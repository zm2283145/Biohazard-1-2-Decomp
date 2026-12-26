// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > nearness_lists.c */
/* GAME.BIN: how far players, NPCs and enemies are from each other, worked out anew each frame. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "npc.h"
#include "model.h"
#include "relation.h"
#include "nearness_lists.h"

/* The matrix position of bone i of a model.
   Both games. */
#define BONE_POS(m, i) (*(Vec3 *)(((SkeletonModel *)(m))->bones[i] + 0x30))

/* Where an enemy is aimed at: its bone unk551, or where it stands when its model has no bones.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the place is read as a Vec3
   of its own; read as the enemy's pos its address would be kept for both uses.
   Games: Both games.
   Versions: Japanese.
   Both games. */
static inline void get_enemy_target(Thing *t, Vec3 *out) {
#ifdef VERSION_F2
    if (t->model == NULL) {
        *out = ((PlacedThing *)t)->pos;
        return;
    }
#endif
    if (((SkeletonModel *)t->model)->bones[0] != NULL) {
        *out = BONE_POS(t->model, t->unk551);
    } else {
        *out = ((PlacedThing *)t)->pos;
    }
}

/* Works out who is how far from whom, in which direction and out of whose sight: the players from each other (offline),
   from the enemies and from the NPCs, and the NPCs from the enemies. Then sorts for each one the others in its room,
   nearest first (0xFF ends a list).
   Both games. */
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void) {
    s32 count[68];
    f32 rows[68][68];
    f32 cols[68][68];
    Vec3 to;
    Vec3 from;
    s32 grid;
    f32 d;
    s32 nrows;
    s32 i;
    s32 j;

    if (is_session_offline() == 1) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                gCharRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gPlayers[j].pos);
                gCharRelations[i][j].angle = Geom_HeadingTo(gPlayers[i].pos, gPlayers[j].pos);
            }
        }
    }

    nrows = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 50; j++) {
            gEnemiesNearPlayer[i][j]  = gPlayersNearEnemy[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++, nrows++) {
        count[i] = 0;
        if (gPlayers[i].active != 0) {
            from = BONE_POS(gPlayers[i].model, 11);
            for (j = 0; j < 50; j++) {
                if (gPlayers[i].room == gEnemyPool[j].room && gEnemyPool[j].active != 0 &&
                    !(gEnemyPool[j].enemyFlags & 0x100)) {
                    gEnemiesNearPlayer[nrows][count[i]] = j;
                    gPlayersNearEnemy[count[i]][nrows] = i;
                    d = gPlayerRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gEnemyPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    get_enemy_target(&gEnemyPool[j], &to);
                    gPlayerRelations[i][j].angle = Geom_HeadingTo((f32 *)&from, (f32 *)&to);
                    if (!(gPlayerRelations[i][j].dist < 3000)) {
                        gPlayerRelations[i][j].hidden = 1;
                    } else {
                        gPlayerRelations[i][j].hidden =
                            Coll_IsBlockedOnGrid0((f32 *)&from, (f32 *)&to, 0x4FFFF, 0, &grid);
                    }
                    if (from.y > to.y) {
                        to.y += 1.0f;
                    } else {
                        to.y -= 1.0f;
                    }
                    gPlayerRelations[i][j].unk7 = Coll_IsLineBlocked((f32 *)&from, (f32 *)&to, 0xFF, 0x81);
                    count[i]++;
                }
            }
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], gEnemiesNearPlayer[i]);
            Rel_SortByDistance(cols[j], nrows, gPlayersNearEnemy[j]);
        }
    }

    nrows = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 50; j++) {
            gEnemiesNearNpc[i][j]  = gNpcsNearEnemy[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 10; i++, nrows++) {
        count[i] = 0;
        if (gNpcPool[i].active != 0) {
            from = BONE_POS(gNpcPool[i].model, 11);
            for (j = 0; j < 50; j++) {
                if (gNpcPool[i].room == gEnemyPool[j].room && gEnemyPool[j].active != 0 &&
                    !(gEnemyPool[j].enemyFlags & 0x100)) {
                    gEnemiesNearNpc[nrows][count[i]] = j;
                    gNpcsNearEnemy[count[i]][nrows] = i;
                    d = gNpcRelations[i][j].dist = flvecCalcDistance(gNpcPool[i].pos, gEnemyPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    get_enemy_target(&gEnemyPool[j], &to);
                    gNpcRelations[i][j].angle = Geom_HeadingTo((f32 *)&from, (f32 *)&to);
                    gNpcRelations[i][j].hidden = 0;
                    gNpcRelations[i][j].unk7 = 0;
                    count[i]++;
                }
            }
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], gEnemiesNearNpc[i]);
            Rel_SortByDistance(cols[j], nrows, gNpcsNearEnemy[j]);
        }
    }

    nrows = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            gNpcsNearPlayer[i][j] = gPlayersNearNpc[j][i] = 0xFF;
        }
    }
    for (i = 0; i < 8; i++) {
        count[i] = 0;
        if (gPlayers[i].active != 0) {
            for (j = 0; j < 10; j++) {
                if (gPlayers[i].room == gNpcPool[j].room && gNpcPool[j].active != 0) {
                    gNpcsNearPlayer[nrows][count[i]] = j;
                    gPlayersNearNpc[count[i]][nrows] = i;
                    d = gPlayerNpcRelations[i][j].dist = flvecCalcDistance(gPlayers[i].pos, gNpcPool[j].pos);
                    cols[count[i]][nrows] = d;
                    rows[nrows][count[i]] = d;
                    gPlayerNpcRelations[i][j].angle = gPlayers[i].unk92 - gNpcPool[j].unk92;
                    gPlayerNpcRelations[i][j].hidden = 0;
                    count[i]++;
                }
            }
            nrows++;
        }
    }
    for (i = 0; i < nrows; i++) {
        for (j = 0; j < count[i]; j++) {
            Rel_SortByDistance(rows[i], count[i], gNpcsNearPlayer[i]);
            Rel_SortByDistance(cols[j], nrows, gPlayersNearNpc[j]);
        }
    }
}
