/* BOTH GAMES | engine > memory cards > save_data.c */
/* The save image: what a save holds and how it is built, scrambled and read back. The image is a header (time stamp,
   options) and sections: the game records, the suspended game and the update patch. build_save_image makes one and
   scramble_save_image protects it with a checksum; unscramble_and_read_save_image puts a loaded one back. */
#include "common.h"
#include "options.h"
#include "cri.h"
#include "sce.h"
#include "mcjob.h"
#include "sdk/libcdvd_3.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "src/engine/memory_cards/save_work.h"

/* The size of the game records (gSystemSave), and the number a save image starts with. */
#ifdef VERSION_F1_PAL
#define GAME_RECORDS_SIZE 0x241C
#else
#define GAME_RECORDS_SIZE 0x4234
#endif
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
#define SAVE_MAGIC 0x5963
#elif defined(VERSION_F2_PAL)
#define SAVE_MAGIC 0x2164
#else
#define SAVE_MAGIC 0x6756
#endif

/* How many halfwords are scrambled: all of the image but its eight-byte header (PAL File 1's first part, for PAL File 2). */
#ifdef VERSION_F2_PAL
#define SAVE_HALFWORDS 0x123D
#else
#define SAVE_HALFWORDS 130652
#endif

typedef struct {
    u8 weekday;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} SaveTime;

#ifdef VERSION_F1_US
extern u8 gSuspendedGameUnk1B[];    /* saved with the suspended game */
extern char D_002F87F0[];           /* name of the patch set in use */
char *strncpy(char *dst, const char *src, u32 n);
#endif

void scramble_save_image(u16 *s);

s32 unscramble_save_image(u16 *s);

/* Binary-coded decimal to a number.
   File 1 only. */
static inline s32 BcdToDec(u8 x) {
    return (x >> 4 & 0xF) * 10 + (x & 0xF);
}

/* The console's clock (BCD) as a save stamp: weekday, second, minute, hour, day, month, year.
   @bug: the weekday formula needs January and February counted as months 13 and 14 of the year before; they
   aren't, so their weekdays come out wrong.
   File 1 only. */
void pack_card_timestamp(SaveTime *t) {
    sceCdCLOCK clk;

    if (sceCdReadClock(&clk) == 0) {
        memcpy(&clk, &gCardOpenClock, 8);
    }
    sceScfGetLocalTimefromRTC(&clk);
    t->year = BcdToDec(clk.year) + 2000;
    t->month = BcdToDec(clk.month);
    t->day = BcdToDec(clk.day);
    t->hour = BcdToDec(clk.hour);
    t->minute = BcdToDec(clk.minute);
    t->second = BcdToDec(clk.second);
    t->weekday = (t->day + (t->year + t->year / 4 - t->year / 100 + t->year / 400 + (t->month * 13 + 8) / 5)) % 7;
}

/* Copies the options and the autosave switch into the save image's header.
   File 1 only. */
void fill_save_header(u8 *p) {
    memcpy(p + 8, gSavedOptions, 0x10);
    p[0x18] = gAutosaveOn[0];
    p[0x19] = 0;
#ifdef VERSION_F1_US
    p[0x1B] = 0;
#endif
}

/* Clears the first 64 KB of the save image's sections and copies the game records to their start.
   File 1 only. */
void reset_save_image(u8 *b) {
#ifdef VERSION_F1_PAL
    memset(b, 0, sizeof(b));   /* original bug: the size of the pointer, not of the sections */
#else
    memset(b, 0, 0x10000);
#endif
    memcpy(b, gSystemSave, GAME_RECORDS_SIZE);
}

/* Copies the suspended game, and whether there is one, into the save image.
   File 1 only. */
void write_suspended_game_to_save(u8 *head, u8 *b) {
    head[0x19] = gHasSuspendedGame[0];
#ifdef VERSION_F1_US
    head[0x1B] = gSuspendedGameUnk1B[0];
#endif
    memset(b + 0x10000, 0, 0x1FBC0);
    memcpy(b + 0x10000, gSuspendedGame, 0x7000);
#ifndef VERSION_F1_US
    memcpy(b + 0x17000, gBootInfo, 0x30);
#endif
}

/* Copies the update patch and its header into the save image.
   File 1 only. */
void write_update_patch_to_save(u8 *b) {
    memcpy(b + 0x2FBC0, gUpdatePatch, 0x8000);
    memcpy(b + 0x37BC0, gUpdatePatchInfo, 0x40);
}

/* Builds the save image in buf1 (time stamp, options, game records, suspended game, update patch) and scrambles it.
   File 1 only. */
void build_save_image(SaveScreenWork *w) {
    u8 *image = (u8 *)w->buf1;
    u8 *a = image + 8;
    u8 *b = image + 0x108;

    pack_card_timestamp((SaveTime *)a);
    fill_save_header(a);
    reset_save_image(b);
    write_suspended_game_to_save(a, b);
    write_update_patch_to_save(b);
    scramble_save_image((u16 *)image);
}

