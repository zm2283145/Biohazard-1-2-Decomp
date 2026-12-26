/* FILE 2 ONLY | game > enemies > zombie > zombie_lie_downed_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner
   allows it) and, at step 3, refills its health and goes back to its saved state. */

#include "zombie_lie_downed_decls.h"

/* Action 4, step 0: a File 1 zombie lies on the floor after it was put down. Pieces:
     0  it lies down (motion 0x32) and forgets its targets; a dead one goes to piece 3
     1  it lies still until its get-up wait (timer1, set by Zombie_SetWait from its difficulty) is over, then gets up
        (action 4, step 1, Zombie_GetUpPoseA) on the machine that runs it; when timer0 is over first, piece 2
     2  it twitches (plays the lying motion once), then lies still again for 1 to 3 seconds (piece 1)
     3  dead, it lies still until its enemy set's timer slot is free (gEnemySetTimer 0xFF); then, on the machine that
        runs it, it comes back to life at full health, gets up (action 4, step 1) and the others are told
     5, 6  lie dead (to piece 3) or alive with a new get-up wait (to piece 1); other code sets these two pieces
   Players' aim and partners skip it; a dead one cannot be hit. You see it lie twitching, then rise.
   Runs every frame it is in action 4 (Zombie_Downed), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Zombie_LieDowned(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4; /* nothing can hit it as it moves */
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off: a later hit tints its model again */
    switch (t->act[2]) {
    case 0: /* piece 0: lie down (motion 0x32), forgetting its targets; a dead one goes to piece 3 */
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) { /* it went down while getting up: blend into lying */
            Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        } else {
            Zombie_SetMotion(t, VER(0x32, 0x12), 0);
        }
        activate_actor_animation_track_banks(t); /* mark every animation layer to start over */
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1: /* piece 1: lie still; get up when the get-up wait (timer1) is over, else twitch when timer0 is */
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySets[t->set].dead = 0;
            Enemy_EnterState(t, 4, 1); /* to Zombie_GetUpPoseA */
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f); /* speed 0: hold the animation on its frame */
        return;
    case 2: /* piece 2: twitch (play the lying motion once), then back to piece 1 for 1 to 3 seconds */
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
                Enemy_EnterState(t, 4, 1);
            }
        }
#else
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySets[t->set].dead = 0;
                Enemy_EnterState(t, 4, 1); /* to Zombie_GetUpPoseA */
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
#endif
        break;
    case 3: /* piece 3: dead, held still; when its set's timer slot is free (0xFF), it comes back to life */
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = D_0071A04E[t->set].v; /* full health: its set's maxHp (byte 0x1E) */
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = ZOMBIE_ACT_DOWNED;
                t->act[1] = 1; /* get up (Zombie_GetUpPoseA) */
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3); /* tell the others: it gets up */
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 5: /* piece 5 (set by other code): lie dead (piece 3) */
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        t->posture = 2;
#ifdef VERSION_F2
        func_00687210(t, 0, 1);
        t->unkD45 = 2;
#endif
        break;
    case 6: /* piece 6 (set by other code): lie alive (piece 1), with a get-up wait by difficulty */
        t->act[2] = 1;
        t->timer1 = Enemy_ScaleDifficultyWait(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        t->posture = 2;
#ifdef VERSION_F2
        func_00687210(t, 0, 1);
        t->unkD45 = 2;
#endif
        break;
    }
}
