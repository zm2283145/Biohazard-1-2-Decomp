/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_f1.c */
/* The G-Mutant, File 1 only.
 *
 *   action 1  GMutant_Move  moving, by patterns of steps
 *   action 2  GMutant_Attack  attacking: GMutant_AttackStrike
 *   action 3  GMutant_Hurt  hurt
 *   action 4  GMutant_Dead  dead
 *   action 5  GMutant_FollowTarget  following its target along the route points
 *   action 6  GMutant_GlideToSentPose  gliding to a stored pose
 *
 * This file holds action 1 step 5, action 5 step 2, action 3 (GMutant_Hurt), the motion step and sending the action. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "g_mutant.h"

/* G-Mutant's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x1E8 - 0xCC];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
} GMutant;

extern EnemySet gEnemySets[];
extern f32 D_0023BF20;
extern Thing *D_0023BF24; /* who hit it */
extern void (*jtbl_006E0530[])(Thing *); /* the steps of action 3 */

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
u8 Nav_NeighbourToward(f32 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void GMutant_Flinch();
void GMutant_HeavyHitSequence();
void GMutant_HurtHard();
void GMutant_PlayMotion6Step();
void GMutant_Stagger();
void GMutant_StaggerSequence();

/* After a hit. */
void (*jtbl_006E0530[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_Flinch, (void (*)(Enemy *))GMutant_HurtHard,
    (void (*)(Enemy *))GMutant_HeavyHitSequence, (void (*)(Enemy *))GMutant_StaggerSequence,
    (void (*)(Enemy *))GMutant_Stagger, (void (*)(Enemy *))GMutant_PlayMotion6Step,
    (void (*)(Enemy *))GMutant_HeavyHitSequence,
};

/* Returns its argument; it exists only so the position loads before the velocity, as in the original.
   File 1 only. */
/* match: identity helper plus a named local make y and z load the position before the velocity (the original adds in
   that order) */
static inline f32 F32Val(f32 v) {
    return v;
}

/* Action 1, step 5: goes on moving until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8,
   blended over the frames it gives. When motion 8 has ended it picks the next action.
   File 1 only. */
void GMutant_MoveStep5(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0:
        n = GMutant_GetStaggerBlendFrames(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            GMutant_SetMotion(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (!(t->layers[0].frame < ((GMutant *)t)->unk1E8)) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                GMutant_StartNextPatternStep(t);
                return;
            }
            GMutant_ChooseNext(t);
            return;
        }
        break;
    }
    *(s16 *)t->unkC = 0x7FFF;
    GMutant_WalkAlongRoute(t);
}

/* Action 2, step 1: plays motion 8, then picks the next action. Coming in with phase 0xFF it picks the route point
   toward its target first and tells the other players.
   File 1 only. */
void GMutant_AttackStrike(Thing *t) {
    DrawObjFull *target = t->target;

    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(target->pos, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        t->tellOthers = 0x41;
    /* falls through into step 0 */
    case 0:
        t->act[2] = 1;
        t->parts[33] = 0;
        GMutant_SetMotion(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                GMutant_StartNextPatternStep(t);
            } else {
                GMutant_ChooseNext(t);
            }
        }
        break;
    }
}

/* Action 3, hurt: marks its set as hit, remembers the attacker and runs the step from the table.
   File 1 only. */
void GMutant_Hurt(Thing *t) {
    t->parts[33] |= 1;
    gEnemySets[t->set].dead |= 0x10;
    D_0023BF24 = t->attacker;
    jtbl_006E0530[t->act[1]](t);
}

/* Action 5, step 2: goes on walking until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion
   8, blended over the frames it gives. When motion 8 has ended and the wait is over it picks the next step.
   File 1 only. */
void GMutant_FollowStep2(Thing *t) {
    u32 n;

    switch (t->act[3]) {
    case 0xFF:
    /* falls through into step 0 */
    case 0:
        n = GMutant_GetStaggerBlendFrames(t) & 0xFF;
        if (n != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            GMutant_SetMotion(t, 8, 0, 0.0f, (f32)n);
        }
        break;
    case 1:
        if (--*(s16 *)t->unkC <= 0 && !(t->layers[0].frame < ((GMutant *)t)->unk1E8)) {
            GMutant_StartFollowPattern(t);
        }
        break;
    }
    GMutant_ChaseAlongRoute(t);
}

/* Moves the G-Mutant by what its motion moves it this frame, turned and scaled as it is.
   File 1 only. */
void GMutant_MoveByMotionStep(Thing *t) {
    GMutant *g = (GMutant *)t;
    f32 m[16];
    f32 s[16];
    f32 py;
    f32 pz;

    flmatInit(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(s, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(m, s);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(g->vel, t->rootMove, m);
    g->vel[0] *= t->moveScale;
    g->vel[1] *= t->moveScale;
    g->vel[2] *= t->moveScale;
    t->pos[0] += g->vel[0];
    py = F32Val(t->pos[1]);
    t->pos[1] = py + g->vel[1];
    pz = F32Val(t->pos[2]);
    t->pos[2] = pz + g->vel[2];
}

/* In an online session, tells the other players about the G-Mutant's new action.
   File 1 only. */
void GMutant_SendAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}

/* Returns 0: the test that would let the G-Mutant glide to its stored pose never says yes.
   File 1 only. */
s32 GMutant_GlideTestReturnsZero(void) {
    return 0;
}

/* Starts action 6, the glide to the stored pose.
   File 1 only. */
void GMutant_StartGlide(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
