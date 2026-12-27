/* FILE 1 ONLY | game > other characters > commands > commands_f1.c */
/* Command states of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "options.h"

/* A label the code reads by its absolute address. */
extern u8 D_0048AD94[];

void classify_command_admission_or_tick_room(Npc *n);
void classify_command_admission_or_tick(Npc *n);
void enter_room_route_command_two_enable(Npc *n);
void enter_scenario29_command_two_enable(Npc *n);
void func_0068FD00(Npc *n);
void func_0068FD10(Npc *n);
void func_0068FD20(Npc *n);
void func_0068FD30(Npc *n);
void func_0068FD40(Npc *n);
void func_00690800(Npc *n);
void func_00690810(Npc *n);
void func_00690820(Npc *n);
void func_00690830(Npc *n);
void func_00690840(Npc *n);
void initialize_room_route_command_state_one(Npc *n);
void initialize_room_route_command_reset(Npc *n);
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
void idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(Npc *n);
void approach_fixed_exit_then_deactivate(Npc *n);
void place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(Npc *n);
void wait_global400_then_advance(Npc *n);
void Npc_StepRoom2Route(Npc *n);

void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Npc *n);
void save_actor_6d6de0_transform(void);

void initialize_idle_and_immediately_advance_scenario29_phase_candidate(Thing *t);
void approach_scenario29_fixed_position(Thing *t);
void rotate_then_relocate_actor(Thing *t);

typedef struct {
    u8 pad0[CHR(0xBA0)];
    u32 flags;
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 held;
    s8 heldB;
    u8 padFB9[0xFCC - 0xFB9];
    s8 fcc;
    u8 padFCD[0xFD1 - 0xFCD];
    u8 step;
    u8 padFD2[0xFD4 - 0xFD2];
    s16 motion;
    u8 padFD6[0x1150 - 0xFD6];
    s32 phase;
    u8 pad1154;
    s8 unk1155;
} ScenarioView;
void dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(Thing *t);

/* Runs the handler for the NPC's current command state, then its common updates.
   File 1 only. */
void dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_room_route_command_state_one(n);
        break;
    case 1:
        enter_room_route_command_two_enable(n);
        break;
    case 2:
        classify_command_admission_or_tick_room(n);
        break;
    case 3:
        func_0068FD20(n);
        break;
    case 5:
        func_0068FD00(n);
        break;
    case 6:
        func_0068FD10(n);
        break;
    case 7:
        func_0068FD30(n);
        break;
    case 4:
        func_0068FD40(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
void initialize_room_route_command_state_one(Npc *n) {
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

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence.
   File 1 only. */
void enter_room_route_command_two_enable(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments.
   File 1 only. */
void func_0068FD00(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments.
   File 1 only. */
void func_0068FD10(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments.
   File 1 only. */
void func_0068FD20(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence.
   File 1 only. */
void func_0068FD30(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* (empty)
   File 1 only. */
void func_0068FD40(Npc *n) {
}

/* Runs the room 1 or room 2 script routine selected by the actor's id (0x1E2) and phase (0x1150).
   File 1 only. */
void dispatch_room_one_two_script(Npc *n) {

    if (n->room == 1) {
        switch (n->phase) {
        case 0:
            idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(n);
            break;
        case 1:
            approach_fixed_exit_then_deactivate(n);
            break;
        case 2:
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
            break;
        }
    } else if (n->room == 2) {
        switch (n->phase) {
        case 0:
            place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(n);
            break;
        case 1:
            wait_global400_then_advance(n);
            break;
        case 2:
            Npc_StepRoom2Route(n);
            break;
        }
    }
}

/* Waits for a global flag and then moves the room script on; resets the actor while its flag is clear.
   File 1 only. */
void wait_global400_then_advance(Npc *n) {
    if (*(s32 *)D_0048AD94 & 0x400) {
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(n);
        /* match: called without its actor, which the call before leaves in a0; passing it adds two instructions */
        save_actor_6d6de0_transform();
        return;
    }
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

/* Runs the handler for the NPC's current command state, then its common updates.
   File 1 only. */
void dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_room_route_command_reset(n);
        break;
    case 1:
        enter_scenario29_command_two_enable(n);
        break;
    case 2:
        classify_command_admission_or_tick(n);
        break;
    case 3:
        func_00690820(n);
        break;
    case 5:
        func_00690800(n);
        break;
    case 6:
        func_00690810(n);
        break;
    case 7:
        func_00690830(n);
        break;
    case 4:
        func_00690840(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it.
   File 1 only. */
void initialize_room_route_command_reset(Npc *n) {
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

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence.
   File 1 only. */
void enter_scenario29_command_two_enable(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments.
   File 1 only. */
void func_00690800(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments.
   File 1 only. */
void func_00690810(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments.
   File 1 only. */
void func_00690820(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence.
   File 1 only. */
void func_00690830(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + CHR(0x10A4)));
}

/* (empty)
   File 1 only. */
void func_00690840(Npc *n) {
}

/* Runs the NPC's room script when the scenario is 0x29.
   File 1 only. */
void tick_room_script_only_when_scenario_3243da_equals29(Thing *t) {
    switch (gOptions.scenario) {
    case 0x29:
        dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(t);
        break;
    }
}

/* Scenario 0x29: in room 0x50 runs the handler for the NPC's script phase (0x1150); in room 0x4C keeps it at request
   0x64D (way 8), asking again each time it ends.
   File 1 only. */
void dispatch_scenario29_room50_phases_or_room4c_fcc_motion_eight_candidate(Thing *t) {
    ScenarioView *v = (ScenarioView *)t;

    if (t->scenario == 0x50) {
        switch (v->phase) {
        case 0:
            initialize_idle_and_immediately_advance_scenario29_phase_candidate(t);
            break;
        case 1:
            approach_scenario29_fixed_position(t);
            break;
        case 2:
            rotate_then_relocate_actor(t);
            break;
        }
    } else if (t->scenario == 0x4C) {
        switch (v->phase) {
        case 0:
            v->motion = 0x64D;
            v->unk1155 = 1;
            v->fcc = 1;
            v->held = 0xFF;
            if (!(v->flags & 0x80000)) {
                if (v->held != 8) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    v->heldB = 0;
                }
                v->held = 8;
                t->visible = 1;
            }
            v->step++;
            break;
        case 1:
            if (v->fcc == 0) {
                v->motion = 0x64D;
                v->unk1155 = 1;
                v->fcc = 1;
                v->held = 0xFF;
                if (!(v->flags & 0x80000)) {
                    if (v->held != 8) {
                        t->act[0] = 0;
                        t->act[1] = 0;
                        t->act[2] = 0;
                        t->act[3] = 0;
                        v->heldB = 0;
                    }
                    v->held = 8;
                    t->visible = 1;
                }
            }
            break;
        case 2:
            break;
        }
    }
}
