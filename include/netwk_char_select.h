/* BOTH GAMES | include > netwk_char_select.h */
#ifndef NETWK_CHAR_SELECT_H
#define NETWK_CHAR_SELECT_H

#include "common.h"
#include "demoui.h"

/* The lobby's character screen: its controller state and pictures (the lobby's smaller copy of the select screen's
   work, title.c's SelectWork; D_003065FC points to it). */
typedef struct {
    u8 unk0[4];
    s32 cursor;                 /* 0x04: the character chosen (8: none) */
    s32 subSel;                 /* 0x08: which of the character's costumes */
    u8 unkC[8];
    s8 state;                   /* 0x14 */
    s8 sel;                     /* 0x15 */
    s8 sub;                     /* 0x16: which way the carousel turns */
    s8 unk17;                   /* 0x17 */
    s16 held;                   /* 0x18 */
    u16 pressed;                /* 0x1A */
    u16 nav;                    /* 0x1C: pressed or repeating */
    u8 unk1E[2];
    s32 timer;                  /* 0x20 */
    u8 unk24[0xC];
    s32 timer2;                 /* 0x30 */
    s32 result;                 /* 0x34: 1 when the choice was cancelled */
    u8 unk38[4];
    s32 tex[27];                /* 0x3C: the screen's texture handles */
    u8 unkA8[0x14];
    UiElem elem[60];            /* 0xBC: the screen's pictures */
    u8 unk119C[0x22A4 - 0x119C];
    s32 order[8];               /* 0x22A4: each carousel picture's slot */
    u8 unk22C4[0x237C - 0x22C4];
    s32 frames;                 /* 0x237C */
    s32 costume[8][3];          /* 0x2380: costumes available, per character */
    s32 costumes[8];            /* 0x23E0: how many of them */
    s32 idle;                   /* 0x2400: frames on the screen; at 9000 the choice confirms itself */
    s16 blink;                  /* 0x2404 */
    u8 unk2406[2];
} NetSelectWork;                /* 0x2408 */

#endif
