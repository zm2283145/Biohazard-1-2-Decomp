/* FILE 1 ONLY | game > player > commands > tick_actor_saved_transform_restore_sequence_f1.c */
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
#include "thing.h"
#include "actor_step.h"

/* An NPC's turn in a conversation (at 0x10A4). */
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);

#define SET_NPC_RESTING_WAY(a, w) \
    do { \
        if (!((a)->status & 0x80000)) { \
            if ((a)->way != (w)) { \
                (a)->act[0] = 0; \
                (a)->act[1] = 0; \
                (a)->act[2] = 0; \
                (a)->act[3] = 0; \
                (a)->wayStep[0] = 0; \
            } \
            (a)->way = (w); \
            (a)->visible = 1; \
        } \
    } while (0)

/* Restores an NPC to its saved stand position and heading, waits five frames, and walks it back onto the floor.
   File 1 only. */
void tick_actor_saved_transform_restore_sequence_candidate(Npc *a) {
    f32 distance;

    switch (a->scriptStep[0]) {
    case 0:
        a->visible = 0;
        a->scriptStep[0]++;
        a->unk102C = 0;
        a->status |= 0x1000000;
        a->status &= ~0x80000;
        SET_NPC_RESTING_WAY(a, 0);
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(a->doorTarget, (s32)a);
        *(StepVec3Val *)a->pos = *(StepVec3Val *)a->standPos;
        a->rot[1] = a->standHeading;
        a->walkHeading = a->rot[1];
        *(StepVec3Val *)a->walkGoal = *(StepVec3Val *)a->pos;
        a->demoTimer = 5;
        func_00347240(160.0f, a->walkGoal, a->walkHeading);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        return;
    case 1:
        a->scriptStep[0]++;
    case 2:
        a->status &= ~0x80000;
        if (a->demoTimer != 0) {
            a->demoTimer--;
            return;
        }
        a->scriptStep[0]++;
        SET_NPC_RESTING_WAY(a, 1);
        a->visible = 1;
    case 3:
        distance = Char_GetFloorDistance((DrawObjFull *)a, a->walkGoal);
        if (a->status & 0x80000) {
            a->scriptStep[0]++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        } else if (distance < 20.0f) {
            a->status &= ~0x1000000;
            a->scriptStep[0]++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
            return;
        } else {
            SET_NPC_RESTING_WAY(a, 1);
            break;
        }
    case 4:
        a->status &= ~0x1000000;
        a->state = 2;
        a->scriptStep[3] = 0;
        a->scriptStep[2] = 0;
        a->scriptStep[1] = 0;
        a->scriptStep[0] = 0;
        memset(&a->unkFF7[1], 0, 16);
        break;
    case 10:
        a->state = 2;
        a->visible = 1;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        a->scriptStep[3] = 0;
        a->scriptStep[2] = 0;
        a->scriptStep[1] = 0;
        a->scriptStep[0] = 0;
        memset(&a->unkFF7[1], 0, 16);
        break;
    }
}
