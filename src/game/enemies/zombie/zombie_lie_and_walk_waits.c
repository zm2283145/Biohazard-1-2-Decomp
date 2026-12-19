/* BOTH GAMES | game > enemies > zombie > zombie_lie_and_walk_waits.c */
/* Zombie (type 1), both games: two short waits, lying for ten updates (Zombie_LieForTenUpdates) and walking toward
   its route goal until its wait ends (Zombie_WalkRouteGoalUntilWait). */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;
extern Speed12 gEnemySpeeds[];
void activate_actor_animation_track_banks(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_ChooseAfterGetUp(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Enemy_SaveStateAndEndAction(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s32 step);

/* Plays its lying motion for ten updates, then picks what to do next.
   Both games. */
void Zombie_LieForTenUpdates(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0xA;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Walks the zombie toward its route goal until its wait ends, then picks what to do next; when it has a target it
   goes on to the next sub-step.
   Both games. */
void Zombie_WalkRouteGoalUntilWait(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy_SaveStateAndEndAction(t);
    } else {
        Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
        if (t->enemyFlags & 0x800) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}
