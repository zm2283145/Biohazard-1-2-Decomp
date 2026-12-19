/* FILE 2 ONLY | game > other characters > command steps > command_steps_f2.c */
/* Steps of the commands of computer-run characters. */

#include "common.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "thing.h"
#include "job.h"
#include "options.h"

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void initialize_command_state_one_without_activation_or_phase_reset_candidate(Npc *n);
void func_006A55F0(Npc *n);
void func_006A5660(Npc *n);
void func_006A5630(Npc *n);
void func_006A5610(Npc *n);
void func_006A5620(Npc *n);
void func_006A5640(Npc *n);
void func_006A5650(Npc *n);

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
s32 Npc_GetLifeState(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void admit_actor_6c_command_sequence(Npc *n);


void Npc_HoldCommandPhaseMove(Npc *n);

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_006A54C0(Npc *n) {
    switch (n->state) {
    case 0:
        initialize_command_state_one_without_activation_or_phase_reset_candidate(n);
        break;
    case 1:
        func_006A55F0(n);
        break;
    case 2:
        func_006A5660(n);
        break;
    case 3:
        func_006A5630(n);
        break;
    case 5:
        func_006A5610(n);
        break;
    case 6:
        func_006A5620(n);
        break;
    case 7:
        func_006A5640(n);
        break;
    case 4:
        func_006A5650(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Shows the actor, sets its state to 2 and steps its retry sequence.
   File 2 only. */
void func_006A55F0(Npc *n) {
    n->state = 2;
    n->visible = 1;
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Steps the actor's retry sequence.
   File 2 only. */
void func_006A5640(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent.
   File 2 only. */
void func_006A5660(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        admit_actor_6c_command_sequence(n);
        tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* For a few scenarios, starts the actor's command phase.
   File 2 only. */
void admit_actor_6c_command_sequence(Npc *n) {
    switch (*(u16 *)0x3137BA) {
    case 1:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 2:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 28:
        Npc_HoldCommandPhaseMove(n);
        break;
    case 35:
        if (n->npcModel == 0x84 || n->npcModel == 0x26) {
            Npc_HoldCommandPhaseMove(n);
        }
        break;
    }
}

/* Starts command request 0x64D: the NPC takes way 8 (restarting its action when it was not on it yet) unless it is
   in the state 0x8000000, and the request is marked as pending.
   File 2 only. */
static inline void request_command_phase_move(Npc *n) {
    n->scriptRequest = 0x64D;
    *(s16 *)&n->unkFD6 = 0;
    n->unk114F = 1;
    n->scriptKind = 1;
    n->way = 0xFF;
    if (!(n->status & 0x8000000)) {
        if (n->way != 8) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = 8;
        n->visible = 1;
    }
}

/* Holds an NPC in its command's movement, asking for it again each time it ends, until the scenario lets it move on.
   File 2 only. */
void Npc_HoldCommandPhaseMove(Npc *n) {
    u8 phase = n->scriptStep[2];

    switch (phase) {
    case 0:
        request_command_phase_move(n);
        n->scriptStep[2]++;
        break;
    case 1:
        if (gOptionsScenario[0] != 1 && n->npcModel == 0x79 && (D_0048FFF4[0] & 0x100)) {
            n->scriptStep[2] = phase + 1;
        }
        if (n->scriptKind == 0) {
            request_command_phase_move(n);
        }
        break;
    case 2:
        break;
    }
}
