#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > sgltext.h */
#ifndef SGLTEXT_H
#define SGLTEXT_H

#include "common.h"

/* SINGLE.BIN: the offline mode's text screen: its work (gSglText) and what it draws with. */

typedef struct {
    u8 state;           /* 0x00 */
    u8 step;            /* 0x01 */
    u8 sub;             /* 0x02 */
    u8 unk3;
    u8 unk4;            /* 0x04 */
    u8 unk5[3];
    u16 pressed;        /* 0x08: buttons pressed */
    u16 repeat;         /* 0x0A: buttons repeating */
    u32 tex[0x10];      /* 0x0C: the screen's textures */
    char (*text)[0x40][0x40]; /* 0x4C: the chapters' lines (0x40 bytes each, 0x40 a chapter), inverted */
    char line[0x40];    /* 0x50: one of them, readable */
    u8 *unk90;          /* 0x90 */
    u8 unk94[0xB4 - 0x94];
    char (*notes)[0x100]; /* 0xB4: the notes, inverted */
    s32 nitems;         /* 0xB8 */
    s32 top;            /* 0xBC: the first item shown */
    s32 items[0x40];    /* 0xC0 */
    s32 hours;          /* 0x1C0: the play time */
    s32 minutes;        /* 0x1C4 */
    s32 seconds;        /* 0x1C8 */
    s32 chapter;        /* 0x1CC */
    s32 found[0x10];    /* 0x1D0: per note: -1 not collected */
    s32 nfound;         /* 0x210 */
    s32 note;           /* 0x214: the note shown */
    char buf[0x100];    /* 0x218: a note, readable */
    s32 timer;          /* 0x318 */
    u16 anim;           /* 0x31C */
    s16 wait;           /* 0x31E */
} SglText;              /* 0x320 */

/* The results screen's work (File 1 at 0x23C268, File 2 at 0x24B518). */
extern SglText *gSglText;

/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box (as GAME.BIN's). */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} SglSprite;

typedef struct {
    s32 tex;            /* 0x0: in SglText.tex */
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SglPicture;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SglBox;

/* A text place. */
typedef struct {
    s16 x;
    s16 y;
} SglPos;

#endif

#else
#ifndef SGLTEXT_H
#define SGLTEXT_H

#include "common.h"

/* SINGLE.BIN: the offline mode's text screen: its work (gSglText) and what it draws with. */

typedef struct {
    u8 state;           /* 0x00 */
    u8 step;            /* 0x01 */
    u8 sub;             /* 0x02 */
    u8 unk3;
    u8 unk4;            /* 0x04 */
    u8 unk5[3];
    u16 pressed;        /* 0x08: buttons pressed */
    u16 repeat;         /* 0x0A: buttons repeating */
    u32 tex[0x10];      /* 0x0C: the screen's textures */
    char (*text)[0x40][0x40]; /* 0x4C: the chapters' lines (0x40 bytes each, 0x40 a chapter), inverted */
    char line[0x40];    /* 0x50: one of them, readable */
    u8 *unk90;          /* 0x90 */
    u8 unk94[0xB4 - 0x94];
    char (*notes)[0x100]; /* 0xB4: the notes, inverted */
    s32 nitems;         /* 0xB8 */
    s32 top;            /* 0xBC: the first item shown */
    s32 items[0x40];    /* 0xC0 */
    s32 hours;          /* 0x1C0: the play time */
    s32 minutes;        /* 0x1C4 */
    s32 seconds;        /* 0x1C8 */
    s32 chapter;        /* 0x1CC */
    s32 found[0x10];    /* 0x1D0: per note: -1 not collected */
    s32 nfound;         /* 0x210 */
    s32 note;           /* 0x214: the note shown */
    char buf[0x100];    /* 0x218: a note, readable */
    s32 timer;          /* 0x318 */
    u16 anim;           /* 0x31C */
    s16 wait;           /* 0x31E */
} SglText;              /* 0x320 */

/* The results screen's work (File 1 at 0x23C268, File 2 at 0x24B518). */
extern SglText *gSglText;

/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box (as GAME.BIN's, gametask.c). */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} SglSprite;

typedef struct {
    s32 tex;            /* 0x0: in SglText.tex */
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SglPicture;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SglBox;

/* A text place. */
typedef struct {
    s16 x;
    s16 y;
} SglPos;

#endif

#endif
