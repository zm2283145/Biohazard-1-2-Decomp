/* FILE 1 ONLY | game > other characters > command steps > command_steps_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"

/* A label the code reads by its absolute address. */
extern u8 D_003065AA[];

void classify_command_admission_or_tick_room8(Npc *n);
void enter_related_command_two_enable(Npc *n);
void func_00692210(Npc *n);
void func_00692220(Npc *n);
void func_00692230(Npc *n);
void func_00692240(Npc *n);
void func_00692250(Npc *n);
void func_00692ED0(Npc *n);
void func_00692EE0(Npc *n);
void func_00692EF0(Npc *n);
void func_00692F00(Npc *n);
void func_00692F10(Npc *n);
void gate_actor_6c_command_adapter(Npc *n);
void initialize_command_state_one_without_activation_or_phase_reset_candidate(Npc *n);
void initialize_room_route_reset(Npc *n);
void set_command_state_two(Npc *n);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
s32 flush_queued_actor_control_publication_candidate(Npc *n);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
s32 actor_command_post_update_original_noop(Npc *n);

/* The NPC cycle record at 0x10A4 of an NPC (npcs.c). */
typedef struct NpcCycle NpcCycle;
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void advance_demo_room_script_phase(Npc *n);
s32 query_sound_bank_request_state(s32 id);

void initialize_actor_6c_command_phase(Npc *n);

/* Runs the handler for the NPC's current command state, then its common updates.
   File 1 only. */
void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_room_route_reset(n);
        break;
    case 1:
        set_command_state_two(n);
        break;
    case 2:
        classify_command_admission_or_tick_room8(n);
        break;
    case 3:
        func_00692230(n);
        break;
    case 5:
        func_00692210(n);
        break;
    case 6:
        func_00692220(n);
        break;
    case 7:
        func_00692240(n);
        break;
    case 4:
        func_00692250(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
void initialize_room_route_reset(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
    if (!(n->status & 0x80000)) {
        if (n->way != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 0;
        n->visible = 1;
    }
}

/* Sets the NPC's command state to 2 and shows it.
   File 1 only. */
void set_command_state_two(Npc *n) {
    n->state = 2;
    n->visible = 1;
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments.
   File 1 only. */
void func_00692210(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments.
   File 1 only. */
void func_00692220(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments.
   File 1 only. */
void func_00692230(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence.
   File 1 only. */
void func_00692240(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* (empty)
   File 1 only. */
void func_00692250(Npc *n) {
}

/* Moves a demo room script to its next phase and clears its sub-phase state.
   File 1 only. */
void advance_demo_room_script_phase(Npc *n) {
    n->scriptStep[0] = 0;
    n->phase++;
    n->scriptStep[2] = 0;
    n->scriptStep[3] = 0;
}

/* Starts mode 6 and a notification, then waits for a sound bank and moves the demo script on.
   File 1 only. */
void start_motion_six_then_wait_fcc(Npc *n) {

    switch (n->scriptStep[2]) {
    case 0:
        if (!(n->status & 0x80000)) {
            if (n->way != 6) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->wayStep[0] = 0;
            }
            n->way = 6;
            n->visible = 1;
        }
        n->scriptStep[2]++;
        FIELD(n, u8, CHR(0xFCC)) = 1;
        n->visible = 1;
        publish_selected_notification_ID_duration_and_active_record_candidate(7, 0xFFFF);
    case 1:
        if (FIELD(n, s8, CHR(0xFCC)) == 0 && query_sound_bank_request_state(0xC) >= 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_demo_room_script_phase(n);
        }
        break;
    }
}

/* Runs the handler for the NPC's current command state, then its common updates.
   File 1 only. */
void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_command_state_one_without_activation_or_phase_reset_candidate(n);
        break;
    case 1:
        enter_related_command_two_enable(n);
        break;
    case 2:
        gate_actor_6c_command_adapter(n);
        break;
    case 3:
        func_00692EF0(n);
        break;
    case 5:
        func_00692ED0(n);
        break;
    case 6:
        func_00692EE0(n);
        break;
    case 7:
        func_00692F00(n);
        break;
    case 4:
        func_00692F10(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence.
   File 1 only. */
void enter_related_command_two_enable(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments.
   File 1 only. */
void func_00692ED0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments.
   File 1 only. */
void func_00692EE0(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments.
   File 1 only. */
void func_00692EF0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence.
   File 1 only. */
void func_00692F00(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* (empty)
   File 1 only. */
void func_00692F10(Npc *n) {
}

/* For a few scenarios, starts the actor's command phase.
   File 1 only. */
void admit_actor_6c_command_sequence(Npc *n) {
    switch (*(u16 *)D_003065AA) {
    case 1:
        initialize_actor_6c_command_phase(n);
        break;
    case 2:
        initialize_actor_6c_command_phase(n);
        break;
    case 28:
        initialize_actor_6c_command_phase(n);
        break;
    case 35:
        if (n->npcModel == 0x84 || n->npcModel == 0x26) {
            initialize_actor_6c_command_phase(n);
        }
        break;
    }
}
