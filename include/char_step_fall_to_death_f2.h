#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_step_fall_to_death_f2.h */
#ifndef CHAR_STEP_FALL_TO_DEATH_F2_H
#define CHAR_STEP_FALL_TO_DEATH_F2_H

#include "actor_f2.h"
#include "motion_ref.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* The first bone of a model, as far as its place. */
typedef struct {
    u8 unk0[0x70];
    Vec3 at;            /* 0x70 */
} FallRoot;

/* A model, as far as its first bone. */
typedef struct {
    u8 unk0[0x828];
    FallRoot *root;     /* 0x828 */
} FallModel;

extern u8 D_007179B8[];     /* the motion of the fall */

s32 Char_TakeMotionChange();
void Char_SaveStart();
void or_primary_motion_track_flags_82();
void Actor_SetTrackRestartMarks();
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);
void func_00590380();
s32 Char_DropHeldItems(DrawObjFull *o, s32 how);
void Char_SendUpdate();

void Char_StepFallToDeath(struct ActorF2 *o);

#endif
#endif
