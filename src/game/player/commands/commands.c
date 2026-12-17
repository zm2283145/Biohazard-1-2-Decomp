/* BOTH GAMES | game > player > commands > commands.c */
/* Starting, refusing and cancelling a character's actions. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "vu0.h"
#include "shot.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"

void Char_SaveStart(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 Npc_GetLifeState(void *n);
void tick_actor_related_record_retry_sequence_candidate(void *n, void *b);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);
s32 is_session_submode_1_or_2(void);
s32 test_registry_entity_owned_by_current_local_actor(s32 kind, u8 slot);
void request_actor_surface_sound(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

typedef struct {
    s16 v[4];
} Rot4;
void activate_actor_animation_track_banks(Thing *t);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
extern u8 D_0030659C[];

s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 dir);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the
   others. */
void route_actor_command_transition_result_or_retry_related_record_candidate(Npc *o) {
    s32 r = Npc_GetLifeState(o);

    if (r == 0) {
        if (!(o->unkBA0 & 0x80000)) {
            if (o->unkFB7 != 0) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->unkFB8[0] = 0;
            }
            o->unkFB7 = 0;
            o->visible = 1;
        }
        tick_actor_related_record_retry_sequence_candidate(o, (u8 *)o + 0x10A4);
        return;
    }
    if (r == 1) {
        o->unkFCF = 3;
    } else {
        o->unkFCF = 4;
        o->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(o->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 0);
}

/* Waits for an NPC's life to settle: alive, it is shown again and goes to state 2 with its way dropped; dead, it goes
   to state 4. Online, the player who owns the NPC tells the others. */
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *o) {
    s32 r;

    /* match: integer-address read of the step byte, so the later accesses don't share its address register */
    switch (*(s8 *)((s32)o + VER(0x1140, 0x1158))) {
    case 0:
        if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
        }
        FIELD(o, s8, VER(0x1140, 0x1158)) += 1;
        break;
    case 1:
        r = Npc_GetLifeState(o);
        if (r == 0) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->unkFCF = 2;
            if (!(o->unkBA0 & VER(0x80000, 0x8000000))) {
                if (o->unkFB7 != 0) {
                    o->act[0] = 0;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->unkFB8[0] = 0;
                }
                o->unkFB7 = 0;
                o->visible = 1;
            }
            if (is_session_submode_1_or_2() == 1 && test_registry_entity_owned_by_current_local_actor(1, o->slot)) {
                pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 1);
            }
        } else if (r == 2) {
            FIELD(o, u8, VER(0x1140, 0x1158)) = 0;
            o->unkFCF = 4;
            publish_zero_actor_transition_payload_candidate(o->slot);
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(o, 6);
        }
        break;
    }
}

