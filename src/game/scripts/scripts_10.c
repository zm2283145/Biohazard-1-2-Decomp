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

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_006C4300 for another kind: func_006D3800, the banks from D_007092A0[set], then
   func_006D3880 and activate_actor_animation_track_banks.
   File 1 only. */
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D3800(t, motion, set, start, blend);
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = D_007092A0[set][D_0023C034];
    }
    func_006D3880(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}
