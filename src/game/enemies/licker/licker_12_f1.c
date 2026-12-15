/* FILE 1 ONLY | game > enemies > licker > licker_12_f1.c */
/* Licker (type 0). */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

/* An enemy as the root motion reads it: its alignment mode (thing.h's unkBA3) and the alignment quaternion that
   overlaps pushB there. */
typedef struct {
    u8 pad0[0xBA3];
    u8 alignMode;
    u8 padBA4[0xD18 - 0xBA4];
    f32 alignQuat[4];
} RootView;

/* A model as the goal move sees it: its bones' matrices. */
typedef struct {
    u8 pad0[0x890];
    Mat44 *unk890;
} GoalModel;

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

extern f32 D_006F4DC8[][3];
extern u8 D_006DBCB0[];
extern u32 D_0048AD90[];
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(DrawObjFull *o, void *goal);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* An actor as the heading function reads it. */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xBA3 - 0x94];
    u8 alignMode;           /* 0xBA3: its alignment mode (as in e_mid_f1k.c) */
    u8 padBA4[0xD18 - 0xBA4];
    f32 quat[4];            /* 0xD18 */
} FacingActor;

extern Vec3 D_006DBDA0;
s32 func_00346C50(const f32 *a, const f32 *b);

/* A scaled action toward a goal: takes its goal from the variant byte, plays the motion at the animation set's speed,
   and when it ends either reseeds the idle variant or goes on to action 1 step 0x13, scaling the bone by the actor's
   scale meanwhile. */
void tick_scaled_goal_action(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        t->unkC38 = o->act[3];
        prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(
            o, D_006DBCB0 + (t->unkC38 - 0x85) * 0xC);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, D_006F4DC8[t->unkBA1][0]) > 0) {
            if (!BitSet(D_0048AD90[t->unkC38 >> 5], t->unkC38 & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = t->unkC38;
            }
        }
        if (t->unkC40 != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion(o, D_006F4DC8[t->unkBA1][0]) > 0) {
            if (!BitSet(D_0048AD90[t->unkC38 >> 5], t->unkC38 & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = t->unkC38;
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

/* Turns the actor's root translation by its rotation (and its alignment quaternion in the aligned modes), scales it,
   and adds the scaled result to the actor's position. */
void integrate_root_translation(DrawObjFull *o) {
    RootView *v = (RootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (v->alignMode == 0) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
    } else if (o->act[0] == 1 && o->act[1] == 0xF) {
        flmatCopy((Mat44 *)rot, (Mat44 *)o->unk50);
    } else if (v->alignMode == 1) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (v->alignMode == 2) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(o->unk54A & 8)) {
        flmatMakeScale(scale, o->unkB4[0], 1.0f, o->unkB4[2]);
        flmatMul33_2(rot, scale);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(o->unkC0, (f32 *)o->unk4E4, rot);
    o->unkC0[0] *= o->unkF0;
    o->unkC0[1] *= o->unkF0;
    o->unkC0[2] *= o->unkF0;
    o->unk38[0] += o->unkC0[0];
    o->unk38[1] = IdF32(o->unk38[1] + o->unkC0[1]);
    o->unk38[2] = IdF32(o->unk38[2] + o->unkC0[2]);
}

/* In alignment mode 2, turns a fixed direction by the actor's yaw and its quaternion and returns the angle from the
   origin to the result; in every other mode returns its yaw. */
s16 get_oriented_heading(FacingActor *a) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (a->alignMode) {
    case 2:
        flvecRotY((f32 *)&dir, D_00239D30 * (s32)(u16)a->yaw / 65536.0f);
        flQuatCnv(a->quat, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return a->yaw;
}
