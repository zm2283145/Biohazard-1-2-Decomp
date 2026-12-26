/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_5_f1.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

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
extern u8 gRoomCamerasCurrent[];
extern EnemySet gEnemySets[];
void func_003404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 id, f32 blend);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 a, s32 b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* In scenario 0x1C, room 0x21, at stage 6 of the timer, hides the enemy (action 5 step 0xA) and tells the others.
   File 1 only. */
void hide_variant_f_actor_on_scenario1c_room21_phase6_candidate(Thing *t) {
    if (t->visible != 0) {
        if (t->act[0] == 5 && t->act[1] == 0xA) {
            return;
        }
        if (gOptions.scenario == 0x1C && gOptions.room == 0x21 && gRoomCamerasCurrent[0] == 6) {
            t->visible = 0;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0xB;
            gEnemySets[t->set].hiddenStep = 0xB;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 5, 0xA);
        }
    }
}

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 1 (2 when it is more than 200
   away), then takes over the action and timers sent with it.
   File 1 only. */
void variant_f_twenty_update_saved_transform_interpolation_candidate(Thing *t) {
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
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 2, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 1, 0.0f);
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
