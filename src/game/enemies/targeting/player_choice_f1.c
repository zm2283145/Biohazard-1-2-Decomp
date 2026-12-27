// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > targeting > player_choice_f1.c */
/* Angles, distances and choosing who to attack: picking a player target and scoring a visible target. */

#include "common.h"
#include "enemy_targeting_f1.h"

u16 D_006FB590[96] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 400, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Picks a player target in t->unkBB6 order, or locks onto a close unflagged player when unkC32 is 0.
   File 1 only. */
void Enemy_PickBestPlayer(Thing *t, s16 range) {
    s8 ok[4];
    s16 i;
    s16 j;
    DrawObjFull *player;
    f32 dist;

    for (i = 0; i < 4; i++) {
        ok[i] = 0;
    }
    if (t->unkC32 == 0) {
        for (i = 0; i < 4; i++) {
            ok[i] = func_00604690((DrawObjFull *)t, t->unkBB6[i]);
            player = &((DrawObjFull *)gPlayers)[t->unkBB6[i]];
            if (ok[i] == 1) {
                dist = Thing_MeasurePlayerDistance(t, t->unkBB6[i]);
                dist -= (f32)(u32)D_006FB590[t->kind];
                if (!(100.0f < dist)) {
                    if (!(player->unkBA0 & 0x20000000)) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBB6[i];
                        for (j = 0; j < 4; j++) {
                            t->interest[0][j] = 0;
                        }
                        t->interest[0][D_0023BEF0] = 0x1FFF;
                        return;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (ok[i] != -1) {
            switch (ok[i]) {
            case 0:
                ok[i] = func_00604690((DrawObjFull *)t, t->unkBB6[i]);
                if (ok[i] == -1) {
                    break;
                }
                /* fallthrough */
            case 1:
            default:
                player = &((DrawObjFull *)gPlayers)[t->unkBB6[i]];
                if (range < t->interest[0][t->unkBB6[i]]) {
                    D_0023BEE8 = player->unk38[1] - t->pos[1];
                    if (D_0023BEE8 < 0.0f) {
                        D_0023BEE8 = D_0023BEE8 * -1.0f;
                    }
                    if ((t->enemyFlags & 0x40) || D_0023BEE8 < 170.0f) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBB6[i];
                        return;
                    }
                }
                break;
            }
        }
    }
}
