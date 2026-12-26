#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_apply_motion_ref_f2.h */
#ifndef CHAR_APPLY_MOTION_REF_F2_H
#define CHAR_APPLY_MOTION_REF_F2_H

#include "common.h"
#include "object.h"
#include "motion_ref.h"
#include "actor.h"
#include "motion.h"

/* What a motion reference asks for. */
typedef struct {
    s8 set;             /* 0x00 */
    s8 unk1;
    s8 events;          /* 0x02 */
    s8 moveA;           /* 0x03 */
    s8 moveB;           /* 0x04 */
    u8 markA;           /* 0x05 */
    u8 markB;           /* 0x06 */
    u8 unk7;
    s16 frame1;         /* 0x08 */
    s16 frame0;         /* 0x0A */
} MotionRefInfo;

/* Where a motion takes the body's sphere, and in how many frames. */
typedef struct {
    f32 v[4];
    u32 frames;
} SphereMove;

typedef struct {
    f32 v[4];
} SphereRow4;

/* A character, as far as its motions. */
typedef struct {
    u8 unk0[2];
    u8 type;
    u8 unk3;
    u8 model;
    u8 unk5[0x2F];
    struct {
        u8 unk0[0x820];
        void *root;
    } *body;
    u8 unk38[0x1A8 - 0x38];
    s32 *sphereTable;
    f32 sphere[4];
    u8 unk1BC[0x1E4 - 0x1BC];
    MotionTrack track[5];
    u8 unk284[0xBB0 - 0x284];
    u8 character;
    u8 slot;
    u8 unkBB2[0xA];
    s32 flags;
    u8 unkBC0[0xCC2 - 0xBC0];
    u8 sphereTime;
    u8 unkCC3[5];
    SphereMove *move;
    u8 unkCCC[0xC];
    Vec3 sphereStep;
    u8 unkCE4[6];
    u8 motionPassed;
    u8 motionMark;
} MotionChar;

extern s32 *D_006E7C30[];
extern SphereMove **D_006E7C50[];
extern f32 D_002497C8;

void Char_UnpackMotionRef();
void Char_OrMotionTrackEvents();
void *Char_GetMotionSet();
/* match: declared here with the layer last, which works the floats out first as the original does. */
s32 Actor_StartMotionTrack(DrawObjFull *o, MotionSet *set, s32 motion, f32 start, f32 blend, u16 layer);
s32 find_and_clear_animation_track_links();
void Char_ResetHeadLook();
void *memset(void *, s32, u32);

void Char_ApplyMotionRefToLayers(DrawObjFull *who, MotRef *m, f32 a, f32 b, s32 which);

#endif
#endif
