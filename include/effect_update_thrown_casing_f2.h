#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effect_update_thrown_casing_f2.h */
#ifndef EFFECT_UPDATE_THROWN_CASING_F2_H
#define EFFECT_UPDATE_THROWN_CASING_F2_H

#include "common.h"
#include "vu0.h"

/* The part sets of an effect, as far as the casing's own. */
typedef struct {
    void *others[6];
    void *casing;       /* 0x18 */
} CasingSets;

/* A casing that flies out of a weapon. */
typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2[2];
    u8 place;           /* 0x04 */
    u8 unk5[3];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x24 - 0x10];
    u8 *who;            /* 0x24 */
    u8 unk28[0x33 - 0x28];
    u8 quiet;           /* 0x33 */
    u8 unk34[4];
    Vec3 pos;           /* 0x38 */
    Vec3 before;        /* 0x44 */
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    s16 spin;           /* 0x98 */
    u8 unk9A[0xC0 - 0x9A];
    Vec3 speed;         /* 0xC0 */
    Vec3 gain;          /* 0xCC */
    Vec3 way;           /* 0xD8 */
    u8 unkE4[0x1F4 - 0xE4];
    CasingSets *sets;   /* 0x1F4 */
    void *set;          /* 0x1F8 */
    u8 unk1FC[0x204 - 0x1FC];
    u16 id;             /* 0x204 */
    u16 seed;           /* 0x206 */
} ThrownCasing;

extern Vec3 D_00717AD0[];
extern f32 D_00717BC0[];

u16 random_number(s32 n);
s32 Grid_ShortenSegment();
s32 Grid_FirstTriangleHit();
f32 Angle_Sin16(s16 a);
void attenuate_spatial_sound_and_request();
void request_class1_actor_sound_bank13();
s32 Effect_Free();

void Effect_UpdateThrownCasing(ThrownCasing *e);

#endif
#endif
