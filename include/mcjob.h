#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > mcjob.h */
#ifndef MCJOB_H
#define MCJOB_H

#include "common.h"
#include "ver.h"

/* Memory cards: Sony's libmc2, and the game's save code on top of it. */

#include "sdk/mc2_socket_param.h" /* sceMc2SocketParam: what sceMc2CreateSocket is given */

typedef struct {
    s32 type;           /* 2: a PS2 memory card */
    s32 formatted;
    s32 freeClusters;
} McInfo;

typedef struct {
    u8 created[8];      /* 0x00: sizeof 0x38; McInfo gCardInfo follows gCardDirEntry */
    u8 modified[8];
    u32 size;           /* 0x10 */
    u16 attr;
    u16 unk16;
    char name[32];      /* 0x18 */
} McDirEntry;

s32 sceMc2GetInfoAsync(s32 socket, McInfo *info);
s32 sceMc2SearchFileAsync(s32 socket, const char *name, McDirEntry *ent);
s32 sceMc2ReadFileAsync(s32 socket, const char *name, void *buf, s32 offset, s32 size);
s32 sceMc2WriteFileAsync(s32 socket, const char *name, const void *buf, s32 offset, s32 size);
s32 sceMc2CreateFileAsync(s32 socket, const char *name);
s32 sceMc2DeleteAsync(s32 socket, const char *name);
s32 sceMc2GetDirAsync(s32 socket, const char *name, s32 offset, s32 max, McDirEntry *ents, s32 *count);
s32 sceMc2MkdirAsync(s32 socket, const char *name);
s32 sceMc2ChdirAsync(s32 socket, const char *name, char *cur);
s32 sceMc2ChmodAsync(s32 socket, const char *name, s32 mode);
s32 sceMc2RenameAsync(s32 socket, const char *from, const char *to);
s32 sceMc2GetEntSpaceAsync(s32 socket, const char *dir);
s32 sceMc2FormatAsync(s32 socket);
s32 sceMc2UnformatAsync(s32 socket);
/* 1 when a command has finished (its number and result filled in), 0 while one runs, -1 none */
s32 sceMc2CheckAsync(s32 *cmd, s32 *result);
s32 sceMc2Init(s32 mode);
s32 sceMc2CreateSocket(sceMc2SocketParam *param, void *buffer);

/* The memory card job: an operation on the save, run a step per frame by McActMain. Capcom calls it memcard_work
   (Capcom Fighting Evolution's debug build, laid out as File 2's); the members it names that ours had not are
   Capcom's names. */
typedef struct {
    s32 step;           /* 0x00 */
    s32 sub;            /* 0x04 */
    s32 file;           /* 0x08: the layout's file being saved */
    s32 count;          /* 0x0C: entries sceMc2GetDirAsync found */
    s32 ports;          /* 0x10: memory card ports in use */
    s32 port;           /* 0x14 */
    s32 mcCmd;          /* 0x18: from sceMc2CheckAsync */
    s32 mcResult;       /* 0x1C */
    s32 retries;        /* 0x20 */
    s32 result;         /* 0x24: -1 while busy, 0 done, else an error */
#ifdef VERSION_F2
    s32 info_type;      /* 0x28: File 2 only: card, free and newCards sit 0xC higher */
    s32 info_free;      /* 0x2C */
    s32 info_format;    /* 0x30 */
#endif
    s32 card[3];        /* 0x28: per port: 0 none, 1 ok, 2 new card, 3 unformatted */
    s32 free[3];        /* 0x34: free clusters */
    s32 newCards;       /* 0x40: bit per port, cleared by McActNewClr */
#ifdef VERSION_F2
    char dir[0x22];     /* 0x50: File 2: the save's directory name */
    char path[0x46];    /* File 2: 0x72 */
#else
    char path[0x40];    /* 0x44: "<dir>/<file>" */
#endif
    s32 used;           /* 0x84 (File 2: 0xB8): SaveFile.used of the file being saved */
    s32 size;           /* 0x88 */
    s32 deleteFiles;    /* 0x8C: mc_delete_dir deletes the directory's files first */
    s32 flags;          /* 0x90 */
    s32 setAttributes;  /* 0x94: mc_mkdir sets the new directory's attributes (from the layout) */
    s32 job;            /* 0x98: index into mc_act_jmp */
    s32 buf;            /* 0x9C */
    s32 layout;         /* 0xA0: index into mc_file_tbl */
    s32 file_no;        /* 0xA4 (File 2: 0xD8) */
#ifdef VERSION_F2
    s32 icon;           /* 0xDC: File 2 only */
#endif
    s32 writing;        /* 0xA8: 1 from McActSaveSet or McActFormatSet until McActStopSet (McActSave0Set leaves it) */
#ifdef VERSION_F2
    u32 mask;           /* 0xE4: File 2: (McActSaveSet) bit per file after the first one saved */
#endif
} McJob;

