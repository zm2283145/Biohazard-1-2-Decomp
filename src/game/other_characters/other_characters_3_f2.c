/* FILE 2 ONLY | game > other characters > other_characters_3_f2.c */
/* GAME.BIN, File 2 only: small functions of File 2's own code (no File 1 twin): room objects, the NPCs' per-frame
   updates, messages that carry the state of an enemy set's actor, and actions an actor is put into. */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "job.h"
#include "object.h"
#include "options.h"

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))
s32 Npc_GetLifeState(Npc *n);
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *cycle);
void publish_zero_actor_transition_payload_candidate(u8 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, u8 kind);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void actor_command_post_update_original_noop(Npc *n);
void func_006A0A90(Npc *n);
void func_00712E00(Npc *n);
void func_00712EB0(Npc *n);
void func_00712FF0(Npc *n);
void func_00712FC0(Npc *n);
void func_00712FA0(Npc *n);
void func_00712FB0(Npc *n);
void func_00712FD0(Npc *n);
void func_00712FE0(Npc *n);
void func_00713BB0(Npc *n);
void func_00713C90(Npc *n);
void func_00713D00(Npc *n);
void func_00713CD0(Npc *n);
void func_00713CB0(Npc *n);
void func_00713CC0(Npc *n);
void func_00713CE0(Npc *n);
void func_00713CF0(Npc *n);

/* State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to
   state 4 with no health. Either change is sent.
   File 2 only. */
void func_006A0A10(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        func_006A0A90(n);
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

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_00712D10(Npc *n) {
    switch (n->state) {
    case 0:
        func_00712E00(n);
        break;
    case 1:
        func_00712EB0(n);
        break;
    case 2:
        func_00712FF0(n);
        break;
    case 3:
        func_00712FC0(n);
        break;
    case 5:
        func_00712FA0(n);
        break;
    case 6:
        func_00712FB0(n);
        break;
    case 7:
        func_00712FD0(n);
        break;
    case 4:
        func_00712FE0(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.
   File 2 only. */
void func_00713AC0(Npc *n) {
    switch (n->state) {
    case 0:
        func_00713BB0(n);
        break;
    case 1:
        func_00713C90(n);
        break;
    case 2:
        func_00713D00(n);
        break;
    case 3:
        func_00713CD0(n);
        break;
    case 5:
        func_00713CB0(n);
        break;
    case 6:
        func_00713CC0(n);
        break;
    case 7:
        func_00713CE0(n);
        break;
    case 4:
        func_00713CF0(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* Clears the actor's bytes 0xFEC, 0xFEE and 0xFEF and adds one to its counter at 0x1168.
   File 2 only. */
void func_00713EA0(ActorF2 *a) {
    a->unkFEC = 0;
    a->unk1168++;
    a->unkFEE = 0;
    a->unkFEF = 0;
}
