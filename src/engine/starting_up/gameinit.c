/* BOTH GAMES | engine > starting up > gameinit.c */
/* Game start-up: heaps for the game's systems, the build id. */
#include "system.h"
#include "sce.h"
#include "options.h"

/* Heap marks: up to 8 nested save points of the main heap, each with how much was taken since. */
typedef struct {
    u32 *mark;
    s32 size;
} HeapMark;

extern HeapMark gHeapCheckpoints[8];
extern s32 D_0023BB20;          /* deepest mark used */
extern s32 D_0023BB24;          /* most memory taken under one mark */

s32 flGetFrame(u32 *mark);
#define init_new_game_state func_001AE160 /* the symbol lists' name for it */
void init_new_game_state(void);
void func_001B98A0(void);
void flReleaseFrame(u32 *mark);

/* A simple arena carved from the big block. */
typedef struct {
    u32 base;
    u32 size;
    u32 used;
    u32 left;
} Arena;

extern Arena gSmallArena;
extern u8 gCharacterPads[8];
extern char D_00217248[];       /* "Nov 17 2003" */
extern char D_00217258[];       /* "22:18:28" */
extern char *D_00217270[12];    /* "Jan" ... "Dec" */
extern char D_00232020[];       /* "%02d" */
extern char D_00232028[];       /* "0%s" */
extern char D_00232030[];       /* "%s" */
extern char D_00232038[];       /* "%s%s%s%s%s" */
extern char D_002F87F0[];
char *strtok(char *s, const char *delim);
s32 strcmp(const char *a, const char *b);
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];

typedef struct {
    char build[10];     /* "YYMMDDhh" */
    char version[10];   /* "1000" */
    s32 unk14;
} BuildInfo;

extern BuildInfo gUpdatePatchInfo;
extern char D_00239B90[];       /* "1000" */
char *strncpy(char *dst, const char *src, u32 n);

/* The game's persistent state (what goes into a save), cleared at start-up. */
#ifdef VERSION_F1_PAL
typedef struct {
    u8 unk0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 nameCount;               /* 0x1E */
    u8 unk1F;
    u8 unk20[0x48 - 0x20];
    char names[1][0x18];        /* 0x48 */
    u8 unk60[0x2340 - 0x60];
    s32 unk2340;
    u8 unk2344[0x235C - 0x2344];
    u32 unlocked[(0x241C - 0x235C) / 4];     /* 0x235C: bit set */
} GameState;
#else
typedef struct {
    u8 unk0[0x1C];
    u8 unk1C;
    u8 playerNo[3];
    u8 nameCount;               /* 0x20 */
    u8 unk21[2];
    u8 unk23;
    u8 unk24[0x9C - 0x24];
    char names[1][0x18];        /* 0x9C */
    u8 unkB4[0x2394 - 0xB4];
    s32 unk2394;
    u8 unk2398[0x4078 - 0x2398];
    s32 unk4078;
    u8 unk407C[0x4094 - 0x407C];
    u32 unlocked[(0x4234 - 0x4094) / 4];     /* 0x4094: bit set */
} GameState;
#endif

extern GameState gSystemSave;
extern s16 D_002167D0[];        /* bits set at start, -1 terminated */
extern u8 D_00239F58[8];        /* name slots, 0xFF terminated */
extern char *D_002167B0[];
extern char D_00231C70[];       /* "%s" */
extern s16 gFrameCounter;
extern s16 D_0023BB94;
extern u32 D_0023BB68[2];       /* heap mark for the game */

typedef struct {
    u32 a3065D8;
    u32 a3065DC;
    u32 a3065E0;
    u8 pad3065E4[0xc];
    u32 a3065F0;
    u32 a3065F4;
    u32 a3065F8;
    u32 a3065FC;
    u32 a306600;
    u32 a306604;
    u32 a306608;
    u32 a30660C;
    u32 a306610;
    u32 a306614;
    u32 a306618;
    u32 a30661C;
    u32 a306620;
    u32 a306624;
    u32 a306628;
    u32 a30662C;
    u32 a306630;
    u32 a306634;
    u32 a306638;
    u32 a30663C;
    u32 a306640;
} GameAreas;

extern GameAreas D_003065D8;   /* addresses of the game's memory areas */
#ifdef VERSION_F1_PAL
extern u32 gSpareArena;         /* what is left of the small arena; nothing reads it */
#endif
void flSetFPS(s32 wait);
void set_clay_buffer_address(s32 value);

/* The build-id delimiters " :\t\n" (see func_001B98A0). */
typedef struct {
    char s[5];
} Delims;

#ifdef VERSION_F2
extern unsigned char D_00231FC8[];

