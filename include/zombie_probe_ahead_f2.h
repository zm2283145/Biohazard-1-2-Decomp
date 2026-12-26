#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zombie_probe_ahead_f2.h */
#ifndef ZOMBIE_PROBE_AHEAD_F2_H
#define ZOMBIE_PROBE_AHEAD_F2_H

#include "actor.h"
#include "object.h"
#include "common.h"
#include "vu0.h"

/* A zombie, as far as what is ahead of it. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x38-0xC];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0xCC-0x44];
    f32 accel[3];       /* 0xCC */
    u8 unkD8[0x115-0xD8];
    u8 contactFlags;    /* 0x115 */
    u8 unk116[0x546-0x116];
    u16 moveFlags;      /* 0x546 */
    u8 unk548[0xAB8-0x548];
    u8 doorPending;     /* 0xAB8 */
    u8 doorAction;      /* 0xAB9 */
    u8 unkABA[0xAD0-0xABA];
    u8 doorId;          /* 0xAD0 */
    u8 unkAD1[0xC9E-0xAD1];
    u8 unkC9E;
    u8 unkC9F[0xD60-0xC9F];
    Vec3 ahead;         /* 0xD60 */
} ProbingZombie;

extern f32 D_007267C8[];

s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
s32 Switch_GetStatus();
void Zombie_SetMotionBlend();
void Actor_RotateVector();
void Vec3_Add(f32 *, const f32 *, const f32 *);
void Zone_Trigger(f32, f32 *, DrawObjFull *, s32);
void Enemy_EndAction();
void move_actor_by_rotated_offset(Actor *, f32, f32 *, f32 *);

void Zombie_ProbeAhead(ProbingZombie *a);

#endif
#endif
