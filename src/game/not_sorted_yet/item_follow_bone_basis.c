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