extern unsigned char D_00231FD8[];

extern unsigned char D_00231FE8[];

extern unsigned char D_00231FF8[];

extern unsigned char D_00232008[];

extern unsigned char D_00232018[];
#else
extern char D_00231C50[];

extern char D_00231C58[];

extern char D_00231C60[];

extern char D_00231C68[];

extern unsigned char D_00231FC0[];

extern unsigned char D_00231FC8[];

extern unsigned char D_00231FD0[];

extern unsigned char D_00231FD8[];

extern unsigned char D_00231FE0[];

extern unsigned char D_00231FE8[];

extern unsigned char D_00231FF0[];

extern unsigned char D_00231FF8[];

extern unsigned char D_00232000[];

extern unsigned char D_00232008[];

extern unsigned char D_00232010[];

extern unsigned char D_00232018[];
#endif

#ifdef VERSION_F2
char D_00217248[] = "Aug 18 2004";

char D_00217258[] = "16:24:06";

unsigned char D_00231FC0[16] =
    "Jan\0\0\0\0\0"
    "Feb";

unsigned char D_00231FD0[16] =
    "Mar\0\0\0\0\0"
    "Apr";

unsigned char D_00231FE0[16] =
    "May\0\0\0\0\0"
    "Jun";

unsigned char D_00231FF0[16] =
    "Jul\0\0\0\0\0"
    "Aug";

unsigned char D_00232000[16] =
    "Sep\0\0\0\0\0"
    "Oct";

unsigned char D_00232010[16] =
    "Nov\0\0\0\0\0"
    "Dec";
#else
char D_00231C48[8] = "\224\255\220\266";

/* The first piece of each scenario's name, for saves and the record page. */
char *D_002167B0[8] = {
    (char *)D_00231C48, D_00231C50, D_00231C58, D_00231C60, D_00231C68, NULL, NULL,
    NULL,
};

s16 D_002167D0[16] = {
    0, 12, 15, 18, 21, 24, 27, 30, 33, -1, 0, 0, 0, 0, 0, 0,
};

char D_00217248[] = "Nov 17 2003";

char D_00217258[] = "22:18:28";
#endif

char *D_00217270[12] = {
    (char *)D_00231FC0, (char *)D_00231FC8, (char *)D_00231FD0, (char *)D_00231FD8, (char *)D_00231FE0,
    (char *)D_00231FE8, (char *)D_00231FF0, (char *)D_00231FF8, (char *)D_00232000, (char *)D_00232008,
    (char *)D_00232010, (char *)D_00232018,
};

#ifndef VERSION_F2
char D_00231C70[16] = "%s";
#endif

char D_00232020[16] =
    "%02d\0\0\0\0"
    "0%s";

