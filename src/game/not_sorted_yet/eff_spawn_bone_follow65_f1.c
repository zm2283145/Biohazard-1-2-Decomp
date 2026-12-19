/* FILE 1 ONLY | game > not sorted yet > eff_spawn_bone_follow65_f1.c */
/* GAME.BIN (File 1): per-frame effect tasks. */

#include "common.h"
#include "gamedecl.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "actor_step.h"

/* match: the original leaves two pointers in a1 and a2 when it calls flmatInit, so this file declares it with more
   arguments, and so keeps its own declarations of the maths functions instead of including vu0.h. */
void flmatInit(f32 *m, ...);

void flmatGetTrans(void *trans, const void *lpmat);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);

typedef struct ChildTrackPart ChildTrackPart;

#include "shot.h"

void flmatSetTrans(void *lpmat, f32 x, f32 y, f32 z);
void Effect_InitParts(Obj250L *p, void *def, void *parts, s32 mask);

/* Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records.
   File 1 only. */
void Eff_SpawnBoneFollow65(void *o) {
    Vec3 off = D_006D5508;
    f32 pos[3];
    void *grp[2];
    f32 rot[16];
    Thing *t;
    Obj250L *c;
    s32 bone;

    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = gThingKinds[t->kind].defs;
        flmatInit(rot, &off, &D_006D5508);
        Mtx_RotAngles(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)&t->model->blockTable[bone * 4]);
        flmatGetTrans(pos, *(f32 **)&t->model->blockTable[bone * 4]);
        func_003404F0(pos, pos, (f32 *)&off);
        if ((c = Effect_AllocForId(0x65)) != NULL) {
            Effect_SelectVariant(c, 0x65, 0);
            Effect_FindDefinition((s32)c, grp, (u16)c->unk206);
            c->update = update_child_resource65_delay_follow_and_detach_work_candidate;
            c->unk4 = 0;
            c->draw = Effect_DrawQueuedPart;
            c->kind = 5;
            c->ofs[0] = pos[0];
            c->ofs[1] = 0.0f;
            c->ofs[2] = pos[2];
            flmatCopy((f32 *)&c->mtxCopy, rot);
            c->mtx = &c->mtxCopy;
            c->flags = 0x1A193;
            Effect_InitParts(c, grp[0], grp[1], -1);
            c->target = o;
        }
    }
}

/* Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it.
   File 1 only. */
void Eff_StepBoneFollow65Children(Obj250L *e) {
    Mat44 m;
    Vec3 pos;
    Thing *owner = e->target;

    flmatCopy(&m, &e->mtxCopy);
    flmatGetTrans(&pos, &m);
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    pos.x += e->pos.x;
    pos.y += owner->pos[1];
    pos.z += e->pos.z;
    Effect_SpawnStandard(&m, &pos.x, 0, 0x66, 0, 0x1A193);
    flmatInit((f32 *)&m);
    Coll_PutOnFloor(&pos.x, (f32 *)&m, 0xFF);
    flmatGetTrans(&pos, &m);
    pos.y += 3.0f;
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    Effect_SpawnStandard(&m, &pos.x, 0xFFFF, 0x67, 0, 0x1A193);
}
