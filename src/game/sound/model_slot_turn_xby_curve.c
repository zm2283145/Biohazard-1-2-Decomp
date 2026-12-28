/* BOTH GAMES | game > sound > model_slot_turn_xby_curve.c */
/* Sound. */

#include "common.h"
#include "thing.h"
#include "enemy_splash.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "vu0.h"

#include "room_model_task.h"

typedef struct {
    u8 unk0[VER(0xB20, 0xB20)];
    Mat44 pose[1];
} PoseTab;

#define RPART(k) (&((PoseTab *)(r + (k) * 0x40))->pose[0])

#pragma push
/* match: the original reads gOptions.halfRate again on every pass of the step loop instead of hoisting it. */
#pragma opt_loop_invariants off

#pragma pop

/* Three floats and four halfword angles, for copying pos and rot into prevPos and prevRot. */
typedef struct {
    f32 v[3];
} PropVec3Copy;

typedef struct {
    s16 a[4];
} PropRot4Copy;

#ifdef VERSION_F2
u32 D_0071E2A0[16] = {
    0x001E0001u, 0xFF00FF00u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x42B40000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
};

QuadUnitCorners D_0071E2E0 = {{{-1.0f, -1.0f}, {-1.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, -1.0f}}};
#else
u32 D_006DC710[16] = {
    0x001E0001u, 0xFF00FF00u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x42B40000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
};

QuadUnitCorners D_006DC750 = {{{-1.0f, -1.0f}, {-1.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, -1.0f}}};
#endif

/* Turns a bound room model slot around Y along keyframe curve D_0023AAF0[t->curve] while awake, then restores its
   matrix on step 2.
   Both games. */
void ModelSlot_TurnYByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF0[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->state = 0;
            }
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Turns a bound room model slot around X along keyframe curve D_0023AAF8[t->curve] while awake, clearing both signal
   halfwords when the curve finishes.
   Both games. */
void ModelSlot_TurnXByCurve(TurnTask *t) {
    SwitchKey *k;
    f32 f;
    Mat44 m;
    s8 j;
    u8 *r = D_00470090;

    switch (t->state) {
    case 0:
        t->state++;
        t->frame = 0;
        t->key = 0;
        t->mtx = ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        break;
    case 1:
        for (j = 0; j < gOptions.halfRate + 1; j++) {
            if (t->go != 1) {
                continue;
            }
            k = &D_0023AAF8[t->curve][t->key];
            f = (k[1].v - k[0].v) * (f32)(t->frame - k[0].t) / (f32)(k[1].t - k[0].t);
            f += k[0].v;
            t->frame++;
            if (k[1].t <= t->frame) {
                k++;
                t->key++;
            }
            if (k[1].t < 0) {
                t->go = 0;
                t->unk12 = 0;
                t->state = 0;
            }
            func_00340310(flConvertRtoS(f) & 0xFFFF, 0, 0, &m);
            flmatInit(&t->mtx);
            flmatMul33(&t->mtx, RPART(t->model), &m);
            t->mtx.m[3][0] = RPART(t->model)->m[3][0];
            t->mtx.m[3][1] = RPART(t->model)->m[3][1];
            t->mtx.m[3][2] = RPART(t->model)->m[3][2];
            t->mtx.m[3][3] = RPART(t->model)->m[3][3];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->model);
        ((PoseTab *)((u32)(t->model << 6) + (u32)r))->pose[0] = t->mtx;
        Task_Free(t);
        break;
    }
}

/* Sets up a static room prop on its first frame with a 100x100x100 type-0x86 trigger zone around its position, then
   queues the prop for frame work each tick.
   Both games. */
void StaticProp_InitZoneAndQueue(Thing *t) {
    s32 corners[4][2];
#ifdef VERSION_F2
    QuadUnitCorners unit = D_0071E2E0;
#else
    QuadUnitCorners unit = D_006DC750;
#endif
    s32 i;
    Zone *z;

    t->moveFlags = 0x13;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x309;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->castsShadow = 0;
        flmatInit(t->mtx);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
        if (t->def == 1) {
            t->moveFlags &= ~4;
#ifdef VERSION_F2
            t->shadowDef = D_0071E2A0;
#else
            t->shadowDef = D_006DC710;
#endif
        } else {
            t->moveFlags |= 4;
            t->shadowDef = NULL;
        }
        *(PropVec3Copy *)t->prevPos = *(PropVec3Copy *)t->pos;
        *(PropRot4Copy *)t->prevRot = *(PropRot4Copy *)t->rot;
        for (i = 0; i < 4; i++) {
            corners[i][0] = (s32)(t->pos[0] + 50.0f * unit.c[i][0]);
            corners[i][1] = (s32)(t->pos[2] + 50.0f * unit.c[i][1]);
        }
        z = Zone_CreateKind86(corners, (s32)(t->pos[1] - 50.0f), (s32)(t->pos[1] + 50.0f));
#ifdef VERSION_F2
        *(u8 *)&z->unk44 = t->params[0];
        z->u.def = (s32 *)t;
#else
        *(u8 *)&z->u.id = t->params[0];
#endif
        break;
    case 1:
        break;
    }
    enqueue_work_pointer_with_tags2_7(t);
}
