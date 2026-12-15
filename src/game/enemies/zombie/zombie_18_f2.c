/* FILE 2 ONLY | game > enemies > zombie > zombie_18_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "ver.h"
#include "enemy.h"
#include "vu0.h"

void func_00678E60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
extern f32 D_249310;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
void f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);

extern EnemySet D_0071A030[];
extern void (*D_00726B80[])(ActorF2 *);
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorF2 *a, void *b, s32 c, s16 d);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 state,
                                                                                                  s32 x);
/* match: no prototype, func_0067BB30 passes a flag word as the third argument. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);

/* Clears byte 0xD40 and the nine halfwords from 0xD46 to 0xD57. */
/* match: opt_propagation off; with it on, the stores use $zero instead of the masked u8. */
#pragma push
#pragma opt_propagation off
void func_005E9C10(Thing *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD40) = z;
    FIELD(t, s16, 0xD4A) = z;
    FIELD(t, s16, 0xD48) = z;
    FIELD(t, s16, 0xD46) = z;
    FIELD(t, s16, 0xD56) = z;
    FIELD(t, s16, 0xD54) = z;
    FIELD(t, s16, 0xD52) = z;
    FIELD(t, s16, 0xD50) = z;
    FIELD(t, s16, 0xD4E) = z;
    FIELD(t, s16, 0xD4C) = z;
}
#pragma pop

/* Slows the actor's motion by D_249310 a frame down to normal speed; when the timer at 0xE has counted enough passes of
   it, saves the state and starts the next action. */
void func_00676100(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, a->unkC5C) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
    }
}

/* Counts two timers down. The end of the second picks the next action; until then, each pass of the motion after the
   first has ended lets f2_func_00687AD0 look for a target. */
void func_00676230(ActorF2 *a) {
    s16 left;

    left = a->unkC - 1;
    a->unkC = left;
    if (left <= 0) {
        a->unkC = 0;
    }
    left = a->unkE - 1;
    a->unkE = left;
    if (left < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->unkC <= 0) {
        f2_func_00687AD0(a);
    }
}

/* The same as func_006CB3E0 for another enemy kind, which enters state 2 step 7 instead of running the handler. */
void func_0067B5E0(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->unk546 = 0x2C;
    a->unkCB0 |= 0x2000;
    a->unkC9E = 1;
    if (target->unk54B != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 7);
        a->unkCB0 &= ~0x2000;
    } else {
        D_00726B80[a->act[2]](a);
    }
}

/* Plays the motion out, then answers the target with 2 (byte 0xB36), enters state 5 step 0x11, sets byte 0xC48 to match
   and sends the action record. */
void func_0067BB30(ActorF2 *a) {
    ActorF2 *target;
    u32 flags;

    target = a->target;
    a->unkC9E = 0;
    a->unk32 = 0xFF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        target->unkB36 = 2;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 5, 0x11);
        flags = a->unkCB0;
        a->unkCB0 = flags & ~0x2000;
        a->unkC48 = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, flags);
    }
}

/* Plays the motion and picks the next step by the state of the door at 0xAD0: 3 for states 1 and 6, 6 for states 2 to
   4. */
void func_00683340(ActorF2 *a) {
    a->unk546 = 5;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->unkAD0)) {
    case 1:
    case 6:
        a->act[2] = 3;
        break;
    case 2:
    case 3:
    case 4:
        a->act[2] = 6;
        break;
    case 0:
    case 5:
    default:
        break;
    }
}

/* Moves the enemy to its next step, starts motion 0 and sets unkC37. */
void func_00683480(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Takes the first route point of a node for the actor, advances its set's route, stores the arrival with a random one
   of eight offsets and enters state 7 step 2. */
void func_00687650(ActorF2 *a, s8 node, void *rec) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[a->unkBB0]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[a->unkBB0], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, node, (s8)((ActorAltF2 *)a)->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, rec, 0x23,
                                                                                (s16)(random_number(1) & 7));
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 7, 2);
}

/* Clears byte 0xD04 and the nine halfwords from 0xCF2 to 0xD03. */
/* match: opt_propagation off; with it on, the stores use $zero instead of the masked u8. */
#pragma push
#pragma opt_propagation off
void func_00688410(Thing *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD04) = z;
    FIELD(t, s16, 0xCF6) = z;
    FIELD(t, s16, 0xCF4) = z;
    FIELD(t, s16, 0xCF2) = z;
    FIELD(t, s16, 0xD02) = z;
    FIELD(t, s16, 0xD00) = z;
    FIELD(t, s16, 0xCFE) = z;
    FIELD(t, s16, 0xCFC) = z;
    FIELD(t, s16, 0xCFA) = z;
    FIELD(t, s16, 0xCF8) = z;
}
#pragma pop
