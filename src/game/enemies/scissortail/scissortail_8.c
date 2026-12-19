/* BOTH GAMES | game > enemies > scissortail > scissortail_8.c */
/* GAME.BIN: the drop and the root movement of an enemy that clings to surfaces. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define func_340310 func_00340310
#endif

/* The members of an aligned actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 alignMode;
    u8 padBA4[VER(0xC40, 0xC5C) - VER(0xBA4, 0xBBC)];
    f32 scale;
    u8 padC44[VER(0xD18, 0xD30) - VER(0xC44, 0xC60)];
    f32 alignQuat[4];
} RootView;

/* match: keeps the operand order of the last two position adds.
   Both games. */
static inline f32 IdF32(f32 v) {
    return v;
}
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion,
                                                                                     f32 start);

/* Moves the actor by its motion's root translation, turned by its rotation (and its alignment in modes 1 and 2) and
   scaled.
   Both games. */
void accumulate_aligned_root_translation(DrawObjFull *o) {
    RootView *v = (RootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (v->alignMode == 0) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
    } else if (o->act[0] == 1 && o->act[1] == VER(0xF, 0xB)) {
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
    if (o->act[0] == 2 && (o->act[1] == 1 || o->act[1] == 2)) {
        flmatMakeScale(scale, 0.0f, v->scale, 0.0f);
        flmatMul33_2(rot, scale);
    } else {
        if (!(o->moveFlags & 8)) {
            flmatMakeScale(scale, o->scale[0], o->scale[1], o->scale[2]);
            flmatMul33_2(rot, scale);
        }
        o->moveFlags &= ~8;
    }
    flvecApplyMat33(o->vel, (f32 *)o->unk4E4, rot);
    o->vel[0] *= o->moveScale;
    o->vel[1] *= o->moveScale;
    o->vel[2] *= o->moveScale;
    o->pos[0] += o->vel[0];
    o->pos[1] = IdF32(o->pos[1] + o->vel[1]);
    o->pos[2] = IdF32(o->pos[2] + o->vel[2]);
}