char D_00232030[32] = {
    37, 115, 0, 0, 0, 0, 0, 0, 37, 115, 37, 115, 37, 115, 37, 115, 37, 115, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

#ifndef VERSION_F2
u8 D_00239F58[8] = {
    0, 1, 2, 3, 4, 0xFF, 0, 0,
};
#endif

Delims D_00239FA0 = {
    " :\011\n",
};

#ifndef VERSION_F2
char D_00231C50[16] = {
    -105, -21, -119, -70, 0, 0, 0, 0, -111, -125, -116, 65, 0, 0, 0, 0,
};

char D_00231C60[16] = {
    -115, -106, -119, -118, 0, 0, 0, 0, -116, -120, -120, -45, 0, 0, 0, 0,
};

unsigned char D_00231FC0[16] =
    "Jan\0\0\0\0\0"
    "Feb";

unsigned char D_00231FD0[16] =
    "Mar\0\0\0\0\0"
    "Apr";

unsigned char D_00231FE0[16] =
    "May\0\0\0\0\0"
    "Jun";

unsigned char D_00231FF0[16] =
    "Jul\0\0\0\0\0"
    "Aug";

unsigned char D_00232000[16] =
    "Sep\0\0\0\0\0"
    "Oct";

unsigned char D_00232010[16] =
    "Nov\0\0\0\0\0"
    "Dec";
#endif

/* Clears the table of heap checkpoints and its two counters.
   Both games. */
void clear_heap_checkpoints(void) {
    memset(gHeapCheckpoints, 0, sizeof(gHeapCheckpoints));
    D_0023BB20 = 0;
    D_0023BB24 = 0;
}

/* Clears the session settings and the heap checkpoints.
   File 1 only. */
void clear_session_settings(void) {
#if defined(VERSION_F1_PAL)
    memset(&gOptions, 0, 0xF4);
#elif defined(VERSION_F1_US_200)
    memset(&gOptions, 0, 0xF0);
#else
    memset(&gOptions, 0, 0xE0);
#endif
    clear_heap_checkpoints();
}

/* Records a heap position in the first free of eight checkpoint slots (hangs when all are used).
   Both games. */
void push_front_arena_checkpoint(u32 *mark) {
    s32 i = 0;
    HeapMark *m = gHeapCheckpoints;

    for (; i < 8; i++, m++) {
        if (m->mark == NULL) {
            break;
        }
    }
    if (i == 8) {
        while (1) {
        }
    }
    flGetFrame(mark);
    if (D_0023BB20 < i) {
        D_0023BB20 = i;
    }
    m->mark = mark;
}

/* Take memory under the innermost mark.
   Both games. */
u32 alloc_front_arena_bytes(u32 size) {
    s32 i = 7;
    HeapMark *m = &gHeapCheckpoints[7];

    for (; i >= 0; i--, m--) {
        if (m->mark != NULL) {
            break;
        }
    }
    m->size += size;
    if (D_0023BB24 < m->size) {
        D_0023BB24 = m->size;
    }
    return flAllocMemory(size);
}

/* Gives back everything taken since a mark (and the marks inside it).
   Both games. */
void pop_front_arena_checkpoint(u32 *mark) {
    s32 i = 0;
    HeapMark *m = gHeapCheckpoints;

    for (; i < 8; i++, m++) {
        if (m->mark == mark) {
            break;
        }
    }
    if (i == 8) {
        while (1) {
        }
    }
    flReleaseFrame(mark);
    for (; i < 8; i++, m++) {
        m->mark = NULL;
        m->size = 0;
    }
}

/* Empty function.
   File 1 only. */
void empty_leaf_1AF900_preserving_v0(void) {
}

/* Sets up the small bump allocator over the given memory range.
   Both games. */
void initialize_small_unaligned_bump_arena(u32 base, u32 size) {
    memset(&gSmallArena, 0, sizeof(Arena));
    gSmallArena.base = base;
    gSmallArena.size = size;
    gSmallArena.left = size;
}

/* Takes size bytes from the small bump allocator and returns their address, or 0 when it is full. In PAL File 1 a size
   of -1 takes all that is left.
   Both games. */
u32 alloc_small_arena_bytes(u32 size) {
    Arena *a = &gSmallArena;
    u32 p = 0;

#ifdef VERSION_F1_PAL
    if (size == -1) {
        size = a->left;
        if (size != 0) {
            p = a->base + a->used;
            a->used += size;
            a->left = 0;
        }
    } else
#endif
    if (a->left >= size) {
        p = a->base + a->used;
        a->used += size;
        a->left -= size;
    }
    return p;
}

/* Fills a table with 0xFF bytes.
   Both games. */
void func_001AFB80(void) {
    memset(gCharacterPads, 0xFF, sizeof(gCharacterPads));
}

/* Returns 1.
   File 1 only. */
s32 func_001A85B0(s32 unused) {
    return 1;
}

/* The build id, from the date and time the executable was built: "YYMMDDhhmm".
   Both games. */
/* match: the buffers are declared in the order the original's stack holds them. The delimiters are a
   char array initialised with " :\t\n" in the original; its bytes stay in the data assembly (the build takes
   no data from C yet), so they are copied from there as one struct. */
void func_001B98A0(void) {
    Delims delim = D_00239FA0;
    char year[8];
    char mon[8];
    char dd[8];
    char hh[8];
    char mi[8];
    char year2[8];
    char month[8];
    char day[8];
    char hour[8];
    char minute[8];
    char date[0x20];
    char time[0x20];
    s32 i;

    strcpy(date, D_00217248);
    strcpy(time, D_00217258);
    strcpy(mon, strtok(date, delim.s));
    strcpy(dd, strtok(NULL, delim.s));
    strcpy(year, strtok(NULL, delim.s));
    strcpy(year2, year + 2);
    for (i = 0; i < 12; i++) {
        if (strcmp(D_00217270[i], mon) == 0) {
            sprintf(month, D_00232020, i + 1);
            break;
        }
    }
    if (strlen(dd) == 1) {
        sprintf(day, D_00232028, dd);
    } else {
        sprintf(day, D_00232030, dd);
    }
    strcpy(hh, strtok(time, delim.s));
    strcpy(mi, strtok(NULL, delim.s));
    sprintf(hour, D_00232030, hh);
    sprintf(minute, D_00232030, mi);
    sprintf(D_002F87F0, D_00232038, year2, month, day, hour, minute);
}

#pragma push
#pragma opt_propagation off
/* match: common-subexpression removal off, so field addresses are not kept in saved registers.
   Both games. */
#pragma opt_common_subs off
void PatchInitCS(void) {
    BuildInfo *info = &gUpdatePatchInfo;

    memset(gUpdatePatch, 0, sizeof(gUpdatePatch));
    memset(gUpdatePatchWork, 0, sizeof(gUpdatePatchWork));
    strncpy(info->build, D_002F87F0, 8);
    strncpy(info->version, D_00239B90, 4);
    info->unk14 = 0;
}
#pragma pop

#ifndef VERSION_F2
/* Clears the game state and sets the starting flags of a new game.
   File 1 only. */
void init_new_game_state(void) {
    s32 i;
    s32 bit;
    s32 n;
    u8 slot;

    memset(&gSystemSave, 0, sizeof(GameState));
    gSystemSave.unk1C = 1;
#ifdef VERSION_F1_PAL
    gSystemSave.unk2340 |= 1;
    gSystemSave.unk1F |= 3;
#else
    gSystemSave.unk4078 |= 1;
    gSystemSave.unk2394 |= 1;
    gSystemSave.unk23 |= 3;
#endif
    /* match: the test reads the bit as an int (the cast) and the body reads it again; with `(bit = D[i]) != -1` the
       table and the bit swap registers, and without the cast the body's read is sign-extended again */
    for (i = 0; (s32)D_002167D0[i] != -1; i++) {
        bit = D_002167D0[i];
        gSystemSave.unlocked[bit >> 5] |= 1 << (bit & 0x1F);
    }
    for (n = 0; (slot = D_00239F58[n]) != 0xFF; n++) {
        sprintf(gSystemSave.names[slot], D_00231C70, D_002167B0[n]);
    }
    gSystemSave.nameCount = n;
}
#endif

#ifdef VERSION_F2
/* File 2 keeps some of the area addresses with the options and the rest in a block of their own. */
extern u32 D_003137F8[];
extern u32 gOptionsWorkMemory[];
extern u32 D_00313800[];
extern u32 D_00313844[];
extern u32 D_00306618[];
extern u32 D_0030661C[];
extern u32 D_003065F4[];
extern u32 D_003065FC[];
extern u32 D_0030662C[];
extern u32 D_0030663C[];
extern u32 D_0030660C[];
extern u32 D_003065F8[];
extern u32 D_00313830[];
extern u32 D_00306640[];
extern u32 D_00306608[];
extern u32 D_00313848[];
extern u32 D_00306634[];
extern u32 D_00306638[];
extern u32 D_00313840[];
extern u32 D_0031383C[];
extern u32 D_0031388C[];
extern u32 D_003065F0[];
extern u32 D_00313824[];
extern u32 D_00313820[];
extern u32 gDictionaryBuffer[];
extern u32 D_0024AD70[2];       /* heap mark for the game */
void func_001A8A90(s32 a);
void reset_session_state(void);
void func_001AF180(void);
void func_001AEFE0(s32 wait);
void func_001A0990(s32 value);
void func_001AC0C0(void);
void start_new_game_state(void);      /* new game state (init_new_game_state in File 1) */

/* Memory for the game's systems: a 5.75 MiB block from the heap, split into named areas.
   File 2 only. */
void allocate_game_system_memory(void) {
    func_001A8A90(0);
    gFrameCounter = 0;
    func_001AFB80();
    reset_session_state();
    D_0023BB94 = 0;
    func_001AF180();
    func_001AEFE0(1);
    push_front_arena_checkpoint(D_0024AD70);
    D_00313800[0] = alloc_front_arena_bytes(0x5C0000);
    memset((void *)D_00313800[0], 0, 0x5C0000);
    D_003137F8[0] = D_00313800[0];
    gOptionsWorkMemory[0] = D_00313800[0] + 0x240000;
    initialize_small_unaligned_bump_arena(D_003137F8[0], 0x240000);
    D_00313844[0] = alloc_small_arena_bytes(0x3C000);
    func_001A0990(D_00313844[0]);
    D_00306618[0] = alloc_small_arena_bytes(0xC000);
    D_0030661C[0] = alloc_small_arena_bytes(0xC000);
    D_003065F4[0] = alloc_small_arena_bytes(0x18000);
    D_003065FC[0] = alloc_small_arena_bytes(0x20000);
    D_0030662C[0] = alloc_small_arena_bytes(0x18000);
    D_0030663C[0] = alloc_small_arena_bytes(0x10000);
    D_0030660C[0] = alloc_small_arena_bytes(0x10000);
    D_003065F8[0] = alloc_small_arena_bytes(0x80000);
    D_00313830[0] = alloc_small_arena_bytes(0x10000);
    D_00306640[0] = alloc_small_arena_bytes(0x18000);
    D_00306608[0] = alloc_small_arena_bytes(0x90000);
    D_00313848[0] = alloc_small_arena_bytes(0x4000);
    D_00306634[0] = alloc_small_arena_bytes(0xC000);
    D_00306638[0] = alloc_small_arena_bytes(0x5400);
    D_00313840[0] = 0x20000;
    D_0031383C[0] = alloc_small_arena_bytes(D_00313840[0]);
    D_0031388C[0] = D_0031383C[0];
    D_00313824[0] = D_003065F4[0] + 0x8000;
    D_003065F0[0] = gOptionsWorkMemory[0];
    D_00313820[0] = D_003065F0[0] + 0x180000;
#ifdef VERSION_F2_PAL
    gDictionaryBuffer[0] = ((u32)malloc(0xF7000 + 0x3F) + 0x3F) & ~0x3F;
#else
    gDictionaryBuffer[0] = ((u32)malloc(0x110000 + 0x3F) + 0x3F) & ~0x3F;
#endif
    start_new_game_state();
#ifndef VERSION_F2_PAL
    func_001B98A0();
#endif
    PatchInitCS();
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    func_001AC0C0();
#endif
}
#else
#ifdef VERSION_F1_PAL
#define MAIN_ARENA_SIZE 0x6C0000
#define DICTIONARY_SIZE 0x100000
#else
#define MAIN_ARENA_SIZE 0x5C0000
#define DICTIONARY_SIZE 0x110000
#endif

/* Memory for the game's systems: a 5.75 MiB block from the heap, split into named areas.
   File 1 only. */
void allocate_game_system_memory(void) {
    func_001A85B0(0);
    gFrameCounter = 0;
    func_001AFB80();
    clear_session_settings();
    D_0023BB94 = 0;
    empty_leaf_1AF900_preserving_v0();
    flSetFPS(1);
    push_front_arena_checkpoint(D_0023BB68);
    D_003065D8.a3065E0 = alloc_front_arena_bytes(MAIN_ARENA_SIZE);
    memset((void *)D_003065D8.a3065E0, 0, MAIN_ARENA_SIZE);
    D_003065D8.a3065D8 = D_003065D8.a3065E0;
    D_003065D8.a3065DC = D_003065D8.a3065E0 + 0x240000;
    initialize_small_unaligned_bump_arena(D_003065D8.a3065D8, 0x240000);
    D_003065D8.a306624 = alloc_small_arena_bytes(0x3C000);
    set_clay_buffer_address(D_003065D8.a306624);
    D_003065D8.a306618 = alloc_small_arena_bytes(0xC000);
    D_003065D8.a30661C = alloc_small_arena_bytes(0xC000);
    D_003065D8.a3065F4 = alloc_small_arena_bytes(0x18000);
    D_003065D8.a3065FC = alloc_small_arena_bytes(0x20000);
    D_003065D8.a30662C = alloc_small_arena_bytes(0x18000);
    D_003065D8.a30663C = alloc_small_arena_bytes(0x10000);
    D_003065D8.a30660C = alloc_small_arena_bytes(0x10000);
    D_003065D8.a3065F8 = alloc_small_arena_bytes(0x80000);
    D_003065D8.a306614 = alloc_small_arena_bytes(0x10000);
    D_003065D8.a306640 = alloc_small_arena_bytes(0x18000);
    D_003065D8.a306608 = alloc_small_arena_bytes(0x80000);
    D_003065D8.a306628 = alloc_small_arena_bytes(0x4000);
    D_003065D8.a306634 = alloc_small_arena_bytes(0xC000);
    D_003065D8.a306638 = alloc_small_arena_bytes(0x5400);
#ifdef VERSION_F1_PAL
    gSpareArena = alloc_small_arena_bytes(-1);
#endif
    D_003065D8.a306604 = D_003065D8.a3065F4 + 0x8000;
    D_003065D8.a3065F0 = D_003065D8.a3065DC;
    D_003065D8.a306600 = D_003065D8.a3065F0 + 0x180000;
    D_003065D8.a306610 = D_003065D8.a3065DC + 0xA0000;
    D_003065D8.a306630 = ((u32)malloc(DICTIONARY_SIZE + 0x3F) + 0x3F) & ~0x3F;
    D_003065D8.a306620 = (u32)((u8 *)D_003065D8.a306610 + 0x18000);
    init_new_game_state();
#ifndef VERSION_F1_PAL
    func_001B98A0();
    PatchInitCS();
#endif
}
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_00239B90[8] = "1000";
