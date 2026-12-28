// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > enemies > low_detail_zombie.c */
/* Low-detail zombie (type 37) and swaying crowd props (type 17): drawing. */

#include "low_detail_zombie.h"

LowZombieQuad D_006E49C0 = {.color = {0.6f, 0.6f, 0.6f, 0.0f}};

Vec3 D_006E49D0 = {0.0f, 0.0f, -1.0f};

#ifdef VERSION_F2
u32 D_00725CC0[36] = {
    0x00000000U, 0x00000000U, 0x3C9DC50DU, 0x42200000U, 0x3CAC94B4U, 0x422C0000U, 0x3BEA39C5U, 0x42700000U, 0x3BBCA537U,
    0x42820000U, 0x3B4575C0U, 0x42960000U, 0x3AE0A84CU, 0x429E0000U, 0xB80205FFU, 0x42AE0000U, 0xBAAA0019U, 0x42B40000U,
    0xBB5C11E4U, 0x42DA0000U, 0xBB981BEBU, 0x42F40000U, 0xBBB17050U, 0x43020000U, 0xBBB7BAEDU, 0x43040000U, 0xBBC1333CU,
    0x43070000U, 0xBBD41312U, 0x430D0000U, 0x00000000U, 0x431C0000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
};

u32 D_00725D50[32] = {
    0x00000000U, 0x00000000U, 0xBBAB7132U, 0x42200000U, 0xBBB84988U, 0x422C0000U, 0xBC0090B4U, 0x42700000U,
    0xBBE2B064U, 0x42820000U, 0xBB788334U, 0x42960000U, 0xBB23C643U, 0x429E0000U, 0x38FDC161U, 0x42AE0000U,
    0x39BD449AU, 0x42B40000U, 0x3AA350D3U, 0x42DA0000U, 0x3AF0E90CU, 0x42F40000U, 0x3B102DE0U, 0x43020000U,
    0x3B16249AU, 0x43040000U, 0x3B1F0E4EU, 0x43070000U, 0x3B30D0EEU, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_00725DD0[32] = {
    0x00000000U, 0x00000000U, 0xBD3356DAU, 0x42200000U, 0xBD40CA60U, 0x422C0000U, 0xBD868124U, 0x42700000U,
    0xBD6D41B7U, 0x42820000U, 0xBD02656BU, 0x42960000U, 0xBCAC57E2U, 0x429E0000U, 0x3A595140U, 0x42AE0000U,
    0x3B25BD94U, 0x42B40000U, 0x3BFDF3B6U, 0x42DA0000U, 0x3C3790FBU, 0x42F40000U, 0x3C5A22F7U, 0x43020000U,
    0x3C62C55DU, 0x43040000U, 0x3C6FB2ABU, 0x43070000U, 0x3C84C8BDU, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_00725E50[32] = {
    0x00000000U, 0x00000000U, 0x4009A2E0U, 0x42200000U, 0x401C2E27U, 0x422C0000U, 0x409C18F2U, 0x42700000U,
    0x40A0B1F0U, 0x42820000U, 0x4098E0FEU, 0x42960000U, 0x408C504CU, 0x429E0000U, 0x405DBFDFU, 0x42AE0000U,
    0x40476E93U, 0x42B40000U, 0x3F669CCBU, 0x42DA0000U, 0x3DFB0E5EU, 0x42F40000U, 0xBE85985BU, 0x43020000U,
    0xBEB545E9U, 0x43040000U, 0xBEA428F6U, 0x43070000U, 0xBE6C219FU, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_00725ED0[32] = {
    0x42DC0000U, 0x00000000U, 0x42E3C625U, 0x42200000U, 0x42E337DCU, 0x422C0000U, 0x42DAC6DCU, 0x42700000U,
    0x42DA62F8U, 0x42820000U, 0x42DC71B7U, 0x42960000U, 0x42DD6282U, 0x429E0000U, 0x42DF4ED9U, 0x42AE0000U,
    0x42E007AEU, 0x42B40000U, 0x42E49AD4U, 0x42DA0000U, 0x42E47190U, 0x42F40000U, 0x42E355C3U, 0x43020000U,
    0x42E1ED01U, 0x43040000U, 0x42DF9B71U, 0x43070000U, 0x42DAEA99U, 0x430D0000U, 0x42DC0000U, 0x431C0000U,
};

u32 D_00725F50[32] = {
    0x00000000U, 0x00000000U, 0xBE07E9D9U, 0x42200000U, 0xBE16084AU, 0x422C0000U, 0xBE7E5A79U, 0x42700000U,
    0xBE82AFDEU, 0x42820000U, 0xBE7D798EU, 0x42960000U, 0xBE6A11A9U, 0x429E0000U, 0xBE3BD838U, 0x42AE0000U,
    0xBE2A4DF4U, 0x42B40000U, 0xBD6B6391U, 0x42DA0000U, 0xBC24228AU, 0x42F40000U, 0x3C807FEDU, 0x43020000U,
    0x3CB4506AU, 0x43040000U, 0x3CA3AF32U, 0x43070000U, 0x3C6B8D82U, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_00725FD0[36] = {
    0xBDA5A576U, 0x00000000U, 0xBDA129CCU, 0x42200000U, 0xBDA0D3D0U, 0x422C0000U, 0x3D538DE7U, 0x42700000U, 0x3DBA5333U,
    0x42820000U, 0x3D9A9974U, 0x42960000U, 0x3D87021DU, 0x429E0000U, 0x3D36640AU, 0x42AE0000U, 0x3D18969AU, 0x42B40000U,
    0xBB693E1DU, 0x42DA0000U, 0xBD007033U, 0x42F40000U, 0xBD467275U, 0x43020000U, 0xBD57BC7FU, 0x43040000U, 0xBD718655U,
    0x43070000U, 0xBD9287C2U, 0x430D0000U, 0xBDA5A576U, 0x431C0000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
};

u32 D_00726060[32] = {
    0x00000000U, 0x00000000U, 0xBA3955F8U, 0x42200000U, 0xBA473ABDU, 0x422C0000U, 0x3AD92FB2U, 0x42700000U,
    0x3B1CA18CU, 0x42820000U, 0x3B408B76U, 0x42960000U, 0x3B4A9260U, 0x429E0000U, 0x3B57060CU, 0x42AE0000U,
    0x3B53CFF6U, 0x42B40000U, 0x3B17B741U, 0x42DA0000U, 0x3ADBCEC8U, 0x42F40000U, 0x3AA808C8U, 0x43020000U,
    0x3A9B3073U, 0x43040000U, 0x3A87CA64U, 0x43070000U, 0x3A41FC8FU, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_007260E0[32] = {
    0x00000000U, 0x00000000U, 0x3C63B470U, 0x42200000U, 0x3C74C6E7U, 0x422C0000U, 0x3C941A69U, 0x42700000U,
    0x3C9B7BF2U, 0x42820000U, 0x3B053C15U, 0x42960000U, 0xBBB00FFEU, 0x429E0000U, 0xBCA91969U, 0x42AE0000U,
    0xBCD81ADFU, 0x42B40000U, 0xBCA1D53DU, 0x42DA0000U, 0xBC6C7000U, 0x42F40000U, 0xBC352008U, 0x43020000U,
    0xBC273711U, 0x43040000U, 0xBC124F22U, 0x43070000U, 0xBBD106EEU, 0x430D0000U, 0x00000000U, 0x431C0000U,
};

u32 D_00726160[36] = {
    0x3E1F34D7U, 0x00000000U, 0xBCE13D32U, 0x42200000U, 0xBD22DA55U, 0x422C0000U, 0xBDCE59B0U, 0x42700000U, 0xBDF2F3C3U,
    0x42820000U, 0xBD535760U, 0x42960000U, 0xBCB12902U, 0x429E0000U, 0x3BF82F51U, 0x42AE0000U, 0x3C927914U, 0x42B40000U,
    0x3DA8E821U, 0x42DA0000U, 0x3E01B1D9U, 0x42F40000U, 0x3E1D883CU, 0x43020000U, 0x3E1F07C0U, 0x43040000U, 0x3E1F2F12U,
    0x43070000U, 0x3E1F35A0U, 0x430D0000U, 0x3E1F34D7U, 0x431C0000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
};

u32 D_007261F0[32] = {
    0x3CEFEF7CU, 0x00000000U, 0x3AA4A05EU, 0x42200000U, 0x39BDCAD1U, 0x422C0000U, 0x3B198D04U, 0x42700000U,
    0x3B436DA8U, 0x42820000U, 0x3A91E215U, 0x42960000U, 0x398C825AU, 0x429E0000U, 0x3B4AE643U, 0x42AE0000U,
    0x3B8A8B09U, 0x42B40000U, 0x3C3B7308U, 0x42DA0000U, 0x3C862B28U, 0x42F40000U, 0x3C9F0E4EU, 0x43020000U,
    0x3CA5460BU, 0x43040000U, 0x3CAE9AB3U, 0x43070000U, 0x3CC1461BU, 0x430D0000U, 0x3CEFEF7CU, 0x431C0000U,
};

u32 D_00726270[32] = {
    0x3D14DC66U, 0x00000000U, 0x3D3AECD0U, 0x42200000U, 0x3D3A16E8U, 0x422C0000U, 0x3D1FDAC7U, 0x42700000U,
    0x3D17F738U, 0x42820000U, 0x3C4FAACEU, 0x42960000U, 0x3B14E5D6U, 0x429E0000U, 0x3B9ED395U, 0x42AE0000U,
    0x3BCA70D2U, 0x42B40000U, 0x3C736695U, 0x42DA0000U, 0x3CAA6091U, 0x42F40000U, 0x3CC857F3U, 0x43020000U,
    0x3CCFD4BFU, 0x43040000U, 0x3CDB120AU, 0x43070000U, 0x3CF18A87U, 0x430D0000U, 0x3D14DC66U, 0x431C0000U,
};

u32 D_007262F0[36] = {
    0xBDCC3B0CU, 0x00000000U, 0x3C775105U, 0x42200000U, 0x3CC23316U, 0x422C0000U, 0x3D947CFAU, 0x42700000U, 0x3DC06E1AU,
    0x42820000U, 0x3E12D235U, 0x42960000U, 0x3E274470U, 0x429E0000U, 0x3E125700U, 0x42AE0000U, 0x3E09463DU, 0x42B40000U,
    0x3D9D6627U, 0x42DA0000U, 0x3D1A61E1U, 0x42F40000U, 0x3C5E9C02U, 0x43020000U, 0x3BF7C244U, 0x43040000U, 0xBAC1DB01U,
    0x43070000U, 0xBCECD6C3U, 0x430D0000U, 0xBDCC3B0CU, 0x431C0000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
};

u32 D_00726380[32] = {
    0xBBC660A2U, 0x00000000U, 0xBB04406CU, 0x42200000U, 0xBAE0C9DAU, 0x422C0000U, 0x00000000U, 0x42700000U,
    0x3BBFEC14U, 0x42820000U, 0x3CB8194CU, 0x42960000U, 0x3CEFC7A4U, 0x429E0000U, 0x3C9A5CA3U, 0x42AE0000U,
    0x3C6CE9A3U, 0x42B40000U, 0xBC614BE0U, 0x42DA0000U, 0xBD076D11U, 0x42F40000U, 0xBD381C71U, 0x43020000U,
    0xBD4447C3U, 0x43040000U, 0xBD568944U, 0x43070000U, 0xBD261D00U, 0x430D0000U, 0xBBC660A2U, 0x431C0000U,
};

u32 D_00726400[32] = {
    0x3DFF9160U, 0x00000000U, 0x3D2A6091U, 0x42200000U, 0x3D10D280U, 0x422C0000U, 0x00000000U, 0x42700000U,
    0xBCE29521U, 0x42820000U, 0xBDCA4F44U, 0x42960000U, 0xBE02C908U, 0x429E0000U, 0xBDD9378FU, 0x42AE0000U,
    0xBDC56042U, 0x42B40000U, 0xBD09539CU, 0x42DA0000U, 0x3C1BC771U, 0x42F40000U, 0x3D136F7EU, 0x43020000U,
    0x3D2E8F2AU, 0x43040000U, 0x3D573EABU, 0x43070000U, 0x3D95CAF3U, 0x430D0000U, 0x3DFF9160U, 0x431C0000U,
};

/* Rotation tracks, then translation tracks, for the six nodes in LowZombie_DrawCrowd. */
NodeCurves D_006E4930[6] = {
    {NULL, NULL, NULL, NULL, NULL, NULL},
    {NULL, NULL, NULL, NULL, NULL, NULL},
    {
        (CurveKey *)D_00725CC0,
        (CurveKey *)D_00725D50,
        (CurveKey *)D_00725DD0,
        (CurveKey *)D_00725E50,
        (CurveKey *)D_00725ED0,
        (CurveKey *)D_00725F50,
    },
    {(CurveKey *)D_00725FD0, (CurveKey *)D_00726060, (CurveKey *)D_007260E0, NULL, NULL, NULL},
    {(CurveKey *)D_00726160, (CurveKey *)D_007261F0, (CurveKey *)D_00726270, NULL, NULL, NULL},
    {(CurveKey *)D_007262F0, (CurveKey *)D_00726380, (CurveKey *)D_00726400, NULL, NULL, NULL},
};
#endif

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
