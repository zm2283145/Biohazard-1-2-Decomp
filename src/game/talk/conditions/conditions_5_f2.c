/* FILE 2 ONLY | game > talk > conditions > conditions_5_f2.c */
/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "enemy.h"
extern ActorD *gEnemyList;
extern ActorD gPlayers[];
ActorD *Npc_FindByModel(s16 index);

/* Script condition: compares the actor's health percentage with the record's value by the record's operator (equal, not
   equal, less, greater, at most, at least).
   File 2 only. */
s32 check_health_percent_condition(TalkCond *rec, ActorD *a) {
    u16 percent = 100.0f * ((f32)a->hp / (f32)a->maxHp);

    switch (rec->not) {
    case 0:
        return percent == rec->val;
    case 1:
        return percent != rec->val;
    case 2:
        return percent < rec->val;
    case 3:
        return percent > rec->val;
    case 4:
        return percent <= rec->val;
    case 5:
        return percent >= rec->val;
    }
    return 0;
}

/* Script condition: compares the health percentage of the character the actor talks to (a player by its place, or an
   NPC) with the record's value by the record's operator.
   File 2 only. */
s32 check_target_health_condition(TalkCond *rec, ActorD *a) {
    ActorD *target;
    u16 percent;

    if (a->unkDD7 < 0) {
        if (a->unkDD2 < 0) {
            return 0;
        }
        target = &gPlayers[a->unkDD2];
    } else {
        target = Npc_FindByModel(a->unkDD2);
        if (target == NULL) {
            return 0;
        }
    }
    percent = 100.0f * ((f32)target->hp / (f32)target->maxHp);
    switch (rec->not) {
    case 0:
        return percent == rec->val;
    case 1:
        return percent != rec->val;
    case 2:
        return percent < rec->val;
    case 3:
        return percent > rec->val;
    case 4:
        return percent <= rec->val;
    case 5:
        return percent >= rec->val;
    }
    return 0;
}

/* Script condition: counts the visible actors in the list that are not flagged 1 and compares the count with the
   record's value by the record's operator.
   File 2 only. */
s32 check_visible_actor_count_condition(TalkCond *rec) {
    s32 count = 0;
    ActorD *actor = gEnemyList;

    while (actor != NULL) {
        if (actor->active != 0 && actor->visible != 0 && (actor->unkCB0 & 1) == 0) {
            count++;
        }
        actor = actor->next;
    }
    switch (rec->not) {
    case 0:
        if (count == rec->val) {
            return 1;
        }
        break;
    case 1: /* @bug: tests greater, as case 3 does; the other conditions test not equal here */
        if (rec->val < count) {
            return 1;
        }
        break;
    case 2:
        if (count < rec->val) {
            return 1;
        }
        break;
    case 3:
        if (rec->val < count) {
            return 1;
        }
        break;
    case 4:
        if (count <= rec->val) {
            return 1;
        }
        break;
    case 5:
        if (count >= rec->val) {
            return 1;
        }
        break;
    }
    return 0;
}
