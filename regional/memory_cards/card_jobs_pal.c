/* The PAL games' memory card jobs: check, load, save, format, delete and list. They do what card_jobs.c does in the
   Japanese games, but through Sony's older card library (libmc) instead of libmc2: a file is opened, read or written
   and closed in steps of its own. A job runs one step a frame from the table mc_act_jmp; each step calls one card command
   (mc_check_card, mc_write_file...) that waits for the card. The names of the functions are those of card_jobs.c.
   File 2 has the rest of the jobs just as the Japanese File 2 has them, so they are not here. */
#include "common.h"

/* A date and time on the card. */
typedef struct CardDate {
    u8 weekday;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} CardDate;

/* A directory entry as sceMcGetDir gives it. */
typedef struct CardEntry {
    CardDate created;
    CardDate modified;
    u32 size;
    u16 attributes;
    u8 unk16[10];
    u8 name[32];
} CardEntry;

/* The job under way. */
typedef struct CardJob {
    s32 step;           /* 0x00 */
    s32 sub;            /* 0x04: the step within a card command */
    s32 file;           /* 0x08: the layout's file being saved */
    s32 count;          /* 0x0C: directory entries found */
    s32 ports;          /* 0x10 */
    s32 port;           /* 0x14 */
    s32 mcCmd;          /* 0x18: from sceMcSync */
    s32 mcResult;       /* 0x1C */
    s32 retries;        /* 0x20 */
    s32 result;         /* 0x24: -1 while busy, 0 done, else an error */
    s32 type;           /* 0x28: from sceMcGetInfo: 2 is a PS2 memory card */
    s32 freeClusters;   /* 0x2C */
    s32 formatted;      /* 0x30 */
    s32 card[3];        /* 0x34: per port: 0 none, 1 there, 2 new card, 3 not formatted */
    s32 free[3];        /* 0x40: per port */
    s32 newCards;       /* 0x4C: a bit per port */
    char dir[0x22];     /* 0x50 */
    char path[0x42];    /* 0x72 */
    s32 fd;             /* 0xB4 */
    s32 used;           /* 0xB8: CardFile.used of the file being saved */
    s32 size;           /* 0xBC */
    s32 deleteFiles;    /* 0xC0: mc_delete_dir deletes the directory's files first */
    s32 flags;          /* 0xC4 */
    s32 setAttributes;  /* 0xC8 */
    s32 job;            /* 0xCC: index into mc_act_jmp */
    s32 buf;            /* 0xD0 */
    s32 layout;         /* 0xD4: index into mc_file_tbl */
    s32 number;         /* 0xD8: the save's number, for the names of the directory and the title */
    s32 unkDC;
    s32 writing;        /* 0xE0 */
    u32 mask;           /* 0xE4: a bit for each file that is left alone when it is there */
} CardJob;

#ifdef VERSION_F2
#define SAVE_FILES 7
#else
#define SAVE_FILES 6
#endif
#define SAVE_MAIN 4                     /* the first of the data files; it has the directory's name */

/* CardLayout.numbered */
#define NUMBER_IN_DIR 1
#define NUMBER_IN_TITLE 2

typedef struct CardFile {
    s32 used;           /* 1: an existing file is kept. 2: it is written each time. */
    char *name;
    s32 data;
    s32 size;
} CardFile;

typedef struct CardLayout {
    char *title;
    char *title2;
    CardFile files[SAVE_FILES];         /* icon.sys, three icons, the data files */
    s32 numbered;                       /* 0x68 (File 2: 0x78, not used) */
    s32 setAttributes;                  /* 0x6C */
    s32 blocks;                         /* 0x70 */
} CardLayout;

