/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_5_f1.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "gamedecl.h"

#ifdef NON_MATCHING   /* 167 instructions against 169, 69 differ, most of them in registers */

typedef struct {
    f32 x, y, z, w;
} Vec4;

/* The Regis Licker as the function that sets it up sees it. */
typedef struct {
    u8 pad0[0x1 - 0x0];
    s8 visible;             /* 0x1 */
    u8 pad2[0x8 - 0x2];
    s8 act[4];              /* 0x8 */
    s16 timerC;             /* 0xC */
    s16 timerE;             /* 0xE */
    u8 pad10[0x38 - 0x10];
    Vec3 pos;               /* 0x38 */
    Vec3 posBefore;         /* 0x44 */
    f32 rot[16];            /* 0x50: the matrix func_00340310 builds from the three angles */
    s16 angleX;             /* 0x90 */
    s16 angleY;             /* 0x92 */
    s16 angleZ;             /* 0x94 */
    u8 pad96[0xF0 - 0x96];
    f32 scale;              /* 0xF0 */
    u8 padF4[0xF6 - 0xF4];
    s8 unkF6;               /* 0xF6 */
    u8 padF7[0x190 - 0xF7];
    u32 drawFlags;          /* 0x190 */
    s32 unk194;             /* 0x194 */
    u8 pad198[0x1A8 - 0x198];
    s32 shadow;             /* 0x1A8 */
    Vec4 unk1AC;            /* 0x1AC */
    Vec4 unk1BC;            /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8;             /* 0x1D8 */
    u8 pad1DC[0x520 - 0x1DC];
    s16 unk520;             /* 0x520 */
    u8 pad522[0x544 - 0x522];
    s16 health;             /* 0x544 */
    u8 pad546[0x551 - 0x546];
    s8 unk551;              /* 0x551 */
    s8 lookBone;            /* 0x552 */
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB98 - 0x554];
    u8 set;                 /* 0xB98: its D_0071A030 entry */
    u8 padB99[0xBE8 - 0xB99];
    u8 unkBE8[4];           /* 0xBE8 */
    u8 padBEC[0xC36 - 0xBEC];
    s8 unkC36;              /* 0xC36 */
    u8 padC37[0xC70 - 0xC37];
    Vec4 unkC70;            /* 0xC70 */
    s8 unkC80;              /* 0xC80 */
    u8 padC81[0xC94 - 0xC81];
    u32 flagsC94;           /* 0xC94 */
    u8 padC98[0xCE8 - 0xC98];
    s8 unkCE8;              /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;              /* 0xCFC */
    u8 padCFD[0xD00 - 0xCFD];
} RelatedActorInit;

extern s32 D_0023AC20[];        /* the blob shadow's first value */
extern s32 D_0023AC24[];
extern Vec4 *D_0023AC28[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern u8 D_0071A071[];         /* per enemy set (0x60 bytes each): seconds it waits first */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void *memset(void *p, s32 c, u32 n);
void initialize_related_actor_transition_counter_or_random_variant_candidate(void *o);
void initialize_related_actor_default_or_action_four_motion_candidate(void *o);

/* Sets the Regis Licker up: its matrix, shadow and draw flags, then its first action: lying dead, waiting as long as
   its set says, or standing. In room 0x23 of scenario 2 it also gets a fixed height. */
void initialize_related_actor_model_collision_style_and_saved_health_state_candidate(RelatedActorInit *o) {
    s32 seconds;

    func_00340310(o->angleX, o->angleY, o->angleZ, o->rot);
    o->visible = 1;
    o->castsShadow = 1;
    o->scale = 1.0f;
    o->unkC80 = 0;
    o->unk520 = -1;
    o->shadow = D_0023AC20[0];
    o->unk1D8 = D_0023AC24[0];
    o->unkC70 = *D_0023AC28[0];
    o->unk1AC = o->unkC70;
    o->unk1BC = o->unk1AC;
    o->flagsC94 |= 0x40;
    o->flagsC94 |= 0x201;
    o->drawFlags = 0x20FFFF;
    o->unk194 = 0;
    o->unk551 = 4;
    o->lookBone = 0xE;
    o->unkCE8 = 0;
    o->unkCFC = 0;
    o->unkF6 = 0;
    memset(o->unkBE8, 0, 4);
    memset(&o->timerC, 0, 8);
    o->timerC = 0;
    if (!(o->health > 0 && !(D_0071A075[o->set * 0x60] & 1))) {
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 3;
        o->act[3] = 0;
        o->health = 0;
    } else {
        seconds = D_0071A071[o->set * 0x60];
        if (seconds > 0) {
            o->timerE = seconds * 60 / D_0023BF7C;
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            o->unkC36 = 1;
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            initialize_related_actor_transition_counter_or_random_variant_candidate(o);
            o->unkC36 = 1;
        }
    }
    if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23) {
        if (o->health <= 0) {
            o->pos.y = 300.0f;
        } else {
            o->pos.y = 611;
        }
    }
    D_0071A071[o->set * 0x60] = 0;
    o->posBefore = o->pos;
    initialize_related_actor_default_or_action_four_motion_candidate(o);
}
#endif
