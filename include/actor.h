#ifndef ACTOR_H
#define ACTOR_H

#include "common.h"
#include "ver.h"
#include "model.h"
#include "ctrl.h"

/* What the actors are made of. An actor is anything that stands in a room and is run and drawn each frame:
   - Character (character.h): the players' characters and the computer's partners;
   - Npc (npc.h): the survivors and other people;
   - Enemy (enemy.h).
   All three start with the same members (actor_fields.h), so code that only needs those works on any of them. Effects
   (effect.h) share the first 0x50 bytes only.

   Offsets in comments are File 1's, then File 2's where it differs: File 2 moved a few members and added others. */

/* A two-bone chain (an arm or a leg) the model bends towards a target (game/ik.c). */
typedef struct {
    f32 m0[16];         /* 0x00: bone 0 relative to its aim */
    f32 m1[16];         /* 0x40: bone 1 relative to its aim */
    s16 mode;           /* 0x80 */
    u16 on;             /* 0x82 */
    f32 angle;          /* 0x84 */
    u8 *b0;             /* 0x88 */
    u8 *b1;             /* 0x8C */
    f32 len0;           /* 0x90 */
    f32 len1;           /* 0x94 */
    u8 unk98[8];
    f32 up[3];          /* 0xA0 */
    f32 tgt[3];         /* 0xAC: where its end reaches */
    u8 unkB8[4];
    f32 unkBC;          /* 0xBC: the end's twist */
} IkChain;              /* 0xC0 */

/* One motion an actor plays; its layers are blended by weight. */
typedef struct {
    f32 frame;          /* 0x00: the frame it is on */
    f32 endFrame;       /* 0x04: its last frame */
    f32 unk8;           /* 0x08 */
    s8 restart;         /* 0x0C: start it over (set_animation_layer_flags) */
    s8 event;           /* 0x0D: the event its frame carries */
    u16 motion;         /* 0x0E: which motion */
    u8 unk10[4];
    f32 weight;         /* 0x14 */
    u8 unk18[3];
    s8 unk1B;           /* 0x1B */
    u8 unk1C[4];
} MotionTrack;          /* 0x20 */

/* The motions of an enemy type. */
typedef struct {
    u8 count;           /* 0x0 */
    u8 per;             /* 0x1 */
    u8 unk2;
    u8 unk3;
    u16 anims[0x640];   /* 0x4 */
} EnemyMotions;         /* 0xC84 */

/* <old names> */
/* The characters' old view of their model (it is a Slot1468): ACTOR_MODEL keeps it for them until their code reads
   Slot1468's members. */
typedef struct {
    u8 unk0[2080];
    void *unk820;                    /* 0x820 / 0x820 */
    u32 unk824;                      /* 0x824 / 0x824 */
    u32 unk828;
    u32 unk82C;
} ObjModel;
typedef struct ThingVec4 {
    f32 v[4];
} ThingVec4;    /* four floats copied as one value (thing.h calls it Vec4f) */

/* MotionTrack before it was shared. */
typedef struct {
    f32 frame;
    u8 unk4[0xE - 0x4];
    s16 motion;
    u8 unk10[0x20 - 0x10];
} ThingLayer;
/* The first sketch of an enemy (four files still use it). */
typedef struct Actor {
    /* 0x000 */ u8 unk0[8];
    /* 0x008 */ u8 state;
    /* 0x009 */ u8 substate;
    /* 0x00A */ u8 unkA[0x38 - 0x0A];
    /* 0x038 */ Vec3 pos;
    /* 0x044 */ u8 unk44[0x80 - 0x44];
    /* 0x080 */ Vec3 prevPos;
    /* 0x08C */ u8 unk8C[0x9A - 0x8C];
    /* 0x09A */ u16 yaw;
    /* 0x09C */ u8 unk9C[0xD0 - 0x9C];
    /* 0x0D0 */ f32 wobbleVel;
    /* 0x0D4 */ f32 liftVel;
    /* 0x0D8 */ u8 unkD8[0x174 - 0xD8];
    /* 0x174 */ u8 groundFlag;
    /* 0x175 */ u8 unk175[VER(0xBA3, 0xBA3) - VER(0x175, 0x175)];
    /* 0xBA3 */ s8 unkBA3;
    /* 0xBA4 */ u8 unkBA4[0xBD4 - 0xBA4];
    /* 0xBD4 */ f32 unkBD4;
    /* 0xBD8 */ u8 unkBD8[0xC3C - 0xBD8];
    /* 0xC3C */ f32 unkC3C;
    /* 0xC40 */ u8 unkC40[0xD00 - 0xC40];
    /* 0xD00 */ u8 unkD00[0x18];
    /* 0xD18 */ u8 unkD18[0x10];
    /* 0xD28 */ f32 floorY;
    /* 0xD2C */ u8 unkD2C[4];
    /* 0xD30 */ Vec3 localOfs;
    /* 0xD3C */ u8 unkD3C[0xD58 - 0xD3C];
    /* 0xD58 */ s16 wobbleTimer;
} Actor;
/* </old names> */

#endif
