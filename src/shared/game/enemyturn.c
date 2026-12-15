/* GAME.BIN: timed turns and alignment with a target (both games). */

#include "common.h"
#include "thing.h"
#include "ver.h"

typedef struct {
    u8 pad0[0xC];
    s16 duration;
    s16 turnTimer;
    s16 sharpTurn;
} TurnView;

extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];

u16 func_001ADEF0(s32 n);
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* While parts2[0x2C] is set, start a sharp turn as soon as the last one ends. */
void func_00691D90(Thing *t) {
    TurnView *v = (TurnView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->duration = (func_001ADEF0(1) % 180 + 120) / D_0023BF7C;
        v->turnTimer = (func_001ADEF0(1) % 30 + 30) / D_0023BF7C;
        v->sharpTurn = 0;
        blend_motion_when_requested_differs_but_write_current_id_to520_candidate(t, 0x66);
        activate_actor_animation_track_banks(t);
        t->unk9A = 0;
        if (t->parts2[0x2C]) {
            v->turnTimer = 0;
        }
        break;
    case 1:
        if (--v->duration < 0) {
            t->act[1] = 0;
            t->act[2] = 0;
        }
        if (!v->sharpTurn && t->parts2[0x2C]) {
            v->turnTimer = 0;
        }
        if (--v->turnTimer < 0) {
            if (t->parts2[0x2C]) {
                t->unk9A = func_001ADEF0(1) ? 0x800 : -0x800;
                v->turnTimer = 30 / D_0023BF7C;
                v->sharpTurn = 1;
            } else {
                t->unk9A = ((func_001ADEF0(1) & 0x1FF) - 0xFF) * 4;
                v->turnTimer = (func_001ADEF0(1) % 60 + 60) / D_0023BF7C;
                v->sharpTurn = 0;
            }
        }
        t->rot[1] += t->unk9A;
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);

/* Turns the actor toward its peer at a fixed speed until the bearing is nearly ahead or its timer ends. */
void turn_actor_6cf0c0_toward_peer_until_bearing_or_timer_threshold_candidate(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 7, 0.0f);
        } else {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 8, 0.0f);
        }
        t->unk9A = D_0023BF7C * 0xCC;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

#ifdef VERSION_F2
#define pick_response_action func_005FC400
#define func_005F0900 func_005FCB30
#else
s32 start_room23_mask_action(Thing *o);
#endif
s32 pick_response_action(Thing *o);
void func_005F0900(Thing *o);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *o);

/* Turn for a target far to the side. Steps 10 and 12 switch between walking and running. */
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *o) {
    s8 pick;

#ifndef VERSION_F2
    if (start_room23_mask_action(o) != 0) {
        return;
    }
#endif
    o->unkBE8[0] = o->act[0];
    o->unkBE8[1] = o->act[1];
    if (o->unkBF8[(u8)o->unkC25][o->unkC26] < 250) {
        select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o);
        return;
    }
    pick = pick_response_action(o);
    if (pick < 0) {
        return;
    }
    if (o->act[0] == 1 && (pick == 1 || pick == 3) && (o->unkBD8 < -0x800 || o->unkBD8 > 0x800)) {
        o->act[3] = o->act[1];
        o->act[1] = 4;
    }
    if (o->act[0] == 1 && o->act[1] != 2 && o->act[1] != VER(13, 10) && (o->unk520 == 4 || o->unk520 == 5)) {
        o->act[2] = 10;
    } else if (o->act[0] == 2 && (o->act[1] == 1 || o->act[1] == 2) && o->unk520 != 4 && o->unk520 != 5) {
        o->act[2] = 12;
    }
    func_005F0900(o);
    o->unkC36 = 7;
}
