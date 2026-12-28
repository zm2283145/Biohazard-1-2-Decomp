/* BOTH GAMES | game > effects > effect_scattered_fragment_and_owner_joint.c */
/* Effects: a thrown fragment that spins and shrinks, and an effect placed on a joint of its owner. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "effect_pool.h"

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

/* The scattering pose work's fields beyond the object: spin, acceleration and scale. */
typedef struct {
    u8 pad0[0x98];
    s16 spin[3];        /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x214 - 0xD8];
    f32 scale;          /* 0x214 */
} ScatterStepView;
extern u8 D_00341EB0[];
extern u8 Effect_DrawQueuedPart[];
extern Vec3 D_006D81C8;
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);
void build_render_work_matrix_from_short_angles_and_position_candidate(DrawObjFull *o);
s32 Grid_FirstTriangleHit(const f32 *from, const f32 *to, f32 *hit, f32 *normal,
                                                                s32 a, s32 b, s32 *kind);
void Vec3_RotateAroundY(f32 *v, s16 angle);

#ifdef VERSION_F2
void Effect_FreePartsAndSlotDF2();
void Effect_PlaceOnOwnerJoint(Obj250L *e);
#endif

#ifdef VERSION_F2
void (*jtbl_0071A330[3])(Obj250L *e) = {
    (void (*)(Obj250L *e))Effect_PlaceOnOwnerJoint, (void (*)(Obj250L *e))Effect_UpdateParts,
    (void (*)(Obj250L *e))Effect_FreePartsAndSlotDF2,
};

Vec3 D_0071A340 = {
    0.0f, 0.0f, 15.0f,
};
#else
Vec3 D_006D81C8 = { 0.0f, 0.0f, 15.0f };
#endif

/* One step of a scattering pose work: turns it by its spin, moves it by its speed (which accelerates), shrinks its
   scale once its time is up and ends it when the scale is gone or its path hits the room.
   Both games. */
void Effect_UpdateScatteredFragment(DrawObjFull *o) {
    ScatterStepView *v = (ScatterStepView *)o;
    f32 hit[3];
    f32 normal[3];
    s32 kind;

    o->unk90 += v->spin[0];
    o->unk92 += v->spin[1];
    o->unk94 += v->spin[2];
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    o->pos[0] += o->vel[0];
    o->pos[1] += o->vel[1];
    o->pos[2] += o->vel[2];
    o->vel[0] += v->accel[0];
    o->vel[1] += v->accel[1];
    o->vel[2] += v->accel[2];
    if (--o->timer0 < 0) {
        v->scale -= o->moveScale;
        if (v->scale < 0.0f) {
            v->scale = 0.0f;
            o->act[0] = 2;
            o->visible = 0;
        }
    }
    build_render_work_matrix_from_short_angles_and_position_candidate(o);
    if (
        Grid_FirstTriangleHit(o->prevPos, o->pos, hit, normal, 0, 0,
                                                                    &kind) != 0) {
        o->act[0] = 2;
        o->visible = 0;
    }
}

/* Places the effect on a joint of the actor it follows: the offset from the table (z -10 and the effect turned half a
   circle for kind 1) is turned by the actor's heading and added to the joint's position, with the height the room
   gives, then runs the standard update of its parts.
   File 1 only. */
#ifdef VERSION_F2
extern void (*jtbl_0071A330[])(Obj250L *e);
extern Vec3 D_0071A340;

void func_005BD7D0(Obj250L *e) {
    jtbl_0071A330[e->act[0]](e);
}
#endif

void Effect_PlaceOnOwnerJoint(Obj250L *e) {
#ifdef VERSION_F2
    Vec3 offset = D_0071A340;
#else
    Vec3 offset = D_006D81C8;
    f32 height;
#endif
    DrawObjFull *parent;
    u8 *joints;

#ifdef VERSION_F2
    e->visible = 1;
    e->act[0] = 1;
#else
    height = Effect_ShowIfRoomAllows(e);
#endif
    if (e->unk5 == 1) {
        e->unk23E = 2;
        e->unk92 = -0x8000;
        offset.z = -10.0f;
    }
    parent = e->target;
    joints = (u8 *)parent->model + 0x820;
    flmatInit(e->mtxCopy.m[0]);
    Mtx_RotAngles(0, parent->unk92, 0, &e->mtxCopy);
    Vec3_RotateAroundY(&offset.x, parent->unk92);
    e->mtxCopy.m[3][0] = offset.x + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][0];
#ifdef VERSION_F2
    e->mtxCopy.m[3][1] = 10.0f + parent->pos[1];
#else
    e->mtxCopy.m[3][1] = parent->pos[1] + height;
#endif
    e->mtxCopy.m[3][2] = offset.z + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][2];
    e->mtx = &e->mtxCopy;
    e->draw = Effect_DrawQueuedPart;
    Effect_UpdateParts(e);
}