/* icon.sys, the memory card browser's description of a save. */
typedef struct CardIconSys {
    char head[4];
    u16 type;
    u16 nlOffset;           /* 0x06: where the title's second line starts */
    u32 unk8;
    u32 trans;              /* 0x0C */
    s32 bgColor[4][4];      /* 0x10 */
    f32 lightDir[3][4];     /* 0x50 */
    f32 lightColor[3][4];   /* 0x80 */
    f32 lightAmbient[4];    /* 0xB0 */
    char title[0x44];       /* 0xC0 */
    char view[0x40];        /* 0x104 */
    char copy[0x40];        /* 0x144 */
    char del[0x40];         /* 0x184 */
} CardIconSys;

/* A job's results. */
#define MC_BROKEN       -0x100
#define MC_NO_CARD      -0xFF
#define MC_UNFORMATTED  -0xFE
#define MC_NO_SAVE      -0xFD
#define MC_NO_ROOM      -0xFC
#define MC_BAD_SAVE     -0xFB

/* What sceMcSync gives. */
#define LIBMC_NEW_CARD      -1
#define LIBMC_UNFORMATTED   -2
#define LIBMC_NO_ENTRY      -4
#define LIBMC_DENIED        -5
#define LIBMC_NO_HANDLE     -6

#define LIBMC_PS2_CARD      2
#define LIBMC_READ          1
#define LIBMC_WRITE         2
#define LIBMC_CREATE        0x200
#define CARD_CLUSTERS       8000

extern CardJob MemcardWork;
extern CardLayout *mc_file_tbl[];
extern void (*mc_act_jmp[])(CardJob *mc);
extern CardEntry gCardDirEntry;
extern char gCardDirPattern[];
extern char gCardDirPatternFmt[];   /* "%s/" and a star */
extern char gCardPathFmt[];         /* "%s/%s" */
extern char gStringFmt[];           /* "%s" */
extern char gCardNumberFmt[];       /* "%02d" */
extern char gCardDirFmt[];          /* "%s/" */
extern char gTwoTextsFmt[];         /* "%s%s" */
extern char gWideDigits[10][2];
extern f32 gIconLightDirs[3][4];
extern f32 gIconLightColours[3][4];
extern f32 gIconAmbient[4];
extern s32 gIconBgColours2[4][4];
extern f32 gIconLightDirs2[3][4];
extern f32 gIconLightColours2[3][4];
extern f32 gIconAmbient2[4];

s32 sceMcInit(void);
s32 sceMcSync(s32 mode, s32 *command, s32 *result);
s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
s32 sceMcGetDir(s32 port, s32 slot, const char *name, u32 mode, s32 most, CardEntry *table);
s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 sceMcClose(s32 fd);
s32 sceMcRead(s32 fd, void *buffer, s32 size);
s32 sceMcWrite(s32 fd, const void *buffer, s32 size);
s32 sceMcMkdir(s32 port, s32 slot, const char *name);
s32 sceMcDelete(s32 port, s32 slot, const char *name);
s32 sceMcFormat(s32 port, s32 slot);
void ADXM_Lock(void);
void ADXM_Unlock(void);
int sprintf(char *out, const char *format, ...);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
char *strncpy(char *to, const char *from, u32 size);
u32 strlen(const char *text);
void *memset(void *to, int value, u32 size);
void *memcpy(void *to, const void *from, u32 size);

void mc_act_return(CardJob *mc);
void set_card_date_weekday(CardDate *date);
void format_wide_number(s32 value, char *out, s32 zeros, s32 digits);
void fill_card_icon_sys(CardJob *mc);

/* Clears the memory card work and starts the card library. */
void MemcardInit(void) {
    memset(&MemcardWork, 0, sizeof(CardJob));
    MemcardWork.ports = 1;
    while (sceMcInit() < 0) {
    }
}

/* 0 when the last memory card command has finished, -1 while it runs. */
s32 mc_sync(CardJob *mc) {
    mc->mcCmd = 0;
    mc->mcResult = 0;
    return -(sceMcSync(1, &mc->mcCmd, &mc->mcResult) == 0);
}

