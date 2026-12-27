/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_stagger_and_follow_f1.c */
/* The G-Mutant, File 1 only: being held back by a hit (GMutant_Stagger), dying (GMutant_Die), following its target
   (GMutant_FollowTarget) and the test for gliding. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "vu0.h"
#include "g_mutant.h"

extern s16 gLoopIndex;
extern DrawObjFull *D_0023BF24;
extern s8 D_0023BF2C;
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
void *Enemy_FindAttacker(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04C[];
void Player_CountHit(DrawObjFull *o);
void set_flag28_only_for_scenario23(s32 on);
extern Thing *D_0023BF28;
extern void (*D_006E0570[])(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 kind);
typedef struct {
    u8 pad0[VER(0xD2B, 0xD2B)];
    u8 seen;
} SeenView;
u8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

typedef struct {
    u8 pad[VER(0xCCA, 0xCCA)];
    s8 unkCCA;
} ProbeView;
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void GMutant_ChaseAlongRoute();
void GMutant_FollowStep2();

/* Following the target. */
void (*D_006E0570[3])(Enemy *t) = {
    (void (*)(Enemy *t))GMutant_ChaseAlongRoute, (void (*)(Enemy *t))GMutant_ChaseAlongRoute,
    (void (*)(Enemy *t))GMutant_FollowStep2,
};

/* Action 3, step 4: is held back by a hit: plays one of eight motions, taken in turn from the table for the side it
   was hit on, until the wait is over, then motion 0x15 or 0x16, and picks the next action.
   File 1 only. */
void GMutant_Stagger(Thing *t) {
    s32 mot;

    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, u8, VER(0xD27, 0xD27))++;
        FIELD(t, u8, VER(0xD27, 0xD27)) &= 7;
        t->tellOthers = 0x11;
    /* falls through into step 0 */
    case 0:
        D_0023BF24 = Enemy_FindAttacker(t);
        t->partner = D_0023BF24;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (FIELD(t, u8, VER(0xD1A, 0xD1A)) == 1) {
            mot = D_0023ACE8[FIELD(t, u8, VER(0xD27, 0xD27))];
        } else {
            mot = D_0023ACF0[FIELD(t, u8, VER(0xD27, 0xD27))];
        }
        GMutant_SetMotion(t, mot, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer2 <= 0) {
            t->act[2]++;
            mot = 0x16;
            if (FIELD(t, u8, VER(0xD1A, 0xD1A)) == 1) {
                mot = 0x15;
            }
            GMutant_SetMotion(t, mot, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, step 1: dies as in GMutant_DieBySide, with motion 0x13.
   File 1 only. */
void GMutant_Die(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46;
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(D_0023BF24);
        set_flag28_only_for_scenario23(1);
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        D_0071A04C[t->set].v = -1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        GMutant_SetMotion(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 5, following: sets where it walks to and runs the step: straight at its target, or to the next route point
   toward it while the target is hidden (a new one within 40 units of the last, or after 600 frames).
   File 1 only. */
void GMutant_FollowTarget(Thing *t) {
    SeenView *sv = (SeenView *)t;

    if (t->target != NULL) {
        if (Thing_IsPlayerHidden(t, D_0023BF28->kind)) {
            if (sv->seen != 0) {
                if (--t->timer2 <= 0) {
                    t->targetDist = 0.0f;
                }
            } else {
                t->targetDist = 0.0f;
            }
            if (t->targetDist <= 40.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint((f32 *)t->unkC44, D_0023BF28->pos, t->pos);
                t->timer2 = 600;
            }
            sv->seen = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        sv->seen = 0;
        FIELD(t, f32, VER(0xC44, 0xC44)) = D_0023BF28->pos[0];
        FIELD(t, f32, VER(0xC4C, 0xC4C)) = D_0023BF28->pos[2];
    }
    D_006E0570[t->act[1]](t);
}

/* Measures the vector from the G-Mutant to the stored point and the heading difference, and says whether it should
   glide there: yes when the point is less than 500 units away (the byte it sets says whether that is 200 or less, or
   more). In File 1 it never glides: it starts with GMutant_GlideTestReturnsZero, which always says no, so everything
   after it is dead code.
   File 1 only. */
s32 GMutant_CanGlideToSentPose(Thing *t) {
    f32 len;

    if (GMutant_GlideTestReturnsZero() != 0) {
        Vec3_Sub(t->slideStep, t->slideEnd, t->pos);
        len = flvecCalcLength(t->slideStep);
        t->slideTurn = t->slideHeading - t->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            ((ProbeView *)t)->unkCCA = 0;
        } else {
            ((ProbeView *)t)->unkCCA = 1;
        }
        return 1;
    }
    return 0;
}