OFFSET_CHECK(McJob, file, 0x08);
OFFSET_CHECK(McJob, result, 0x24);
OFFSET_CHECK(McJob, used, VER(0x84, 0xB8));
OFFSET_CHECK(McJob, deleteFiles, VER(0x8C, 0xC0));
OFFSET_CHECK(McJob, setAttributes, VER(0x94, 0xC8));
OFFSET_CHECK(McJob, layout, VER(0xA0, 0xD4));
OFFSET_CHECK(McJob, writing, VER(0xA8, 0xE0));

extern McJob MemcardWork;

/* Starting, running and reading the memory card jobs (card_jobs.c). */
#define MC_BUSY             -1      /* a job's result while it runs */
void McActInit(s32 layout);
void McActMain(void);
void McActStopSet(s32 result);
void McActCheckSet(void);
void McActLoadSet(s32 port, s32 buf);
void McActSave0Set(s32 port, s32 buf, s32 flags);
void McActSaveSet(s32 port, s32 buf);
void McActFormatSet(s32 port);
void McActListSet(s32 port, char *dir, s32 buf);
s32 McActResult(void);
s32 McActConChk(s32 port);
void McActNewClr(void);
s32 McActNewChk(s32 port);


/* icon.sys, the memory card browser's description of a save (the PS2's documented file format) */
typedef struct {
    char head[4];           /* 0x00 */
    u16 type;               /* 0x04 */
    u16 nlOffset;           /* 0x06: where the title's second line starts */
    u32 unk8;
    u32 trans;              /* 0x0C: background opacity */
    s32 bgColor[4][4];      /* 0x10 */
    f32 lightDir[3][4];     /* 0x50 */
    f32 lightColor[3][4];   /* 0x80 */
    f32 lightAmbient[4];    /* 0xB0 */
    char title[0x44];       /* 0xC0 */
    char view[0x40];        /* 0x104: the icon file shown in the list */
    char copy[0x40];        /* 0x144: while copying */
    char del[0x40];         /* 0x184: while deleting */
} McIconSys;

/* Save-data layouts: which files a save has and how many memory card clusters it needs. */
typedef struct {
    s32 used;
    char *name;
    s32 data;           /* where the file's contents are */
    s32 size;
} SaveFile;

typedef struct {
    char *title;        /* 0x00: icon.sys's title, first line */
    char *title2;       /* 0x04: its second line */
#ifdef VERSION_F2
#define SAVE_FILES 7
    SaveFile files[SAVE_FILES];     /* 0x08 */
    u8 f2_unk78[4];
    s32 setAttributes;              /* 0x7C: what a save job puts in McJob.setAttributes */
#else
#define SAVE_FILES 5
    s32 setAttributes;              /* 0x08: what a save job puts in McJob.setAttributes */
    SaveFile files[SAVE_FILES];     /* 0x0C: [0] the directory and its main file, then the icons */
#endif
    s32 blocks;                     /* 0x5C (File 2: 0x80): 1 KB clusters the save takes */
} SaveDesc;

OFFSET_CHECK(SaveDesc, title2, 0x04);
OFFSET_CHECK(SaveDesc, setAttributes, VER(0x08, 0x7C));
OFFSET_CHECK(SaveDesc, blocks, VER(0x5C, 0x80));

extern SaveDesc *mc_file_tbl[];      /* the save layouts */
extern s32 gCardSockets[2];           /* memory card sockets, per port */

/* Job results */
#define MC_BROKEN       -0x100  /* couldn't read it */
#define MC_NO_CARD      -0xFF
#define MC_UNFORMATTED  -0xFE
#define MC_NO_SAVE      -0xFD   /* and room to make one */
#define MC_NO_ROOM      -0xFC   /* no save and no room for one */
#define MC_BAD_SAVE     -0xFB   /* a save of the wrong size */

