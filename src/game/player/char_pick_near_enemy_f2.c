// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_pick_near_enemy_f2.c */
#define UPSTREAM_F2_PORT 1
/* The enemy a File 2 character goes for. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_pick_near_enemy_f2.h"

u16 D_00728FA0[24] = {
    0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0, 0, 0, 0,
    0,      0,      0,      0x4220, 0,      0x4316, 0,      0,      0, 0, 0, 0,
};

/* Where an enemy's middle is: its part of that name, or its own place.
   File 2 only. */
static inline f32 *Enemy_GetMiddle(ActorF2 *e) {
    if (e->model == NULL) {
        return e->pos;
    }
    if (((PartsModel *)e->model)->part[0] != NULL) {
        return ((PartsModel *)e->model)->part[e->unk54D]->m[3];
    }
    return e->pos;
}

/* The nearest enemy within `range` that the character sees, near enough in height and to the front, and keeps its set;
   NULL when there is none.
   Runs when Char_PickAimTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
ActorF2 *Char_PickEnemyInReach(ActorF2 *o, f32 range) {
    Relation *rel;
    u8 *ids;
    u8 i;
    ActorF2 *e;
    u8 id;
    f32 *at;
    ActorF2 *lock;
    TargetLock *l = (TargetLock *)o;

    if (is_session_offline() == 1 && o->type == ACTOR_TYPE_PLAYER && o->unkBB4 != 0 && (lock = l->lock) != NULL) {
        if ((u8)gPlayerRelations[o->kind][((Thing *)lock)->index].hidden != 0 ||
            (u8)gPlayerRelations[o->kind][((Thing *)lock)->index].unk7 != 0) {
            o->unkCE4 = 0xFF;
            return NULL;
        }
        o->unkCE4 = lock->set;
        return l->lock;
    }
    i = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        ids = gEnemiesNearPlayer[o->kind];
        rel = gPlayerRelations[o->kind];
    } else {
        ids = gEnemiesNearNpc[o->kind];
        rel = gNpcRelations[o->kind];
    }
    for (; ids[i] != 0xFF && i < 50; i++) {
        id = ids[i];
        e = (ActorF2 *)&gEnemyPool[id];
        if (e->enemyFlags & 1) {
            continue;
        }
        if (rel[id].dist <= range) {
            at = Enemy_GetMiddle(e);
            switch (e->kind) {
            default:
                if (!(at[1] - o->pos[1] <= 380.0f)) {
                    break;
                }
            case 0x19:
            case 0x2A:
            case 0x2C:
            case 0x20:
                if (o->pos[1] - at[1] <= 100.0f && (u8)rel[id].hidden == 0 &&
                    flAbs((s16)(rel[id].angle - o->rot[1])) <= (f32)D_00728FA0[o->set]) {
                    o->unkCE4 = e->set;
                    return e;
                }
            }
        }
    }
    o->unkCE4 = 0xFF;
    return NULL;
}
