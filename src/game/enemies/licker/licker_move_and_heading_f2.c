/* FILE 2 ONLY | game > enemies > licker > licker_move_and_heading_f2.c */
/* Licker (type 0), File 2: the moving action's dispatcher, the two chase steps, the recoil, moving by the motion's own
   movement, snapping onto its surface, hiding in some rooms and finding which way it faces. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"

/* The licker's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[0xC60 - 0xCC];
    f32 route[3];            /* 0xC60: the route point it heads for: thing.h's unkC44 */
    u8 padC6C[0xD18 - 0xC6C];
    f32 normal[3];           /* 0xD18: the normal of the surface it holds on to */
    u8 padD0C[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to that surface */
    f32 unkD28;              /* 0xD40 */
} Licker;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern u32 gEventFlags[]; /* the event flags */
extern SpeedRow gEnemySpeeds[];

s32 func_00346C50(const f32 *a, const f32 *b);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion,
                                                                                     f32 start);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 Thing_PickTarget(Thing *t, s32 a);

extern f32 D_00239CB0;
extern void (*D_0071D880[])(Thing *);
void activate_actor_animation_track_banks(Thing *t);
void Licker_ChooseNextAction(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
s8 func_005FE090(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Licker_AfterHitStep(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);

Vec3 D_006DBDA0 = { 0.0f, 0.0f, 1.0f };

void Licker_ChangeSurfaceStep();
void Licker_ChaseRunStep(Enemy *t);
void Licker_ChaseWalkStep(Enemy *t);
void Licker_CrouchWaitStep();
void Licker_GlideToSavedPointStep();
void Licker_IdleStep();
void Licker_IdleThenChooseStep();
void Licker_JumpDownStep();
void Licker_LookAroundStep();
void Licker_SideStepTurnRepeatStep();
void Licker_SideStepTurnStep();
void Licker_TurnToFaceTargetStep();
void Licker_TurnToSurface();
void Licker_WalkOntoCeilingStep();
void Licker_WalkRouteStep();
void tick_spin_in_place();

/* Movement. */
void (*D_0071D880[16])(Enemy *) = {
    (void (*)(Enemy *))Licker_IdleStep, (void (*)(Enemy *))Licker_WalkRouteStep,
    (void (*)(Enemy *))Licker_LookAroundStep, (void (*)(Enemy *))tick_spin_in_place,
    (void (*)(Enemy *))Licker_TurnToFaceTargetStep, (void (*)(Enemy *))Licker_ChaseWalkStep,
    (void (*)(Enemy *))Licker_ChaseRunStep, (void (*)(Enemy *))Licker_SideStepTurnStep,
    (void (*)(Enemy *))Licker_IdleThenChooseStep, (void (*)(Enemy *))Licker_SideStepTurnRepeatStep,
    (void (*)(Enemy *))Licker_CrouchWaitStep, (void (*)(Enemy *))Licker_JumpDownStep,
    (void (*)(Enemy *))Licker_ChangeSurfaceStep, (void (*)(Enemy *))Licker_TurnToSurface,
    (void (*)(Enemy *))Licker_WalkOntoCeilingStep, (void (*)(Enemy *))Licker_GlideToSavedPointStep,
};

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;

CategoryMot8F2 D_0071DAA0[36] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0 }, 304, 304 },
    { 1, { 0, 50, 0 }, -244, -252 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 32, 66 }, 0, 17008 },
    { 12, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 128, 191 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 17096 },
    { 0, { 0, 0, 0 }, 0, 17096 },
};

CategoryMot8F2 D_0071DBC0[18] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0 }, 256, 256 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 0, { 0, 0, 0 }, 0, 0 },
};

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006DBDF0[] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

Vec4f D_006DBE20 = { { 0.0f, 0.0f, 10.0f, 30.0f } };

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds.
   File 2 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.)
   File 2 only. */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4
   to 11, shows the licker on a step's first frame and runs the step.
   File 2 only. */
void Licker_RunMovingAction(Thing *t) {
    f32 x;
    f32 y;
    s32 c;

    if (t->posture == 2) {
        y = 200.0f + ((Licker *)t)->unkD28;
        c = 0xFFFF;
    } else {
        y = t->unkBD0;
        c = t->sightAngle;
    }
    x = t->sightRange;
    Enemy_UpdatePlayerInterest(t, x, c, y, 0x10);
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->params[0]] = 0;
    }
    D_0071D880[t->act[1]](t);
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 5. Chases its target (motion 6) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action.
   File 2 only. */
void Licker_ChaseWalkStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(t);
        } else if (t->targetDist < 130.0f) {
            Licker_ChooseNextAction(t);
        } else {
            if (func_005FE090(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 6. Chases its target (motion 7) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action.
   File 2 only. */
void Licker_ChaseRunStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 6) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(t);
        } else if (t->targetDist < 130.0f) {
            Licker_ChooseNextAction(t);
        } else {
            if (func_005FE090(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((Licker *)t)->route) - t->rot[1], t->turnSpeed2);
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].unk4);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3, step 1. Plays the recoil (motion 0x22), then gets over the hit or goes down.
   File 2 only. */
void Licker_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}

/* Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the
   wall or ceiling it holds on to.
   File 2 only. */
void Licker_ApplyMotionMovement(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (t->posture == 0) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
    } else if (t->act[0] == 1 && t->act[1] == 0xC) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(&licker->vel.x, t->rootMove, rot);
    licker->vel.x *= t->moveScale;
    licker->vel.y *= t->moveScale;
    licker->vel.z *= t->moveScale;
    t->pos[0] += licker->vel.x;
    t->pos[1] = IdF32(t->pos[1] + licker->vel.y);
    t->pos[2] = IdF32(t->pos[2] + licker->vel.z);
}

/* Keeps the licker on its surface: looks 50 units out from it and 100 into it and moves the licker onto the point
   hit, when that is a floor, wall or ceiling that it may hold on to.
   File 2 only. */
void Licker_SnapToSurface(Thing *t) {
    Licker *licker = (Licker *)t;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];

    from[0] = t->pos[0] + 50.0f * licker->normal[0];
    from[1] = t->pos[1] + licker->normal[1];
    from[2] = t->pos[2] + 50.0f * licker->normal[2];
    to[0] = t->pos[0] - 100.0f * licker->normal[0];
    to[1] = t->pos[1] - licker->normal[1];
    to[2] = t->pos[2] - 100.0f * licker->normal[2];
    if (Grid_ShortenSegment(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, licker->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set.
   File 2 only. */
void Licker_HideInFlaggedRooms(Thing *t) {
    u16 room = gOptions.scenario;

    if (room < 0x15 || room > 0x17) {
        return;
    }
    if (FlagTest(gEventFlags, gOptions.room)) {
        t->visible = 0;
    }
}

/* Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt.
   File 2 only. */
s16 Licker_GetFacingAngle(Thing *t) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (t->posture) {
    case 2:
        flvecRotY((f32 *)&dir, D_00239CB0 * (s32)(u16)t->rot[1] / 65536.0f);
        flQuatCnv(((Licker *)t)->tilt, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return t->rot[1];
}
