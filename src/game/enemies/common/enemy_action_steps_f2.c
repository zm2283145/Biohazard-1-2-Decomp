/* FILE 2 ONLY | game > enemies > common > enemy_action_steps_f2.c */
/* Four steps that one family of File 2 enemies share (which enemies they are is not known; they are told apart by a
   variant byte, unk5, of 0, 1 or 2): the per-frame action step, the choice of the next action, a walk to a nearby item
   and the waking of a hidden enemy.

   Enemy_RunAction runs every frame and calls the handler for the enemy's current step from its table (D_007201D0);
   Enemy_PickActionByTarget chooses the next action from where the player is; Enemy_GoToNearestItem is called by the
   other enemies' state steps (player_36_f2.c) and Enemy_WakeHiddenEnemy by the action handler func_00656EC0 in
   player_9_f2.c. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "hit_shapes.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

void func_006580D0();
void func_006582F0();
void func_00658550();
void func_006586C0();
void func_00658700();

void (*D_007201D0[12])(ActorF2 *a) = {
    (void (*)(ActorF2 *a))func_006580D0, (void (*)(ActorF2 *a))func_006582F0, (void (*)(ActorF2 *a))func_00658550,
    (void (*)(ActorF2 *a))func_006586C0, (void (*)(ActorF2 *a))func_00658700, NULL, (void (*)(ActorF2 *a))0x5dc07d0,
    (void (*)(ActorF2 *a))0xf8300006, (void (*)(ActorF2 *a))0x6fa24, NULL, (void (*)(ActorF2 *a))0x44f3c000,
    (void (*)(ActorF2 *a))0x45098000,
};

/* Sends an enemy of variant 0 after the nearest item lying on the floor: to action 1 step 7 when the item is more than
   200 units away, step 8 when more than 50, step 9 when closer. Returns 1 when it found an item. Enemies of any other
   variant, and enemies whose unk4 is 1, do not look.
   File 2 only. */
s32 Enemy_GoToNearestItem(ActorF2 *a) {
    f32 dist;

    if (a->unk5 != 0) {
        return 0;
    }
    if (a->unk4 == 1) {
        return 0;
    }
    if (ItemObj_FindNearestPickup(a->pos, a->unkC60) != 0) {
        dist = flvecCalcDistance(a->pos, a->unkC60);
        if (dist > 200.0f) {
            Enemy_ChangeAction(a, 1, 7);
        } else if (dist > 50.0f) {
            Enemy_ChangeAction(a, 1, 8);
        } else {
            Enemy_ChangeAction(a, 1, 9);
        }
        return 1;
    }
    return 0;
}

/* The enemy's main step each frame: marks it unhittable (noHitTimer 0xFF) and without a floor, and runs the handler for
   its step (act[1]) from D_007201D0. On the first step it first shows the enemy at its type's size, gives variant 0 its
   shadow definition from D_00720940 and, offline and for any variant but 2, sets its weight (from
   the weight function, the one in actor_pushing.c).
   File 2 only. */
void Enemy_RunAction(ActorF2 *a) {
    f32 size;

    a->noHitTimer = 0xFF;
    a->noFloor = 1;
    a->enemyFlags |= 0x301;
    if (a->act[2] == 0) {
        a->castsShadow = 1;
        a->motion = -1;
        a->unkCE7 = 0xFF;
        size = read_category_resource_float_at_bba_index(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (is_session_offline() == 1 && a->unk5 != 2) {
            a->weight = get_actor_weight(a);
        }
        if (a->unk5 == 0) {
            a->shadowDef = D_00720940[a->unk5];
        }
    }
    D_007201D0[a->act[1]](a);
}

/* Picks the enemy's next action. Action 2 when the player passes the interaction test within the distance unkBD4.
   Otherwise action 1: step 4 when the target is more than a quarter turn (0x4000) to either side, step 3 when the
   target is nearer than unkBD4, else step 6 one time in three and step 4 the rest of the time.
   File 2 only. */
void Enemy_PickActionByTarget(ActorF2 *a, void *p) {
    if (test_and_apply_related_actor_interaction_admission_candidate(a, p, 0x8000, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 0;
        return;
    }
    if (a->unkBF4 < -0x4000 || a->unkBF4 > 0x4000) {
        a->act[0] = 1;
        a->act[1] = 4;
    } else if (a->unkBEC < a->unkBD4) {
        a->act[0] = 1;
        a->act[1] = 3;
    } else if (random_number(1) % 3 == 0) {
        a->act[0] = 1;
        a->act[1] = 6;
    } else {
        a->act[0] = 1;
        a->act[1] = 4;
    }
}

/* Called for an enemy of variant 2: finds the first live enemy of kind 0x12 that has unkBD2 equal to 1 and waits in
   action state 4 while its enemy set's timer is off, marks it as woken (its set's hiddenStep becomes 5), tells the
   other players so over the network (the conditionally_encode... call) and sends it to action 5 step 4.
   File 2 only. */
void Enemy_WakeHiddenEnemy(ActorF2 *a) {
    ActorF2 *n;
    u8 slot;

    n = gEnemyList;
    if (a->unk5 != 2) {
        return;
    }
    for (; n != NULL; n = n->next) {
        if (n->active != 0 && n->kind == 0x12 && n->unkBD2 == 1 && n->unkC48 == 4
                && gEnemySetTimer[n->unkBB0] == 0xFF) {
            n->unkC48 = 5;
            slot = n->unkBB0;
            gEnemySets[slot].hiddenStep = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(n, 0x32, slot, 5);
            Enemy_ChangeAction(n, 5, 4);
            return;
        }
    }
}
