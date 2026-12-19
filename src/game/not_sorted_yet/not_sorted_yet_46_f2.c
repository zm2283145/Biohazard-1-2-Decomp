/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_46_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"

s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void f2_func_00687AD0(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006F1F50(ActorF2 *a, s32 x);
void func_006F1CB0(ActorF2 *a, s32 x, s32 y);

extern EnemySet gEnemySets[];
extern Vec3 D_0074E9C8;
void func_006F1C10(ActorF2 *a, s32 slot, Vec3 *pos);

/* The same as Zombie_PauseTick, but the second timer ends at zero instead of below it.
   File 2 only. */
void Zombie_PauseTickEndAtZero(ActorF2 *a) {
    s16 left;

    left = a->timer0 - 1;
    a->timer0 = left;
    if (left <= 0) {
        a->timer0 = 0;
    }
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left <= 0) {
        Enemy_EndAction(a);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2 && a->timer0 <= 0) {
        f2_func_00687AD0(a);
    }
}

/* Action handler for an enemy that drops in: step 0 starts motion 1, step 1 plays it until frame 16 and step 2
   lowers the enemy by 5 a frame until it reaches the floor, then goes to action 4, step 1.
   File 2 only. */
void Enemy_FallToFloorAction(ActorF2 *a) {
    f32 y;
    f32 lim;

    a->noHitTimer = 0xFF;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->contactFlags |= 1;
        func_006F1F50(a, 1);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->motionTracks < 16.0f)) {
            a->act[2]++;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        lim = a->floorY;
        y = a->pos[1] - 5.0f;
        a->pos[1] = y;
        if (y <= lim) {
            a->pos[1] = a->floorY;
            func_006F1CB0(a, 4, 1);
        }
        break;
    }
}

/* Action handler that brings an enemy back: steps 0 and 1 play motion 2, step 2 fades it out by 8 a frame, and step
   3 puts it at a fixed spot with full health, clears its set's dead flag and lets the next action be picked. Step 5
   hides it and goes on to step 3.
   File 2 only. */
void Enemy_ReappearAction(ActorF2 *a) {
    Vec3 pos;
    u8 val;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        func_006F1F50(a, 2);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
        }
        break;
    case 2:
        if (a->unkCE4 < 8) {
            a->act[2]++;
            a->unkCE4 = 0;
            a->visible = 0;
            a->unkCE4 = 0xFF;
        } else {
            a->unkCE4 -= 8;
        }
        val = a->unkCE4;
        a->unkCE6 = val;
        a->unkCE5 = val;
        a->unkCE7 = val;
        break;
    case 3:
        pos = D_0074E9C8;
        a->visible = 1;
        slot = a->unkBB0;
        gEnemySets[slot].dead = 0;
        *(Vec3 *)a->pos = pos;
        a->hp = a->maxHp;
        a->timer2 = 0;
        func_006F1C10(a, slot, &pos);
        break;
    case 5:
        a->act[2] = 3;
        a->visible = 0;
        func_006F1F50(a, 2);
        break;
    }
}
