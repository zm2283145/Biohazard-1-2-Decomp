/* FILE 2 ONLY | game > other characters > other_characters_6_f2.c */
/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */

#include "common.h"
#include "gamedecl.h"

s32 Npc_GetLifeState();
s32 tick_actor_related_record_retry_sequence_candidate(u8 *, u8 *);
s32 publish_zero_actor_transition_payload_candidate(u8);
s32 pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(u8 *, s32);
s32 func_00713D80(u8 *);
void func_00713D00(u8 *arg0);

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change.
   File 2 only. */
void func_00713D00(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = Npc_GetLifeState();
    if (temp_v0 == 0) {
        func_00713D80(arg0);
        tick_actor_related_record_retry_sequence_candidate(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        publish_zero_actor_transition_payload_candidate(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(arg0, 0);
}
