/* BOTH GAMES | game > enemies > giant spider > spider_take_hit.c */
/* Giant spider (type 7). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "giant_spider.h"

/* Resolves hit damage on the giant spider, releases an active grab, plays sound 6, updates the enemy-set status, and
   picks the reaction or knockdown.
   File 1 only. */
s32 Spider_TakeHit(Thing *t) {
    DrawObjFull *attacker;
    s8 death;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        ((Thing *)attacker)->grabAnswer = 6;
    }
    t->hitWhere = (((Thing_GetPlayerAngleFromFacing(t, attacker->kind) + 0x4000) & 0xFFFFU) >> 15);
    gHitEffects[t->hitKind](t, 7);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(attacker);
    }
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 1) {
        gEnemySetsDead[t->set * 0x60] = 1;
    } else if (death == 2) {
        gEnemySetsDead[t->set * 0x60] = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 1) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else if (death != 0) {
            GiantSpider_StartDownAfterHit(t);
        } else {
            GiantSpider_StartHitReaction(t);
        }
    } else if (t->act[0] == 3) {
        if (death != 0 && t->act[1] == 0) {
            GiantSpider_StartDownAfterHit(t);
        } else {
            Knockback_StartRandomPair(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[0] == 4) {
        if (death == 1 && (t->act[1] == 0 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] += 2;
        } else {
            Knockback_StartRandomPair(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[1] == 7) {
        Knockback_StartRandomPair(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (t->act[1] == 6) {
        Knockback_StartRandomPair(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (death != 0) {
        GiantSpider_StartDownAfterHit(t);
    } else {
        GiantSpider_StartHitReaction(t);
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