/* The save screens' messages, by number: what File 1's message table (gCardMessages) says, in English.
   File 2's save screen texts (the table at 0x0021D9B0 in its program, read by get_save_screen_text) say the same for
   the numbers its saving screen uses (5, 6, 7, 9, 0xA, 0xE to 0x10 and 0x14 to 0x17; 9 reads "access to the card
   failed"); the others were not checked. */
enum CardMessage {
    CARD_MSG_MENU_LABELS = 1,               /* LOAD, SAVE, AUTOLOAD, the slot name, YES, NO */
    CARD_MSG_WHICH_SLOT = 2,                /* which memory card slot to use? */
    CARD_MSG_LOADING = 3,                   /* loading the main data from the card in slot %s; do not remove it */
    CARD_MSG_LOAD_FAILED = 4,               /* an error: the main data could not be loaded */
    CARD_MSG_NO_CARD = 5,                   /* no memory card in slot %s */
    CARD_MSG_UNFORMATTED = 6,               /* the card in slot %s is not formatted */
    CARD_MSG_NO_SAVE = 7,                   /* the card in slot %s holds no main data */
    CARD_MSG_CHECKING = 8,                  /* checking the card in slot %s; do not remove it */
    CARD_MSG_CHECK_FAILED = 9,              /* checking the card failed */
    CARD_MSG_ASK_CREATE = 0xA,              /* no main data on the card: make it? */
    CARD_MSG_CREATING = 0xB,                /* making the main data on the card */
    CARD_MSG_SAVE_DAMAGED = 0xC,            /* the main data is damaged and could not be loaded */
    CARD_MSG_CREATE_FAILED = 0xD,           /* the main data could not be made */
    CARD_MSG_ASK_FORMAT = 0xE,              /* the card is not formatted: format it? */
    CARD_MSG_FORMATTING = 0xF,              /* formatting the card */
    CARD_MSG_FORMAT_FAILED = 0x10,          /* an error: the card could not be formatted */
    CARD_MSG_WHICH_FILE_TO_LOAD = 0x11,     /* which file to load? */
    CARD_MSG_WHICH_FILE_TO_SAVE = 0x12,     /* which file to save to? */
    CARD_MSG_ASK_OVERWRITE = 0x13,          /* the card already holds main data: write over it? */
    CARD_MSG_SAVING = 0x14,                 /* saving the main data; do not remove the card */
    CARD_MSG_SAVED = 0x15,                  /* the save is finished */
    CARD_MSG_SAVE_FAILED = 0x16,            /* an error: the main data could not be saved */
    CARD_MSG_NO_ROOM = 0x17,                /* not enough free space; the save needs %a KB */
    CARD_MSG_ASK_RESUME = 0x18,             /* a suspended game is on the card: carry on from it? (it is then erased) */
    CARD_MSG_TEST_WRITE = 0x19,             /* test-writing to the card in slot %s */
    CARD_MSG_AUTOLOADED = 0x1A,             /* the main data's automatic load is finished */
    CARD_MSG_LOAD_FAILED_2 = 0x1B,          /* the same text as LOAD_FAILED */
    CARD_MSG_NO_CARD_START_ANYWAY = 0x1C,   /* no card; the save needs %a KB free: start the game anyway? */
    CARD_MSG_NO_ROOM_START_ANYWAY = 0x1D,   /* not enough free space for %a KB: start the game anyway? */
    CARD_MSG_CHECKING_2 = 0x1E,             /* the same text as CHECKING */
    CARD_MSG_PRESS_ANY_BUTTON = 0x1F,       /* press any button */
    CARD_MSG_LOADED = 0x20,                 /* the load is finished (waits for a button) */
    CARD_MSG_ASK_SAVE = 0x21,               /* save the main data to the card in slot %s? */
    CARD_MSG_ASK_LOAD = 0x22,               /* load the main data from the card in slot %s? */
    CARD_MSG_AUTOSAVING = 0x23,             /* saving the main data automatically; do not remove the card */
    CARD_MSG_AUTOSAVED = 0x24,              /* the automatic save is finished */
    CARD_MSG_AUTOSAVE_FAILED = 0x25,        /* an error: the main data could not be saved */
    CARD_MSG_AUTOLOADING = 0x26,            /* loading the main data automatically; do not remove the card */
    CARD_MSG_RESUMED = 0x27,                /* the suspended game is loaded and carries on */
    CARD_MSG_ASK_ERASE_SUSPENDED = 0x28,    /* erase the suspended game to start a new scenario? */
    CARD_MSG_ERASING_SUSPENDED = 0x29,      /* erasing the suspended game */
    CARD_MSG_AUTOSAVE_ON = 0x2A,            /* automatic saving is on, to the card in slot %s */
    CARD_MSG_AUTOSAVE_OFF = 0x2B,           /* automatic saving is off */
    CARD_MSG_NO_CARD_AUTOSAVE_OFF = 0x2C,   /* no card in slot %s: automatic saving is off */
    CARD_MSG_NO_ROOM_AUTOSAVE_OFF = 0x2D,   /* not enough free space: automatic saving is off */
    CARD_MSG_UNFORMATTED_AUTOSAVE_OFF = 0x2E,/* the card is not formatted: automatic saving is off */
    CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF = 0x2F,/* the card was taken out or put in: automatic saving is off */
    CARD_MSG_SAVE_FAILED_AUTOSAVE_OFF = 0x30,/* the save failed: automatic saving is off */
    CARD_MSG_NO_SAVE_AUTOSAVE_OFF = 0x31,   /* no main data on the card: automatic saving is off */
    CARD_MSG_LOADED_2 = 0x32,               /* the load is finished (no wait) */
    CARD_MSG_SAVE_DAMAGED_2 = 0x33,         /* the main data is damaged and could not be loaded from slot %s */
    CARD_MSG_LOAD_FAILED_3 = 0x34,          /* the same text as LOAD_FAILED */
    CARD_MSG_ASK_QUIT_GAME_UNSAVED = 0x35,  /* end the game without saving the main data? */
    CARD_MSG_CHECK_FAILED_START_ANYWAY = 0x36,/* checking the card failed: start the game anyway? */
    CARD_MSG_ASK_QUIT_UNSAVED = 0x37,       /* end without saving the main data? */
    CARD_MSG_ASK_QUIT_UNLOADED = 0x38,      /* end without loading the main data? */
    CARD_MSG_LOAD_FAILED_START_ANYWAY = 0x39,/* the load failed: start the game anyway? */
};

