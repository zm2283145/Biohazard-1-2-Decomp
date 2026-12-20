/* FILE 1 ONLY | game > enemies > common > action_dispatch_f1.c */
/* The sliding model. Its first two frames prepare the actor and bind it to a room part. */

#include "common.h"
#include "sliding_model_f1.h"
#include "options.h"
#include "room.h"
#include "room_model_turn.h"
#include "vu0.h"

typedef struct {
    Vec3 center;
    f32 radius;
    u32 flags;
} SlidingSphere;

/* Five spheres along the length of the model, followed by a negative radius. */
SlidingSphere gSlidingModelShape[] = {
    { { 0.0f, 150.0f, -350.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f, -175.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,    0.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,  175.0f }, 150.0f, 0 },
    { { 0.0f, 150.0f,  350.0f }, 150.0f, 0 },
    { { 0.0f,   0.0f,    0.0f },  -1.0f, 0 },
};

Vec3 gSlidingModelHome = { 3550.0f, 0.0f, 800.0f };

SlidingAction gSlidingModelActions[4] = {
    (SlidingAction)SlidingModel_Init,
    (SlidingAction)start_sliding,
    SlidingModel_Update,
    (SlidingAction)SlidingModel_FinishCycle,
};

/* Keeps the sliding model's last position and runs the handler for its action.
   File 1 only. */
void SlidingModel_Run(Thing *t) {
    t->moveFlags = 0x13;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->noHitTimer = 0xFF;
    gSlidingModelActions[t->act[0]](t);
}

/* First set up the actor at home. On the next frame, take the pose of the first model in
   the room script and find the object that follows it along x.
   File 1 only. */
void SlidingModel_Init(SlidingModel *s) {
    SlidingLink *p;
    s32 addr;

    if (s->act[1] == 0) {
        flmatInit(&s->matrix);
        func_00340310(s->rot[0], s->rot[1], s->rot[2], &s->matrix);
        s->act[1] = 1;
        s->visible = 0;
        s->layerCount = 1;
        s->enemyFlags |= 0x1305;
        s->shadowDef = NULL;
        s->hitShape = gSlidingModelShape;
        s->enemyFlags |= 2;
        addr = (s32)s->work;
        addr = (addr + 16) & ~15;
        s->bound = (SlidingPose *)addr;
        s->pos = gSlidingModelHome;
        s->rot[0] = 0;
        s->rot[1] = -0x4000;
        s->rot[2] = 0;
        s->home = s->pos;
        s->event = 0;
        s->step = 0;
    } else {
        s->act[0] = 1;
        s->act[1] = 0;
        s->index = ((RoomModelScript *)gOptions.script)->models[0];
        flmatCopy(&s->bound->matrix, &D_00470090.partMtx[s->index]);
        s->bound->origin = *(Vec3 *)D_00470090.partMtx[s->index].m[3];
        bind_model_slot_to_external_pose_and_copy_current_pose(s->index, &s->bound->matrix);
        for (p = D_0023BDDC; p != NULL; p = p->next) {
            if (p->id == 0x1A) {
                break;
            }
        }
        s->bound->link = p;
    }
}
