/* FILE 2 ONLY | game > other characters > other_characters_5_f2.c */
#include "common.h"
#include "thing.h"
#include "object.h"

s32 Npc_GetLifeState(Npc *n);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 tick_actor_related_record_retry_sequence_candidate(Npc *n, void *retry);
void publish_zero_actor_transition_payload_candidate(u8 slot);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void func_00713080(Npc *n);

/* While the NPC is well, runs its own step and its retry record; otherwise sets its state (3 hurt, 4 dead, with event
   flag 0x50 and its health cleared) and tells the others.
   File 2 only. */
void func_00712FF0(Npc *n) {
    s32 life = Npc_GetLifeState(n);

    if (life == 0) {
        func_00713080(n);
        tick_actor_related_record_retry_sequence_candidate(n, (u8 *)n + 0x10C0);
    } else {
        if (life == 1) {
            n->state = 3;
        } else {
            EvFlag_PutAsOurs(0x50, 1);
            n->state = 4;
            n->hp = 0;
            publish_zero_actor_transition_payload_candidate(n->slot);
        }
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
    }
}
