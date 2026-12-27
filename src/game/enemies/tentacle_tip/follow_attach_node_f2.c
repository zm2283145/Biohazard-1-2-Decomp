// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > tentacle tip > follow_attach_node_f2.c */
#define UPSTREAM_F2_PORT 1
/* How a tentacle's tip stays on its target in File 2. */

#include "common.h"
#include "follow_attach_node_f2.h"

PairBones gTentaclePairBones = {
    { 8, 5, 9, 6 },
};

/* Keeps the tip at the place where it holds on to its target, and turns it the way the body bends there. Returns 0 when
   it holds nobody.
   Runs when TentacleTip_ClingAndBite calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 TentacleTip_FollowAttachNode(TipActor *t) {
    AttachPlace *node;
    TipActor *target = (TipActor *)t->target;
    PairBones pairBones = gTentaclePairBones;
    Vec3 rotOfs;
    Vec3 axis;
    Vec3 mid;

    if (target == NULL) {
        return 0;
    }
    if (t->player <= 0) {
        return 0;
    }
    node = &gTentacleAttachNodes[t->node];
    t->rot[0] = 0;
    if (t->node < 6) {
        Vec3_Scale(&rotOfs.x, &node->offset.x, target->size);
        flvecApplyMat33_2(&rotOfs.x, ((BonesView *)target->model)->bones[node->bone]);
        func_003404F0(t->pos, &rotOfs.x, target->model->bones[node->bone]->m[3]);
        if (t->node == 3 || t->node == 4) {
            PointToPoint(&axis.x, target->model->bones[node->bone]->m[3], target->model->bones[0xA]->m[3]);
            flvecRotY(&axis.x, D_00239D30 * (s32)(u16)(-target->rot[1]) / 65536.0f);
            if (axis.y != 0.0f && axis.z != 0.0f) {
                axis.x = 0.0f;
                flvecNormalize(&axis.x);
                t->rot[0] = 0x4000 - (u16)(s16)(s32)(0.5f + 65536.0f * flArcTan2(axis.y, axis.z) / D_00239D30);
            }
        }
    } else {
        flvecApplyMat33(&rotOfs.x, &node->offset.x, ((BonesView *)target->model)->bones[node->bone]);
        func_003404F0(&mid.x, target->model->bones[pairBones.b[t->node - 6]]->m[3], target->model->bones[node->bone]->m[3]);
        Vec3_Scale(&mid.x, &mid.x, 0.5f);
        func_003404F0(t->pos, &rotOfs.x, &mid.x);
        PointToPoint(&axis.x, target->model->bones[node->bone]->m[3],
                     target->model->bones[pairBones.b[t->node - 6]]->m[3]);
        flvecRotY(&axis.x, D_00239D30 * (s32)(u16)(-target->rot[1]) / 65536.0f);
        if (axis.y != 0.0f && axis.z != 0.0f) {
            axis.x = 0.0f;
            flvecNormalize(&axis.x);
            t->rot[0] = 0x4000 - (u16)(s16)(s32)(0.5f + 65536.0f * flArcTan2(axis.y, axis.z) / D_00239D30);
        }
    }
    t->rot[1] = Enemy_GetBearingToPlayer((Thing *)t, target->kind);
    return 1;
}
