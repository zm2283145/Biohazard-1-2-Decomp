/* FILE 1 ONLY | game > other characters > command steps > command_steps_f1.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "job.h"
#include "ver.h"
#include "npc_script_f1.h"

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

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->unkFCF) {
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

/* Clears the NPC's way and step bytes, puts it in action 0 and state 1 and, unless flag 0x80000 is set, shows it. */
void initialize_room_route_reset(Npc *n) {
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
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
}

/* Sets the NPC's command state to 2 and shows it. */
void set_command_state_two(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692210(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692220(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692230(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692240(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692250(Npc *n) {
}

/* Moves a demo room script to its next phase and clears its sub-phase state. */
void advance_demo_room_script_phase(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}

/* Starts mode 6 and a notification, then waits for a sound bank and moves the demo script on. */
void start_motion_six_then_wait_fcc(Npc *n) {

    switch (n->unkFD0[2]) {
    case 0:
        if (!(n->unkBA0 & 0x80000)) {
            if (n->unkFB7 != 6) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 6;
            n->visible = 1;
        }
        n->unkFD0[2]++;
        n->unkFCC = 1;
        n->visible = 1;
        publish_selected_notification_ID_duration_and_active_record_candidate(7, 0xFFFF);
    case 1:
        if (FIELD(n, s8, 0xFCC) == 0 && query_sound_bank_request_state(0xC) >= 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_demo_room_script_phase(n);
        }
        break;
    }
}

/* Starts an NPC motion way unless held (bit 19 of status), resetting action steps on change. */
#define DEMO_SET_WAY(n, w)                  \
    if (!((n)->status & 0x80000)) {         \
        if ((n)->way != (w)) {              \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;            \
        }                                   \
        (n)->way = (w);                     \
        (n)->visible = 1;                   \
    }

/* Plays room 8 demo phase 2 gestures, timed SPK speech lines and notices, then advances the demo phase. */
void Npc_StepRoom8DemoTalk(Npc *n) {
    s32 life;

    switch (n->scriptStep[2]) {
    case 0:
        n->scriptRequest = 0x64A;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        n->demoTimer = 0;
        n->demoStep = 0;
        n->demoCount = 0;
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        if (n->scriptKind == 0) {
            n->demoCount++;
            if (n->demoCount > 2) {
                n->scriptStep[2] = 2;
            } else {
                n->rot[1] = 0x271C;
                n->scriptRequest = 0x64C;
                n->demoQueued = 1;
                n->scriptKind = 1;
                n->way = 0xFF;
                DEMO_SET_WAY(n, 8);
            }
        }
        break;
    case 2:
        n->scriptStep[2]++;
        n->scriptRequest = 0x64B;
        n->demoQueued = 1;
        n->scriptKind = 1;
        n->way = 0xFF;
        DEMO_SET_WAY(n, 8);
        break;
    case 3:
        if (n->scriptKind == 0) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_demo_room_script_phase(n);
            return;
        }
        break;
    }
    if (n->scriptStep[3] == 0) {
        if (n->demoTimer == gRoom8DemoLineFrames[n->demoStep]) {
            if (n->demoTimer == 0x12) {
                request_sound_default_params(0xC, 0, 0);
                life = 0xCD;
            } else if (n->demoTimer == 0xE2) {
                life = 0xB3;
            } else {
                life = 0x59;
            }
            if (gRoom8DemoSpkIds[n->demoStep] >= 0) {
                request_mode0_spk_text_with_explicit_lifetime_priority_one(gRoom8DemoSpkIds[n->demoStep], (s16)life);
            }
            publish_selected_notification_ID_duration_and_active_record_candidate(gRoom8DemoNoticeIds[n->demoStep],
                0xFFFF);
            n->demoStep++;
            if (n->demoStep > 5) {
                n->scriptStep[3] = 1;
            }
        }
        n->demoTimer++;
    }
}

/* Turns and walks the room 8 demo NPC out, sets event flag 3, and saves its record in room 11. */
void Npc_StepRoom8DemoExit(Npc *n) {
    Vec3 exitPos = gRoom8DemoExitPos;
    SavedRec *rec = &D_003614F0[n->slot];

    switch (n->scriptStep[2]) {
    case 0:
        n->rot[1] += 0x58E4;
        DEMO_SET_WAY(n, 3);
        n->scriptStep[2]++;
        n->scriptKind = 1;
        n->walkHeading = 0x8000;
        clear_current_notification_and_refresh_camera_view_dispatch_candidate();
        EvFlag_Set(3);
        /* fall through */
    case 1:
        if (!(D_00476DD0[D_0048BF7D[0]].status & 0x10000)) {
            if (n->scriptKind == 0) {
                n->scriptStep[2]++;
                n->visible = 0;
            }
            break;
        }
        /* fall through */
    case 2:
        *(Vec3 *)n->pos = exitPos;
        n->scriptStep[2]++;
        rec->pos = *(Vec3 *)n->pos;
        rec->yaw = n->rot[1];
        rec->room = 11;
        rec->phase = 0;
        n->demoTimer = 60;
        break;
    case 3:
        if (--n->demoTimer < 0) {
            n->scriptStep[2]++;
        }
        break;
    case 4:
        break;
    }
}

/* Walks the room 11 NPC back and forth across three patrol points, pausing 90 frames at flagged stops. */
void Npc_StepRoom11Patrol(Npc *n) {
    switch (n->scriptStep[2]) {
    case 0:
        n->demoTimer = 0;
        DEMO_SET_WAY(n, 0);
        n->scriptStep[2]++;
        /* fall through */
    case 1:
        n->scriptGoal[0] = gRoom11PatrolPoints[n->demoTimer][0];
        n->scriptGoal[1] = gRoom11PatrolPoints[n->demoTimer][1];
        n->scriptGoal[2] = gRoom11PatrolPoints[n->demoTimer][2];
        n->scriptStep[2]++;
        break;
    case 2:
        Npc_WalkTo(n, n->scriptGoal);
        DEMO_SET_WAY(n, 1);
        if (30.0f > Char_GetDistance((Character *)n, n->scriptGoal)) {
            if (gRoom11PatrolStops[n->demoTimer] != 0) {
                n->demoStep = 90;
                n->scriptStep[2]++;
                n->walkHeading = gRoom11PatrolHeadings[n->demoTimer];
                n->scriptKind = 1;
                DEMO_SET_WAY(n, 0xD);
            } else {
                if (n->demoCount == 0) {
                    n->demoTimer++;
                    if (n->demoTimer > 2) {
                        n->demoCount ^= 1;
                    }
                } else {
                    n->demoTimer--;
                    if (n->demoTimer < 0) {
                        n->demoCount ^= 1;
                    }
                }
                n->scriptStep[2] = 1;
            }
        }
        break;
    case 3:
        if (n->scriptKind == 0) {
            n->scriptStep[2]++;
            DEMO_SET_WAY(n, 0);
        }
        break;
    case 4:
        if (--n->demoStep < 0) {
            if (n->demoCount == 0) {
                n->demoTimer++;
                if (n->demoTimer > 2) {
                    n->demoTimer = 2;
                    n->demoCount ^= 1;
                }
            } else {
                n->demoTimer--;
                if (n->demoTimer < 0) {
                    n->demoTimer = 0;
                    n->demoCount ^= 1;
                }
            }
            n->scriptStep[2] = 1;
        }
        break;
    }
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Npc *n) {
    switch (n->unkFCF) {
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

/* Sets the NPC's command state to 2, shows it and runs its related record retry sequence. */
void enter_related_command_two_enable(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments. */
void func_00692ED0(Npc *n) {
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

/* Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments. */
void func_00692EE0(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

/* Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments. */
void func_00692EF0(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

/* Runs the NPC's related record retry sequence. */
void func_00692F00(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

/* (empty) */
void func_00692F10(Npc *n) {
}

/* For a few scenarios, starts the actor's command phase. */
void admit_actor_6c_command_sequence(Npc *n) {
    switch (*(u16 *)0x3065AA) {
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
        if (n->unkBB4 == 0x84 || n->unkBB4 == 0x26) {
            initialize_actor_6c_command_phase(n);
        }
        break;
    }
}
