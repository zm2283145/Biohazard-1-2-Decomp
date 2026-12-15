/* FILE 1 ONLY | game > game flow > game_flow_5_f1.c */
/* Game flow. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "options.h"
#include "item.h"
#include "game.h"

void initialize_actor_6d6de0_command_fields(Npc *n);
void start_actor_6d6de0_related_record_retry(Npc *n);
void tick_actor_6d6de0_normal(Npc *n);
void actor_6d6de0_command_transition_poll(Npc *n);
void actor_6d6de0_saved_transform_restore(Npc *n);
void actor_6d6de0_route_transfer_adapter(Npc *n);
void actor_6d6de0_related_record_retry(Npc *n);
void actor_6d6de0_primary_four_original_noop(Npc *n);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);

s32 Npc_GetLifeState(Npc *n);
void dispatch_actor_6d6de0_scenario16(Npc *n);
void tick_actor_6ed9c0_auxiliary_sequence(Npc *n);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, u8 *c);
s32 publish_zero_actor_transition_payload_candidate(u8 id);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} ScenView;
extern s32 D_0048AD9C[];
void advance_actor_6d6de0_scenario_sequence_clear_substates(Thing *t, s32 flags);

/* Runs the actor's command step selected by byte 0xFCF (0 to 7), then the resource and pose helpers, the queued
   control publication and the transition message scheduler. */
void update_actor_6d6de0_primary_command_dispatch_candidate(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_6d6de0_command_fields(n);
        break;
    case 1:
        start_actor_6d6de0_related_record_retry(n);
        break;
    case 2:
        tick_actor_6d6de0_normal(n);
        break;
    case 3:
        actor_6d6de0_command_transition_poll(n);
        break;
    case 5:
        actor_6d6de0_saved_transform_restore(n);
        break;
    case 6:
        actor_6d6de0_route_transfer_adapter(n);
        break;
    case 7:
        actor_6d6de0_related_record_retry(n);
        break;
    case 4:
        actor_6d6de0_primary_four_original_noop(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Runs the NPC's scenario sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void tick_actor_6d6de0_normal(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        dispatch_actor_6d6de0_scenario16(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 25
   of D_0048AD9C and advance the scenario sequence. */
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;
    s32 flags;

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        flags = D_0048AD9C[0];
        if (flags & 0x02000000) {
            advance_actor_6d6de0_scenario_sequence_clear_substates(t, flags);
        }
        return;
    }
}

/* Runs the NPC's auxiliary sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and
   sends the change. */
void tick_actor_6ed9c0_scenario_work(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        tick_actor_6ed9c0_auxiliary_sequence(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}