#endif

#else
#ifndef MCJOB_H
#define MCJOB_H

#include "common.h"
#include "ver.h"

/* Memory cards: Sony's libmc2, and the game's save code on top of it. */

typedef struct {
    s32 type;           /* 2: memory card */
    s32 port;
    s32 slot;
    u8 unkC[0x14];      /* not set here; the caller's frame shows the struct is over 0x10 bytes */
} sceMc2SocketParam;

typedef struct {
    s32 type;           /* 2: a PS2 memory card */
    s32 formatted;
    s32 freeClusters;
} McInfo;

typedef struct {
    u8 created[8];      /* 0x00: sizeof 0x38; McInfo gCardInfo follows gCardDirEntry */
    u8 modified[8];
    u32 size;           /* 0x10 */
    u16 attr;
    u16 unk16;
    char name[32];      /* 0x18 */
} McDirEntry;

s32 sceMc2GetInfoAsync(s32 socket, McInfo *info);
s32 sceMc2SearchFileAsync(s32 socket, const char *name, McDirEntry *ent);
s32 sceMc2ReadFileAsync(s32 socket, const char *name, void *buf, s32 offset, s32 size);
s32 sceMc2WriteFileAsync(s32 socket, const char *name, const void *buf, s32 offset, s32 size);
s32 sceMc2CreateFileAsync(s32 socket, const char *name);
s32 sceMc2DeleteAsync(s32 socket, const char *name);
s32 sceMc2GetDirAsync(s32 socket, const char *name, s32 offset, s32 max, McDirEntry *ents, s32 *count);
s32 sceMc2MkdirAsync(s32 socket, const char *name);
s32 sceMc2ChdirAsync(s32 socket, const char *name, char *cur);
s32 sceMc2ChmodAsync(s32 socket, const char *name, s32 mode);
s32 sceMc2RenameAsync(s32 socket, const char *from, const char *to);
s32 sceMc2GetEntSpaceAsync(s32 socket, const char *dir);
s32 sceMc2FormatAsync(s32 socket);
s32 sceMc2UnformatAsync(s32 socket);
/* 1 when a command has finished (its number and result filled in), 0 while one runs, -1 none */
s32 sceMc2CheckAsync(s32 *cmd, s32 *result);
s32 sceMc2Init(s32 mode);
s32 sceMc2CreateSocket(sceMc2SocketParam *param, void *buffer);

