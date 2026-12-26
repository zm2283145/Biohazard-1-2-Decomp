/* FILE 2 ONLY | game > game flow > messages > receive_room_message_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's messages between players about the room: flags, claims, doors, enemy sets and items. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "enums/condition.h"
#include "lift_zone.h"
#include "effect_parts.h"
#include "npc_script_f1.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_objects_decls.h"
#include "game_player_types.h"
#include "enemy_message_send_f1_decls.h"
#include "game_player_decls.h"
#include "player_action_one_steps_decls.h"
#include "receive_room_message_f2.h"

/* Does what a message of another player says: 0 an event flag, 1 a flag of the room, 2 and 3 a claim taken or given
   back and the server's answer, 4 damage to doors, 5 that one's claims are void, 6 an enemy set let out, 7 a door
   locked, 9 something done with an item.
   No caller found yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Net_RecvRoomMessage(RoomNetMsg *m) {
    s32 i;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    switch (m->kind) {
    case 0:
        if (m->u.event.on != 0) {
            gEventFlagOwners[m->u.event.flag] = m->from + 1;
            EvFlag_Set(m->u.event.flag);
            return;
        }
        EvFlag_Clear(m->u.event.flag);
        break;
    case 1:
        if (m->u.word.on != 0) {
            FlagWord_Set(m->u.word.row, m->u.word.bit, m->u.word.col);
            if (m->u.word.col == 2) {
                Door_MendAndMoveSwitch(m->u.word.row, m->u.word.bit);
            }
        } else {
            FlagWord_Clear(m->u.word.row, m->u.word.bit, m->u.word.col);
        }
        break;
    case 2: {
        ClaimTake *b = &m->u.take;

        if (is_session_up() == 0) {
            break;
        }
        if (b->take != 0) {
            if (D_0048AC10.claimHolder[b->claim] == 0xFF || D_0048AC10.claimHolder[b->claim] == m->from) {
                D_0048AC10.claimHolder[b->claim] = m->from;
                D_0048AC10.claimStamp[b->claim] = b->value;
                route_claim_slot_owner_timer_update(b->claim, m->from, 0, b->value);
            } else {
                route_claim_slot_owner_timer_update(b->claim, m->from, 1, b->value);
            }
        } else if (D_0048AC10.claimHolder[b->claim] == m->from && D_0048AC10.claimStamp[b->claim] == b->value) {
            D_0048AC10.claimHolder[b->claim] = 0xFF;
            D_0048AC10.claimStamp[b->claim] = -1;
            route_claim_slot_owner_timer_update(b->claim, 0xFF, 0, -1);
        }
        break;
    }
    case 3: {
        ClaimAnswer *b = &m->u.answer;

        if (b->granted != 0) {
            if (gGame.playerNo == b->holder && D_0048AC10.claimCount[b->claim] == b->value) {
                D_0048AC10.claimTime[b->claim] = 0;
            }
        } else if (is_session_up() == 0) {
            if (gGame.playerNo == b->holder && D_0048AC10.claimCount[b->claim] != b->value) {
                request_or_release_timed_claim_slot_using_local_session_owner(b->claim, 0, 0);
                break;
            }
            D_0048AC10.claimHolder[b->claim] = b->holder;
            D_0048AC10.claimStamp[b->claim] = b->value;
        }
        break;
    }
    case 4:
        for (i = 0; i < m->u.doors.count; i++) {
            Door_TakeDamage(m->u.doors.hits[i].room, m->u.doors.hits[i].slot, m->u.doors.hits[i].amount);
        }
        break;
    case 5:
        if (is_session_up() != 0) {
            invalidate_registry_owner(m->from);
        }
        break;
    case 6:
        gEnemySetsReleased[m->u.released.set].v = m->u.released.value;
        break;
    case 7:
        Door_SetLockedAndBindPose(m->u.lock.room, m->u.lock.bit, m->u.lock.on);
        break;
    case 9:
        Item_RunRemoteOperation(m->u.item.slot, m->u.item.who, m->u.item.op, m->u.item.pos);
        break;
    }
}
