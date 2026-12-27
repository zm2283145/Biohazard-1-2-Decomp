// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scr_pick_range_action.c */
/* The room's things: the enemies (and such) its enemy sets place, from the pool gEnemyPool. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "script_range_step.h"
extern s16 D_0023C034;          /* (a shared loop counter) */

u8 D_007093F0[2][2][16][4] = {
    {
        {
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 3, 0, 0},
        },
        {
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {0xFF, 0, 0, 1},
            {0xFF, 0, 0, 1},
            {0xFF, 0, 0, 1},
            {0xFF, 0, 0, 1},
            {0xFF, 0, 0, 1},
        },
    },
    {
        {
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 1, 0, 0},
            {2, 3, 0, 0},
            {2, 2, 0, 0},
            {2, 2, 0, 0},
        },
        {
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 0, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 2, 0, 0},
            {2, 2, 0, 0},
            {2, 2, 0, 0},
            {0xFF, 0, 0, 1},
            {0xFF, 0, 0, 1},
        },
    },
};

/* Picks a near or far (>120) action triple from D_007093F0 and sets a random wait from D_0023B3D0.
   Both games. */
s32 Scr_PickRangeAction(Enemy *e) {
    RangeActionView *v = (RangeActionView *)e;
    u8 farBand;

    if (func_006D4380(e) != 0) {
        return 0;
    }
    farBand = !(v->targetDist <= 120.0f);
    D_0023C02C = random_number(1) & 0xF;
    if (D_007093F0[v->kind][farBand][D_0023C02C][0] == 0xFF) {
        v->retryWait = VER(180, 60) / gFrameStep;
        return 0;
    }
    v->retryWait = 0;
    for (D_0023C034 = 0; D_0023C034 < 3; D_0023C034++) {
        v->act[D_0023C034] = D_007093F0[v->kind][farBand][D_0023C02C][D_0023C034];
    }
    v->act[2] = 0xFF;
    if (v->act[0] == 2 && v->act[1] == 3 && v->altGate != 0) {
        v->act[1] = 0;
    }
    v->waitFrames = D_0023B3D0[random_number(1) & 3];
    v->waitFrames = v->waitFrames / gFrameStep;
    return 1;
}

#ifdef VERSION_F2
/* File 2 keeps the list of absent characters 16 bytes further into the script state. */
#define ABSENT_CHARS (gScript.unkD8 + 0x10)
#else
#define ABSENT_CHARS gScript.unkD8
#endif

/* Records absent playable character indices in ABSENT_CHARS and remaps placeholder NPC and spawn models.
   Both games. */
s32 Scr_RemapAbsentChars(void) {
    s32 j;
    s32 i;
    s32 out;
    s32 present;

    out = 0;
    for (i = 0; i < 8; i++) {
        present = 0;
        for (j = 0; j < D_0023BE14; j++) {
            if ((u8)gPlayers[j].character == i) {
                present = 1;
            }
        }
        if (present == 0) {
            ABSENT_CHARS[out] = i;
            out++;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_003614F0[i].active != 0 && D_003614F0[i].model >= 200) {
            D_003614F0[i].model = ABSENT_CHARS[D_003614F0[i].model - 200] + 200;
        }
    }
    for (j = 0; j < 128; j++) {
        for (i = 0; i < 4; i++) {
            if (D_0048A010[j][i].model >= 200 && D_0048A010[j][i].model != 0xFFFF) {
                D_0048A010[j][i].model = ABSENT_CHARS[D_0048A010[j][i].model - 200] + 200;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        if (gEnemySets[i].type == 1 && gEnemySets[i].variant >= 60 && gEnemySets[i].variant < 70) {
            gEnemySets[i].variant = ABSENT_CHARS[gEnemySets[i].variant - 60] + 70;
        }
    }
    return 0;
}

#undef ABSENT_CHARS
