/* FILE 2 ONLY | game > enemies > zombie > zombie_lie_then_get_up_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Action 4 (down): lies in its waiting motion; when its enemy set's timer runs out it gets up (action 4, step 3). */

#include "zombie_lie_then_get_up_decls.h"

/* Action 4 (down): lies in its waiting motion; when its own wait (timer1) runs out it gets up (action 4 step 3,
   Zombie_GetUpNoBlend). A zombie with no health left waits until its enemy set's timer reads 0xFF (gEnemySetTimer:
   ready to come back), then comes back with the health its set's record keeps (D_0071A04E). Between plays it rests 1
   to 3 seconds ((a random 0 to 119, plus 60) sixtieths, divided by gFrameStep).
   Runs every frame it is in action 4 (Zombie_Downed), step 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Zombie_LieThenGetUp(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) {
            Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        } else {
            Zombie_SetMotion(t, VER(0x33, 0x13), 0);
        }
        activate_actor_animation_track_banks(t); /* mark every animation layer to start over */
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySets[t->set].dead = 0;
            Enemy_EnterState(t, 4, 3); /* to Zombie_GetUpNoBlend */
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f); /* speed 0: hold the animation on its frame */
        return;
    case 2:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
#ifdef VERSION_F2
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterState(t, 4, 3);
                tick_actor_animation_tracks_candidate(t, 0.0f);
            }
        }
#else
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterState(t, 4, 3); /* to Zombie_GetUpNoBlend */
                tick_actor_animation_tracks_candidate(t, 0.0f); /* speed 0: hold the animation on its frame */
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
#endif
        break;
    case 3:
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = D_0071A04E[t->set].v;
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = ZOMBIE_ACT_DOWNED;
                t->act[1] = 3;
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5:
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        t->posture = 1;
#ifdef VERSION_F2
        func_00687210(t, 1, 1);
        t->unkD45 = 2;
#endif
        break;
    case 6:
        t->act[2] = 1;
        t->timer1 = Enemy_ScaleDifficultyWait(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        t->posture = 1;
#ifdef VERSION_F2
        func_00687210(t, 1, 1);
        t->unkD45 = 2;
#endif
        break;
    }
}
