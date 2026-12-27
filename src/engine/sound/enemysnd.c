/* BOTH GAMES | engine > sound > enemysnd.c */
/* The enemy sound bank. Entering a room loads enemy.tq and enemy.tsb (the common enemy sounds), then the sound file
   of each of the room's (up to four) enemy types, one step a call: load_enemy_sounds_step does one step, and
   clear_enemy_sound_state starts over. The files are staged for the sound driver by stage_enemy_sound_bank_data
   (sebank.c). The file tables below are by enemy type. The types list uses 0 for "none", so its numbers
   are not known to be include/enemy_types.h's (where 0 is the Licker); the case numbers stay as plain numbers. */
#include "common.h"
#include "options.h"
#include "enemy_sound_files.h"

void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
u16 random_number(s32 n);
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2);
void flSndJointInit(u8 *seqs, u8 *waves);
void flSndJointSet(u8 *snd);

/* Where the files are read to, as byte counts from the start of the work memory; each is rounded up to 64 bytes. */
#define ENEMY_SOUND_FILE_AREA 0x4000
#define ENEMY_SOUND_SEQUENCE_AREA 0x80000
#define ENEMY_SOUND_WAVE_AREA 0xC0000
#define ALIGN_64(address) (((u32)(address) + 0x3F) & ~0x3F)

extern s8 gEnemySoundLoadStep[5];    /* [0]: the step: 0 the common files, 1 to 4 the room's enemy types, then done */
extern char gEnemyTqFileFmt[];   /* "%senemy.tq" */
extern char gSoundDirectory[];   /* "data\\rom\\sound\\ps2\\snd\\" */
extern char gEnemyTsbFileFmt[];   /* "%senemy.tsb" */
extern char gDirAndNameFmt[];   /* "%s%s" */
extern char *gEnemySoundFilesHigh[];  /* by type (from 0x3A) */
extern char *gEnemyType3SoundFiles[];  /* type 3: one of two */
extern char *gRatSoundFiles[];  /* type 4 */
extern char *gDogSoundFiles[];  /* type 2 */

/* Clears the enemy sound state table.
   Both games. */
void clear_enemy_sound_state(void) {
    memset(gEnemySoundLoadStep, 0, sizeof(gEnemySoundLoadStep));
}

/* Loads the sounds of the enemy types in types (four at most, 0 for none), one step a call: the common bank first.
   Returns 0 while there is more to do, 1 when done, -1 when a file is missing or there are no types.
   Both games. */
s32 load_enemy_sounds_step(u8 *types) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    char name[0x100];
    char *p;
    s32 r = 0;
    u32 type;
    s32 tsbSize;
    u8 *file;
    s32 tqSize;
    u8 *buf;
#else
    char name[0x100];
    s32 tsbSize;
    u32 type;
    s32 r = 0;
    char *p;
    s32 tqSize;
    u8 *buf;
#define file buf    /* match: Japan uses one variable for both */
#endif

    switch (gEnemySoundLoadStep[0]) {
    case 0:
        if (types[0] == 0) {
            return -1;
        }
        flSndJointInit((u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_SEQUENCE_AREA),
                       (u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_WAVE_AREA));
        sprintf(name, gEnemyTqFileFmt, gSoundDirectory);
        buf = (u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_FILE_AREA);
        p = name;
        tqSize = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (tqSize <= 0) {
            return -1;
        }
        sprintf(p, gEnemyTsbFileFmt, gSoundDirectory);
        tsbSize = gfx_decode_image_dispatch(p, buf + tqSize, 1, 0);
        if (tsbSize <= 0) {
            return -1;
        }
        stage_enemy_sound_bank_data(buf, tqSize, tsbSize);
        gEnemySoundLoadStep[0]++;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        type = types[gEnemySoundLoadStep[0] - 1];
        if (type == 0) {
            gEnemySoundLoadStep[0]++;
            break;
        }
        if (type >= 0x3A) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemySoundFilesHigh[type]);
        } else if (type == 2) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gDogSoundFiles[random_number(1) & 1]);
        } else if (type == 3) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemyType3SoundFiles[random_number(1) & 1]);
        } else if (type == 4) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gRatSoundFiles[random_number(1) & 1]);
        } else {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemySoundFiles[type].name);
        }
        file = (u8 *)gOptions.workMemory + 0x4000;
        if (gfx_decode_image_dispatch(name, file, 1, 0) <= 0) {
            return -1;
        }
        flSndJointSet(file);
        gEnemySoundLoadStep[0]++;
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
#undef file

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char gEnemyTqFileFmt[] = "%senemy.tq";
#else
char gEnemyTqFileFmt[] = "%senemy.tq";
#endif

char gSoundDirectory[24] = {"\144\141\164\141\134\162\157\155\134\163\157\165\156\144\134\160\163\062\134\163"
                            "\156\144\134"};

char gEnemyTsbFileFmt[] = "%senemy.tsb";

char gDirAndNameFmt[8] = "%s%s";
