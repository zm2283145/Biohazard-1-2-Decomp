// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > targeting > player_choice_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's enemies choose a player to go for, and turn towards a place. */

#include "common.h"
#include "player_choice_f2.h"

/* Indexed by target choice and enemy set row. For choice 1, a leading 4
   switches to choice 2 and the four priorities follow that marker. */
u8 D_0073C220[3][8][5] = {
    {
        {0, 1, 2, 3, 0xFF},
        {3, 2, 1, 0, 0xFF},
        {1, 3, 0, 2, 0xFF},
        {2, 1, 3, 0, 0xFF},
        {0, 1, 2, 3, 0xFF},
        {3, 2, 1, 0, 0xFF},
        {1, 3, 0, 2, 0xFF},
        {2, 1, 3, 0, 0xFF},
    },
    {
        {0, 1, 2, 3, 4},
        {3, 2, 1, 0, 4},
        {1, 3, 0, 2, 4},
        {2, 1, 3, 0, 4},
        {4, 0, 1, 2, 3},
        {4, 3, 2, 1, 0},
        {4, 1, 3, 0, 2},
        {4, 2, 1, 3, 0},
    },
    {
        {0, 1, 2, 3, 0xFF},
        {3, 2, 1, 0, 0xFF},
        {1, 3, 0, 2, 0xFF},
        {2, 1, 3, 0, 0xFF},
        {0, 1, 2, 3, 0xFF},
        {3, 2, 1, 0, 0xFF},
        {1, 3, 0, 2, 0xFF},
        {2, 1, 3, 0, 0xFF},
    },
};

u16 D_0073C2D0[96] = {
    0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    300, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,   0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Picks a player as the target, by the order the enemy wants them in; at once when one is near who does not have status
   flag 0x800.
   Runs when Thing_PickTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_PickBestPlayer(ActorF2 *t, s16 range) {
    s8 ok[4];
    s16 i;
    s16 j;
    DrawObjFull *player;
    f32 dist;

    for (i = 0; i < 4; i++) {
        ok[i] = 0;
    }
    if (*(s16 *)&t->padC4E[2] == 0) {
        for (i = 0; i < 4; i++) {
            ok[i] = Enemy_CanTargetPlayerF2(t, t->unkBCE[i]);
            player = &gPlayers[t->unkBCE[i]];
            if (ok[i] == 1) {
                dist = Thing_MeasurePlayerDistance((Thing *)t, t->unkBCE[i]);
                dist -= (f32)(u32)D_0073C2D0[t->kind];
                if (!(100.0f < dist)) {
                    if (!(player->status & 0x800)) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBCE[i];
                        for (j = 0; j < 4; j++) {
                            t->unkC00[j] = 0;
                        }
                        t->unkC00[D_0023BEF0] = 0x1FFF;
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
                ok[i] = Enemy_CanTargetPlayerF2(t, t->unkBCE[i]);
                if (ok[i] == -1) {
                    break;
                }
            case 1:
            default:
                player = &gPlayers[t->unkBCE[i]];
                if (range < t->unkC00[t->unkBCE[i]]) {
                    D_0024B13C = player->pos[1] - t->pos[1];
                    if (D_0024B13C < 0.0f) {
                        D_0024B13C = D_0024B13C * -1.0f;
                    }
                    if ((t->enemyFlags & 0x40) || D_0024B13C < 170.0f) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBCE[i];
                        return;
                    }
                }
                break;
            }
        }
    }
}

/* Loads the order in which the enemy wants the players, from the row of its set; from row 0 when we play alone.
   Runs when Placement_CreateRoomEnemies calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy_LoadTargetPriorities(ActorF2 *t) {
    u8 row = D_00760672[t->set].v;
    s16 i;
    s16 j;

    if (get_session_mode_byte() == 0) {
        row = 0;
    }
    switch (t->padBBC[0]) {
    case 0:
    case 4:
        for (i = 0; i < 4; i++) {
            t->unkBCE[i] = D_0073C220[0][row][i];
        }
        break;
    case 1:
        if (D_0073C248[row][0] == 4) {
            t->padBBC[0] = 2;
            for (i = 1, j = 0; i < 5; i++, j++) {
                t->unkBCE[j] = D_0073C220[1][row][i];
            }
        } else {
            for (i = 0; i < 4; i++) {
                t->unkBCE[i] = D_0073C220[1][row][i];
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            t->unkBCE[i] = D_0073C220[2][row][i];
        }
        break;
    }
}

/* How far an enemy is to turn this frame towards a place: at once when it is out of view or a wall is in the way, else
   every `frames` frames. Notes the angle, and whether the place is hidden (-1: to its left).
   Runs when Caterpillar_ChaseTarget, Caterpillar_CrawlAfterTarget, Caterpillar_CrawlAlongRoute and 28 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 frames) {
    SeePos p = *(SeePos *)goal;
    s16 ang[4];
    s16 turn;
    f32 dx;
    f32 dz;
    f32 d;

    t->targetHidden = 0;
    if ((s8)Thing_IsInView(t, p.v, view) == 0) {
        t->targetHidden = 1;
        t->timer3 = 1;
    }
    if (t->wallFlags) {
        t->timer3 = 1;
    }
    if (--t->timer3 <= 0) {
        dx = p.v[0] - t->pos[0];
        dz = p.v[2] - t->pos[2];
        d = Math_SafeSqrt(dx * dx + dz * dz);
        t->timer3 = frames;
        turn = derive_positive_counter(d, D_002492C0, step);
        Geom_PitchAndHeadingTo(ang, t->pos, p.v);
        t->targetAngle = ang[1];
        turn = Enemy_GetTurnStep(t->rot[1], t->targetAngle, turn);
        if ((s8)t->targetHidden != 0 && turn < 0) {
            *(s8 *)&t->targetHidden = -1;
        }
        return turn;
    }
    return 0;
}
