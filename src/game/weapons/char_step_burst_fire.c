/* BOTH GAMES | game > weapons > char_step_burst_fire.c */
/* GAME.BIN, shared by both games: a player's upper body with the weapon up (act[0] == 2). One step per act[1], picked
   through a jump table: aiming, firing, recovering and putting the weapon away. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "actord.h"
#include "vu0.h"

#ifdef VERSION_F2
#define select_actor_resource_pose_motion_and_secondary_channel_pair_candidate func_005A7050
#define Char_StepDirectionalPose func_005A7530
#define Player_PutAwayHandItem func_00631C50
#endif

/* The idle motion an upper body returns to; File 2 has its own after a shot. */
#define MOTION_IDLE 0x2050

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);
u8 Char_StepDirectionalPose(DrawObjFull *o, f32 speed);
void select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(DrawObjFull *o, s32 a);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 sound);
void Player_PutAwayHandItem(DrawObjFull *o);

/* Returns to aiming once an upper-body step is over: our own character to the aim step, another
   player's to the one that only follows it (File 2: both to the aim step). */
extern u8 gGamePlayerNo[];
#ifdef VERSION_F2
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0])
#else
#define IS_AIMED_LOCALLY(o) ((o)->kind == gGamePlayerNo[0] || (o)->type == 1)
#endif
/* match: the second arm stores the step through a cast, or File 2's two equal arms fold into one */
#define RETURN_TO_AIM(o)                        \
    if (IS_AIMED_LOCALLY(o)) {                  \
        (o)->act[0] = 2;                        \
        (o)->act[1] = 1;                        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    } else {                                    \
        (o)->act[0] = 2;                        \
        *(u8 *)&(o)->act[1] = VER(7, 1);        \
        (o)->act[2] = 0;                        \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    }

/* Lowers the weapon: back to the free upper body and its idle motion, blended over `blend` frames.
   Both games. */
static inline void lower_weapon(DrawObjFull *o, s16 idle, f32 blend) {
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, idle, 0.0f, blend);
    activate_actor_animation_track_banks(o);
}

/* Fires a weapon that keeps going while loaded: up to three volleys, then back to aiming.
   Both games. */
void Char_StepBurstFire(DrawObjFull *o) {
    s32 pitch;

    if (Char_TakeMotionChange(o)) {
        lower_weapon(o, MOTION_IDLE, 10.0f);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
#ifdef VERSION_F2
    pitch = o->unkBC8;
#else
    pitch = o->unkCD4 + o->unkBC8;
#endif
    if (pitch == 0) {
        o->unkBCA[3] = 1;
    } else if (pitch > 0) {
        o->unkBCA[3] = 0;
    } else {
        o->unkBCA[3] = 2;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->unk54F = 0x80;
        o->unkD10[0] = 4;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkC = 2;
    case 0x14:
        if (gRoomItems[o->unkC7C].count == 0) {
            if (o->unkC == 2) {
                request_actor_sound_or_class1_remap(o, 1);
                RETURN_TO_AIM(o);
                return;
            } else {
                o->act[2] = 0x16;
                o->unkC = 0;
            }
        } else {
            o->unkBA8 = 1.0f;
            select_actor_resource_pose_motion_and_secondary_channel_pair_candidate(o, 1);
            o->unkBA0 |= 0x80000000;
            Player_PutAwayHandItem(o);
            o->act[2]++;
        }
        break;
    case 0x15:
        if (o->unkC != 0) {
            o->unkC--;
            o->act[2] = 0x14;
            Char_StepDirectionalPose(o, 0.1f);
        } else if (Char_StepDirectionalPose(o, o->unkBA8) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    case 0x16:
        if (Char_StepDirectionalPose(o, o->unkBA8) == 1) {
            RETURN_TO_AIM(o);
        }
        break;
    }
}
