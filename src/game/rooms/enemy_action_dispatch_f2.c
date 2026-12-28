/* FILE 2 ONLY | game > rooms > enemy_action_dispatch_f2.c */
/* Enemy action steps of File 2 that the game reaches through a table, not through a C call.

   - run_enemy_action_handler runs the handler that the enemy's current action names (the table gEnemyActionHandlers)
     and passes the event on to the other players;
   - tick_enemy_wait_step is the step of an enemy that waits: it counts the wait down and ticks the animation. */

#include "common.h"
#include "actor_steps_f2.h"

void EnemySet_HideAndMarkDead();
void func_0055B2F0();
void func_0055B390();
void func_0055B680();

void (*gEnemyActionHandlers[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_0055B2F0, (void (*)(Enemy *t))func_0055B390, (void (*)(Enemy *t))func_0055B680,
    (void (*)(Enemy *t))func_0055B390, (void (*)(Enemy *t))EnemySet_HideAndMarkDead, NULL, NULL, NULL,
};

/* Runs the handler for an enemy's action and passes its event on; an enemy that has been hit goes to action 2 first
   when this machine owns the room.
   File 2 only. */
void run_enemy_action_handler(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    if (Enemy_IsRunByThisMachine(t) != 0 && t->hitPending != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->noHitTimer = 0xFF;
    }
    gEnemyActionHandlers[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Counts down an enemy's wait step. When the wait runs out the enemy hands its control over (bit 0x800 of its enemy
   flags) or goes on to step 1 of its action; every call also ticks its animation at the speed of its speed row.
   File 2 only. */
void tick_enemy_wait_step(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}
