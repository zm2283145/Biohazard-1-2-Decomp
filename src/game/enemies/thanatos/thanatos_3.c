/* BOTH GAMES | game > enemies > thanatos > thanatos_3.c */
/* GAME.BIN: the start of an enemy set's route through the rooms, and steps of several enemies. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

extern s16 D_00707EBE[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

/* Plays motion 0x10 (turning the actor around when one motion had passed frame 40), then moves it on at the motion's
   event bit 0x40.
   Both games. */
void tick_actor_6f18a0_primary_three_fixed(Thing *t) {
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            }
        }
        func_006C4300(t, 0x10, 0, 0.0f, 10.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}