/* Is there a card in the port? Returns -1 while checking, else the card's state. */
s32 mc_check_card(CardJob *mc) {
    s32 state;

    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub++;
            mc->retries = 3;
        case 1:
            if (sceMcGetInfo(mc->port, 0, &mc->type, &mc->freeClusters, &mc->formatted) < 0) {
                if (--mc->retries > 0) {
                    break;
                }
            none:
                mc->sub = 0;
                mc->card[mc->port] = 0;
                mc->free[mc->port] = 0;
                return 0;
            }
            mc->sub++;
            break;
        case 2:
            if (mc_sync(mc) < 0) {
                break;
            }
            switch (mc->mcResult) {
                case 0:
                    state = 1;
                found:
                    if (mc->type != LIBMC_PS2_CARD) {
                        goto none;
                    }
                    if (mc->formatted == 0) {
                        goto retry;
                    }
                    mc->card[mc->port] = state;
                    mc->free[mc->port] = mc->freeClusters;
                    goto done;
                case LIBMC_NEW_CARD:
                    mc->newCards |= 1 << mc->port;
                    state = 2;
                    goto found;
                case LIBMC_UNFORMATTED:
                    if (mc->type != LIBMC_PS2_CARD) {
                        goto none;
                    }
                    mc->newCards |= 1 << mc->port;
                retry:
                    if (--mc->retries > 0) {
                    again:
                        mc->sub = 1;
                        return -1;
                    }
                    mc->card[mc->port] = 3;
                    mc->free[mc->port] = CARD_CLUSTERS;
                    goto done;
                default:
                    if (--mc->retries > 0) {
                        goto again;
                    }
                    goto none;
            }
        done:
            mc->sub = 0;
            return mc->card[mc->port];
    }
    return -1;
}

/* Looks for the file or directory mc->path: 0 found, 1 not there, 2 no card, 3 error. */
s32 mc_check_file(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcGetDir(mc->port, 0, mc->path, 0, 1, &gCardDirEntry) < 0) {
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            if (mc->mcResult == 1) {
                return 0;
            }
            if (mc->mcResult == LIBMC_DENIED || mc->mcResult < -10) {
                return 2;
            }
            if (mc->mcResult == LIBMC_NO_HANDLE) {
                return 3;
            }
            return 1;
    }
    return -1;
}