/* The memory card job: an operation on the save, run a step per frame by McActMain. */
typedef struct {
    s32 step;           /* 0x00 */
    s32 sub;            /* 0x04 */
    s32 file;           /* 0x08: the layout's file being saved */
    s32 count;          /* 0x0C: entries sceMc2GetDirAsync found */
    s32 ports;          /* 0x10: memory card ports in use */
    s32 port;           /* 0x14 */
    s32 mcCmd;          /* 0x18: from sceMc2CheckAsync */
    s32 mcResult;       /* 0x1C */
    s32 retries;        /* 0x20 */
    s32 result;         /* 0x24: -1 while busy, 0 done, else an error */
#ifdef VERSION_F2
    u8 f2_unk28[0xC];   /* File 2: card, free and newCards sit 0xC higher */
#endif
    s32 card[3];        /* 0x28: per port: 0 none, 1 ok, 2 new card, 3 unformatted */
    s32 free[3];        /* 0x34: free clusters */
    s32 newCards;       /* 0x40: bit per port, cleared by McActNewClr */
#ifdef VERSION_F2
    u8 f2_unk50[0x22];
    char path[0x46];    /* File 2: 0x72 */
#else
    char path[0x40];    /* 0x44: "<dir>/<file>" */
#endif
    s32 used;           /* 0x84 (File 2: 0xB8): SaveFile.used of the file being saved */
    s32 size;           /* 0x88 */
    s32 deleteFiles;    /* 0x8C: mc_delete_dir deletes the directory's files first */
    s32 flags;          /* 0x90 */
    s32 setAttributes;  /* 0x94: mc_mkdir sets the new directory's attributes (from the layout) */
    s32 job;            /* 0x98: index into mc_act_jmp */
    s32 buf;            /* 0x9C */
    s32 layout;         /* 0xA0: index into mc_file_tbl */
    s32 unkA4;
#ifdef VERSION_F2
    s32 f2_unkDC;       /* File 2 only */
#endif
    s32 writing;        /* 0xA8: 1 from McActSaveSet or McActFormatSet until McActStopSet (McActSave0Set leaves it) */
#ifdef VERSION_F2
    u32 f2_unkE4;       /* File 2: (McActSaveSet) bit per file after the first one saved */
#endif
} McJob;

OFFSET_CHECK(McJob, file, 0x08);
OFFSET_CHECK(McJob, result, 0x24);
OFFSET_CHECK(McJob, used, VER(0x84, 0xB8));
OFFSET_CHECK(McJob, deleteFiles, VER(0x8C, 0xC0));
OFFSET_CHECK(McJob, setAttributes, VER(0x94, 0xC8));
OFFSET_CHECK(McJob, layout, VER(0xA0, 0xD4));
OFFSET_CHECK(McJob, writing, VER(0xA8, 0xE0));

extern McJob MemcardWork;

/* Starting, running and reading the memory card jobs (card_jobs.c). */
#define MC_BUSY             -1      /* a job's result while it runs */
void McActInit(s32 layout);
void McActMain(void);
void McActStopSet(s32 result);
void McActCheckSet(void);
void McActLoadSet(s32 port, s32 buf);
void McActSave0Set(s32 port, s32 buf, s32 flags);
void McActSaveSet(s32 port, s32 buf);
void McActFormatSet(s32 port);
void McActListSet(s32 port, char *dir, s32 buf);
s32 McActResult(void);
s32 McActConChk(s32 port);
void McActNewClr(void);
s32 McActNewChk(s32 port);


