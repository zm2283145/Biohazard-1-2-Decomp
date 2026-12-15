/* FILE 1 ONLY | game > game flow > game_flow_f1.c */
/* Game flow. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "ver.h"

void Char_SaveStart(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 n);

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(Npc *n);
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(Npc *n);
void finish_actor_6d6de0_scenario_sequence(Npc *n);
void actor_6ed9c0_command_four_noop(Npc *n);
void actor_6ed9c0_primary_transition_adapter(Npc *n);
void actor_6ed9c0_restore_saved_transform(Npc *n);
void actor_6ed9c0_route_endpoint_transition(Npc *n);
void actor_6ed9c0_transition_work10a4_adapter(Npc *n);
void enter_actor_6ed9c0_command_two(Npc *n);
void initialize_actor_6ed9c0_record_flags(Npc *n);
void tick_actor_6ed9c0_scenario_work(Npc *n);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
s32 flush_queued_actor_control_publication_candidate(Npc *n);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
s32 actor_command_post_update_original_noop(Npc *n);
void tick_actor_scenario_1c_repeated_numeric(Thing *t);

typedef struct {
    u8 pad[0xBA0];
    s32 bits;        /* 0xBA0 */
    u8 padBA4[0xBB4 - 0xBA4];
    u16 unkBB4;
    u8 padBB6[0xFB7 - 0xBB6];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;     /* 0xFD4 */
    u8 padFD6[0x1155 - 0xFD6];
    s8 flag1155;
} ScenarioView;
extern s32 D_0048AD94[];

/* Puts the actor in action 1, substate 0x12, saves its start state and publishes the change. */
void enter_primary_one_secondary12_save(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x12;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

/* Puts the actor in action 3, substate 0x13, saves its start state and publishes the change. */
void enter_primary_three_secondary13_save(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0x13;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 3);
}

/* Returns 0. */
s32 func_0068F680(void) {
    return 0;
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void start_actor_6d6de0_related_record_retry(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6d6de0_saved_transform_restore(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6d6de0_route_transfer_adapter(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6d6de0_command_transition_poll(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6d6de0_related_record_retry(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6d6de0_primary_four_original_noop(Npc *n) {
}

/* Runs the scenario 0x16 sequence step selected by the actor's phase (0x1150); other scenarios just restart the held
   state. */
void dispatch_actor_6d6de0_scenario16(Npc *n) {

    if (n->unk1E2 == 0x16) {
        switch (n->unk1150) {
        case 0:
            tick_actor_6d6de0_scenario16_wait_for_flag_candidate(n);
            break;
        case 1:
            tick_actor_6d6de0_approach_fixed_scenario_position_candidate(n);
            break;
        case 2:
            finish_actor_6d6de0_scenario_sequence(n);
            break;
        case 3:
            if (!(n->unkBA0 & 0x80000)) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
                n->visible = 1;
            }
            break;
        }
    } else if (!(n->unkBA0 & 0x80000)) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_actor_6ed9c0_numeric_command_then_shared_updates_candidate(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_6ed9c0_record_flags(n);
        break;
    case 1:
        enter_actor_6ed9c0_command_two(n);
        break;
    case 2:
        tick_actor_6ed9c0_scenario_work(n);
        break;
    case 3:
        actor_6ed9c0_primary_transition_adapter(n);
        break;
    case 5:
        actor_6ed9c0_restore_saved_transform(n);
        break;
    case 6:
        actor_6ed9c0_route_endpoint_transition(n);
        break;
    case 7:
        actor_6ed9c0_transition_work10a4_adapter(n);
        break;
    case 4:
        actor_6ed9c0_command_four_noop(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_actor_6ed9c0_command_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void actor_6ed9c0_restore_saved_transform(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void actor_6ed9c0_route_endpoint_transition(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void actor_6ed9c0_primary_transition_adapter(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void actor_6ed9c0_transition_work10a4_adapter(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void actor_6ed9c0_command_four_noop(Npc *n) {
}

/* Runs the auxiliary sequence of the actor, only in scenario 0x1C. */
void tick_actor_6ed9c0_auxiliary_sequence(Thing *t) {
    switch (*(u16 *)0x3065AA) {
    case 0x1C:
        tick_actor_scenario_1c_repeated_numeric(t);
        break;
    }
}

/* Keeps an NPC at request 0x64D (way 8), asking again each time it ends, and moves to the next phase once global flag
   0x80 is set. */
void tick_actor_scenario_1c_repeated_numeric(Thing *t) {
    ScenarioView *v = (ScenarioView *)t;
    u8 phase = v->phase;
    switch (phase) {
    case 0:
        v->request = 0x64D;
        v->flag1155 = 1;
        v->fcc = 1;
        v->mode = 0xFF;
        if (!(v->bits & 0x80000)) {
            if (v->mode != 8) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->sub = 0;
            }
            v->mode = 8;
            t->visible = 1;
        }
        v->phase++;
        break;
    case 1:
        if (D_0048AD94[0] & 0x80) {
            v->phase = phase + 1;
        }
        if (v->fcc == 0) {
            v->request = 0x64D;
            v->flag1155 = 1;
            v->fcc = 1;
            v->mode = 0xFF;
            if (!(v->bits & 0x80000)) {
                if (v->mode != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->sub = 0;
                }
                v->mode = 8;
                t->visible = 1;
            }
        }
        break;
    case 2:
        break;
    }
}
