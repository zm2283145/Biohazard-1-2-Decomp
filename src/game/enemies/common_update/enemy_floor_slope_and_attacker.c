// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > common update > enemy_floor_slope_and_attacker.c */
/* What every enemy shares: how it stands on a slope and its floor, turning, following a target a message asked for,
 * finding who hit it, answering a hit, and moving all the enemies each frame.
 *
 * The function that moves every enemy settles each on its floor; Enemy_UpdateFloorAndSlope does it for the types
 * that lean on slopes. Two functions find who hit an enemy and answer the hit. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"

/* An object whose first byte says it is in use. */
typedef struct {
    s8 active;
    u8 unk1[0x1EF];
} Obj1F0View;

/* The same, for a pool of smaller objects. */
typedef struct {
    s8 active;
    u8 unk1[0xBF];
} ObjC0View;

extern Thing gEnemyPool[50];        /* the enemies */
extern Thing *gEnemyList;           /* the first of them in use */
extern Npc gNpcPool[];            /* the NPCs */
extern DrawObjFull gPlayers[];    /* the players */
extern u8 gFrameStep;           /* frames per game frame */
extern u16 D_0023AC80[2];       /* the slope's headings: across, then down */
extern f32 kTinyX;          /* a tiny x */
extern Obj1F0View D_003BD5B0[];
extern ObjC0View D_003E6A30[];
extern u8 D_006F7B20[];         /* per enemy type: seconds it holds on to who hit it */
extern EnemySet gEnemySets[];
extern void *gHitEffects[];
void Char_MoveCollSphere(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void Char_FindFloor(Thing *t, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Enemy_IsRunByThisMachine(Thing *t);
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(void *o);
u16 lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(Thing *t, u16 id);

/* Says how the enemy stands on the slope of the floor under a point: 1 facing down it, 0 along it, -1 across it
   (0xFF); 0 off a floor of kind 1.
   Both games. */
s8 Enemy_ClassifySlopeFacing(Thing *t, f32 *p) {
    f32 v[3];
    f32 n[4];
    f32 m[16];
    u32 i;
    s32 d;
    u8 kind;
    u8 r = 0xFF;

    Coll_GetFloorHeight(p, &kind, 1);
    if (kind != 1) {
        return 0;
    }
    Coll_PutOnFloor(p, m, 0xFF);
    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    flvecApplyMat33(n, v, m);
    if (n[0] == 0.0f) {
        n[0] = kTinyX;
    }
    d = (s16)flAbs((s16)(t->rot[1] - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
    for (i = 0; i < 2; i++) {
        if (d < D_0023AC80[i]) {
            break;
        }
    }
    switch (i) {
    case 0:
        r = 0xFF;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Turns the enemy's heading by the given difference when that is within one step either way (returns 1), else by one
   step toward it (returns 0).
   File 1 only. */
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step) {
    u8 r;

    if (diff <= step && diff >= -step) {
        t->rot[1] += diff;
        r = 1;
    } else {
        if (diff > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* Finds the floor under the enemy and puts it on it, then classifies the slope at a point 18 units ahead of it, 18
   behind it or at its middle, as the byte it is given says, and keeps the answer in that byte. A sloped answer sets
   the enemy's floor kind to 1; File 1 also sets it to 0 when the answer is flat, File 2 leaves it as it was.
   Both games. */
void Enemy_UpdateFloorAndSlope(Thing *t, s8 *s) {
    f32 p[3];
    f32 v[4];
    f32 w[3];
    u8 kind;

    Char_FindFloor(t, t->pos, 0xFF);
    if (t->floorKind == 1) {
        t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
    }
    if (t->noFloor == 0) {
        t->pos[1] = t->floorY;
    }
    switch (s[1]) {
    case 0:
        v[2] = 18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    case 1:
        *(Vec3 *)p = *(Vec3 *)t->pos;
        break;
    case -1:
        v[2] = -18.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        Thing_RotateVector(t, v, w);
        p[0] = t->pos[0] + w[0];
        p[1] = t->pos[1];
        p[2] = t->pos[2] + w[2];
        break;
    }
#ifdef VERSION_F2
    if ((s[1] = Enemy_ClassifySlopeFacing(t, p)) != 0) {
        t->floorKind = 1;
    }
#else
    if ((s[1] = Enemy_ClassifySlopeFacing(t, p)) == 0) {
        t->floorKind = 0;
    } else {
        t->floorKind = 1;
    }
#endif
}

/* When the set's follow flag is up, clears it and makes the player or NPC that the target number names the enemy's
   target, for as many seconds as the table gives for its type (none: 0). Returns whether it did.
   File 1 only. */
s32 Enemy_FollowPendingTarget(Thing *t) {
    s16 n;
    DrawObjFull *p;

    if (!(gEnemySets[t->set].dead & 0x20)) {
        return 0;
    }
    gEnemySets[t->set].dead &= ~0x20;
    n = D_006F7B20[t->kind];
    if (n == 0) {
        return 0;
    }
    Enemy_ForgetTargets(t);
    t->unkC30 = n * (s16)(60 / gFrameStep);
    FIELD(t, s16, VER(0xC32, 0xC50)) = 300 / gFrameStep;
    t->enemyFlags |= 0x20;
    p = &gPlayers[t->targetIndex];
    if (p->type == 0) {
        t->target = &gPlayers[p->index];
        t->unkC25 = 0;
    } else {
        t->target = &gNpcPool[p->index];
        t->unkC25 = 1;
    }
    t->interest[(u8)t->unkC25][t->targetIndex] = 0x1FFF;
    return 1;
}

/* Clears the follow flag of an enemy set.
   Both games. */
void EnemySet_ClearFollowFlag(EnemySet *set) {
    set->dead &= ~0x20;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Returns the player, NPC, enemy or object that hit the enemy, named by the hit's kind and number (a player, an NPC,
   the enemy of a set, or an object of two pools); falls back to the hit before it. NULL when it is gone.
   File 1 only. */
void *Enemy_FindAttacker(Thing *t) {
    void *p = NULL;
    u8 i;

    switch (t->parts2[10]) {
    case 0:
        p = &gPlayers[t->parts2[11]];
        break;
    case 1:
        p = &gNpcPool[t->parts2[11]];
        break;
    case 2:
        for (i = 0; i < 50; i++) {
            if (gEnemyPool[i].active != 0 &&
                t->parts2[11] == gEnemyPool[i].set) {
                p = &gEnemyPool[i];
                break;
            }
        }
        break;
    case 9:
        if (D_003BD5B0[t->parts2[11]].active != 0) {
            p = &D_003BD5B0[t->parts2[11]];
        }
        break;
    case 5:
        if (D_003E6A30[t->parts2[11]].active != 0) {
            p = &D_003E6A30[t->parts2[11]];
        }
        break;
    default:
        switch (t->parts2[8]) {
        case 0:
            p = &gPlayers[t->parts2[9]];
            break;
        case 1:
            p = &gNpcPool[t->parts2[9]];
            break;
        case 2:
            for (i = 0; i < 50; i++) {
                if (gEnemyPool[i].active != 0 &&
                    t->parts2[9] == gEnemyPool[i].set) {
                    p = &gEnemyPool[i];
                    break;
                }
            }
            break;
        case 9:
            if (D_003BD5B0[t->parts2[9]].active != 0) {
                p = &D_003BD5B0[t->parts2[9]];
            }
            break;
        case 5:
            if (D_003E6A30[t->parts2[9]].active != 0) {
                p = &D_003E6A30[t->parts2[9]];
            }
            break;
        }
        break;
    }
    return p;
}

/* Answers a hit: remembers who or what hit the enemy, runs the handler for the kind of hit and clears the attacker's
   frame count.
   Both games. */
void Enemy_RunHitReaction(Thing *t, s32 a) {
    void *p = Enemy_FindAttacker(t);

    t->attacker = p;
    ((void (*)(Thing *, u8))gHitEffects[t->parts2[1]])(t, a);
    clear_class_zero_actor_d2c_word_candidate(p);
}

/* Moves every enemy, by what carries it or into the walls, then puts it on its floor. Enemy types 1, 41 and 45 find
   their floor with Enemy_UpdateFloorAndSlope.
   Both games. */
void Enemy_MoveAllOntoFloor(void) {
    Thing *t;
    u8 kind;

    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->moveFlags & 0x20) {
            t->pos[0] += t->carryMove[0];
            t->pos[1] += t->carryMove[1];
            t->pos[2] += t->carryMove[2];
        } else {
            Char_MoveCollSphere(t);
        }
        switch (t->kind) {
        case 1:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD44, 0xD5C));
            break;
        case 0x29:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD38, 0xD50));
            break;
        case 0x2D:
            Enemy_UpdateFloorAndSlope(t, (s8 *)t + VER(0xD24, 0xD3C));
            break;
        default:
            Char_FindFloor(t, t->pos, 0xFF);
            if (t->floorKind == 1) {
                t->floorY = Coll_GetFloorHeight(t->pos, &kind, 1);
            }
            if (t->noFloor == 0) {
                t->pos[1] = t->floorY;
            }
            break;
        }
    }
}

/* Picks at random one of the ids in a list (ended by 0xFFFF) out of the first 16 that a motion lookup accepts for the
   enemy; 0 when it accepts none.
   Both games. */
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list) {
    u16 ok[16];
    s32 n = 0;

    while (*list != 0xFFFF && n < 16) {
        if (lookup_actor_motion_variant_through_current_descriptor_adapter_candidate(t, *list) != 0) {
            ok[n++] = *list;
        }
        list++;
    }
    if (n != 0) {
        n = ok[random_number(1) % n];
    }
    return n;
}

/* Counts frames for an enemy that this machine runs and returns 1 once a second, 0 otherwise.
   Both games. */
s32 Enemy_TickEverySecond(Thing *t) {
    u8 n;

    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    n = t->hasGoal + 1;
    t->hasGoal = n;
    if (n > 60 / gFrameStep) {
        t->hasGoal = 0;
        return 1;
    }
    return 0;
}
