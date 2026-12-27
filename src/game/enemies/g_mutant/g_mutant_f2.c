/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_f2.c */
/* The G-Mutant, File 2 only: its own versions of action 1 step 5, action 2, action 3, action 5 and the glide, with the
   stagger step (action 3, step 4). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "enemy_update.h"
#include "g_mutant.h"

/* G-Mutant's own fields, and those thing.h has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x1E8 - 0xCC];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[0xC60 - 0x1EC];
    f32 route[3];            /* 0xC60: thing.h's unkC44 */
    u8 padC6C[0xD32 - 0xC6C];
    u8 hitSide;              /* 0xD32: the side it was hit on */
    u8 padD33[0xD3F - 0xD33];
    u8 hurtMotion;           /* 0xD3F: which of the eight motions comes next */
    u8 padD40[0xD43 - 0xD40];
    u8 hidden;               /* 0xD43: its target was hidden last frame */
} GMutant;

extern EnemySet gEnemySets[];
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
extern f32 D_0023BF20;
extern Thing *D_0023BF24;
extern Thing *D_0023BF28; /* its target */
extern s8 D_0023BF2C;
extern s16 gLoopIndex; /* a shared loop counter */
extern Thing *D_24B17C; /* who hit it */
extern void (*D_006E0570[])(Thing *t); /* the steps of action 5 */
extern void (*jtbl_00721290[])(Thing *); /* the steps of action 3 */

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
u8 Nav_NeighbourToward(f32 *out, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
u8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void *Enemy_FindAttacker(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 kind);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void GMutant_FollowStep2(Enemy *t);

/* Following the target. */
void (*D_006E0570[3])(Enemy *t) = {
    (void (*)(Enemy *t))GMutant_ChaseAlongRoute, (void (*)(Enemy *t))GMutant_ChaseAlongRoute,
    (void (*)(Enemy *t))GMutant_FollowStep2,
};

void GMutant_Flinch();
void GMutant_HeavyHitSequence();
void GMutant_HurtHard();
void GMutant_PlayMotion6Step();
void GMutant_Stagger(Enemy *t);
void GMutant_StaggerSequence();

/* After a hit. */
void (*jtbl_00721290[7])(Enemy *) = {
    (void (*)(Enemy *))GMutant_Flinch, (void (*)(Enemy *))GMutant_HurtHard,
    (void (*)(Enemy *))GMutant_HeavyHitSequence, (void (*)(Enemy *))GMutant_StaggerSequence,
    (void (*)(Enemy *))GMutant_Stagger, (void (*)(Enemy *))GMutant_PlayMotion6Step,
    (void (*)(Enemy *))GMutant_HeavyHitSequence,
};

/* Returns its argument; it exists only so the position loads before the velocity, as in the original.
   File 2 only. */
/* match: identity helper plus a named local make y and z load the position before the velocity (the original adds in
   that order) */
static inline f32 F32Val(f32 v) {
    return v;
}

/* Action 1, step 5: goes on moving until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion 8,
   blended over the frames it gives. When motion 8 has ended it picks the next action.
   File 2 only. */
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
   File 2 only. */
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
   File 2 only. */
void GMutant_Hurt(Thing *t) {
    t->parts[33] |= 1;
    gEnemySets[t->set].dead |= 0x10;
    D_24B17C = t->attacker;
    jtbl_00721290[t->act[1]](t);
}

/* Action 3, step 4: is held back by a hit: plays one of eight motions, taken in turn from the table for the side it
   was hit on, until the wait is over, then motion 0x15 or 0x16, and picks the next action.
   File 2 only. */
void GMutant_Stagger(Thing *t) {
    GMutant *g = (GMutant *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        g->hurtMotion++;
        g->hurtMotion &= 7;
        t->tellOthers = 0x11;
    /* falls through into step 0 */
    case 0:
        D_0023BF24 = Enemy_FindAttacker(t);
        t->attacker = D_0023BF24;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (g->hitSide == 1) {
            motion = D_0023ACE8[g->hurtMotion];
        } else {
            motion = D_0023ACF0[g->hurtMotion];
        }
        GMutant_SetMotion(t, motion, 0, 0.0f, 0.0f);
        break;
    case 1:
        D_0023BF2C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0) {
            t->act[2]++;
            motion = 0x16;
            if (g->hitSide == 1) {
                motion = 0x15;
            }
            GMutant_SetMotion(t, motion, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 5, following: sets where it walks to and runs the step: straight at its target, or to the next route point
   toward it while the target is hidden (a new one within 40 units of the last, or after 600 frames).
   File 2 only. */
void GMutant_FollowTarget(Thing *t) {
    GMutant *g = (GMutant *)t;

    if (t->target != NULL) {
        if (Thing_IsPlayerHidden(t, D_0023BF28->kind)) {
            if (g->hidden != 0) {
                if (--*(s16 *)t->unk10 <= 0) {
                    t->targetDist = 0.0f;
                }
            } else {
                t->targetDist = 0.0f;
            }
            if (t->targetDist <= 40.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(g->route, D_0023BF28->pos, t->pos);
                *(s16 *)t->unk10 = 600;
            }
            g->hidden = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        g->hidden = 0;
        g->route[0] = D_0023BF28->pos[0];
        g->route[2] = D_0023BF28->pos[2];
    }
    D_006E0570[t->act[1]](t);
}

/* Action 5, step 2: goes on walking until GMutant_GetStaggerBlendFrames says it may change motion, then plays motion
   8, blended over the frames it gives. When motion 8 has ended and the wait is over it picks the next step.
   File 2 only. */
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
   File 2 only. */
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
   File 2 only. */
void GMutant_SendAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}

/* Measures the vector from the G-Mutant to the stored point and the heading difference, and says whether it should
   glide there: yes when the point is less than 500 units away (the byte it sets says whether that is 200 or less, or
   more). In File 2 it never glides: it starts with GMutant_GlideTestReturnsZero, which always says no, so everything
   after it is dead code.
   File 2 only. */
s32 GMutant_CanGlideToSentPose(SavedTargetThing *t) {
    f32 len;

    if (GMutant_GlideTestReturnsZero() != 0) {
        Vec3_Sub(t->toTarget, t->savedPos, t->pos);
        len = flvecCalcLength(t->toTarget);
        t->turnError = t->savedYaw - t->yaw;
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            t->farBand = 0;
        } else {
            t->farBand = 1;
        }
        return 1;
    }
    return 0;
}

/* Returns 0: the test that would let the G-Mutant glide to its stored pose never says yes.
   File 2 only. */
s32 GMutant_GlideTestReturnsZero(void) {
    return 0;
}

/* Starts action 6, the glide to the stored pose.
   File 2 only. */
void GMutant_StartGlide(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

#include "actord.h"
#include "object.h"

void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *a, u8 layer, f32 frame, f32 speed);

/* For kinds 0x1F and 0x20, fires shot 9 from bone 21 once layer 0 of its motion passes the frame given.
   File 2 only. */
void func_00666F60(s32 frame, Thing *t, f32 speed) {
    if ((t->def == 0x1F || t->def == 0x20) && animation_event_crosses_frame_candidate_00543460((DrawObjFull *)t, 0, frame, speed)) {
        Shot_Create((DrawObjFull *)t, t->mtx, ((Mat44 **)t->model->blockTable)[21]->m[3], t->rot, 9, 0);
    }
}
