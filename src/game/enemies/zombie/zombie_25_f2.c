/* FILE 2 ONLY | game > enemies > zombie > zombie_25_f2.c */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "actord.h"
#include "vu0.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_EnterState(Thing *t, s32 act,
    s32 step);

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0.
   File 2 only. */
void f2_func_00682FC0(Thing *t) {
    t->noHitTimer = 0xFF;
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Plays the motion out with flag 0x20 of unk54A off, then sends the enemy to action 1, substate 0x24.
   File 2 only. */
void Zombie_ThirdGrabRelease(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EnterState(t, 1, 0x24);
        t->enemyFlags &= ~0x2000;
    }
}
