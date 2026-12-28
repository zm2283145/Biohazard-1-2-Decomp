/* BOTH GAMES | game > not sorted yet > item_follow_bone_basis.c */
/* Not sorted yet: an attached item that follows one of a character's bones. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"

void flmatGetTrans(void *trans, const void *lpmat);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);

#ifdef VERSION_F2
Vec3 D_006D7918 = {-11.3f, -2.0f, 1.9f};
#endif

#ifndef VERSION_F2
u32 D_006D78C0[60] = {
    0x00000000U, 0x00000000U, 0x42700000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A00003U, 0x00A000A0U,
    0x00000005U, 0x00000000U, 0x00A00003U, 0x00A000A0U, 0x00000005U, 0x00000000U, 0x003C003CU, 0x003C003CU,
    0x003C000FU, 0x003C003CU, 0x00FF0005U, 0x00FF00FFU, 0x0000FFFFU, 0x00000000U, 0xC134CCCDU, 0xC0000000U,
    0x3FF33333U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000062U,
    0xC12EB7CAU, 0x000000B6U, 0x00000000U, 0xFFFFFFFFU, 0xB60637BDU, 0x00000000U, 0xB60637BDU, 0x00000062U,
    0x41DA1480U, 0x00000066U, 0x4297F131U, 0x00000072U, 0x42BBA9A1U, 0x0000007AU, 0x42CAE5C9U, 0x00000082U,
    0x42C6EAF9U, 0x0000008AU, 0x42BD801EU, 0x00000091U, 0x429BEED3U, 0x0000009CU, 0x423641DAU, 0x000000A8U,
    0xC1A94CFCU, 0x000000B6U, 0x00000000U, 0xFFFFFFFFU,
};
#endif

/* Aligns an attached item's matrix and position to a normalized bone basis and scaled offset on character o.
   Both games. */
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 bone) {
    f32 world[3];
    Vec3 off = D_006D7918;
    Vec3 rot = {0};
    Mat44 m;
    ItemObj *obj;

    obj = (ItemObj *)((Obj250L *)fx)->owner;
    if (obj != NULL) {
        Mat44 **jp = &((Mat44 **)((Slot1468 *)o->model)->blockTable)[bone];
        *(Mat44 *)obj->mat = **jp;
        flmatGetTrans(obj->pos, *jp);
        flvecNormalize(&obj->mat[0]);
        flvecNormalize(&obj->mat[4]);
        flvecNormalize(&obj->mat[8]);
        off.x *= o->scale[0];
        off.y *= o->scale[1];
        off.z *= o->scale[2];
        if (bone == 0xF) {
            off.x *= -1.0f;
        }
        if (((Obj250L *)fx)->unk4 != 0) {
            rot.y = gSinCosPi; /* turned round */
        }
        flvecApplyMat33(world, &off.x, obj->mat);
        ((Vec3 *)obj->pos)->x += ((Vec3 *)world)->x;
        ((Vec3 *)obj->pos)->y += ((Vec3 *)world)->y;
        ((Vec3 *)obj->pos)->z += ((Vec3 *)world)->z;
        flmatInit((f32 *)&m);
        flmatRotXYZ33(&m, rot.x, rot.y, rot.z);
        flmatMul33(obj->mat, &m, obj->mat);
    }
}
