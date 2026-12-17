// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_10.c */
/* The room's things: the enemies (and such) its enemy sets place, from the pool D_003FFCA0. */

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
extern u8 D_007092A0[][5];      /* per variation: each layer's motion bank */
void activate_actor_animation_track_banks(Thing *t);
void func_006D3800(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_006C4300 for another kind: func_006D3800, the banks from D_007092A0[set], then
   func_006D3880 and activate_actor_animation_track_banks. */
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D3800(t, motion, set, start, blend);
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
    }
    func_006D3880(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* Picks a near or far (>120) action triple from D_007093F0 and sets a random wait from D_0023B3D0. */
s32 Scr_PickRangeAction(Enemy *e) {
    RangeActionView *v = (RangeActionView *)e;
    u8 farBand;

    if (func_006D4380(e) != 0) {
        return 0;
    }
    farBand = !(v->targetDist <= 120.0f);
    D_0023C02C = random_number(1) & 0xF;
    if (D_007093F0[v->kind][farBand][D_0023C02C][0] == 0xFF) {
        v->retryWait = VER(180, 60) / D_0023BF7C;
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
    v->waitFrames = v->waitFrames / D_0023BF7C;
    return 1;
}

#ifndef VERSION_F2
/* Records absent playable character indices in D_0048BE70.unkD8 and remaps placeholder NPC and spawn models. */
s32 Scr_RemapAbsentChars(void) {
    s32 j;
    s32 i;
    s32 out;
    s32 present;

    out = 0;
    for (i = 0; i < 8; i++) {
        present = 0;
        for (j = 0; j < D_0023BE14; j++) {
            if ((u8)D_00476DD0[j].character == i) {
                present = 1;
            }
        }
        if (present == 0) {
            D_0048BE70.unkD8[out] = i;
            out++;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_003614F0[i].active != 0 && D_003614F0[i].model >= 200) {
            D_003614F0[i].model = D_0048BE70.unkD8[D_003614F0[i].model - 200] + 200;
        }
    }
    for (j = 0; j < 128; j++) {
        for (i = 0; i < 4; i++) {
            if (D_0048A010[j][i].model >= 200 && D_0048A010[j][i].model != 0xFFFF) {
                D_0048A010[j][i].model = D_0048BE70.unkD8[D_0048A010[j][i].model - 200] + 200;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        if (D_0071A030[i].type == 1 && D_0071A030[i].variant >= 60 && D_0071A030[i].variant < 70) {
            D_0071A030[i].variant = D_0048BE70.unkD8[D_0071A030[i].variant - 60] + 70;
        }
    }
    return 0;
}
#endif
