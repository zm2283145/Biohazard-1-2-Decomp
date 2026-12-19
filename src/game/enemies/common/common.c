/* BOTH GAMES | game > enemies > common > common.c */
/* What enemies share: how far and in which direction the players and NPCs are from an enemy (from the relation
   tables), keeping a target, and the walkable-floor test. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"

typedef struct {
    f32 dist;           /* 0x0 */
    u16 angle;          /* 0x4 */
    s8 hidden;          /* 0x6 */
    s8 unk7;            /* 0x7 */
} Relation;

/* The start every character shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 1 an NPC */
    s8 index;           /* 0x3: in its pool */
} ObjHead;

extern Relation gPlayerRelations[8][50];      /* players to things */
extern Relation gNpcRelations[10][50];     /* NPCs to things */
extern DrawObjFull gPlayers[];        /* the players */
extern Npc gNpcPool[];                /* the NPCs */
extern u16 D_3844F4[][200];

/* How far player p is from t.
   Both games. */
f32 Thing_GetPlayerDistance(Thing *t, s8 p) {
    if (t == NULL) {
        return 0.0f;
    }
    return gPlayerRelations[p & 3][t->index].dist;
}

/* How far player p is from t: measured afresh when t's flag 0x40 is set and the player is not
   at t's height, else from the relation table.
   Both games. */
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->enemyFlags & 0x40) && t->pos[1] != gPlayers[p].pos[1]) {
        dx = gPlayers[p].pos[0] - t->pos[0];
        dz = gPlayers[p].pos[2] - t->pos[2];
        return Math_SafeSqrt(dx * dx + dz * dz);
    }
    return gPlayerRelations[p & 3][t->index].dist;
}

/* Which way player p lies from t, as a world direction (the table's angle turned half a circle).
   Both games. */
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000;
}

/* Which way player p is from t, relative to its heading.
   Both games. */
u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle + 0x8000 - t->rot[1];
}

/* The raw angle in the relation table for player p and t: it points from player p to t, the opposite of
   Enemy_GetBearingToPlayer.
   Both games. */
u16 Enemy_GetRawPlayerAngle(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].angle;
}

/* Whether player p is hidden from t.
   Both games. */
u8 Thing_IsPlayerHidden(Thing *t, s8 p) {
    if (t == NULL) {
        return 0;
    }
    return gPlayerRelations[p & 3][t->index].hidden;
}

/* How far NPC n is from t.
   Both games. */
f32 Thing_GetNpcDistance(Thing *t, s8 n) {
    if (t == NULL) {
        return 0.0f;
    }
    return gNpcRelations[n][t->index].dist;
}

/* The same for NPC n.
   Both games. */
f32 Thing_MeasureNpcDistance(Thing *t, s8 n) {
    f32 dx;
    f32 dz;

    if (t == NULL) {
        return 0.0f;
    }
    if ((t->enemyFlags & 0x40) && t->pos[1] != gNpcPool[n].pos[1]) {
        dx = gNpcPool[n].pos[0] - t->pos[0];
        dz = gNpcPool[n].pos[2] - t->pos[2];
        return Math_SafeSqrt(dx * dx + dz * dz);
    }
    return gNpcRelations[n][t->index].dist;
}

/* Which way NPC n is from t, relative to its heading.
   Both games. */
u16 Thing_GetNpcAngleFromFacing(Thing *t, s8 n) {
    if (t == NULL) {
        return 0;
    }
    return gNpcRelations[n][t->index].angle + 0x8000 - t->rot[1];
}

/* Returns the direction of player k from the thing, relative to its heading and turned half a circle, from the table of
   directions; its own target direction while flag 0x80 is set, 0 for no thing.
   Both games. */
u16 Enemy_GetAngleToPlayerOrOverride(Thing *o, s8 k) {
    if (o == NULL) {
        return 0;
    }
    if ((o->enemyFlags & 0x80) != 0) {
        return o->targetAngle;
    }
    return D_3844F4[k][o->index * 4] + 0x8000 - o->rot[1];
}

/* Updates t's distance (keeping last frame's) and direction to target.
   Both games. */
void Thing_UpdateTargetRelation(Thing *t, ObjHead *target) {
    if (target != NULL) {
        t->prevTargetDist = t->targetDist;
        if (target->type == 0) {
            t->targetDist = Thing_GetPlayerDistance(t, target->index);
            t->targetAngle = Thing_GetPlayerAngleFromFacing(t, target->index);
        } else if (target->type == 1) {
            t->targetDist = Thing_GetNpcDistance(t, target->index);
            t->targetAngle = Thing_GetNpcAngleFromFacing(t, target->index);
        }
    }
}

/* t's distance to target, measured (Thing_MeasurePlayerDistance / Thing_MeasureNpcDistance); keeps last frame's.
   Both games. */
f32 Enemy_MeasureTargetDistance(Thing *t, ObjHead *target) {
    f32 d = t->targetDist;

    if (target == NULL) {
        return d;
    }
    t->prevTargetDist = d;
    if (target->type == 0) {
        d = Thing_MeasurePlayerDistance(t, target->index);
    } else if (target->type == 1) {
        d = Thing_MeasureNpcDistance(t, target->index);
    }
    return d;
}

/* target's direction relative to t's heading.
   Both games. */
s16 Thing_GetTargetAngle(Thing *t, ObjHead *target) {
    s16 a = t->targetAngle;

    if (target == NULL) {
        return a;
    }
    if (target->type == 0) {
        a = Thing_GetPlayerAngleFromFacing(t, target->index);
    } else if (target->type == 1) {
        a = Thing_GetNpcAngleFromFacing(t, target->index);
    }
    return a;
}

/* Takes t's candidate target when it is a player or an NPC;
   otherwise clears its answer. Returns whether it did.
   File 1 only. */
s32 Thing_TakeCandidateTarget(Thing *t) {
    ObjHead *p = t->found;
    s32 ok = 0;

    if (p != NULL) {
        if (p->type == 0 || p->type == 1) {
            ok = 1;
        }
    }
    if (ok) {
        t->targetIndex = t->foundIndex;
        t->target = p;
    } else {
        t->grabAnswer = 0;
    }
    return ok;
}

/* Whether t and its target both stand on floors whose id has bit 0 clear; File 2 also wants the target's status bit
   0x2000 clear.
   Both games. */
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t) {
    DrawObjFull *target = t->target; /* @bug: reads t->target before t is checked for NULL (never NULL in practice) */

    if (t == NULL || target == NULL) {
        return 0;
    }
    if (t->floorId & 1) {
        return 0;
    }
#ifdef VERSION_F2
    if (target->floorId & 1) {
        return 0;
    }
    return !(target->status & 0x2000);
#else
    return !(target->floorId & 1);
#endif
}