/* icon.sys, the memory card browser's description of a save (the PS2's documented file format) */
typedef struct {
    char head[4];           /* 0x00 */
    u16 type;               /* 0x04 */
    u16 nlOffset;           /* 0x06: where the title's second line starts */
    u32 unk8;
    u32 trans;              /* 0x0C: background opacity */
    s32 bgColor[4][4];      /* 0x10 */
    f32 lightDir[3][4];     /* 0x50 */
    f32 lightColor[3][4];   /* 0x80 */
    f32 lightAmbient[4];    /* 0xB0 */
    char title[0x44];       /* 0xC0 */
    char view[0x40];        /* 0x104: the icon file shown in the list */
    char copy[0x40];        /* 0x144: while copying */
    char del[0x40];         /* 0x184: while deleting */
} McIconSys;

/* Save-data layouts: which files a save has and how many memory card clusters it needs. */
typedef struct {
    s32 used;
    char *name;
    s32 data;           /* where the file's contents are */
    s32 size;
} SaveFile;

typedef struct {
    char *title;        /* 0x00: icon.sys's title, first line */
    char *title2;       /* 0x04: its second line */
#ifdef VERSION_F2
#define SAVE_FILES 7
    SaveFile files[SAVE_FILES];     /* 0x08 */
    u8 f2_unk78[4];
    s32 setAttributes;              /* 0x7C: what a save job puts in McJob.setAttributes */
#else
#define SAVE_FILES 5
    s32 setAttributes;              /* 0x08: what a save job puts in McJob.setAttributes */
    SaveFile files[SAVE_FILES];     /* 0x0C: [0] the directory and its main file, then the icons */
#endif
    s32 blocks;                     /* 0x5C (File 2: 0x80): 1 KB clusters the save takes */
} SaveDesc;

OFFSET_CHECK(SaveDesc, title2, 0x04);
OFFSET_CHECK(SaveDesc, setAttributes, VER(0x08, 0x7C));
OFFSET_CHECK(SaveDesc, blocks, VER(0x5C, 0x80));

extern SaveDesc *mc_file_tbl[];      /* the save layouts */
extern s32 gCardSockets[2];           /* memory card sockets, per port */

/* Job results */
#define MC_BROKEN       -0x100  /* couldn't read it */
#define MC_NO_CARD      -0xFF
#define MC_UNFORMATTED  -0xFE
#define MC_NO_SAVE      -0xFD   /* and room to make one */
#define MC_NO_ROOM      -0xFC   /* no save and no room for one */
#define MC_BAD_SAVE     -0xFB   /* a save of the wrong size */

/* The save screens' messages, by number: what File 1's message table (gCardMessages) says, in English.
   File 2 loads its card texts from the disc and they were not checked against these. */
