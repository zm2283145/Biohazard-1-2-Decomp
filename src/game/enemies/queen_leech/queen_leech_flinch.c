/* BOTH GAMES | game > enemies > queen leech > queen_leech_flinch.c */
/* Queen leech (type 19): its reaction to a hit (QueenLeech_Flinch). */

#include "common.h"
#include "thing.h"

extern f32 gEnemySpeeds[][3];

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_RunHitReaction(Thing *t, s32 a);
void QueenLeech_StartMotion(Thing *t, s32 a, s32 b, s32 c, f32 d);
void QueenLeech_ChooseNext(Thing *t, s32 a);

/* Action 3, steps 0, 1 and 3 to 6. Reacts to a hit: plays motion 0xC at its speed, then goes on to the next action.
   Both games. */
void QueenLeech_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        QueenLeech_StartMotion(t, 0xC, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]) != 0) {
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}
