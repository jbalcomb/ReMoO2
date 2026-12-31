#include "..\sound.h"
#include "..\wsimtex.h"
#include "..\dll.h"
#include <string.h>
#include "..\ail.h"
#include "..\lbx.h"
#include <stdio.h>
#include "..\util.h"
#include <stdlib.h>
#include <dos.h>
#include <conio.h>
#include <ctype.h>

/* F:\WLIBS\sound\sound.c - sound effects, music and streams through Miles (AIL 3.x): a 32-entry block list in
   one sound buffer (allocate / merge free and done blocks), 16 sample handles, the XMIDI sequence, LBX-packed
   sounds and music, a double-buffered stream. Names Simtex's (debug info); layout ours. */

#pragma off (check_stack)

/* declaration order = the compiler's symbol-handle buffers (PLAYBOOK SYMBOL HANDLES): 3 groups, prototypes between */
int soundOn = 0;
int musicOn = 0;
DIG_DRIVER *AIL_dig_driver = 0;
MDI_DRIVER *AIL_mdi_driver = 0;
int currentIndex = 0;
SoundIndex soundIndices[33];
HSEQUENCE xmi;
HSAMPLE samples[17];
SDWORD fades[17];
void Audio_Clear_Cache(); void Stop_All_Sounds(); void Stop_Music();
int Is_Sound_Playing(int num); int Get_Sound_Volume(SampleHandle handle);

char *soundBuffer = 0;
int soundBufferSize = 0;
int audioInitialized = 0;
unsigned int current_tick = 0;
char globalSoundVolume = 127;
char globalSoundPan = 64;
char globalMusicVolume = 127;
int globalMaxSoundVolume = 127;
int fadeStreamUp = 0;
char default_sound_file_name[40] = "sound.lbx";
char default_music_file_name[40] = "music.lbx";
char stream_file_name[40] = "stream.lbx";
int doubleBufferEnabled = 0;
HSAMPLE doubleBufferSample = 0;
FILE *doubleBufferFile = 0;
int doubleBufferSize = 0;
int doubleBuffering = 0;
int doubleBufferLoops = 0;
char doubleBufferFilename[80];
char *doubleBuffers[2];
LBX soundLBX, musicLBX;
void Set_Sound_Volume(SampleHandle handle, int volume); void Resume_All_Sounds();
void Set_Sound_Volume_All(int volume);

long doubleBufferDataSize = 0;
int doubleBufferLBXentry = 0;
int doubleBufferHandle = 0;
int global_stream_volume = 100;
int streamIncVal = -1;
int streaming_enabled = 1;
int soundsPlayed = 0;
int soundCallbacks = 0;
lbxHeader streamLBX;

void Set_Sound_Pan_All(int potpos);
int Get_Stream_Volume(void); void Set_Stream_Volume(int volume); SampleHandle Play_Sound_File(char *filename);
SampleHandle Play_Stream_Vol(int num, int vol); void Exit_With_Message(char *message);
extern char secondary_drive_path[]; int File_Exists(char *filename);
void Debug_Break(void);
#pragma aux Debug_Break = "int 3";













void Set_Sound_File(char *filename)
{
    strcpy(default_sound_file_name, filename);
}


void Set_Music_File(char *filename)
{
    strcpy(default_music_file_name, filename);
}


void Set_Audio_Buffer(void *buffer)
{
    if (buffer != 0) {

        soundBufferSize = Get_Remaining_Block_Space(buffer);

        if (soundBufferSize != 0)
            soundBuffer = buffer;
        else
            soundBuffer = 0;

    } else {

        soundBufferSize = 0;
        soundBuffer = 0;
    }

    Audio_Clear_Cache();
}


void cdecl sampleCallback(HSAMPLE sample)
{
    int i, j, state;




    ++soundCallbacks;
    for (i = 1; i < 33; i++) {
        for (j = 0; j < soundIndices[i].state; j++) {
            if (sample == samples[soundIndices[i].handle[j]]) {

                if (soundIndices[i].state > 1) {

                    state = --soundIndices[i].state;
                    soundIndices[i].handle[j] = soundIndices[i].handle[state];

                } else
                    soundIndices[i].state = -1;

                return;
            } } }
}


void cdecl xmiCallback(HSEQUENCE sequence)
{
    int i;

    for (i = 1; i < 33; i++)
        if (soundIndices[i].handle == 17)
            soundIndices[i].state = -1;
}


