/* BOTH GAMES | include > sliding_model.h */
#ifndef SLIDING_MODEL_H
#define SLIDING_MODEL_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The sliding model moves a room part and the visible object it finds by id. */
typedef struct SlidingLink {
    s8 live;
    s8 shown;
    u8 pad2[3];
    u8 id;
    u8 pad6[0x1C - 6];
    struct SlidingLink *next;
    u8 pad20[0x38 - 0x20];
    f32 x;
} SlidingLink;

typedef struct {
    Mat44 matrix;
    Vec3 origin;       /* 0x40: translation before the model moves */
    s32 unk4C;         /* 0x4C, 0x50, 0x54: cleared when a slide starts (start_sliding); not known yet */
    s32 unk50;
    s32 unk54;
    Vec3 unk58;        /* 0x58: set from D_006D5F38 when a slide starts; not known yet */
    SlidingLink *link;
} SlidingPose;

typedef struct {
    u8 active;
    s8 visible;
    u8 pad2[4];
    u8 index;          /* 0x06: the model slot from the room script */
    u8 pad7;
    u8 act[4];
    u8 padC[0x38 - 0xC];
    Vec3 pos;
    u8 pad44[0x50 - 0x44];
    Mat44 matrix;
    s16 rot[3];
    u8 pad96[0xD8 - 0x96];
    f32 dx;            /* 0xD8: displacement from home */
    u8 padDC[0x115 - 0xDC];
    u8 contactFlags;   /* 0x115: 1: left out of hits and collision (Actor.contactFlags) */
    u8 pad116[0x1A8 - 0x116];
    void *shadowDef;
    u8 pad1AC[0x1D8 - 0x1AC];
    void *hitShape;
    u8 pad1DC[0x508 - 0x1DC];
    Vec3 home;         /* 0x508 */
    u8 pad514[0x524 - 0x514];
    s8 layerCount;
    u8 pad525[0xC36 - 0x525];
    u8 event;
    u8 step;
    u8 padC38[8];
    SlidingPose *bound; /* 0xC40: aligned inside work */
    u8 padC44[0xC94 - 0xC44];
    s32 enemyFlags;
    u8 padC98[0xCD8 - 0xC98];
    u8 work[0x80];     /* 0xCD8 */
} SlidingModel;

typedef void (*SlidingAction)(Thing *t);

extern SlidingLink *D_0023BDDC;
extern Vec3 gSlidingModelHome;

void SlidingModel_Init(SlidingModel *s);
void start_sliding(DrawObjFull *o);
void SlidingModel_Update(Thing *t);
void SlidingModel_FinishCycle(DrawObjFull *o);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

#endif
