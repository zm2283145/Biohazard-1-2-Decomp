// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_10.c */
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
extern s16 D_0023C034;          /* (a shared loop counter) */
extern u8 D_007092A0[][5];      /* per variation: each layer's motion bank */
void activate_actor_animation_track_banks(Thing *t);
void func_006D3800(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start);
#ifdef VERSION_F2
extern s16 D_00709504[][3];     /* per motion: its id (and two more values) */
void func_006DDD20(Thing *t);
s32 tick_actor_animation_tracks_candidate(void *t, f32 speed);
#endif

#ifndef VERSION_F2
u8 D_007092A0[3][5] = {
    {0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0},
    {0, 1, 1, 1, 1},
};
#endif

#ifdef VERSION_F2
u8 D_007092A0[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};
#endif

/* func_006C4300 for another kind: func_006D3800, the banks from D_007092A0[set], then
   func_006D3880 and activate_actor_animation_track_banks. File 2 calls func_006DDD20 first instead, and when
   the motion asked for (by D_00709504) already plays, only ticks it.
   Both games. */
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
#ifdef VERSION_F2
    func_006DDD20(t);
    /* File 2 only ticks the motion when it is already the one asked for. */
    if ((u16)t->layers[0].motion != D_00709504[motion][0]) {
        for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
            t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
        }
        func_006D3880(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
#else
    func_006D3800(t, motion, set, start, blend);
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
    }
    func_006D3880(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
#endif
}
