// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > common update > common_update_3.c */
/* What every enemy shares: how it stands on slopes, its floor, turning, what it holds on to, and moving them all. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "common_update.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

extern Npc gNpcPool[];            /* the NPCs */
extern DrawObjFull gPlayers[];    /* the players */
extern u8 gFrameStep;           /* frames per game frame */
extern EnemySet gEnemySets[];
void Enemy_ForgetTargets(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

/* When t owns the room, already holds flag 0x20, is not scripted, and notices its partner within sightRange, binds that
   player or NPC as t->target with interest 0x1FFF and seeds its hold timers.
   Both games. */
s32 Enemy_TakeNoticedTarget(Thing *t, s32 flag) {
    Thing *src;
    s16 mult;

    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (!(t->enemyFlags & 0x20)) {
        return 0;
    }
    if (t->scripted == 1) {
        return 0;
    }
    src = t->partner;
    if (Thing_Notices(t, src, 0x10000, flag, t->sightRange) != 0) {
        Enemy_ForgetTargets(t);
        t->targetIndex = src->kind;
        if (src->type == 0) {
            t->target = &gPlayers[src->index];
            t->targetIsNpc = 0;
        } else {
            t->target = &gNpcPool[src->index];
            t->targetIsNpc = 1;
        }
        t->interest[t->targetIsNpc][t->targetIndex] = 0x1FFF;
        t->enemyFlags |= 0x20;
        gEnemySets[t->set].dead |= 0x20;
        mult = D_0023AFC8[random_number(0) & 7];
        t->unkC30 = mult * (s16)(60 / gFrameStep);
        ((TargetHoldView *)t)->holdTimer = 300 / gFrameStep;
        return 1;
    }
    return 0;
}