void cdecl Ail_Timer(void)
{
    ++current_tick;
}


int getFreeSampleHandle()
{
    int i;

    for (i = 1; i < 16; i++)
        if (AIL_sample_status(samples[i]) == 2)
            return i;

    for (i = 1; i < 16; i++)
        if (AIL_sample_status(samples[i]) == 8)
            return i;

    return 0;
}


int getFreeSoundIndex()
{
    int i;

    for (i = 1; i < 33; i++)
        if (soundIndices[i].next == -1 && soundIndices[i].prev == -1)
            return i;

    Debug_Break();
    return -1;
}


void mergeFreeBlocks()
{   int i; SoundIndex *si, *nextSi;
    i = 1;



    while (i != -1 && soundIndices[i].next != -1) {

        si = &soundIndices[i];
        nextSi = &soundIndices[si->next];

        if (si->state == 0 && nextSi->state == 0) {

            si->next = nextSi->next;
            si->length += nextSi->length;
            si->state = 0;
            si->handle[0] = 0;
            si->soundNum = 0;

            memset(nextSi, 0, sizeof(SoundIndex));
            nextSi->next = -1;
            nextSi->prev = -1;
        }

        i = si->next;
    }
}


void mergeDoneBlocks()
{   int i; SoundIndex *si, *nextSi;
    i = 1;



    while (i != -1 && soundIndices[i].next != -1) {

        si = &soundIndices[i];
        nextSi = &soundIndices[si->next];

        if (si->state < 1 && nextSi->state < 1) {

            si->next = nextSi->next;
            si->length += nextSi->length;
            si->state = 0;
            si->handle[0] = 0;
            si->soundNum = 0;

            memset(nextSi, 0, sizeof(SoundIndex));
            nextSi->next = -1;
            nextSi->prev = -1;
        }

        i = si->next;
    }
}


char *allocateSoundBlock(int handle, int num, int size)
{
    int x, i;
    SoundIndex *si;
    int siNum;
    si = soundIndices;
    siNum = 0;

    if (size > soundBufferSize)
        return 0;

    mergeFreeBlocks();

    for (i = 0; i < 3; i++) {
        for (;;) {

            if ((i ? si->state < 1 : si->state == 0) && size <= si->length) {

                x = getFreeSoundIndex();
                if (x < 0)
                    return 0;

                soundIndices[x].prev = siNum;
                soundIndices[x].next = si->next;
                soundIndices[x].location = si->location + size;
                soundIndices[x].length = si->length - size;
                soundIndices[x].state = 0;
                soundIndices[x].handle[0] = 0;
                soundIndices[x].soundNum = 0;

                si->next = x;
                si->handle[0] = handle;
                si->soundNum = num;
                si->length = size;
                si->state = 1;

                return soundBuffer + si->location;
            }

            if (si->next < 0) {

                si = soundIndices;
                siNum = 0;

                if (i == 1)
                    mergeDoneBlocks();

                break;
            }


            siNum = si->next;
            si = &soundIndices[siNum];

        } }

    return 0;
}


void Audio_Init()
{
    int i;
    HTIMER h;

    if (audioInitialized == 0) {


        audioInitialized = 1;

        memset(&soundLBX, 0, sizeof(LBX));
        memset(&musicLBX, 0, sizeof(LBX));
        memset(fades, 0, sizeof(fades));

        AIL_startup();

        h = AIL_register_timer(Ail_Timer);

        if (h == -1) {

            printf("\r\nCould not register timer with AIL.\r\n");
            AIL_shutdown();
            exit(255);
        }

        AIL_set_timer_frequency(h, 60);
        AIL_start_timer(h);

        AIL_set_preference(4, 17);
        AIL_set_preference(7, 1);
        AIL_set_preference(1, 22050);
        AIL_set_preference(8, 0);

        AIL_set_preference(0, 80);


        AIL_dig_driver = AIL_install_DIG_INI();

        if (AIL_dig_driver != 0) {

            LBX_init(&soundLBX, default_sound_file_name);

            memset(samples, 0, sizeof(HSAMPLE));

            for (i = 1; i <= 16; i++) {

                samples[i] = AIL_allocate_sample_handle(AIL_dig_driver);
                AIL_init_sample(samples[i]);
            }
            soundOn = 1;
        }

        if (soundBuffer != 0) {

            soundBufferSize = Get_Remaining_Block_Space(soundBuffer);

            memset(soundBuffer, 0, soundBufferSize);
        }

        memset(soundIndices, 0, sizeof(soundIndices));
        for (i = 0; i < 33; i++) {

            soundIndices[i].next = -1;
            soundIndices[i].prev = -1;
        }

        soundIndices[0].next = 1;
        soundIndices[0].soundNum = -1;
        soundIndices[0].state = 1000000;
        soundIndices[1].length = soundBufferSize;
        soundIndices[1].prev = 0; }
}


