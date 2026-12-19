/* BOTH GAMES | game > player > npc_dispatch_command_step.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "thing.h"

void publish_zero_actor_transition_payload_candidate(u8 slot);

#ifdef VERSION_F2
/* File 2's twins of these keep their address names */
#else
#endif

/* Dispatches the default NPC command step (0..7) and runs pose and transition post-updates. */
/* @bug: case 0 lacks a break and falls into case 1, and case 2's hurt/dead branch falls into case 3.
   Both games. */
void Npc_DispatchCommandStep(Npc *n) {
    s32 life;

    switch (n->state) {
    case 0:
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
        if (!(n->status & VER(0x80000, 0x8000000))) {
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
    case 1:
        n->scriptStep[3] = 0;
        n->scriptStep[2] = 0;
        n->scriptStep[1] = 0;
        n->scriptStep[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->state = 2;
        n->visible = 1;
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 2:
        life = Npc_GetLifeState(n);
        if (life == 0) {
            route_actor_command_transition_result_or_retry_related_record_candidate(n);
            tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
            break;
        }
        if (life == 1) {
            n->state = 3;
        } else {
            n->state = 4;
            n->hp = 0;
            publish_zero_actor_transition_payload_candidate(n->slot);
        }
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
    case 3:
        poll_actor_command_transition_and_route_primary_state_candidate(n);
        break;
    case 5:
        tick_actor_saved_transform_restore_sequence_candidate(n);
        break;
    case 6:
        break;
    case 7:
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)&n->unk_104C[0x58]);
        break;
    case 4:
        break;
    }
    if (n->unkFF7[VER(0, 4)] == 0) {
        service_actor_resource_and_pose_helpers_without_action_dispatch_candidate((DrawObjFull *)n);
    }
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}
