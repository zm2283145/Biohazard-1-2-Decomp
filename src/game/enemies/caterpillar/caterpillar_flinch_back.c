/* BOTH GAMES | game > enemies > caterpillar > caterpillar_flinch_back.c */
/* The giant caterpillar (enemy type 10).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is (0xFF:
 * just begun, the other players are still to be told). In File 1 (D_006D7470) this file holds:
 *
 *   action 1  Caterpillar_RunMoveAction, with step 0 Caterpillar_IdleStep and step 1
 *             Caterpillar_PlayMotionChain
 *   action 2  func_005A27C0
 *   action 5  func_005A28E0
 *
 * File 2 has its own versions of most of them, in src. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "caterpillar.h"

/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 as the original
   does */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern void (*jtbl_23A8C8)(Thing *t);

s32 Enemy_IsRunByThisMachine(Thing *t);

#ifndef VERSION_F2
/* The two death motions and the hit side for each row. */
CatDeathRow D_006D7540[5] = {
    { 12, 13, 0 },
    { 10, 11, 1 },
    { 6, 7, 2 },
    { 8, 9, 3 },
    { 12, 13, 4 },
};
#endif

/* Action 6: hangs hidden until its set triggers, waits out timer0, drops to the floor and plays landing motion 15.
   File 1 only. */
void Caterpillar_WaitAndDropIn(Thing *t) {
    CatView *v = (CatView *)t;

    t->moveFlags = 7;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (gEnemySets[t->set].unk2E != 0) {
            t->act[2]++;
            gEnemySets[t->set].hiddenStep = 0;
            t->unkC2B = 0;
            t->tellOthers = 0x32;
            return;
        }
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[2]++;
            v->slip[1] = -10.0f;
            t->accel[1] = -0.5f;
            return;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += v->slip[1];
        v->slip[1] += t->accel[1];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            Caterpillar_SetMotion(t, 15, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
            return;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->motionTracks[0].event & 0x40) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}

/* Action 3: flinches with motion 6 and slides backward along its hit direction for 6 game frames, then resumes idle.
   File 1 only. */