void Audio_Uninit()
{
    if (audioInitialized != 0) {


        audioInitialized = 0;

        Stop_All_Sounds();
        Stop_Music();

        LBX_uninit(&soundLBX);
        LBX_uninit(&musicLBX);

        AIL_shutdown();

        soundOn = 0;
        musicOn = 0; }
}


void Audio_Clear_Cache()
{
    int i;

    Stop_All_Sounds();

    if (soundBuffer != 0)
        memset(soundBuffer, 0, soundBufferSize);

    memset(soundIndices, 0, sizeof(soundIndices));
    for (i = 0; i < 33; i++) {

        soundIndices[i].next = -1;
        soundIndices[i].prev = -1;
    }

    soundIndices[0].next = 1;
    soundIndices[0].soundNum = -1;
    soundIndices[0].state = 1000000;
    soundIndices[1].length = soundBufferSize;
    soundIndices[1].prev = 0;
}


void Sound_On()
{
    if (audioInitialized != 0 && AIL_dig_driver != 0)
        soundOn = 1;
}


void Sound_Off()
{
    Stop_All_Sounds();
    soundOn = 0;
}


SampleHandle Play_Sound_Buffer(void *voc)
{
    int handle;

    if (soundOn == 0)
        return 0;

    handle = getFreeSampleHandle();

    if (handle == 0)
        return 0;

    AIL_init_sample(samples[handle]);
    AIL_set_sample_volume(samples[handle], globalSoundVolume);
    AIL_set_sample_pan(samples[handle], globalSoundPan);

    if (AIL_set_sample_file(samples[handle], voc, -1) == 0)
        return 0;

    AIL_start_sample(samples[handle]);

    return handle;
}


SampleHandle Play_Sound(int num)
{
    int i, recordSize;
    char *playBlock;
    int handle;


    if (soundOn == 0)
        return 0;

    handle = getFreeSampleHandle();

    if (handle == 0 || num == 0 || soundBuffer == 0 || soundBufferSize == 0)
        return 0;

    for (i = 0; i < 33; i++) {
        if (soundIndices[i].soundNum == num && soundIndices[i].state != 0) {

            if (soundIndices[i].state == -1) {

                soundIndices[i].state = 1;
                soundIndices[i].handle[0] = handle;

            } else if (soundIndices[i].state > 0) {

                soundIndices[i].handle[soundIndices[i].state] = handle;
                ++soundIndices[i].state;

            } else
                continue;

            AIL_init_sample(samples[handle]);
            AIL_set_sample_volume(samples[handle], globalSoundVolume);
            AIL_set_sample_pan(samples[handle], globalSoundPan);

            AIL_register_EOS_callback(samples[handle], sampleCallback);
            AIL_set_sample_file(samples[handle], soundBuffer + soundIndices[i].location, -1);
            AIL_start_sample(samples[handle]);

            ++soundsPlayed;
            return handle;
        } }

    recordSize = LBX_getRecordLength(&soundLBX, num);

    if (recordSize == 0)
        return 0;

    playBlock = allocateSoundBlock(handle, num, recordSize);

    if (playBlock == 0)
        return 0;

    LBX_readRecord(&soundLBX, num, playBlock);

    AIL_init_sample(samples[handle]);
    AIL_set_sample_volume(samples[handle], globalSoundVolume);
    AIL_set_sample_pan(samples[handle], globalSoundPan);

    if (AIL_set_sample_file(samples[handle], playBlock, -1) == 0)
        return 0;

    AIL_register_EOS_callback(samples[handle], sampleCallback);

    AIL_start_sample(samples[handle]);
    ++soundsPlayed;

    return handle;
}


long Get_Sound_Max_Volume()
{
    return globalMaxSoundVolume * 100 / 127;
}