enum CardMessage {
    CARD_MSG_MENU_LABELS = 1,               /* LOAD, SAVE, AUTOLOAD, the slot name, YES, NO */
    CARD_MSG_WHICH_SLOT = 2,                /* which memory card slot to use? */
    CARD_MSG_LOADING = 3,                   /* loading the main data from the card in slot %s; do not remove it */
    CARD_MSG_LOAD_FAILED = 4,               /* an error: the main data could not be loaded */
    CARD_MSG_NO_CARD = 5,                   /* no memory card in slot %s */
    CARD_MSG_UNFORMATTED = 6,               /* the card in slot %s is not formatted */
    CARD_MSG_NO_SAVE = 7,                   /* the card in slot %s holds no main data */
    CARD_MSG_CHECKING = 8,                  /* checking the card in slot %s; do not remove it */
    CARD_MSG_CHECK_FAILED = 9,              /* checking the card failed */
    CARD_MSG_ASK_CREATE = 0xA,              /* no main data on the card: make it? */
    CARD_MSG_CREATING = 0xB,                /* making the main data on the card */
    CARD_MSG_SAVE_DAMAGED = 0xC,            /* the main data is damaged and could not be loaded */
    CARD_MSG_CREATE_FAILED = 0xD,           /* the main data could not be made */
    CARD_MSG_ASK_FORMAT = 0xE,              /* the card is not formatted: format it? */
    CARD_MSG_FORMATTING = 0xF,              /* formatting the card */
    CARD_MSG_FORMAT_FAILED = 0x10,          /* an error: the card could not be formatted */
    CARD_MSG_WHICH_FILE_TO_LOAD = 0x11,     /* which file to load? */
    CARD_MSG_WHICH_FILE_TO_SAVE = 0x12,     /* which file to save to? */
    CARD_MSG_ASK_OVERWRITE = 0x13,          /* the card already holds main data: write over it? */
    CARD_MSG_SAVING = 0x14,                 /* saving the main data; do not remove the card */
    CARD_MSG_SAVED = 0x15,                  /* the save is finished */
    CARD_MSG_SAVE_FAILED = 0x16,            /* an error: the main data could not be saved */
    CARD_MSG_NO_ROOM = 0x17,                /* not enough free space; the save needs %a KB */
    CARD_MSG_ASK_RESUME = 0x18,             /* a suspended game is on the card: carry on from it? (it is then erased) */
    CARD_MSG_TEST_WRITE = 0x19,             /* test-writing to the card in slot %s */
    CARD_MSG_AUTOLOADED = 0x1A,             /* the main data's automatic load is finished */
    CARD_MSG_LOAD_FAILED_2 = 0x1B,          /* the same text as LOAD_FAILED */
    CARD_MSG_NO_CARD_START_ANYWAY = 0x1C,   /* no card; the save needs %a KB free: start the game anyway? */
    CARD_MSG_NO_ROOM_START_ANYWAY = 0x1D,   /* not enough free space for %a KB: start the game anyway? */
    CARD_MSG_CHECKING_2 = 0x1E,             /* the same text as CHECKING */
    CARD_MSG_PRESS_ANY_BUTTON = 0x1F,       /* press any button */
    CARD_MSG_LOADED = 0x20,                 /* the load is finished (waits for a button) */
    CARD_MSG_ASK_SAVE = 0x21,               /* save the main data to the card in slot %s? */
    CARD_MSG_ASK_LOAD = 0x22,               /* load the main data from the card in slot %s? */
    CARD_MSG_AUTOSAVING = 0x23,             /* saving the main data automatically; do not remove the card */
    CARD_MSG_AUTOSAVED = 0x24,              /* the automatic save is finished */
    CARD_MSG_AUTOSAVE_FAILED = 0x25,        /* an error: the main data could not be saved */
    CARD_MSG_AUTOLOADING = 0x26,            /* loading the main data automatically; do not remove the card */
    CARD_MSG_RESUMED = 0x27,                /* the suspended game is loaded and carries on */
    CARD_MSG_ASK_ERASE_SUSPENDED = 0x28,    /* erase the suspended game to start a new scenario? */
    CARD_MSG_ERASING_SUSPENDED = 0x29,      /* erasing the suspended game */
    CARD_MSG_AUTOSAVE_ON = 0x2A,            /* automatic saving is on, to the card in slot %s */
    CARD_MSG_AUTOSAVE_OFF = 0x2B,           /* automatic saving is off */
    CARD_MSG_NO_CARD_AUTOSAVE_OFF = 0x2C,   /* no card in slot %s: automatic saving is off */
    CARD_MSG_NO_ROOM_AUTOSAVE_OFF = 0x2D,   /* not enough free space: automatic saving is off */
    CARD_MSG_UNFORMATTED_AUTOSAVE_OFF = 0x2E,/* the card is not formatted: automatic saving is off */
    CARD_MSG_CARD_CHANGED_AUTOSAVE_OFF = 0x2F,/* the card was taken out or put in: automatic saving is off */
    CARD_MSG_SAVE_FAILED_AUTOSAVE_OFF = 0x30,/* the save failed: automatic saving is off */
    CARD_MSG_NO_SAVE_AUTOSAVE_OFF = 0x31,   /* no main data on the card: automatic saving is off */
    CARD_MSG_LOADED_2 = 0x32,               /* the load is finished (no wait) */
    CARD_MSG_SAVE_DAMAGED_2 = 0x33,         /* the main data is damaged and could not be loaded from slot %s */
    CARD_MSG_LOAD_FAILED_3 = 0x34,          /* the same text as LOAD_FAILED */
    CARD_MSG_ASK_QUIT_GAME_UNSAVED = 0x35,  /* end the game without saving the main data? */
    CARD_MSG_CHECK_FAILED_START_ANYWAY = 0x36,/* checking the card failed: start the game anyway? */
    CARD_MSG_ASK_QUIT_UNSAVED = 0x37,       /* end without saving the main data? */
    CARD_MSG_ASK_QUIT_UNLOADED = 0x38,      /* end without loading the main data? */
    CARD_MSG_LOAD_FAILED_START_ANYWAY = 0x39,/* the load failed: start the game anyway? */
};

#endif

#endif