void Caterpillar_FlinchBack(Thing *t) {
    CatView *v = (CatView *)t;

    gEnemySets[t->set].dead |= 0x10;
    D_0023BE60 = t->attacker;
    switch (t->act[2]) {
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x1D;
        }
        t->act[2] = 1;
        t->timer2 = 2 / gFrameStep;
        v->slip[0] = 0.0f;
        v->slip[1] = 0.0f;
        v->slip[2] = 5.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = 0.0f;
        t->accel[2] = D_00239D50;
        Caterpillar_SetMotion(t, 6, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (--t->timer2 <= 0) {
            t->act[2]++;
            t->timer2 = 6 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer2 > 0) {
            Caterpillar_ApplyLocalDisplacement((DrawObjFull *)t);
            v->slip[2] += t->accel[2];
        } else {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}

typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} CatSetHealth;
extern CatSetHealth D_0071A04C[];
extern f32 D_00239E48;
extern f32 D_00239E4C;
void activate_actor_animation_track_banks(DrawObjFull *o);
void spawn_yaw_effects_72_73_74(Thing *t);

/* Action 4: dies. It plays the fall motion of its death row, slides back along the hit for a few frames, plays the
   dead motion, then shrinks to nothing and hides (step 0x63). Step 6 would bring it back at full size.
   File 1 only. */
void Caterpillar_DieAndShrink(Thing *t) {
    CatView *v = (CatView *)t;

    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    D_0023BE60 = t->attacker;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        Enemy_RunHitReaction(t, t->kind);
        Player_CountHit(D_0023BE60);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x42;
        }
        t->act[2] = 1;
        t->timer2 = 2 / gFrameStep;
        t->hp = -1;
        D_0071A04C[t->set].hp = -1;
        v->slip[0] = 0.0f;
        v->slip[1] = 0.0f;
        v->slip[2] = 6.0f;
        t->accel[0] = 0.0f;
        t->accel[1] = 0.0f;
        t->accel[2] = D_00239E48;
        Caterpillar_SetMotion(t, D_006D7540[v->deathRow].fallMotion, 0, 0.0f, 10.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        spawn_yaw_effects_72_73_74(t);
        break;
    case 1:
        if (--t->timer2 <= 0) {
            t->act[2]++;
            t->timer2 = 2 / gFrameStep;
        }
        return;
    case 2:
        if (--t->timer2 <= 0) {
            t->act[2]++;
        } else {
            Caterpillar_ApplyLocalDisplacement((DrawObjFull *)t);
            v->slip[2] += t->accel[2];
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer2 = 20 / gFrameStep;
            Caterpillar_SetMotion(t, D_006D7540[v->deathRow].deadMotion, 0, 0.0f, 5.0f);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer2 <= 0) {
            t->act[2]++;
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->scale[1] -= D_00239E4C;
        if (t->scale[1] <= 0.0f) {
            t->act[2] = 0x63;
            t->visible = 0;
            t->noHitTimer = 0xFF;
            t->hitShape = D_0023A840[1];
        }
        break;
    case 6:
        if (--t->timer2 <= 0) {
            t->visible = 1;
            t->noHitTimer = 0;
            t->scale[1] = 1.0f;
            Caterpillar_ChooseNext(t);
        }
        break;
    case 0x63:
        t->moveFlags = 0xF;
        break;
    }
}

/* Applies incoming hit damage when owned locally, records the hit quarter-turn side and enters action 4.
   File 1 only. */
s32 Caterpillar_TakeHit(Thing *t) {
    CatView *v = (CatView *)t;
    u8 *sidePtr;

    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    D_0023BE60 = Enemy_FindAttacker(t);
    t->attacker = D_0023BE60;
    sidePtr = &D_006D7542[
        (u16)((u32)(u16)(return_cached_target_bearing_relative((DrawObjFull *)t, D_0023BE60) & 0xC000) >> 14) * 3];
    t->hitWhere = *sidePtr;
    v->hitAngle = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(t, D_0023BE60);
    t->contactFlags |= 1;
    t->noHitTimer = 0xFF;
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->hp != 0x7FFF) {
        t->hp -= t->damage;
    }
    gHitEffects[t->parts2[1]](t, 10);
    clear_class_zero_actor_d2c_word_candidate(D_0023BE60);
    switch (t->parts2[0]) {
    case 0:
        t->hp = -1;
        t->hitShape = D_0023A840[1];
        v->deathRow = D_006D7540[4].side;
        Player_CountHit(D_0023BE60);
        break;
    case 1:
    case 2:
        t->hp = -2;
        v->deathRow = *sidePtr;
        t->hitShape = D_0023A840[1];
        Player_CountHit(D_0023BE60);
        break;
    }
    return 1;
}

/* Action 1, step 3: idles for a random timer, crawls along its route until close to the target, then rests again.
   File 1 only. */
void Caterpillar_WaitCrawlAndRest(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->timer1 = D_0023A8D8[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        t->tellOthers = 0x3B;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_006D6434[0] != t->motionTracks[0].motion) {
            Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            if (D_006D644C[0] != t->motionTracks[0].motion) {
                Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        if (t->act[3] == 0) {
            D_0023BE6C = tick_actor_animation_tracks_candidate(t, 1.0f);
            if (t->targetDist <= 30.0f) {
                if (D_0023BE6C != 0) {
                    t->act[2]++;
                    Caterpillar_StartIdle(t);
                } else {
                    t->act[3] = 1;
                }
            }
            if (t->targetHidden != 0) {
                t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                            t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
            } else {
                t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                            t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
            }
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            Caterpillar_StartIdle(t);
        }
        break;
    case 3:
        if (--t->timer1 <= 0) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}
