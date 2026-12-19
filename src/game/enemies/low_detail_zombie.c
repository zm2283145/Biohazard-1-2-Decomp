// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > enemies > low_detail_zombie.c */
/* Low-detail zombie (type 37) and swaying crowd props (type 17): drawing. */

#include "low_detail_zombie.h"

/* Draws the swaying props belonging to t's crowd slice under a fixed directional light.
   Both games. */
void CrowdProp_DrawSwayGroup(struct Enemy *t, u16 unused, void *anim) {
    Vec3 dir;
    Mat44 m;
    Light l;
    LowZombieQuad col = D_006E49C0;
    Slot1468 *model;
    s32 i;
    CrowdPart *c;
    s32 j;

    dir = D_006E49D0;
    flSetRenderState(0x67, (u32)-1);
    memcpy(&l.w[13], &dir, sizeof(Vec3));
    memcpy(&l.w[9], &col, 0x10);
    memcpy(&l.w[1], &col, 0x10);
    flSetRenderState(0x5A, (u32)&l);
    model = t->model;
    for (i = 0; i < ((ModelPart *)model->buf)->nmats; i++) {
        flSetRenderState((i + 0x3A) & 0xFF, (u32)&gMaterials[model->ids[((ModelPart *)model->buf)->mats[i]]]);
    }
    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        c = &D_003873D0[j];
        if (c->type == t->unkBA7) {
            flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
            flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
            flSetRenderState(0x19, (u32)&m);
            flSetRenderState(0x5E, 0x32);
            flmatInit(&m);
            flmatMakeTrans(&m, c->sway + D_00710A80[j].x, D_00710A80[j].y, D_00710A80[j].z);
            flSetRenderState(0x1A, (u32)&m);
            flExecuteClay(((ModelPart *)model->buf)->group, 0);
        }
    }
    publish_base_lighting_block();
}

/* Evaluates the six bone rotation and translation curves for each low-detail zombie in t's slice and draws it.
   Both games. */
void LowZombie_DrawCrowd(struct Enemy *t, u16 unused, void *anim) {
    Slot1468 *model;
    LowZombieRec *e;
    FlBone *bone;
    s32 j;
    s32 i;
    s32 n;
    s32 h;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 tx;
    f32 ty;
    f32 tz;
    NodeCurves *nc;
    CurveKey *seg;

    h = Model_GetSkinWorkArea(0xFF);
    flSetRenderState(0x67, (u32)-1);
    model = t->model;
    for (i = 0; i < ((ModelPart *)model->buf)->nmats; i++) {
        flSetRenderState((i + 0x3A) & 0xFF, (u32)&gMaterials[model->ids[((ModelPart *)model->buf)->mats[i]]]);
    }
    for (j = t->crowdFirst; j < t->crowdFirst + t->crowdCount; j++) {
        e = &D_00386BD0[j];
        if (e->type == t->unkBA7) {
            for (n = 0; n < 6; n++) {
                bone = ((FlBone **)model->blocks)[n];
                rz = 0.0f;
                ry = 0.0f;
                rx = 0.0f;
                nc = &D_006E4930[n];
                tx = bone->local[3][0];
                ty = bone->local[3][1];
                tz = bone->local[3][2];
                if (nc->rx != NULL) {
                    seg = &nc->rx[e->key[n]];
                    rx = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->ry != NULL) {
                    seg = &nc->ry[e->key[n]];
                    ry = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->rz != NULL) {
                    seg = &nc->rz[e->key[n]];
                    rz = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->tx != NULL) {
                    seg = &nc->tx[e->key[n]];
                    tx = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->ty != NULL) {
                    seg = &nc->ty[e->key[n]];
                    ty = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                if (nc->tz != NULL) {
                    seg = &nc->tz[e->key[n]];
                    tz = seg[0].v + ((f32)e->frame[n] - seg[0].t) * (seg[1].v - seg[0].v) / (seg[1].t - seg[0].t);
                }
                flmatSetXYZ33(bone->local, rx, ry, rz);
                bone->local[3][0] = tx;
                bone->local[3][1] = ty;
                bone->local[3][2] = tz;
            }
            func_00340310(0, D_00710880[j], 0, (Mat44 *)t->mtx);
            t->mtx[12] = D_00710900[j].x;
            t->mtx[13] = D_00710900[j].y;
            t->mtx[14] = D_00710900[j].z;
            Actor_PoseSkeleton(t);
            flSetSkinTransMatrixList((f32 *)h, *(FlBone **)model->blocks);
            flSetMatrixList((s16 *)model->unk818, (f32 *)h);
            flExecuteClay(((ModelPart *)model->buf)->group, 0);
        }
    }
}
