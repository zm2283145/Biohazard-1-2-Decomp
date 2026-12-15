/* FILE 2 ONLY | game > game flow > game_flow_7_f2.c */
/* Game flow. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "options.h"
#include "thing.h"

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);
void initialize_actor_6d6de0_command_fields(Npc *n);
void func_006B4540(Npc *n);
void func_006B45B0(Npc *n);
void func_006B4580(Npc *n);
void func_006B4560(Npc *n);
void func_006B4570(Npc *n);
void func_006B4590(Npc *n);
void func_006B45A0(Npc *n);
void initialize_actor_6ed9c0_record_flags(Npc *n);
void func_006CA670(Npc *n);
void func_006CA6E0(Npc *n);
void func_006CA6B0(Npc *n);
void func_006CA690(Npc *n);
void func_006CA6A0(Npc *n);
void func_006CA6C0(Npc *n);
void func_006CA6D0(Npc *n);
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(ActorF2 *a);
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(ActorF2 *a);
void finish_actor_6d6de0_scenario_sequence(ActorF2 *a);

void func_006CA7A0(Thing *t);

/* Puts the actor in action 1, step 0x12, saves its start position and sends its state to the other players. */
void func_006A3EF0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Puts the actor in action 3, step 0x13, saves its start position and sends its state to the other players. */
void func_006A3F40(ActorF2 *a) {
    a->act[0] = 3;
    a->act[1] = 0x13;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    serialize_actor_state_message_candidate(a, 3);
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it. */
void func_006B43B0(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_6d6de0_command_fields(n);
        break;
    case 1:
        func_006B4540(n);
        break;
    case 2:
        func_006B45B0(n);
        break;
    case 3:
        func_006B4580(n);
        break;
    case 5:
        func_006B4560(n);
        break;
    case 6:
        func_006B4570(n);
        break;
    case 7:
        func_006B4590(n);
        break;
    case 4:
        func_006B45A0(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Runs room variant 0x16's sequence step, chosen by the count at 0x1168; elsewhere the actor just enters state 0. */
void dispatch_actor_6d6de0_scenario16(ActorF2 *a) {
    if (a->unk1E2 == 0x16) {
        switch (a->unk1168) {
        case 0:
            tick_actor_6d6de0_scenario16_wait_for_flag_candidate(a);
            break;
        case 1:
            tick_actor_6d6de0_approach_fixed_scenario_position_candidate(a);
            break;
        case 2:
            finish_actor_6d6de0_scenario_sequence(a);
            break;
        case 3:
            ActorF2_EnterState(a, 0);
            break;
        }
    } else {
        ActorF2_EnterState(a, 0);
    }
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it. */
void func_006CA520(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_6ed9c0_record_flags(n);
        break;
    case 1:
        func_006CA670(n);
        break;
    case 2:
        func_006CA6E0(n);
        break;
    case 3:
        func_006CA6B0(n);
        break;
    case 5:
        func_006CA690(n);
        break;
    case 6:
        func_006CA6A0(n);
        break;
    case 7:
        func_006CA6C0(n);
        break;
    case 4:
        func_006CA6D0(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Runs func_006CA7A0 on the enemy in scene 0x1A only. */
void func_006CA760(Thing *t) {
    switch (D_00306590.scenario) {
    case 0x1A:
        func_006CA7A0(t);
        break;
    }
}
