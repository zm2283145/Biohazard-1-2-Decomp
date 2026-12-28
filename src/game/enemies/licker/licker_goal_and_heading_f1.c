/* FILE 1 ONLY | game > enemies > licker > licker_goal_and_heading_f1.c */
/* Licker (type 0), File 1: reaching for a goal point (Licker_ReachForGoalStep), moving by the motion's own movement
   and finding
   which way it faces. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

/* An enemy as the root motion reads it: its posture (what it holds on to: floor, wall or ceiling) and the alignment
   quaternion that
   overlaps pushB there. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBA3)];
    u8 posture;
    u8 padBA4[0xD18 - 0xBA4];
    f32 alignQuat[4];
} RootView;

/* A model as the goal move sees it: its bones' matrices. */
typedef struct {
    u8 pad0[0x890];
    Mat44 *unk890;
} GoalModel;

Vec3 D_006DBDA0 = { 0.0f, 0.0f, 1.0f };

typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F1;

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;

CategoryMot8F1 D_006DBE30[32] = {
    { 2, { 0, 0, 0 }, 0, 0 },
    { 100, { 0, 100, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 102, { 0, 102, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 111, { 0, 111, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -55, { 0, 201, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -54, { 0, 202, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 45, { 1, 45, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 52, { 1, 52, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 49, { 1, 49, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 50, { 1, 50, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 54, { 1, 54, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 304, 304 },
    { 0, { 0, 0, 0 }, 0, 17096 },
    { 0, { 0, 0, 0 }, 0, 17096 },
};

CategoryMot12F1 D_006DBF30[40] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 105, 105 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 160, 160 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 353, 353 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 352, 352 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 353, 353 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 354, 354 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 355, 355 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 356, 356 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 357, 357 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 358, 358 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 162, 162 },
};

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds.
   File 1 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test.
   File 1 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

extern f32 gEnemySpeedsColumn2[][3];
extern u8 D_006DBCB0[];
extern u32 gEventFlags[];
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
#include "licker_leap.h"
void Licker_PickIdleStep(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 Licker_TickBlendedMotion(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* An actor as the heading function reads it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;                /* 0x092 */
    u8 pad94[VER(0xBA3, 0xBA3) - VER(0x94, 0x94)];
    u8 posture;           /* 0xBA3: its alignment mode (as in e_mid_f1k.c) */
    u8 padBA4[0xD18 - 0xBA4];
    f32 quat[4];            /* 0xD18 */
} FacingActor;

extern Vec3 D_006DBDA0;
s32 func_00346C50(const f32 *a, const f32 *b);

/* Action 1, step 20. Reaches for a fixed goal point (the table entry numbered by act[3]), stretching one bone of
   its model; when the motion ends it rests (step 19) while that event flag is up, else it picks an idle step.
   File 1 only. */
void Licker_ReachForGoalStep(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        t->pickup = o->act[3];
        Licker_StartPitchBlendedLeap(
            o, D_006DBCB0 + (t->pickup - 0x85) * 0xC);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            if (!BitSet(gEventFlags[t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = t->pickup;
            }
        }
        if (t->unkC40 != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 2:
        if (Licker_TickBlendedMotion(o, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            if (!BitSet(gEventFlags[t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = t->pickup;
            }
        }
        if (t->unkC40 != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the
   wall or ceiling it holds on to.
   File 1 only. */
void Licker_ApplyMotionMovement(DrawObjFull *o) {
    RootView *v = (RootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (v->posture == 0) {
        flmatInit(rot);
        func_00340310(o->unk90, o->unk92, o->unk94, rot);
    } else if (o->act[0] == 1 && o->act[1] == 0xF) {
        flmatCopy((Mat44 *)rot, (Mat44 *)o->unk50);
    } else if (v->posture == 1) {
        flmatInit(rot);
        func_00340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (v->posture == 2) {
        flmatInit(rot);
        func_00340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(scale, o->scale[0], 1.0f, o->scale[2]);
        flmatMul33_2(rot, scale);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(o->vel, (f32 *)o->unk4E4, rot);
    o->vel[0] *= o->moveScale;
    o->vel[1] *= o->moveScale;
    o->vel[2] *= o->moveScale;
    o->pos[0] += o->vel[0];
    o->pos[1] = IdF32(o->pos[1] + o->vel[1]);
    o->pos[2] = IdF32(o->pos[2] + o->vel[2]);
}

/* Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt.
   File 1 only. */
s16 Licker_GetFacingAngle(FacingActor *a) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (a->posture) {
    case 2:
        flvecRotY((f32 *)&dir, D_00239D30 * (s32)(u16)a->yaw / 65536.0f);
        flQuatCnv(a->quat, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return a->yaw;
}

s32 Grid_ShortenSegment(f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s16 Licker_GetHeadingToPoint(Thing *t, f32 *target);
s16 S16_ClampAbs(s16 v, s16 limit);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *in, f32 scale);

/* Turns the licker aside when its path ahead (twice 101 times its scale) would take it, on the floor, out of the
   height range at 0xD28 to 0xD2C, or into a wall (tested from its place, and along a line 20 behind it along the
   surface vector at 0xD00). Returns 1 when it turned. The giant bee's GiantBee_SteerOffSurface is the same code.
   File 1 only. */
s8 Licker_SteerOffSurface(Thing *t) {
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach;
    f32 offset = 20.0f;
    s8 turn = 0;

    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return 0;
    }
    reach = 2.0f * (101.0f * t->scale[2]);
    Vec3_Scale(&target.x, t->vel, reach / length);
    func_003404F0(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - FIELD(t, f32, ENM(0xD00)) * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - FIELD(t, f32, ENM(0xD08)) * offset;
    to.x = target.x - FIELD(t, f32, ENM(0xD00)) * offset;
    to.y = target.y;
    to.z = target.z - FIELD(t, f32, ENM(0xD08)) * offset;
    if (FIELD(t, u8, ENM(0xBA3)) == 1 && target.y < FIELD(t, f32, ENM(0xD2C))) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (FIELD(t, u8, ENM(0xBA3)) == 1 && !(target.y <= FIELD(t, f32, ENM(0xD28)))) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(t->pos, &target.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) &&
               (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, -reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(&to.x, &from.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) &&
               (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(Licker_GetHeadingToPoint(t, &target.x) - t->rot[1], FIELD(t, s16, ENM(0xBDA)));
    }
    return turn;
}