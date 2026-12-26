/* BOTH GAMES | include > trigger_zones_decls.h */
#ifndef TRIGGER_ZONES_DECLS_H
#define TRIGGER_ZONES_DECLS_H

#include "common.h"

/* A trigger zone (an area where something happens when a character steps in), one of the pool of 128. */
#ifdef VERSION_F2
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
}
Aot;
#else
typedef struct Aot {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 unk20[2];       /* 0x20 */
    struct Aot *prev;   /* 0x28 */
    struct Aot *next;   /* 0x2C */
    u8 type;            /* 0x30 */
    u8 unk31;           /* 0x31 */
    u8 unk32;           /* 0x32: D_006D6D60[type] */
    u8 unk33[0x3C - 0x33];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;
    u8 num;             /* 0x3F: its number in the room data + 1 */
    union {
        s32 w[0x20];
        u16 h[0x40];
        u8 b[0x80];
    } p;                /* 0x40: parameters (p.w[0]: its index in the scene's tables) */
    u8 unkC0[4];
} Aot;
#endif                  /* 0xC4 */

extern u8 D_006D6D60[]; /* per type */
extern f32 D_0047092C[];
s32 Lockpick_RollProgress(s16 a, u8 item);
void TimedText_ShowMode2Delayed(s32 a, s32 b, s32 c);
void request_bank1_sound_no_owner(f32 *p, s32 a);

#endif
