/* ail.h - Miles Sound System (AIL 3.x) declarations used by the engine's sound code (F:\WLIBS\ail.h: the
   name and place are Simtex's, from sound.c's include list). Miles 3.x headers were never published with
   the game: the types below come from the EXE's debug type records, the prototypes from the calls' code
   (cdecl, caller pops); layout ours. */
#ifndef AIL_H
#define AIL_H
#pragma pack(1)    /* Miles structs are byte-packed (VDI_HDR: a REALFAR at +0x12); left on - sound.c's _DATA is packed too */

#ifndef WSIMTEX_H   /* ours: smckplay.c has the Miles base types from here (its type records: after time.h, before
                       CALLBACK); sound.c includes wsimtex.h / dll.h first and has them from there */
typedef unsigned char UBYTE;
typedef unsigned short UWORD;
typedef unsigned long ULONG;
typedef char BYTE;
typedef short WORD;
typedef long LONG;
#endif

typedef void *CALLBACK;
typedef ULONG REALFAR;
typedef LONG HTIMER;

typedef struct {
    WORD IO;
    WORD IRQ;
    WORD DMA_8_bit;
    WORD DMA_16_bit;
    LONG IO_reserved[4];
} IO_PARMS;

typedef struct {
    BYTE ID[8];
    ULONG driver_version;
    REALFAR common_IO_configurations;
    UWORD num_IO_configurations;
    REALFAR environment_string;
    IO_PARMS IO;
    WORD service_rate;
    UWORD busy;
    UWORD driver_num;
    UWORD this_ISR;
    REALFAR prev_ISR;
    BYTE scratch[128];
    BYTE dev_name[80];
} VDI_HDR;

typedef struct {
    REALFAR seg;
    ULONG sel;
    void *buf;
    VDI_HDR *VHDR;
    LONG type;
    LONG initialized;
    LONG PM_ISR;
    HTIMER server;
    void (cdecl *destructor)(void *);
    void *descriptor;
} AIL_DRIVER;

typedef struct {
    UWORD minimum_physical_sample_rate;
    UWORD nominal_physical_sample_rate;
    UWORD maximum_physical_sample_rate;
    UWORD minimum_DMA_half_buffer_size;
    UWORD maximum_DMA_half_buffer_size;
    ULONG flags;
} DIG_MODE;

typedef struct {
    UBYTE format_supported[16];
    DIG_MODE format_data[16];
} DIG_DDT;

typedef struct {
    REALFAR DMA_buffer_A;
    REALFAR DMA_buffer_B;
    WORD active_buffer;
} DIG_DST;

typedef struct _SAMPLE SAMPLE;

struct _DIG_DRIVER {
    AIL_DRIVER *drvr;
    DIG_DDT *DDT;
    DIG_DST *DST;
    HTIMER timer;
    LONG half_buffer_size;
    LONG DMA_rate;
    LONG hw_format;
    ULONG hw_mode_flags;
    REALFAR DMA_seg;
    ULONG DMA_sel;
    void *DMA_buf;
    void *DMA[2];
    WORD *buffer_flag;
    LONG last_buffer;
    LONG channels_per_sample;
    LONG bytes_per_channel;
    LONG channels_per_buffer;
    LONG samples_per_buffer;
    LONG build_size;
    LONG *build_buffer;
    LONG playing;
    LONG quiet;
    SAMPLE *samples;
    LONG n_samples;
    LONG n_active_samples;
    LONG system_data[8];
};

typedef struct _DIG_DRIVER DIG_DRIVER;

struct _SAMPLE {
    struct _DIG_DRIVER *driver;
    ULONG status;
    void *start[2];
    ULONG len[2];
    ULONG pos[2];
    ULONG done[2];
    LONG current_buffer;
    LONG last_buffer;
    LONG loop_count;
    LONG format;
    ULONG flags;
    LONG playback_rate;
    LONG volume;
    LONG pan;
    LONG vol_scale[2][256];
    CALLBACK SOB;
    CALLBACK EOB;
    CALLBACK EOS;
    LONG user_data[8];
    LONG system_data[8];
};

typedef SAMPLE *HSAMPLE;

typedef struct {
    REALFAR library_environment;
    REALFAR GTL_suffix;
    UWORD num_voices;
    UWORD max_melodic_channel;
    UWORD min_melodic_channel;
    UWORD percussion_channel;
} MDI_DDT;

typedef struct {
    BYTE library_directory[128];
    BYTE GTL_filename[128];
    BYTE MIDI_data[512];
} MDI_DST;

typedef struct {
    LONG program[16];
    LONG pitch_l[16];
    LONG pitch_h[16];
    LONG c_lock[16];
    LONG c_prot[16];
    LONG c_v_prot[16];
    LONG bank[16];
    LONG indirect[16];
    LONG callback[16];
    LONG mod[16];
    LONG vol[16];
    LONG pan[16];
    LONG exp[16];
    LONG sus[16];
    LONG reverb[16];
    LONG chorus[16];
    LONG bend_range[16];
} CTRL_LOG;

