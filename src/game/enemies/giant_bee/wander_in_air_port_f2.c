/* FILE 2 ONLY | game > enemies > giant bee > wander_in_air_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The giant bee (enemy type 6): wandering in the air, dying in the air (File 1), and taking a hit.

   How the games differ: File 2's death in the air is still in assembly.

   Games: Both games.
   Versions: Japanese. */

#include "vu0.h"
#include "giant_bee.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* Action 1, step 11: the bee wanders in the air. Every 20 frames it picks a new turn: straight on half the time, else
   about 2.8 degrees a frame (0x200) to one side or the other (table D_23B060). It keeps 200 to 300 units
   above the floor and flies forward by D_006FC1F8 each frame. When someone catches its interest it chases
   them (action 1, step 4); when it meets a wall it lands on it (action 1, step 6).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start; 1 pick a turn, running on into 2; 2 fly.
   Name: worked out from what it does.

   How the games differ: File 2 looks for a wall only when the bee's unk5 (a byte from its enemy set, not known yet) is
   0.

   Games: Both games.
   Versions: Japanese. */
#if 0
void GiantBee_WanderInAir(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    f32 zero[3] = { 0.0f, 0.0f, 0.0f };
    Vec3 off;
    u8 pick;

    t->noFloor = 1; /* it is not put on the floor */
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        /* Fly from frame 48 and take the first step forward along its heading. */
        t->act[2]++; /* on to the next piece */
        t->posture = 3; /* in the air */
        GiantBee_PlayMotion(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        off = D_006FC1F8;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    case 1:
        /* Pick a turn for the next 20 frames: 0 straight, 1 left or 2 right (odds 4, 2, 2 in 8). */
        t->act[2]++; /* on to the next piece */
        pick = D_23B060[random_number(1) & 7];
        switch (pick) {
        case 0:
            t->spin[1] = 0;
            break;
        case 1:
            t->spin[1] = 0x200;
            break;
        case 2:
            t->spin[1] = -0x200;
            break;
        }
        t->timer1 = 20;
        /* fall through: piece 1 runs on into piece 2 in the same frame */
    case 2:
        /* Turn; over a floor, keep 200 to 300 units above it. */
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->rot[1] += t->spin[1];
        if (t->floorKind != FLOOR_KIND_NONE) {
            if (!(200.0f + bee->lowerHeight < t->pos[1])) {
                t->pos[1] += 10.0f;
            } else if (300.0f + bee->lowerHeight <= t->pos[1]) {
                t->pos[1] -= 10.0f;
            }
        }
        /* Someone with 250 interest or more: chase. A wall within about 107 units: face it and land on it. When the
           20 frames are up: pick a new turn. */
        if (Thing_PickTarget(t, 250) != 0) {
            GiantBee_StartAction(t, 1, 4);
            return;
        }
        if (VER_LABEL(1, t->unk5 == 0) && GiantBee_FindWallAhead(
                t, &bee->refVec, &bee->contact, 0, D_00239E60) != 0) {
            t->rot[1] = func_00346C50(&bee->refVec.x, zero);
            GiantBee_StartAction(t, 1, 6);
        } else if (--t->timer1 <= 0) {
            t->act[2] = 1;
        }
        /* Fly forward along its heading (two pi / 65536 turns its angle into radians). */
        off = D_006FC1F8;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    }
}
#endif

/* Action 3, step 10: a bee killed in the air falls (motion 0x10), lands on the floor (motion 0x13), plays its death
   motion (0x16) and goes to action 4: step 2 (respawn) when its set's respawn byte is 1, else step 0 (fade away).
   With no floor below it, it falls for 40 frames and then lands where it is.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start the fall; 1 until frame 18; 2 drop; 3 land; 4 die; 5 fall with no floor.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void GiantBee_DieInAir(Thing *t) {
    BeeTail *bee = (BeeTail *)t;

    t->moveFlags |= MOVE_NO_HITS; /* for this frame */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 1; /* players' aim skips it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        GiantBee_PlayMotion(t, 0x10, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        /* At frame 18: drop to a floor, or fall on for 40 frames when there is none. */
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == FLOOR_KIND_NONE) {
                t->act[2] = 5;
                t->timer1 = 40;
            } else {
                t->act[2]++; /* on to the next piece */
            }
#ifdef VERSION_F2
            GiantBee_NoteWaterBelow(t);
#endif
        }
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        /* About 45 units above the floor: it stands on it and lands. Never below the floor. */
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(D_00239E5C + bee->lowerHeight < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = D_00239E5C + bee->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        if (!(bee->lowerHeight < t->pos[1])) {
            t->pos[1] = bee->lowerHeight;
        }
#ifdef VERSION_F2
        GiantBee_PlaySplashSound(t);
#endif
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4:
        /* The death motion has ended: respawn or fade away. */
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->timer1 > 0) {
            t->timer1--;
            break;
        }
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->visible = 0;
            t->noFloor = 0;
            if (gEnemySets[t->set].respawn == 1) {
                GiantBee_StartAction(t, 4, 2);
            } else {
                GiantBee_StartAction(t, 4, 0);
            }
        } else {
            t->color[0] -= 8;
        }
        t->color[3] = t->color[1] = t->color[2] = t->color[0];
#else
        if (--t->timer1 <= 0) {
            t->act[2] = 3;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
#endif
        break;
    }
}

/* The bee answers a hit. It finds who hit it, plays the hit's effect and takes the damage. A hit that kills it starts
   its death step (GiantBee_ChooseHitStep); one it lives through starts its hurt step (GiantBee_StartHitReaction). Hit
   again while hurt it only shakes (a random knockback pair from D_23B058); hit while down it starts action
   3, step 0. A kill marks its enemy set dead and starts the set's timer at step 2 (respawn 1) or step 0.

   When the game runs it: from the bee's update when a hit is waiting. In: t, the bee. Out: always 1.
   Name: worked out from what it does.

   How the games differ: File 1 stops after a hit while hurt; File 2 goes on to mark a kill there too.

   Games: Both games.
   Versions: Japanese. */
#if 0
s32 GiantBee_TakeHit(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Thing *attacker;
    s32 res;
    s32 sub;

    /* Who hit it; a grab is let go (6 tells the attacker). */
    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        attacker->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 6); /* the hit's effect, for enemy type 6 */
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)attacker); /* resets a counter of the attacker's (not known yet) */
    }
    /* res: 1 killed, else 0 (reaching the knock-down limit, 2, counts as 0 here). */
    res = (s8)Enemy_ApplyHitDamage(t, attacker, 100); /* knock-down limit 100 */
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023B090[0];
    if (t->act[0] == GIANT_BEE_ACT_ATTACK) {
        /* Hit while attacking: whoever it held is let go and the hit is reported online. */
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            GiantBee_StartHitReaction(t, t->hitStrength);
        }
    } else if (t->act[0] == GIANT_BEE_ACT_HURT) {
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            Knockback_StartRandomPair(D_23B058, (Knock *)bee->knocks);
        }
#ifndef VERSION_F2
        return 1; /* File 2 goes on to the death check */
#endif
    } else if (t->act[0] == GIANT_BEE_ACT_DOWN) {
        t->act[0] = GIANT_BEE_ACT_HURT;
        t->act[1] = 0;
    } else {
        if (res != 0) {
            GiantBee_ChooseHitStep(t);
        } else {
            GiantBee_StartHitReaction(t, t->hitStrength);
        }
    }
    /* Killed: mark its set dead and start the set's timer. */
    if ((s8)res == 1) {
        if (gEnemySets[t->set].respawn == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate((Thing *)t, sub);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}
#endif