/* Starts action 1 at step sel, or at 0x71 or 0x72 for pending interaction 0xD or 0xE, and tells the others. */
void set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate(DrawObjFull *o, u8 sel) {
    switch (o->unkAD5) {
    case 0xD:
        sel = 0x71;
        break;
    case 0xE:
        sel = 0x72;
        break;
    }
    o->act[0] = 1;
    o->act[1] = sel;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise,
   and saves its start state. */
void set_actor_secondary8c_or8d(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->act[0] = 1;
        o->act[1] = 0x8C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0x8D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion
   0x2050. */
void initialize_actor_zero_health_flags(DrawObjFull *o) {
    o->unkBA0 &= ~VER(0xA8, 0x68);
    o->unkBA0 |= VER(0x18, 8);
    o->unkB9C = 3;
    o->unkB9B = 3;
    o->unk544 = 0;
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
    activate_actor_animation_track_banks((Thing *)o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Puts the actor back at its saved position and facing, clears its tilt and its motion vector. */
void restore_actor_saved_transform(Thing *t) {
    *(Vec3 *)t->pos = *(Vec3 *)((u8 *)t + 0xABC);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->rot[0] = 0;
    t->rot[1] = FIELD(t, s32, 0xAC8);
    t->rot[2] = 0;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x548, 0x544)) = FIELD(t, s16, VER(0x548, 0x544)) & -2;
    FIELD(t, s32, VER(0xB90, 0xBA8)) = 0;
    t->unk4E4[0] = 0.0f;
    t->unk4E4[1] = 0.0f;
    t->unk4E4[2] = 0.0f;
}

/* Puts the actor in action 1, substate 0, saves its start state and publishes the change. */
void set_actor_action_one_secondary_0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Puts the actor in action 1, substate 0, sets two flags and sends its state to the other players. */
void set_actor_action_one_snapshot(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkBA0 |= 0x200000;
    o->unkBD0 = 1;
    serialize_actor_state_message_candidate(o, 1);
}

/* Returns 0. */
s32 func_005F5520(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5530(void) {
    return 0;
}

/* Byte 0xD10 is 5, with a footstep, in a frame where a button is pressed, else 1; button 0x20 starts action 1, step
   0x6E. Returns 1 when it did. */
s32 route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate(DrawObjFull *o) {
    if (o->ctrl.pressed != 0) {
        o->unkD10[0] = 5;
        request_actor_surface_sound(o, 0);
    } else {
        o->unkD10[0] = 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0. */
s32 func_005F55C0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55D0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55E0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F55F0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5600(void) {
    return 0;
}

/* Nothing for our player while D_0048BF7E names it. Obstacles, the action button, zones; down starts step 0xDE;
   walking, turning. */
s32 preempt_actor_category_zero_control(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0xDE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones, walking, pressing left or right; letting go of both starts step 0x74. */
s32 preempt_actor_control_chain(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, the action button, zones, turning); then, with up let go, a turning step or action 1,
   step 0x74. Returns 1 when an action started. */
s32 preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Obstacles, the action button, zones; letting go of up starts a turning step or step 0x74; turning; with up held
   step 0x77 goes on at sub-step 1. */
s32 preempt_actor_control_chain_or_select(DrawObjFull *o) {
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones, turning); then, with down let go, action 1, step 0x74. Returns 1 when an
   action started. */
s32 preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* A player's checks (obstacle, zones); then, with down let go, action 1, step 0x74; after the check for turning,
   with down held, step 0x7A at sub-step 1. Returns 1 when an action started. */
s32 preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0x7A;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Returns 0. */
s32 func_005F5CF0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5D00(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5D10(void) {
    return 0;
}

/* On the first step sets the actor's metric to 10 and its timer to 30 frames (15 while D_0030659C is set); 0.
   match: a one-case switch gives the original's branch over the return */
s32 seed_actor_cdd_and_edge_timer(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 10;
        FIELD(o, s16, 0x12) = D_0030659C[0] ? 0xF : 0x1E;
        break;
    }
    return 0;
}

/* Returns 0. */
s32 func_005F5D60(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F5FE0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F6040(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60A0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60B0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F60C0(void) {
    return 0;
}

/* Returns 0. */
s32 func_005F61B0(void) {
    return 0;
}

#ifndef VERSION_F2
/* Ticks the 0xCDD struggle counter for motion set 0x304 and routes edge buttons 8 or 4 to action 0x82 or 0x83. */
s32 Char_StepCddEdgeAction(DrawObjFull *actor) {
    CddActorView *o = (CddActorView *)actor;
    u8 prev;

    if (actor_primary_transition_disabled_zero_stub_f680(actor) != 0) {
        return 1;
    }
    if (lookup_actor_current_descriptor_motion_variant_entry_candidate(actor, 0x304) != 0) {
        if (o->lockDir != 0) {
            o->edgeBtns &= ~0xF;
            o->heldBtns &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->motionKind != 0x31) {
                o->cdd = 10;
                o->timer = D_00306590.unkC ? 15 : 30;
            }
            break;
        case 1:
        case 2:
            prev = o->cdd;
            if (o->timer-- <= 0) {
                o->timer = D_00306590.unkC ? 15 : 30;
                o->cdd = 10;
            }
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(actor) <= 0) {
                o->act[0] = 1;
                o->act[1] = 0xD6;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(actor);
            } else if (o->cdd != prev) {
                o->timer = D_00306590.unkC ? 15 : 30;
            }
            break;
        }
    }
    if (o->edgeBtns & 8) {
        o->act[0] = 1;
        o->act[1] = 0x82;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    if (o->edgeBtns & 4) {
        o->act[0] = 1;
        o->act[1] = 0x83;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        return 1;
    }
    return 0;
}
#endif