typedef struct {
    struct _MDI_DRIVER *driver;
    ULONG status;
    void *TIMB;
    void *RBRN;
    void *EVNT;
    BYTE *EVNT_ptr;
    BYTE *ICA;
    CALLBACK prefix_callback;
    CALLBACK trigger_callback;
    CALLBACK EOS;
    LONG loop_count;
    LONG interval_count;
    LONG interval_num;
    LONG volume;
    LONG volume_target;
    LONG volume_accum;
    LONG volume_period;
    LONG tempo_percent;
    LONG tempo_target;
    LONG tempo_accum;
    LONG tempo_period;
    LONG tempo_error;
    LONG beat_count;
    LONG measure_count;
    LONG time_numerator;
    LONG time_fraction;
    LONG beat_fraction;
    LONG time_per_beat;
    void *FOR_ptrs[4];
    LONG FOR_loop_count[4];
    LONG chan_map[16];
    CTRL_LOG shadow;
    LONG note_count;
    LONG note_chan[32];
    LONG note_num[32];
    LONG note_time[32];
    LONG user_data[8];
    LONG system_data[8];
} SEQUENCE;

typedef SEQUENCE *HSEQUENCE;

struct _MDI_DRIVER {
    AIL_DRIVER *drvr;
    MDI_DDT *DDT;
    MDI_DST *DST;
    HTIMER timer;
    LONG interval_time;
    LONG disable;
    SEQUENCE *sequences;
    LONG n_sequences;
    LONG lock[16];
    HSEQUENCE locker[16];
    HSEQUENCE owner[16];
    HSEQUENCE user[16];
    LONG state[16];
    LONG notes[16];
    CALLBACK event_trap;
    CALLBACK timbre_trap;
    LONG message_count;
    LONG offset;
    LONG system_data[8];
};

typedef struct _MDI_DRIVER MDI_DRIVER;


/* the AIL calls sound.c makes (Miles 3.x API names; cdecl, caller pops) */
void cdecl AIL_startup(void);
void cdecl AIL_shutdown(void);
HTIMER cdecl AIL_register_timer(void (cdecl *callback)());
void cdecl AIL_set_timer_frequency(HTIMER timer, ULONG hertz);
void cdecl AIL_start_timer(HTIMER timer);
LONG cdecl AIL_set_preference(ULONG number, LONG value);
DIG_DRIVER *cdecl AIL_install_DIG_INI(void);
HSAMPLE cdecl AIL_allocate_sample_handle(DIG_DRIVER *dig);
void cdecl AIL_init_sample(HSAMPLE S);
LONG cdecl AIL_set_sample_file(HSAMPLE S, void *file_image, LONG block);
void cdecl AIL_set_sample_type(HSAMPLE S, LONG format, ULONG flags);
void cdecl AIL_start_sample(HSAMPLE S);
void cdecl AIL_stop_sample(HSAMPLE S);
void cdecl AIL_resume_sample(HSAMPLE S);
ULONG cdecl AIL_sample_status(HSAMPLE S);
LONG cdecl AIL_sample_volume(HSAMPLE S);
void cdecl AIL_set_sample_volume(HSAMPLE S, LONG volume);
LONG cdecl AIL_sample_pan(HSAMPLE S);
void cdecl AIL_set_sample_pan(HSAMPLE S, LONG pan);
LONG cdecl AIL_sample_playback_rate(HSAMPLE S);
void cdecl AIL_set_sample_playback_rate(HSAMPLE S, LONG playback_rate);
void cdecl AIL_set_sample_loop_count(HSAMPLE S, LONG loop_count);
ULONG cdecl AIL_minimum_sample_buffer_size(DIG_DRIVER *dig, LONG playback_rate, LONG format);
LONG cdecl AIL_sample_buffer_ready(HSAMPLE S);
void cdecl AIL_load_sample_buffer(HSAMPLE S, ULONG buff_num, void *buffer, ULONG len);
CALLBACK cdecl AIL_register_EOS_callback(HSAMPLE S, void (cdecl *EOS)(HSAMPLE S));
ULONG cdecl AIL_init_sequence(HSEQUENCE S, void *start, LONG sequence_num);
void cdecl AIL_start_sequence(HSEQUENCE S);
void cdecl AIL_stop_sequence(HSEQUENCE S);
void cdecl AIL_resume_sequence(HSEQUENCE S);
void cdecl AIL_end_sequence(HSEQUENCE S);
ULONG cdecl AIL_sequence_status(HSEQUENCE S);
LONG cdecl AIL_sequence_volume(HSEQUENCE S);
void cdecl AIL_set_sequence_volume(HSEQUENCE S, LONG volume, LONG milliseconds);
void cdecl AIL_set_sequence_loop_count(HSEQUENCE S, LONG loop_count);
CALLBACK cdecl AIL_register_sequence_callback(HSEQUENCE S, CALLBACK callback);

#endif
