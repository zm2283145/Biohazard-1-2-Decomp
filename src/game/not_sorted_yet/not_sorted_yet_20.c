/* BOTH GAMES | game > not sorted yet > not_sorted_yet_20.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"

/* The NPCs' update: by state, then the common parts. */
s32 is_session_submode_1_or_2(void);

s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
void Char_SetUpPush(Npc *n);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);

/* An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1
   on its last frame, 0 when there's none (or it can't be pushed now, which cancels it).
   Both games. */
s32 apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(Npc *n) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (n->type != 1) {
        return 0;
    }
    if (test_registry_entity_owned_by_current_local_actor(1, n->slot) || (n->moveFlags & 0x4000)) {
        n->pushTime = 0;
        n->pushStep[0] = 0.0f;
        n->pushStep[1] = 0.0f;
        n->pushStep[2] = 0.0f;
        n->pushTurn = 0;
        return 0;
    }
    Char_SetUpPush(n);
    vy = &n->pushStep[1];
    vz = &n->pushStep[2];
    n->pushStep[1] = 0.0f;
    n->pos[0] += n->pushStep[0];
    n->pos[1] += *vy;
    n->pos[2] += *vz;
    if (n->pushTime == 0) {
        return 0;
    }
    if (--n->pushTime != 0) {
        n->moveFlags |= 1;
        return 2;
    }
    *(Vec3 *)n->pos = *(Vec3 *)n->pushEnd;
    if (n->pushTime == 0) {
        n->pushStep[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        n->pushTurn = 0;
    }
    return 1;
}

/* Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle pack_actor_transition_selector_message_and_update_local_record_mirror_candidate requests (3 in the
   slot 15 later; 5 when 0xBA0 has 0x80000, else 7 in action 1 and 0 in most of action 2).
   Both games. */
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n) {
    s32 f = D_0048BF93[0] >> 1;
    u8 k = n->kind;
    s32 t = f % 30;

    if (t == k + 15) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
        return;
    }
    if (t == k) {
#ifdef VERSION_F2
        if (n->status & 0x8000000) {
#else
        if (n->status & 0x80000) {
#endif
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 5);
        } else {
            switch (n->act[0]) {
            case 1:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
#ifndef VERSION_F2
                case 12:
                case 13:
                case 14:
#endif
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 7);
                    break;
                }
                break;
            case 2:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 10:
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
                    break;
                }
                break;
            }
        }
    }
}

/* Where the direction ang lies from o's heading: 3 within w either side, 1 behind-left (from
   0xA000), 2 right (below 0x6000), 0x15 straight behind.
   Both games. */
s32 classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(DrawObjFull *o, s16 ang, s16 w) {
    u16 d = ang - o->unk92;

    if (d >= (u16)-w || d < (u16)w) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}