void Set_Sound_Max_Volume(long volume_percent)
{
    SDWORD i;

    globalMaxSoundVolume = (volume_percent * 127 / 100 < 0) ? 0 : ((volume_percent * 127 / 100 > 127) ? 127 : volume_percent * 127 / 100);
    globalSoundVolume = globalMaxSoundVolume;

    for (i = 1; i <= 16; i++)
        if (Is_Sound_Playing(i) && Get_Sound_Volume(i) > globalSoundVolume && i != doubleBufferHandle)
            Set_Sound_Volume(i, globalSoundVolume);
}


void Restart_Sound(SampleHandle handle)
{
    if (soundOn != 0) {


        if (handle > 0 && handle < 33)
            AIL_start_sample(samples[handle]); }
}


void Stop_Sound(SampleHandle handle)
{
    if (soundOn != 0) {


        if (handle == -1)
            Stop_All_Sounds();
        else if (handle != 0 && handle <= 16 && handle != doubleBufferHandle) {

            AIL_stop_sample(samples[handle]);
            sampleCallback(samples[handle]);
        } }
}


void Stop_All_Sounds()
{
    int i;

    if (soundOn != 0)


        for (i = 1; i <= 16; i++)
            Stop_Sound(i);
}


void Resume_Sound(SampleHandle handle)
{
    if (soundOn != 0) {


        if (handle == -1)
            Resume_All_Sounds();
        else if (handle != 0 && handle <= 16)
            AIL_resume_sample(samples[handle]); }
}


void Resume_All_Sounds()
{
    int i;

    if (soundOn != 0)


        for (i = 1; i <= 16; i++)
            Resume_Sound(i);
}


int Is_Sound_Playing(int num)
{
    int i, j;


    if (soundOn == 0)
        return 0;

    if (num == 0)
        return 0;

    for (i = 0; i < 16; i++)
        if (soundIndices[i].state > 0)
            for (j = 0; j < soundIndices[i].state; j++)
                if (soundIndices[i].handle[j] == num)
                    return 1;

    return 0;
}


int Get_Sound_Volume(SampleHandle handle)
{

    if (soundOn == 0)
        return 0;

    if (handle != 0 && handle <= 16)
        return AIL_sample_volume(samples[handle]);

    return 0;
}


void Set_Sound_Volume(SampleHandle handle, int volume)
{

    if (soundOn != 0) {


        if (handle == -1)
            Set_Sound_Volume_All(volume);
        else if (handle != 0 && handle <= 16 && volume <= 127)
            AIL_set_sample_volume(samples[handle], volume); }
}


void Set_Sound_Volume_All(int volume)
{
    int i;

    if (soundOn != 0) {


        if (volume < 0)
            volume = 0;
        else if (volume > 127)
            volume = 127;

        globalSoundVolume = (volume < 0) ? 0 : ((volume > globalMaxSoundVolume) ? globalMaxSoundVolume : volume);
        for (i = 1; i <= 16; i++)
            if (i != doubleBufferHandle)
                Set_Sound_Volume(i, volume); }
}


int Get_Sound_Pan(SampleHandle handle)
{
    if (soundOn != 0 && handle != 0 && handle <= 16)
        return AIL_sample_pan(samples[handle]);

    return 64;
}


void Set_Sound_Pan(SampleHandle handle, int potpos)
{
    if (soundOn != 0) {


        if (handle == -1)
            Set_Sound_Pan_All(potpos);
        else if (handle != 0 && handle <= 16 && potpos <= 127)
            AIL_set_sample_pan(samples[handle], potpos); }
}


void Set_Sound_Pan_All(int potpos)
{
    int i;

    if (soundOn != 0) {


        if (potpos < 0)
            potpos = 0;
        else if (potpos > 127)
            potpos = 127;

        globalSoundPan = potpos;

        for (i = 1; i <= 16; i++)
            Set_Sound_Pan(i, potpos); }
}


void Loop_Sound(SampleHandle s, int num_loops)
{
    if (s < 1 || s > 16 || num_loops == 0 || soundOn == 0)
        return;

    if (num_loops == -1)
        num_loops = 0;

    if (Is_Sound_Playing(s))
        AIL_set_sample_loop_count(samples[s], num_loops);
}


void Fadeout_Sound(SampleHandle s, int dec_val)
{
    if (s < 1 || s > 16 || soundOn == 0)
        return;

    fades[s] = dec_val;
}


