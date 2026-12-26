/* FILE 1 ONLY | game > enemies > licker > licker_6_f1.c */
/* Licker (type 0). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"

/* The pose and action an enemy glides to (as Thing has them for File 1). */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    f32 savedPos[3];    /* 0xCA4 */
    f32 delta[3];       /* 0xCB0 */
    s16 count;          /* 0xCBC */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 id, f32 blend);

extern u16 gOptionsRoom[];
extern u32 D_0048ADA0[];
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *o, s32 act, s32 step);

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}

/* In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's
   number in act[3], unless it is busy (act[1] 0xF or 0x12 and up); returns 1 when it did.
   File 1 only. */
s32 start_room23_mask_action(DrawObjFull *o) {
    if (gOptionsScenario[0] != 2 || gOptionsRoom[0] != 0x23) {
        return 0;
    }
    if (((u8 *)&o->status)[3] == 0) {
        if (o->act[1] != 0xF && o->act[1] < 0x12) {
            if ((D_0048ADA0[0] & 0x20) || (D_0048ADA0[0] & 0x40) || (D_0048ADA0[0] & 0x80)) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x12);
                if (D_0048ADA0[0] & 0x20) {
                    o->act[3] = 0x85;
                } else if (D_0048ADA0[0] & 0x40) {
                    o->act[3] = 0x86;
                } else if (D_0048ADA0[0] & 0x80) {
                    o->act[3] = 0x87;
                }
                return 1;
            }
        }
    }
    return 0;
}
