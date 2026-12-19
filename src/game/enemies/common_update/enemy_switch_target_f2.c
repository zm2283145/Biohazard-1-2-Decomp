// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_switch_target_f2.c */
/* File 2's version of switching an enemy's target to the one who hit it (File 1's is in common_update.c). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"

extern u8 gEnemySetsDead[];
extern u8 D_00737A90[];
extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];
extern u8 gFrameStep;

u8 Enemy_IsRunByThisMachine(Thing *t);
u16 random_number(s32 which);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
void Enemy_ForgetTargets(Thing *t);

/* With a chance of the given number in 32, an enemy that this machine runs turns on whoever hit it: if that is a
   player or NPC in its room, in the game and not poisoned, it becomes the target, the set's follow flag goes up and
   the hold timers start. Returns 1 when it did.
   File 2 only. */
s32 Enemy_SwitchTargetToAttacker(Thing *t, s32 chance) {
    DrawObjFull *c;
    u8 set;

    if (Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (t->enemyFlags & 0x20) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    if (((u16)random_number(1) & 0x1F) >= (u8)chance) {
        return 0;
    }
    c = (Character *)t->partner;
    if (c->room != t->scenario) {
        return 0;
    }
    if (c->type != 0 && c->type != 1) {
        return 0;
    }
    if (c->active == 0) {
        return 0;
    }
    if (Char_IsOutOfGame(c, 0) != 0) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(c) != 0) {
        return 0;
    }
    if (c->status & 8) {
        return 0;
    }
    if (!(c->fadeColor & 0xFF000000)) {
        return 0;
    }
    t->target = c;
    t->enemyFlags |= 0x20;
    set = t->set;
    gEnemySetsDead[set * 0x60] |= 0x20;
    Enemy_ForgetTargets(t);
    t->targetIndex = c->kind;
    if (c->type == 0) {
        t->target = &gPlayers[c->index];
        t->unkC25 = 0;
    } else {
        t->target = &gNpcPool[c->index];
        t->unkC25 = 1;
    }
    t->interest[(u8)t->unkC25][t->targetIndex] = 0x1FFF;
    t->unkC30 = (s16)D_00737A90[t->kind] * (s16)(60 / gFrameStep);
    FIELD(t, s16, 0xC50) = 300 / gFrameStep;
    return 1;
}
