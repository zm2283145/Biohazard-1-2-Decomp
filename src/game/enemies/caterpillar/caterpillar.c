/* BOTH GAMES | game > enemies > caterpillar > caterpillar.c */
/* The giant caterpillar (enemy type 10).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is (0xFF:
 * just begun, the other players are still to be told). In File 1 this file holds:
 *
 *   action 1  Caterpillar_RunMoveAction, with step 0 Caterpillar_IdleStep and step 1
 *             Caterpillar_PlayMotionChain
 *   action 2  Caterpillar_SpitShot
 *   action 5  Caterpillar_RunCrawlAction
 *
 * File 2 has its own versions of most of them, in src. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"

extern void (*D_006D7490[])(Thing *t);
extern u8 gFrameStep;
extern s16 D_0023A8D8[4];
extern s16 D_006D6434[];
s32 Thing_PickTarget(Thing *t, s32 a);
void Caterpillar_ChooseAction(Thing *t);
/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 as the original
   does */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

typedef struct {
    u8 act0;
    u8 act1;
    u8 pad2;
    u8 ce6;
} CaterpillarChoice;

extern u8 D_0023BE68;
extern u8 D_006D74B0[];
extern CaterpillarChoice D_006D74C0[];
extern CaterpillarChoice D_006D7500[];
s32 Caterpillar_IdleIfNotRoomOwner(Thing *t);
extern u8 D_006D74A0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Caterpillar_ChooseNext(Thing *t);
s32 tick_animation_and_report_timer_expiry(Thing *t);

void Shot_Create();

extern s16 D_006D644C[];
extern void *D_0023BE64;
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void Caterpillar_ChooseNearAction(Thing *t);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
    s8 frames);
extern void (*jtbl_23A8C8)(Thing *t);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

#ifndef VERSION_F2
u8 D_006D74A0[12] = {
    3, 2, 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 1, 3, 2, 0xFF,
};

/* The low four bits of a random number select a movement step or an action. */
u8 D_006D74B0[16] = { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 };

/* The regular choice starts action 5 half the time. */
CaterpillarChoice D_006D74C0[16] = {
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 0, 0, 1 },
    { 1, 0, 0, 1 },
    { 1, 0, 0, 1 },
};

/* When the target is near, ten choices start action 2. */
CaterpillarChoice D_006D7500[16] = {
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 1, 0, 1 },
    { 1, 0, 0, 1 },
    { 1, 0, 0, 1 },
};
#endif

#ifndef VERSION_F2
void Caterpillar_CrawlAlongRoute();
void Caterpillar_IdleStep(Enemy *t);
void Caterpillar_PlayMotionChain(Enemy *t);
void Caterpillar_WaitCrawlAndRest();
#endif

#ifndef VERSION_F2
/* Movement. */
void (*D_006D7490[4])(Enemy *t) = {
    (void (*)(Enemy *t))Caterpillar_IdleStep, (void (*)(Enemy *t))Caterpillar_PlayMotionChain,
    (void (*)(Enemy *t))Caterpillar_CrawlAlongRoute, (void (*)(Enemy *t))Caterpillar_WaitCrawlAndRest,
};
#endif

/* Returns v. match: Caterpillar_ApplyLocalDisplacement uses it for the order it loads its operands in.
   File 1 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Action 1: starts one of the moves it makes at a target when it finds one, else runs the step.
   File 1 only. */
void Caterpillar_RunMoveAction(Thing *t) {
    if (t->unkCE6 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
        Caterpillar_ChooseAction(t);
    } else {
        D_006D7490[t->act[1]](t);
    }
}

/* Action 1, step 0. Idles until its timer runs out, then picks what to do next.
   File 1 only. */