/* Puts the saved options back and applies them, with the autosave switch and whether there is a suspended game.
   File 1 only. */
void read_options_from_save(u8 *a) {
    memcpy(gSavedOptions, a + 8, 0x10);
    apply_saved_options();
    gAutosaveOn[0] = ((s8 *)a)[0x18];
    gHasSuspendedGame[0] = ((s8 *)a)[0x19];
#ifdef VERSION_F1_US
    gSuspendedGameUnk1B[0] = ((s8 *)a)[0x1B];
#endif
}

/* Puts the saved game records back.
   File 1 only. */
void read_game_records_from_save(u8 *b) {
    memcpy(gSystemSave, b, GAME_RECORDS_SIZE);
}

/* Puts the saved suspended game back.
   File 1 only. */
void read_suspended_game_from_save(u8 *b) {
    memcpy(gSuspendedGame, b + 0x10000, 0x7000);
#ifndef VERSION_F1_US
    memcpy(gBootInfo, b + 0x17000, 0x30);
    gLoadedSuspendedGame[0] = gHasSuspendedGame[0];
#endif
}

/* Puts the saved update patch and its header back.
   File 1 only. */
void read_update_patch_from_save(u8 *b) {
#ifdef VERSION_F1_US
    s32 i;
    u8 *info;

#endif
    memcpy(gUpdatePatch, b + 0x2FBC0, 0x8000);
    memcpy(gUpdatePatchInfo, b + 0x37BC0, 0x40);
#ifdef VERSION_F1_US
    /* the patch's build becomes the one in use; the loop tests the first letter every time */
    for (i = 0, info = gUpdatePatchInfo; i < 8; i++) {
        if (*info != 0) {
            break;
        }
    }
    if (i != 8) {
        strncpy(D_002F87F0, (char *)info, 8);
    }
#endif
}

/* Unscrambles the save image in buf2 and puts each of its sections back; -1 when it is not a good save.
   File 1 only. */
s32 unscramble_and_read_save_image(SaveScreenWork *w) {
    u8 *buf = (u8 *)w->buf2;
    u8 *a = buf + 8;
    u8 *b = buf + 0x108;

    if (unscramble_save_image((u16 *)buf) < 0) {
        return -1;
    }
    read_options_from_save(a);
    read_game_records_from_save(b);
    read_suspended_game_from_save(b);
    read_update_patch_from_save(b);
    return 0;
}

/* Clears the suspended game when the save screen was opened from the boot check or the title menus (modes 0 and
   1); the other modes keep it.
   File 1 only. */
void clear_suspended_game_from_menus(SaveScreenWork *w) {
    switch (w->mode) {
    case 0:
    case 1:
        gHasSuspendedGame[0] = 0;
        memset(gSuspendedGame, 0, 0x7000);
#ifndef VERSION_F1_US
        memset(gBootInfo, 0, 0x30);
#endif
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}

/* Scrambles the save image: header (magic 0x6756, key, sum of the plain halfwords), then each halfword xored with a key
   that steps through key * 0xB0 mod 0xFF53.
   Both games. */
void scramble_save_image(u16 *s) {
    s32 i;
    u16 key = random_number(1);
#ifdef VERSION_F2_PAL
    u16 *sum;
#else
    u16 *sum = s + 2;
#endif

#ifdef VERSION_F2_PAL
    *s++ = SAVE_MAGIC;
    *s++ = key;
    sum = s;
    *s++ = 0;
    *s++ = 0;
#else
    s[0] = SAVE_MAGIC;
    s[1] = key;
    s[2] = 0;
    s[3] = 0;
    s += 4;
#endif
    for (i = 0; i < SAVE_HALFWORDS; i++) {
        *sum += *s;
        *s ^= key;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
}

/* Unscrambles the save image: 0 good, -1 not a save, -2 the sum is wrong.
   Both games. */
s32 unscramble_save_image(u16 *s) {
    u16 key;
    s32 i;
    u16 sum;
    u16 total;

    if (s[0] != SAVE_MAGIC) {
        return -1;
    }
#ifdef VERSION_F2_PAL
    s++;
    key = *s++;
#else
    key = s[1];
#endif
    total = 0;
#ifdef VERSION_F2_PAL
    sum = *s++;
    s++;
#else
    sum = s[2];
    s += 4;
#endif
    for (i = 0; i < SAVE_HALFWORDS; i++) {
        *s ^= key;
        total += *s;
        s++;
        if (key == 0) {
            key = 1;
        }
        key = key * 0xB0 % 0xFF53;
    }
    if (sum != total) {
        return -2;
    }
    return 0;
}

