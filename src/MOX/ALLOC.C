/* ALLOC.C - allocation of the game's data areas at start-up (Master of Orion II 1.31, L:\MOX\ALLOC.C).
   Reconstructed from ORION2.EXE; function and global names are Simtex's (debug info), the engine prototypes are
   Simtex's (allocate.c, buffer.c); local names, struct tags and the record counts in the comments are ours. */

char *Allocate_Space(int size);
char *Allocate_Dos_Space(int size);
int Linear_Free(void);
char *Allocate_Buffer_Space(int size);
void Clear_Structure(void *p, int size);
int Windows_Check(void);

extern char *global_screen_seg;
extern char *techname_seg;
extern struct s_planet *planet;
extern struct s_player *player;
extern struct s_colony *colony;
extern char *nebula_screen_seg;
extern int global_cache_size;
extern char *global_cache_seg;
extern char *global_data_seg;
extern struct s_nebula *nebula;
extern struct s_star *star;
extern struct s_ship *ship;
extern struct s_leader *leaders;

char *special_names_seg;

void Allocate_Data_Space(void)
{
    int free;

    global_screen_seg = Allocate_Space(1790000);
    techname_seg = Allocate_Space(30000);
    special_names_seg = Allocate_Space(1000);
    planet = (struct s_planet *)Allocate_Space(6120);           /* 360 x 17 bytes */
    Clear_Structure(planet, 6120);
    player = (struct s_player *)Allocate_Space(30024);          /* 8 x 3753 bytes */
    Clear_Structure(player, 30024);
    colony = (struct s_colony *)Allocate_Space(90250);          /* 250 x 361 bytes */
    Clear_Structure(colony, 90250);
    if (Windows_Check()) {
        nebula_screen_seg = 0;
        global_cache_seg = Allocate_Buffer_Space(1525000);
        global_cache_size = 1525000;
    } else {
        free = Linear_Free() * 1000;
        if (free > 1791000) {
            nebula_screen_seg = Allocate_Space(256000);
            free = free - 266000;
            global_cache_seg = Allocate_Buffer_Space(free);
            global_cache_size = free;
        } else {
            nebula_screen_seg = 0;
            global_cache_size = (Linear_Free() - 50) * 1000;
            global_cache_seg = Allocate_Buffer_Space(global_cache_size);
        }
    }
    global_data_seg = Allocate_Dos_Space(10240);
    nebula = (struct s_nebula *)Allocate_Dos_Space(20);         /* 4 x 5 bytes */
    Clear_Structure(nebula, 20);
    star = (struct s_star *)Allocate_Dos_Space(8136);           /* 72 x 113 bytes */
    Clear_Structure(star, 8136);
    ship = (struct s_ship *)Allocate_Dos_Space(64500);          /* 500 x 129 bytes */
    Clear_Structure(ship, 64500);
    leaders = (struct s_leader *)Allocate_Dos_Space(3953);      /* 67 x 59 bytes */
    Clear_Structure(leaders, 3953);
}