void Caterpillar_IdleStep(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x3D;
    case 0:
        t->act[2] = 1;
        if (D_006D6434[0] != (u16)t->layers[0].motion) {
            Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n <= 0) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 1. Plays the motions of one row of a table one after the other (0xFF ends them), then picks what
   to do next.
   File 1 only. */
void Caterpillar_PlayMotionChain(Thing *t) {
    s32 m;
    u8 *row;

    switch (t->act[2]) {
    case 0xFF:
        t->timer1 = 90 / gFrameStep;
        t->tellOthers = 0x3D;
        Caterpillar_SetMotion(t, D_006D74A0[FIELD(t, u8, VER(0xCE7, 0xCE7)) * 4], 0, 0.0f, 10.0f);
        t->act[2] = 1;
        break;
    default:
        if (tick_animation_and_report_timer_expiry(t)) {
            row = D_006D74A0 + FIELD(t, u8, VER(0xCE7, 0xCE7)) * 4;
            m = row[t->act[2]];
            t->act[2]++;
            if (m == 0xFF) {
                Caterpillar_ChooseNext(t);
            } else {
                Caterpillar_SetMotion(t, m, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Sets its timer to one of four lengths at random and starts the idle motion unless that is playing already.
   File 1 only. */
void Caterpillar_StartIdle(Thing *t) {
    u16 r = random_number(1);

    t->timer1 = D_0023A8D8[r & 3];
    t->timer1 /= gFrameStep;
    if (D_006D6434[0] != (u16)t->layers[0].motion) {
        Caterpillar_SetMotion(t, 0, 0, 0.0f, 10.0f);
    }
}

/* Action 2. Plays motion 5, fires a shot from its bone 4 on frame 70, and picks what to do next when the motion
   ends.
   File 1 only. */
void Caterpillar_SpitShot(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->tellOthers = 0x41;
    case 0:
        t->act[2]++;
        Caterpillar_SetMotion(t, 5, 0, 0.0f, 10.0f);
        return;
    case 1:
        if (!(t->layers[0].frame < 70.0f)) {
            t->act[2]++;
            Shot_Create(t, t->mtx, (f32 *)(*(u8 **)((u8 *)t->model + 0x830) + 0x30), t->rot, 10, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Caterpillar_ChooseNext(t);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 5: runs the current step.
   File 1 only. */
void Caterpillar_RunCrawlAction(Thing *t) {
    (&jtbl_23A8C8)[t->act[1]](t);
}

/* A step of action 5. Goes for its target with motion 4, turning toward its route point. Picks what to do next when
   its count for the target falls under 250, and starts a move from the second table when the target is in reach
   (200).
   File 1 only. */
void Caterpillar_CrawlToTarget(Thing *t) {
    s32 r;

    Thing_PickTarget(t, 0xFA);
    if (t->interest[0][t->targetIndex] < 0xFA) {
        Caterpillar_ChooseNext(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
    case 0:
        t->act[2] = 1;
        if (D_006D644C[0] != (u16)t->layers[0].motion) {
            Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023BE64, 0x2AA8, 0, 200.0f)) {
            Caterpillar_ChooseNearAction(t);
            return;
        }
        break;
    }
    if (t->targetHidden != 0) {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, t->unkC44, t->turnSpeed2,
            0xE38, 0);
        t->rot[1] = t->rot[1] + r;
    } else {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, t->unkC44, t->turnSpeed,
            0x6AA4, t->unkC84);
        t->rot[1] = t->rot[1] + r;
    }
}

/* Starts a step of action 1 picked at random from a table, with a random timer; step 1 also gets one of two chains
   of motions. An enemy that another machine runs idles instead.
   File 1 only. */
void Caterpillar_ChooseMoveStep(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = 1;
        t->act[1] = D_006D74B0[D_0023BE68];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep;
        if (t->act[1] == 1) {
            FIELD(t, u8, VER(0xCE7, 0xCE7)) = (u16)random_number(1) % 2;
        }
    }
}

/* Starts an action picked at random from a table, with a random timer. An enemy that another machine runs idles
   instead.
   File 1 only. */
void Caterpillar_ChooseAction(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = D_006D74C0[D_0023BE68].act0;
        t->act[1] = D_006D74C0[D_0023BE68].act1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkCE6 = D_006D74C0[D_0023BE68].ce6;
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep;
    }
}

/* As Caterpillar_ChooseAction, from the table for a target close by.
   File 1 only. */
void Caterpillar_ChooseNearAction(Thing *t) {
    if (Caterpillar_IdleIfNotRoomOwner(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = D_006D7500[D_0023BE68].act0;
        t->act[1] = D_006D7500[D_0023BE68].act1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkCE6 = D_006D7500[D_0023BE68].ce6;
        t->timer1 = D_0023A8D8[(u16)random_number(1) & 3];
        t->timer1 /= gFrameStep;
    }
}

/* Puts an enemy that another machine runs in action 1, step 0; returns 1 when it did.
   File 1 only. */
s32 Caterpillar_IdleIfNotRoomOwner(Thing *t) {
    if (!(u8)Enemy_IsRunByThisMachine(t)) {
        ENTER_ACTION_ONE(t, 0);
        return 1;
    }
    return 0;
}

/* Moves the enemy by its stored displacement, turned by its angles with the heading taken from its stored heading.
   File 1 only. */
void Caterpillar_ApplyLocalDisplacement(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(o->unk90, FIELD(o, s16, ENM_VER(0xCE4, 0xCE4)), o->unk94, &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + ENM_VER(0xCD8, 0xCD8)), (f32 *)&m);
    o->pos[0] += v[0];
    /* match: IdF32 loads the y and z displacement before the position; a plain += loads the position first. */
    o->pos[1] += IdF32(v[1]);
    o->pos[2] += IdF32(v[2]);
}

/* Passes the enemy's event on to the others in an online session.
   File 1 only. */
void Caterpillar_TellOthersOfAction(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}

/* Whether the action last sent to the other players is 1 or 5.
   Both games. */
s32 test_cached_primary_state_is_one_or_five_candidate(void *o) {
    if (FIELD(o, u8, ENM_VER(0xCC2, 0xCDA)) == 1) {
        return 1;
    }
    return FIELD(o, u8, ENM_VER(0xCC2, 0xCDA)) == 5;
}

/* Starts action 7 from its first step.
   File 1 only. */
void Caterpillar_BeginGlide(DrawObjFull *o) {
    o->act[0] = 7;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
}