/* Reads the file mc->path into mc->buf: 0 done, 1 error. */
s32 mc_read_file(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcOpen(mc->port, 0, mc->path, LIBMC_READ) < 0) {
            fail:
                mc->sub = 0;
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            mc->fd = mc->mcResult;
            if (sceMcRead(mc->fd, (void *)mc->buf, mc->size) < 0) {
                goto fail;
            }
            mc->sub++;
            break;
        case 2:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            if (sceMcClose(mc->fd) < 0) {
                goto fail;
            }
            mc->sub++;
            break;
        case 3:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* Makes the save directory; an existing one is fine. */
s32 mc_mkdir(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcMkdir(mc->port, 0, mc->path) < 0) {
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult == LIBMC_NO_ENTRY) {
                mc->mcResult = 0;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* Creates the file mc->path. The file it closes is the one opened before it: the new one's number is not kept. */
s32 mc_create_file(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcOpen(mc->port, 0, mc->path, LIBMC_CREATE) < 0) {
            fail:
                mc->sub = 0;
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            if (sceMcClose(mc->fd) < 0) {
                goto fail;
            }
            mc->sub++;
            break;
        case 2:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* Writes mc->size bytes at mc->buf to the file mc->path. */
s32 mc_write_file(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcOpen(mc->port, 0, mc->path, LIBMC_WRITE) < 0) {
            fail:
                mc->sub = 0;
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            mc->fd = mc->mcResult;
            if (sceMcWrite(mc->fd, (void *)mc->buf, mc->size) < 0) {
                goto fail;
            }
            mc->sub++;
            break;
        case 2:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            if (sceMcClose(mc->fd) < 0) {
                goto fail;
            }
            mc->sub++;
            break;
        case 3:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* Deletes the file mc->path. */
s32 mc_delete_file(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcDelete(mc->port, 0, mc->path) < 0) {
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* Formats the card. */
s32 mc_format(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcFormat(mc->port, 0) < 0) {
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            return mc->mcResult < 0;
    }
    return -1;
}

/* The PAL games do not unformat a card: this always fails. */
static s32 mc_unformat(CardJob *mc) {
    return 1;
}

/* Deletes the save directory: its files one at a time (while deleteFiles is set), then the directory. */
s32 mc_delete_dir(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->deleteFiles == 0) {
                goto dir;
            }
            mc->count = 0;
        list:
            sprintf(gCardDirPattern, gCardDirPatternFmt, mc->path);
            mc->sub = 1;
        case 1:
            if (sceMcGetDir(mc->port, 0, gCardDirPattern, mc->count, 1, &gCardDirEntry) < 0) {
            fail:
                mc->sub = 0;
                return 1;
            }
            mc->sub++;
            break;
        case 2:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            if (mc->mcResult == 1) {
                mc->count++;
                if (gCardDirEntry.name[0] == '.') {
                    goto list;
                }
                sprintf(gCardDirPattern, gCardPathFmt, mc->path, gCardDirEntry.name);
                mc->flags = 0;
            } else {
            dir:
                sprintf(gCardDirPattern, gStringFmt, mc->path);
                mc->flags = 1;
            }
            if (sceMcDelete(mc->port, 0, gCardDirPattern) < 0) {
                goto fail;
            }
            mc->sub = 3;
            break;
        case 3:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (mc->mcResult < 0) {
                goto fail;
            }
            mc->sub = 0;
            if (mc->flags == 0) {
                goto list;
            }
            return 0;
    }
    return -1;
}

/* Lists the directory mc->path into mc->buf: 0 done, 1 the call failed, 2 the command failed. */
s32 mc_get_dir(CardJob *mc) {
    switch (mc->sub) {
        case 0:
            if (mc_sync(mc) < 0) {
                break;
            }
            if (sceMcGetDir(mc->port, 0, mc->path, 0, 0x100, (CardEntry *)mc->buf) < 0) {
                return 1;
            }
            mc->sub++;
            break;
        case 1:
            if (mc_sync(mc) < 0) {
                break;
            }
            mc->sub = 0;
            if (mc->mcResult < 0) {
                mc->count = 0;
                return 2;
            }
            mc->count = mc->mcResult;
            return 0;
    }
    return -1;
}

#ifdef VERSION_F1
/* Prepares the memory card work for a save layout and a save's number, with no job running. */
void McActInit(s32 layout, s32 number) {
    char text[4];
    CardJob *mc = &MemcardWork;
    CardLayout *d = mc_file_tbl[layout];

    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.job = 0;
    MemcardWork.layout = layout;
    MemcardWork.number = number;
    strcpy(MemcardWork.dir, d->files[SAVE_MAIN].name);
    if (d->numbered & NUMBER_IN_DIR) {
        sprintf(text, gCardNumberFmt, number);
        strcat(mc->dir, text);
    }
}
#endif

/* Runs one step of the current job. */
void McActMain(void) {
    ADXM_Lock();
    mc_act_jmp[MemcardWork.job](&MemcardWork);
    ADXM_Unlock();
}

#ifdef VERSION_F1
/* Job 1: checks the card in each port in turn. It never ends. */
void mc_act_check(CardJob *mc) {
    if (mc_check_card(mc) >= 0) {
        if (++mc->port >= mc->ports) {
            mc->port = 0;
        }
    }
}

/* Job 2: gives the date of the save file, and reads it when flags is set. */
void mc_act_load_date(CardJob *mc) {
    CardDate *date;

    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    break;
            }
            break;
        case 1:
            switch (mc_check_file(mc)) {
                case 0:
                    date = &gCardDirEntry.modified;
                    set_card_date_weekday(date);
                    if (mc->flags == 0) {
                        mc->step = 0;
                        mc->result = 0;
                        memcpy((void *)mc->buf, date, sizeof(CardDate));
                    } else {
                        mc->step++;
                    }
                    break;
                case 1:
                    mc->step += 2;
                    strcpy(mc->path, mc->dir);
                    mc->size = 0;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 2:
            switch (mc_read_file(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = 0;
                    memcpy((void *)mc->buf, &gCardDirEntry.modified, sizeof(CardDate));
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 3:
            switch (mc_check_file(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = MC_BAD_SAVE;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_NO_SAVE;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

/* Starts job 3: load the save from the card in port into buf. */
void McActLoadSet(s32 port, s32 buf) {
    CardLayout *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 3;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.dir, MemcardWork.dir);
    MemcardWork.size = d->files[SAVE_MAIN].size;
}
#endif

/* Job 3: checks that the save file is there and reads it. */
void mc_act_load(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    break;
            }
            break;
        case 1:
            switch (mc_check_file(mc)) {
                case 0:
                    mc->step++;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_NO_SAVE;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 2:
            switch (mc_read_file(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = 0;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F1
/* Starts job 4: look for the save and, with flags set, read it into buf. */
void McActSave0Set(s32 port, s32 buf, s32 flags) {
    CardLayout *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 4;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.port = port;
    MemcardWork.buf = buf;
    MemcardWork.flags = flags;
    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.dir, MemcardWork.dir);
    MemcardWork.size = d->files[SAVE_MAIN].size;
    memset((void *)MemcardWork.buf, 0, MemcardWork.size);
}
#endif

/* Job 4: reads the save file if there is one, and if not, checks that the card has room to make it. */
void mc_act_save0(CardJob *mc) {
    CardLayout *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    break;
            }
            break;
        case 1:
            switch (mc_check_file(mc)) {
                case 0:
                    if (mc->flags == 0) {
                        mc->step = 0;
                        mc->result = 0;
                    } else {
                        mc->step++;
                    }
                    break;
                case 1:
                    mc->step += 2;
                    strcpy(mc->path, mc->dir);
                    mc->size = 0;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 2:
            switch (mc_read_file(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = 0;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 3:
            switch (mc_check_file(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = 0;
                    break;
                case 1:
                    mc->step = 0;
                    if (mc->free[mc->port] >= d->blocks) {
                        mc->result = MC_NO_SAVE;
                    } else {
                        mc->result = MC_NO_ROOM;
                    }
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F1
/* Starts job 5, which writes the save. buf holds the two data files one after another. */
void McActSaveSet(s32 port, s32 buf) {
    s32 next;
    CardLayout *d = mc_file_tbl[MemcardWork.layout];

    MemcardWork.job = 5;
    MemcardWork.result = -1;
    MemcardWork.step = 0;
    MemcardWork.sub = 0;
    MemcardWork.file = 0;
    MemcardWork.port = port;
    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.dir, MemcardWork.dir);
    next = buf + d->files[SAVE_MAIN].size;
    d->files[SAVE_MAIN].data = buf;
    d->files[SAVE_MAIN + 1].data = next;
    MemcardWork.writing = 1;
    MemcardWork.mask = 1 << (SAVE_MAIN + 1);
}
#endif

/* Job 5: writes the save: the directory, then each of the layout's files (replacing one of the wrong size). */
void mc_act_save(CardJob *mc) {
    CardLayout *d = mc_file_tbl[mc->layout];

    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    fill_card_icon_sys(mc);
                    sprintf(mc->path, gStringFmt, mc->dir);
                    mc->setAttributes = d->setAttributes;
                    break;
            }
            break;
        case 1:
            switch (mc_mkdir(mc)) {
                case 0:
                    mc->step++;
                    mc->file = 0;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 2:
        file:
            if ((mc->used = d->files[mc->file].used) == 0) {
                goto next;
            }
            sprintf(mc->path, gCardDirFmt, mc->dir);
            if (mc->file == SAVE_MAIN) {
                strcat(mc->path, mc->dir);
            } else {
                strcat(mc->path, d->files[mc->file].name);
            }
            mc->buf = d->files[mc->file].data;
            mc->size = d->files[mc->file].size;
            mc->step++;
        case 3:
            switch (mc_check_file(mc)) {
                case 0:
                    if (mc->mask & (1 << mc->file)) {
                        goto next;
                    }
                    if (gCardDirEntry.size != mc->size) {
                        mc->step++;
                    } else {
                        if (mc->used == 1) {
                            goto next;
                        }
                        mc->step += 3;
                    }
                    break;
                case 1:
                    mc->step += 2;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 4:
            switch (mc_delete_file(mc)) {
                case 0:
                    mc->step++;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 5:
            switch (mc_create_file(mc)) {
                case 0:
                    mc->step++;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 6:
            switch (mc_write_file(mc)) {
                case 0:
                next:
                    if (++mc->file < SAVE_FILES) {
                        mc->step = 2;
                        goto file;
                    } else {
                        mc->step = 0;
                        mc->result = 0;
                    }
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F1
/* Points the job at the layout's second data file, and clears its buffer first when asked. */
void McActSecondFile(s32 clear) {
    CardLayout *d = mc_file_tbl[MemcardWork.layout];
    CardJob *mc = &MemcardWork;

    sprintf(MemcardWork.path, gCardPathFmt, MemcardWork.dir, d->files[SAVE_MAIN + 1].name);
    MemcardWork.size = d->files[SAVE_MAIN + 1].size;
    MemcardWork.mask = 1 << SAVE_MAIN;
    if (clear) {
        memset((void *)mc->buf, 0, mc->size);
    }
}

/* Starts job 6: format the card in port. */
void McActFormatSet(s32 port) {
    MemcardWork.port = port;
    MemcardWork.step = 0;
    MemcardWork.job = 6;
    MemcardWork.result = -1;
    MemcardWork.writing = 1;
    MemcardWork.sub = 0;
}
#endif

/* Job 6: formats the card. */
void mc_act_format(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_format(mc)) {
                case 0:
                    mc->result = 0;
                    break;
                case 1:
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

/* Job 7: unformats the card, which always fails here. */
void mc_act_unformat(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_unformat(mc)) {
                case 0:
                    mc->result = 0;
                    break;
                case 1:
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

/* Job 8: checks the card, finds the save's file and deletes its directory. */
void mc_act_delete(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    break;
            }
            break;
        case 1:
            switch (mc_check_file(mc)) {
                case 0:
                    mc->step++;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_NO_SAVE;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
        case 2:
            switch (mc_delete_dir(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = 0;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F1
/* Job 9: deletes the save directory. */
void mc_act_remove(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_delete_dir(mc)) {
                case 0:
                    mc->result = 0;
                    break;
                case 1:
                    mc->result = MC_BROKEN;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}
#endif

/* Job 10: lists a directory; the result is the number of entries. */
void mc_act_list(CardJob *mc) {
    switch (mc->step) {
        case 0:
            switch (mc_check_card(mc)) {
                case 0:
                    mc->result = MC_NO_CARD;
                    break;
                case 3:
                    mc->result = MC_UNFORMATTED;
                    break;
                case 1:
                case 2:
                    mc->step++;
                    break;
            }
            break;
        case 1:
            switch (mc_get_dir(mc)) {
                case 0:
                    mc->step = 0;
                    mc->result = mc->count;
                    break;
                case 1:
                    mc->step = 0;
                    mc->result = MC_BROKEN;
                    break;
                case 2:
                    mc->step = 0;
                    mc->result = MC_NO_SAVE;
                    break;
            }
            break;
    }
    mc_act_return(mc);
}

#ifdef VERSION_F1
/* The result code of the current job. */
s32 McActResult(void) {
    return MemcardWork.result;
}

/* The state of the card in a port. */
s32 McActConChk(s32 port) {
    return MemcardWork.card[port];
}

/* Forgets which ports had a card put in. */
void McActNewClr(void) {
    MemcardWork.newCards = 0;
}

/* Nonzero when the card in a port was changed since McActNewClr. */
s32 McActNewChk(s32 port) {
    return MemcardWork.newCards & (1 << port);
}

/* Takes the offsets and sizes of the layout's first four files from a packed file, and returns the save's size in
   clusters. */
s32 compute_card_clusters_needed(s32 *pack) {
    s32 blocks;
    s32 base;
    s32 i;
    s32 n;
    CardLayout *d = mc_file_tbl[MemcardWork.layout];

    if (pack != NULL) {
        n = pack[1];
        base = (s32)pack;
        pack += 2;
        for (i = 0; i < SAVE_MAIN; i++) {
            if (n <= 0) {
                break;
            }
            if (d->files[i].used) {
                n--;
                d->files[i].data = pack[0];
                d->files[i].data += base;
                d->files[i].size = pack[1];
                pack += 2;
            }
        }
    }
    n = 0;
    blocks = 0;
    for (i = 0; i < SAVE_FILES; i++) {
        if (d->files[i].used) {
            blocks += (d->files[i].size + 1023) / 1024;
            n++;
        }
    }
    blocks += (n + 1) / 2;
    return d->blocks = blocks + 2;
}

/* Writes a number in full-width digits, with leading zeros when asked. */
void format_wide_number(s32 value, char *out, s32 zeros, s32 digits) {
    s32 i;
    s32 unit;
    s32 digit;

    if (digits <= 0 || digits > 10) {
        digits = 10;
    }
    unit = 1;
    for (i = 0; i < digits - 1; i++) {
        unit *= 10;
    }
    for (i = 0; i < digits; i++) {
        digit = value / unit;
        if (digit > 9) {
            digit = 9;
        }
        value %= unit;
        if (digit > 0) {
            zeros = 1;
        }
        if (zeros) {
            strncpy(out, gWideDigits[digit], 2);
            out += 2;
        }
        unit /= 10;
    }
    *out = 0;
}

/* Works out the day of the week of a date on the card (Zeller's rule). */
void set_card_date_weekday(CardDate *date) {
    s32 month = date->month;
    s32 year = date->year;

    if (month < 3) {
        year--;
        month += 12;
    }
    date->weekday = (date->day + (year + year / 4 - year / 100 + year / 400 + (month * 13 + 8) / 5)) % 7;
}
#endif

/* Fills in the save's icon.sys: title, icon file names, background and lights. */
void fill_card_icon_sys(CardJob *mc) {
#ifdef VERSION_F1
    char number[8];
#endif
    CardIconSys *icon;
    CardLayout *d = mc_file_tbl[mc->layout];

    if (d->files[0].used != 0) {
        icon = (CardIconSys *)d->files[0].data;
        icon->nlOffset = strlen(d->title);
        sprintf(icon->title, gTwoTextsFmt, d->title, d->title2);
#ifdef VERSION_F1
        if (d->numbered & NUMBER_IN_TITLE) {
            format_wide_number(mc->number, number, 1, 2);
            strcat(icon->title, number);
        }
#endif
        strcpy(icon->view, d->files[1].name);
        strcpy(icon->copy, d->files[2].name);
        strcpy(icon->del, d->files[3].name);
        switch (mc->layout) {
            case 0:
                memcpy(icon->lightDir, gIconLightDirs, sizeof(icon->lightDir));
                memcpy(icon->lightColor, gIconLightColours, sizeof(icon->lightColor));
                memcpy(icon->lightAmbient, gIconAmbient, sizeof(icon->lightAmbient));
                break;
            case 1:
                icon->trans = 0x40;
                memcpy(icon->bgColor, gIconBgColours2, sizeof(icon->bgColor));
                memcpy(icon->lightDir, gIconLightDirs2, sizeof(icon->lightDir));
                memcpy(icon->lightColor, gIconLightColours2, sizeof(icon->lightColor));
                memcpy(icon->lightAmbient, gIconAmbient2, sizeof(icon->lightAmbient));
                break;
        }
    }
}
