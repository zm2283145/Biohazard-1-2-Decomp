/* FILE 2 ONLY | game > player > commands > commands_f2.c */
/* Starting, refusing and cancelling a character's actions. */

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
#include "effect.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"

void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, ActorSaved *b);
void func_34A530(f32 radius, f32 *pos, u16 yaw);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorSaved *a, s32 kind);
f32 Char_GetFloorDistance(ActorSaved *a, f32 *to);

typedef struct {
    f32 v[3];
} Vec3Copy;

/* While flag 0x08000000 is clear, marks the actor as resting in the given mode: its action bytes are cleared when the
   mode changes. */
/* match: a macro, as the original writes it out in each of its places. */
#define SET_RESTING_MODE(a, mode) \
    do { \
        if (!((a)->flags & 0x08000000)) { \
            if ((a)->unkFD3 != (mode)) { \
                (a)->act[0] = 0; \
                (a)->act[1] = 0; \
                (a)->act[2] = 0; \
                (a)->act[3] = 0; \
                (a)->unkFD4 = 0; \
            } \
            (a)->unkFD3 = (mode); \
            (a)->visible = 1; \
        } \
    } while (0)
#ifdef NON_MATCHING

void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, ActorSaved *b);
void func_34A530(f32 radius, f32 *pos, u16 yaw);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorSaved *a, s32 kind);
f32 Char_GetFloorDistance(ActorSaved *a, f32 *to);
#endif

/* Whether a target is fit for the NPC: 2 when it is gone, hidden or has a flag of 0x1E0, 1 when the NPC is frozen,
   else 0.
   File 2 only. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->status & 0x8000000) {
            return 1;
        }
        return (p->status & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* Returns 2 when the NPC is dead (flag 0x40), 1 when it is knocked down in a late action, and 0 otherwise.
   File 2 only. */
s32 Npc_GetLifeState(DrawObjFull *n) {
    s32 f = n->status;

    if (f & 0x40) {
        return 2;
    }
    if (f & 0x400) {
        if (n->act[0] < 3) {
            return 0;
        }
        n->unkFCC = 0;
        return 1;
    }
    return 0;
}

/* Restore sequence of an actor that goes back to its saved pose: puts it at the saved position and yaw, waits five
   frames, then waits until the floor under it is within 20 units (or the 0x08000000 flag is set), and ends by clearing
   its work bytes.
   File 2 only. */
void tick_actor_saved_transform_restore_sequence_candidate(ActorSaved *a) {
    f32 distance;

    switch (a->step) {
    case 0:
        a->visible = 0;
        a->step++;
        a->unk1048 = 0;
        a->flags |= 0x4000;
        a->flags &= ~0x08000000;
        SET_RESTING_MODE(a, 0);
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(a->unk1170, a);
        *(Vec3Copy *)a->pos = *(Vec3Copy *)a->savedPos;
        a->yaw = a->savedYaw;
        a->restoreYaw = a->yaw;
        *(Vec3Copy *)a->restorePos = *(Vec3Copy *)a->pos;
        a->unkFE0 = 5;
        func_34A530(160.0f, a->restorePos, a->restoreYaw);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        return;
    case 1:
        a->step++;
    case 2:
        a->flags &= ~0x08000000;
        if (a->unkFE0 != 0) {
            a->unkFE0--;
            return;
        }
        a->step++;
        SET_RESTING_MODE(a, 1);
        a->visible = 1;
    case 3:
        distance = Char_GetFloorDistance(a, a->restorePos);
        if (a->flags & 0x08000000) {
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        } else if (distance < 20.0f) {
            a->flags &= ~0x4000;
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
            return;
        } else {
            SET_RESTING_MODE(a, 1);
            break;
        }
    case 4:
        a->flags &= ~0x4000;
        a->unkFEB = 2;
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    case 10:
        a->unkFEB = 2;
        a->visible = 1;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    }
}

/* Clears the actor's transient command flag and resets its pad state so that no button reads as pressed.
   File 2 only. */
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o) {
    *(u8 *)0x490108 = 0;
    o->status &= ~0x1000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}