void Pitch_Bend_Sound(SampleHandle s, int bend)
{
    SDWORD rate;

    if (s < 1 || s > 16 || soundOn == 0)
        return;

    rate = AIL_sample_playback_rate(samples[s]);

    rate += bend;

    if (rate < 0)
        rate = 0;

    AIL_set_sample_playback_rate(samples[s], rate);
}


void Music_On()
{
    if (audioInitialized != 0 && AIL_mdi_driver != 0)
        musicOn = 1;
}


void Music_Off()
{
    Stop_Music();
    musicOn = 0;
}


void Play_Music_Buffer(void *buffer)
{
    int error;

    if (musicOn != 0) {


        error = AIL_init_sequence(xmi, buffer, 0);

        if (error > 0) {


            AIL_set_sequence_volume(xmi, globalMusicVolume, 200);

            AIL_start_sequence(xmi); } }
}


void Play_Music(int num)
{
    int i, recordSize;
    char *playBlock;



    if (num == 0 || musicOn == 0)
        return;

    for (i = 0; i < 33; i++) {
        if (num + 512 == soundIndices[i].soundNum && soundIndices[i].state != 0) {

            if (soundIndices[i].state == -1)
                soundIndices[i].state = 1;
            else if (soundIndices[i].state > 0)
                ++soundIndices[i].state;
            else
                continue;

            AIL_stop_sequence(xmi);
            AIL_register_sequence_callback(xmi, xmiCallback);
            AIL_init_sequence(xmi, soundBuffer + soundIndices[i].location, 0);
            AIL_set_sequence_volume(xmi, globalMusicVolume, 200);
            AIL_start_sequence(xmi);

            return;
        } }

    recordSize = LBX_getRecordLength(&musicLBX, num);

    if (recordSize == 0) return;


    playBlock = allocateSoundBlock(17, num + 512, recordSize);

    if (playBlock == 0) return;


    LBX_readRecord(&musicLBX, num, playBlock);

    AIL_stop_sequence(xmi);
    AIL_init_sequence(xmi, playBlock, 0);
    AIL_set_sequence_volume(xmi, globalMusicVolume, 200);
    AIL_register_sequence_callback(xmi, xmiCallback);
    AIL_start_sequence(xmi);
}


void Stop_Music()
{
    if (musicOn != 0)


        AIL_end_sequence(xmi);
}


void Resume_Music()
{
    if (musicOn != 0)


        AIL_resume_sequence(xmi);
}


void Set_Music_Volume(int volume)
{
    if (volume < 0 || volume > 127 || musicOn == 0)
        return;

    globalMusicVolume = volume;

    AIL_set_sequence_volume(xmi, volume, 200);
}


int Get_Music_Volume()
{
    if (musicOn == 0)
        return 0;

    return AIL_sequence_volume(xmi);
}


void Loop_Music(int num_loops)
{
    if (musicOn != 0)


        AIL_set_sequence_loop_count(xmi, num_loops);
}


void Fade_Music_Down(int seconds)
{
    if (musicOn != 0)


        AIL_set_sequence_volume(xmi, 0, seconds * 1000);
}


void Fade_Music_Up(int seconds)
{
    if (musicOn != 0)


        AIL_set_sequence_volume(xmi, 127, seconds * 1000);
}


int Is_Music_Playing()
{
    if (musicOn == 0)
        return 0;

    return AIL_sequence_status(xmi) == 4;

}


void Register_Music_Callback(CALLBACK callback)
{
    if (musicOn != 0)


        AIL_register_sequence_callback(xmi, callback);
}


