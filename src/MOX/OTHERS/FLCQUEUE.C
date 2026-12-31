/* FLCQUEUE.C - a queue of animations (flics) drawn every frame (Master of Orion II 1.31, D:\MOX\OTHERS\FLCQUEUE.C).
   Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info), the engine prototypes and
   struct s_animation_header are Simtex's (animate.c, graphics.c, strings.c); the queue record's tag, its field
   names and the parameter names are ours. */

struct s_animation_header {             /* animate.c */
    short ddx;
    short ddy;
    short current_frame;
    short total_frames;
    char repeat_frame;
    char multi_frame_full_store;
    char group_count;
    char mask;
    char *frame_offsets[510];
};

struct s_flic_queue {                   /* ours: one queued animation, 12 bytes */
    short x;
    short y;
    short frame;
    struct s_animation_header *anim;
    char mode;                          /* 0 = loop, 1 = play once, then leave the queue */
    char clip;                          /* draw clipped to the 640 x 480 window */
};

void Set_Animation_Frame(struct s_animation_header *anim, long frame);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Clip_Off(void);
void Draw(short x, short y, void *pict);
void Delete_Structure(short entry, char *table, int size, short count);

static short n_queue_entries = 0;
static struct s_flic_queue flic_queue[100];

static void Draw_Queue_Entry(short entry);

void Allocate_Flic_Queue_And_Pointers(void)
{
    n_queue_entries = 0;
}

void Deallocate_Flic_Queue_And_Pointers(void)
{
    n_queue_entries = 0;
}

void Add_Flic_To_End_Of_Queue(short x, short y, struct s_animation_header *anim, char mode, char clip)
{
    if (n_queue_entries < 100) {
        flic_queue[n_queue_entries].x = x;
        flic_queue[n_queue_entries].y = y;
        flic_queue[n_queue_entries].anim = anim;
        flic_queue[n_queue_entries].mode = mode;
        flic_queue[n_queue_entries].clip = clip;
        n_queue_entries++;
    }
}

void Draw_Flic_Queue(void)
{
    short i;

    for (i = 0; i < n_queue_entries; i++) {
        Draw_Queue_Entry(i);
    }
}

static void Draw_Queue_Entry(short entry)
{
    Set_Animation_Frame(flic_queue[entry].anim, flic_queue[entry].frame);
    if (flic_queue[entry].clip) {
        Set_Window(0, 0, 639, 479);
        Clip_On();
        Draw(flic_queue[entry].x, flic_queue[entry].y, flic_queue[entry].anim);
        Clip_Off();
    } else {
        Draw(flic_queue[entry].x, flic_queue[entry].y, flic_queue[entry].anim);
    }
    flic_queue[entry].frame++;
    switch (flic_queue[entry].mode) {
    case 0:
        if (flic_queue[entry].frame >= flic_queue[entry].anim->total_frames) {
            flic_queue[entry].frame = 0;
        }
        break;
    case 1:
        if (flic_queue[entry].frame >= flic_queue[entry].anim->total_frames) {
            Delete_Structure(entry, (char *)flic_queue, sizeof(struct s_flic_queue), 100);
            n_queue_entries--;
        }
        break;
    }
}

static void Squeze_Out_Queue_Entry(short entry)
{
    Delete_Structure(entry, (char *)flic_queue, sizeof(struct s_flic_queue), 100);
    n_queue_entries--;
}
