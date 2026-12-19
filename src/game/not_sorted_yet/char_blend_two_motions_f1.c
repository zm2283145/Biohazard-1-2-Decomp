/* FILE 1 ONLY | game > not sorted yet > char_blend_two_motions_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"

u16 random_number(s32 n);

typedef struct {
    s16 v[4];
} MotRefCopy;

typedef struct {
    s8 set;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} MotInfoCopy;
void Char_UnpackMotionRef(DrawObjFull *o, MotInfoCopy *info, MotRefCopy *m);
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
void initialize_actor_animation_channel_in_selected_node_bank_candidate(f32 z, DrawObjFull *o, void *set, s32 frame, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);

Obj250L *Effect_Spawn(void *m, f32 *ofs, s32 a, s32 id, s32 variant, s32 flags, void *update);

void Char_ApplyMotionRef(DrawObjFull *o, void *ref, f32 a, f32 b);
void flmatGetTrans(void *trans, const void *lpmat);
void flmatRotXYZ33(void *lpmat, f32 x, f32 y, f32 z);
void flmatMul33(void *lpdst, const void *lpsrc1, const void *lpsrc2);

/* Applies motion ref1 on the primary channel, unpacks ref2 across the secondary channels, and blends both by w.
   File 1 only. */
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w) {
    MotInfoCopy info;
    void *set;
    f32 inv;

    Char_ApplyMotionRef(o, ref1, 0.0f, 0.0f);
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    Char_UnpackMotionRef(o, &info, ref2);
    set = Char_GetMotionSet(o, info.set);
    if (set != NULL) {
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame1, 1, 1);
        initialize_actor_animation_channel_in_selected_node_bank_candidate(0.0f, o, set, info.frame0, 0, 1);
        o->unk1F8 = w;
        inv = 1.0f - w;
        o->unk218 = w;
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, inv);
        blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, w, inv);
    }
}

/* Aligns an attached item's matrix and position to a normalized bone basis and scaled offset on character o.
   File 1 only. */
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
            rot.y = D_00239CA0;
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

/* Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative.
   File 1 only. */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter) {
    s8 *cnt = (s8 *)counter;
    s32 bone;
    u16 idx;
    s32 dur;
    Obj250L *e;

    if (*cnt < 0) {
        switch (o->kind) {
        case 0:
            bone = 0x11;
            idx = random_number(1) & 3;
            dur = 0x10;
            break;
        case 2:
            bone = 0x12;
            idx = (random_number(1) & 3) + 4;
            dur = bone;
            break;
        case 0x16:
            bone = 0x18;
            idx = (random_number(1) & 3) + 8;
            dur = 0xE;
            break;
        default:
            return;
        }
        e = Effect_Spawn(
            NULL, &D_006D7C60[idx].x, 0xFFFE, 0x69, 0, 0x1A593, Effect_RunStepByType);
        if (e != NULL) {
            u32 bones = (u32)((Slot1468 *)o->model)->blockTable;
            e->visible = 0;
            e->unk4 = idx;
            e->timer3 = dur;
            e->target = *(void **)(bones + bone * 4);
            *(Thing **)e->unk28 = o;
            e->unk5 = bone;
            e->unk92 = D_006D7CF0[e->unk4];
        }
        *cnt = (random_number(1) % 85) + 5;
    } else {
        (*cnt)--;
    }
}