void Sound_Update(void)
{
    int i, vol, len, b, done;





    if (soundOn != 0) {


        for (i = 1; i < 16; i++) {
            if (fades[i] != 0 && Is_Sound_Playing(i)) {

                vol = (Get_Sound_Volume(i) - fades[i] > 0) ? Get_Sound_Volume(i) - fades[i] : 0;

                Set_Sound_Volume(i, vol);

                if (vol == 0) {

                    Stop_Sound(i);
                    fades[i] = 0;
                }
        } }

        if (doubleBuffering == 0 || doubleBufferSample == 0)
            return;

        if (fadeStreamUp != 0) {

            vol = streamIncVal + Get_Stream_Volume();

            if (vol >= global_stream_volume) {

                vol = global_stream_volume;
                fadeStreamUp = 0;
            }

            Set_Stream_Volume(vol);
        }

        done = AIL_sample_status(doubleBufferSample) == 2;
        b = AIL_sample_buffer_ready(doubleBufferSample);

        if (b != -1) {

            if (b != 0 && b != 1)
                Exit_With_Message("AIL error\n");

            len = (doubleBufferDataSize > doubleBufferSize) ? doubleBufferSize : doubleBufferDataSize;

            len = fread(doubleBuffers[b], 1, len, doubleBufferFile);
            doubleBufferDataSize -= len;

            AIL_load_sample_buffer(doubleBufferSample, b, doubleBuffers[b], len);

        } else if (done != 0) {

            vol = Get_Stream_Volume();
            AIL_stop_sample(doubleBufferSample);
            doubleBuffering = 0;
            fclose(doubleBufferFile);
            doubleBufferFile = 0;
            doubleBufferSample = 0;
            doubleBufferHandle = 0;
            streamIncVal = -1;

            if (doubleBufferLoops != 0) {

                if (doubleBufferLBXentry < 1)
                    Play_Sound_File(doubleBufferFilename);
                else
                    Play_Stream_Vol(doubleBufferLBXentry, vol);

                if (doubleBufferLoops > 0)
                    --doubleBufferLoops;
            }
        }
    }
}




SampleHandle Play_Sound_File(char *filename)
{
    char alt_path[80];
    HTIMER t;
    int s;

    if (soundOn == 0 || streaming_enabled == 0)
        return 0;

    s = getFreeSampleHandle();

    if (s == 0)
        return 0;

    if (doubleBufferEnabled == 0) {

        doubleBufferSize = AIL_minimum_sample_buffer_size(AIL_dig_driver, 22050, 2) << 5;

        doubleBuffers[0] = _nmalloc(doubleBufferSize);
        doubleBuffers[1] = _nmalloc(doubleBufferSize);

        if (doubleBuffers[0] == 0 || doubleBuffers[1] == 0)
            Exit_With_Message("Out of memory\n");

        doubleBufferEnabled = 1;
    }

    if (doubleBufferSample != 0)
        AIL_stop_sample(doubleBufferSample);

    if (doubleBufferFile != 0 && doubleBufferLBXentry < 1)
        fclose(doubleBufferFile);

    doubleBufferDataSize = 0;
    doubleBufferLBXentry = -1;

    memset(doubleBuffers[0], 0, doubleBufferSize);
    memset(doubleBuffers[1], 0, doubleBufferSize);

    if (!File_Exists(filename)) {

        strcpy(alt_path, secondary_drive_path);
        strcat(alt_path, filename);

        if (!File_Exists(alt_path))
            return 0;

        doubleBufferFile = fopen(alt_path, "rb");

    } else
        doubleBufferFile = fopen(filename, "rb");

    if (doubleBufferFile == 0) {

        sprintf(alt_path, "\nError opening %s\n", filename);
        Exit_With_Message(alt_path);
    }

    fread(doubleBuffers[0], 1, 44, doubleBufferFile);
    doubleBufferDataSize = *(long *)(doubleBuffers[0] + 40);

    if (doubleBufferFile == 0)
        return 0;

    strcpy(doubleBufferFilename, filename);

    doubleBuffering = 1;
    doubleBufferSample = samples[s];
    AIL_init_sample(doubleBufferSample);
    AIL_set_sample_type(doubleBufferSample, 2, 0);
    AIL_set_sample_playback_rate(doubleBufferSample, 22050);
    Sound_Update();

    return s;
}


void Loop_Sound_File(int loops)
{
    doubleBufferLoops = loops;
}
















void Set_Stream_Filename(char *filename)
{
    SDWORD i;

    if (*filename != 0)
        strcpy(stream_file_name, filename);

    for (i = 0; i < strlen(filename); i++)
        if (filename[i] == '.') {

            filename[i] = 0;
            break;
        }

    strcat(filename, ".lbx");
}


