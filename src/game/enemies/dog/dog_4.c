/* BOTH GAMES | game > enemies > dog > dog_4.c */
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
extern u8 D_0023BF7C;
extern EnemySet D_0071A030[];
void func_3404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 get_first_room_owner(u16 slot);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 a, s32 b);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 id, f32 blend);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* An enemy hidden until its enemy set calls it while the room is ours; after the set's number of seconds it tells
   the others and enters action 5 step 3. */
void func_005D74E0(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
            if (D_0071A030[t->set].unk2E != 0) {
                t->act[2]++;
                t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            }
        }
        break;
    case 2:
        if (--t->unkE < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 4;
            D_0071A030[t->set].unk2A = 4;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 5, 3);
        }
        break;
    }
}

/* Glides an enemy to the pose another player sent over 20 frames, walking with motion 5 (8 when it is more than 200
   away), then takes over the action and timers sent with it. */
void interpolate_received_actor_transform_over_twenty_ticks_and_restore_command_state_candidate(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->unk54A = 5;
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
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(8, 7), 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->unkE = l->savedE;
        }
        break;
    }
}
