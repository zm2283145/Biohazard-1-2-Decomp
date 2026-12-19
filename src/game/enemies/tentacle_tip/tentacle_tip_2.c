/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_2.c */
/* Severed tentacle tip (type 55). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "job.h"

/* An enemy's animation speeds by its unkBA1 (a row). */
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];
void activate_actor_animation_track_banks(void *o);   /* a DrawObjFull or a Thing */
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 get_first_room_owner(u16 room);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void Enemy_ForgetTargets(Thing *o);
void request_spatial_actor_sound_bank12(Thing *o, s32 a, s32 b);
void spawn_linked_effects_72_73_74(Thing *o);

/* Plays motion 0, counts waits at each animation loop, then picks a random state or reacts to a target.
   Both games. */
void variant_f_motion0_boundary_count(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
#ifdef VERSION_F2
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 0, 0.0f);
#else
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0, 0.0f);
#endif
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            t = o->timer1 - 1;
            o->timer1 = t;
            if (t < 0) {
                choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
            }
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o)) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        break;
    }
}

/* Plays motion 1, counts down the actor's wait, then picks a random state or reacts to a target.
   Both games. */
void variant_f_motion1_countdown(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
#ifdef VERSION_F2
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 1, 0.0f);
#else
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 1, 0.0f);
#endif
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->timer1 - 1;
        o->timer1 = t;
        if (t < 0) {
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o)) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->speedRow].col0);
        break;
    }
}

/* Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends.
   File 1 only. */
void variant_f_motion_terminal_effect(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0xA, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends.
   File 1 only. */
void variant_f_motion_b_terminal_effect(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(o, 0xB, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74(o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 4, 3);
        }
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5.
   File 1 only. */
void variant_f_hide_until_room_class_gate(Thing *o) {
    o->moveFlags |= 1;
    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->scenario)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 2;
                gEnemySets[o->set].hiddenStep = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 1);
            }
        }
        break;
    }
}

/* Hides the actor until its room's owner is this player and its record is active, then sends the actor to action
   5, substate 3.
   File 1 only. */
void variant_f_hide(Thing *o) {
    o->moveFlags |= 1;
    o->noFloor = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(o->scenario)) {
            if (gEnemySets[o->set].released != 0) {
                o->unkC2B = 4;
                gEnemySets[o->set].hiddenStep = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
                set_variant_f_action_state_and_initialize_counters_candidate(o, 5, 3);
            }
        }
        break;
    }
}

/* While the actor is in an early substate, looks for the nearest pickup and, when one is found, sends the actor to
   fetch it.
   File 1 only. */
void enter_variant_f_resource_seek(Thing *o) {
    u8 found;

    if (o->act[1] < 7) {
        found = ItemObj_FindNearestPickup(o->pos, (f32 *)o->unkC44);
        if (found != 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(o, 1, 7);
            o->act[3] = found;
        }
    }
}