SampleHandle Play_Stream_Vol(int num, int vol)
{
    char alt_path[80];
    HTIMER t;
    int s;

    if (num < 1 || streaming_enabled == 0 || soundOn == 0)
        return 0;

    s = getFreeSampleHandle();

    if (s == 0)
        return 0;

    if (doubleBufferEnabled == 0) {
        int multiplier;
        multiplier = 16;

        doubleBuffers[0] = 0;
        doubleBuffers[1] = 0;

        while (multiplier != 0 && (doubleBuffers[0] == 0 || doubleBuffers[1] == 0)) {

            doubleBufferSize = multiplier * AIL_minimum_sample_buffer_size(AIL_dig_driver, 22050, 2);

            doubleBuffers[0] = _nmalloc(doubleBufferSize);
            doubleBuffers[1] = _nmalloc(doubleBufferSize);
            multiplier -= 2;
        }

        if (doubleBuffers[0] == 0 || doubleBuffers[1] == 0)
            Exit_With_Message("Out of memory\n");

        doubleBufferEnabled = 1; }
    if (doubleBufferSample != 0)


        AIL_stop_sample(doubleBufferSample);

    if (doubleBufferFile != 0)
        fclose(doubleBufferFile);

    doubleBufferDataSize = 0;
    doubleBufferLBXentry = num;

    memset(doubleBuffers[0], 0, doubleBufferSize);
    memset(doubleBuffers[1], 0, doubleBufferSize);

    if (!File_Exists(stream_file_name)) {

        strcpy(alt_path, secondary_drive_path);
        strcat(alt_path, stream_file_name);

        if (!File_Exists(alt_path))
            return 0;

        doubleBufferFile = fopen(alt_path, "rb");

    } else
        doubleBufferFile = fopen(stream_file_name, "rb");

    if (doubleBufferFile == 0)
        return 0;

    fread(&streamLBX, sizeof(lbxHeader), 1, doubleBufferFile);

    fseek(doubleBufferFile, streamLBX.offsets[num], SEEK_SET);

    fread(doubleBuffers[0], 1, 44, doubleBufferFile);
    doubleBufferDataSize = *(long *)(doubleBuffers[0] + 40);

    strcpy(doubleBufferFilename, stream_file_name);

    doubleBuffering = 1;
    doubleBufferSample = samples[s];
    doubleBufferHandle = s;
    AIL_init_sample(doubleBufferSample);
    AIL_set_sample_type(doubleBufferSample, 2, 0);
    AIL_set_sample_playback_rate(doubleBufferSample, 22050);

    Set_Stream_Volume(vol);

    Sound_Update();

    return s;
}


SampleHandle Play_Stream(int num)
{
    return Play_Stream_Vol(num, global_stream_volume);
}


void Stop_Stream(void)
{
    if (soundOn != 0) {


        if (doubleBufferSample != 0) {

            AIL_stop_sample(doubleBufferSample);
            fades[doubleBufferHandle] = 0;
            doubleBuffering = 0;
            if (doubleBufferFile != 0)
                fclose(doubleBufferFile);
            doubleBufferFile = 0;
            doubleBufferSample = 0;
            doubleBufferHandle = 0;
            streamIncVal = -1;
            doubleBufferLoops = 0;
            fadeStreamUp = 0; } }

}


void Set_Stream_Volume(int volume)
{
    if (soundOn != 0) {


        if (volume > global_stream_volume)
            volume = global_stream_volume;

        volume = volume * 127 / 100;

        if (doubleBufferSample != 0)
            AIL_set_sample_volume(doubleBufferSample, volume); }
}


int Get_Stream_Volume(void)
{
    int volume;

    if (doubleBufferSample != 0) {

        volume = AIL_sample_volume(doubleBufferSample);
        volume = volume * 100 / 127;
        return volume;
    }

    return 0;
}


void Loop_Stream(int num_loops)
{
    doubleBufferLoops = num_loops;
}


int Is_Stream_Playing(void)
{
    if (soundOn == 0)
        return 0;

    if (doubleBufferSample != 0 && AIL_sample_status(doubleBufferSample) == 4)
        return 1;

    return 0;
}


void Fade_Stream_Down(int dec_val)
{
    if (soundOn != 0) {


        if (doubleBufferHandle > 0) {

            fadeStreamUp = 0;
            Fadeout_Sound(doubleBufferHandle, dec_val); } }

}


void Set_Stream_Max_Volume(long volume_percent)
{
    if (volume_percent >= 0 && volume_percent <= 100)
        global_stream_volume = volume_percent;
}


long Get_Stream_Max_Volume()
{
    return global_stream_volume;
}


void Fade_Stream_Up(int inc_val)
{
    fades[doubleBufferHandle] = 0;
    streamIncVal = inc_val;
    fadeStreamUp = 1;
}


void Stream_On()
{
    if (audioInitialized != 0)
        streaming_enabled = 1;
}


void Stream_Off()
{
    Stop_Stream();
    streaming_enabled = 0;
}
