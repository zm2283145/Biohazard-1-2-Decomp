// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > eff_update_bone_follow65.c */
/* Steps bone-follow child effect 0x65 through its delay, tracking, detach, and fade-out sub-states. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"

typedef struct {
    s16 x, y, z, w;
} PieceAngles;

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

typedef struct {
    s16 ids[16];
    void *objs[16];
} ChildPartsView;

typedef struct Eff65 {
    s8 active;
    s8 visible;
    u8 unk2;
    u8 kind;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 list;
    u8 act[4];
    s16 timer0;
    s16 timer1;
    s16 timer2;
    s16 timer3;
    void *update;
    void *draw;
    struct Eff65 *next;
    struct Eff65 *prev;
    void *target;
    u8 unk28[8];
    u8 unk30;
    u8 nparts;
    u8 unk32[6];
    Vec3 pos;
    f32 ofs[3];
    u8 unk50[0xD0 - 0x50];
    f32 unkD0;
    f32 unkD4;
    f32 unkD8;
    f32 unkDC;
    f32 unkE0;
    u8 unkE4[0x114 - 0xE4];
    s16 partIds[16];
    void *parts[16];
    u8 unk174[0x1F0 - 0x174];
    void *mtx;
    void *unk1F4;
    s32 unk1F8;
    u8 unk1FC[0x206 - 0x1FC];
    s16 unk206;
} Eff65;

void Effect_SampleTrackPose(Eff65 *e, SampledXform *x, u16 group, s32 id);
void Eff_SamplePieceChannels(Eff65 *e, void *part);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void Effect_ReleaseParts(Eff65 *e);
void Effect_Free(Eff65 *e);
void Eff_StepBoneFollow65Children(Eff65 *e);
void Effect_PushPartTowardCamera(Eff65 *e, void *part, f32 dist);

void update_child_resource65_delay_follow_and_detach_work_candidate(Eff65 *e) {
    f32 out[4];
    f32 out2[4];
    SampledXform x;
    SampledXform x2;
    s32 i;
    Eff65 *owner;
    ChildPartsView *parts;
    ChildXform *part;
    owner = e->target;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 0;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->timer0 = 5;
        e->timer3 = 10;
    case 1:
        switch (e->act[1]) {
        case 0:
            if (--e->timer0 >= 0) {
                break;
            }
            e->timer0 = 0;
            e->visible = 1;
            e->act[1]++;
            e->pos.x = e->ofs[0];
            e->pos.y = e->ofs[1];
            e->pos.z = e->ofs[2];
        case 1:
            if (--e->timer3 < 0) {
                e->act[1]++;
            }
            goto step_parts;
        case 3:
            if (e->timer1 < 0) {
                Effect_ReleaseParts(e);
                Effect_Free(e);
                break;
            }
        step_parts:
            parts = (ChildPartsView *)e->partIds;
            e->timer1--;
            for (i = 0; i < e->nparts; i++) {
                part = parts->objs[i];
                if (parts != NULL) {
                    x.trans.x = x.trans.y = x.trans.z = 0.0f;
                    x.scale.x = x.scale.y = x.scale.z = 1.0f;
                    x.rot.x = x.rot.y = x.rot.z = 0;
                    Effect_SampleTrackPose(e, &x, e->unk206, parts->ids[i] - 1);
                    Eff_SamplePieceChannels(e, part);
                    if (e->mtx != NULL) {
                        x.trans.x += e->unkD8;
                        x.trans.y = owner->pos.y;
                        x.trans.z += e->unkE0;
                        flvecApplyMat33(out, &x.trans.x, (f32 *)e->mtx);
                    } else {
                        out[0] = x.trans.x + e->unkD8;
                        out[1] = x.trans.y + e->unkDC;
                        out[2] = x.trans.z + e->unkE0;
                    }
                    part->pos[0] = e->ofs[0] + out[0];
                    part->pos[1] = 40.0f + (e->ofs[1] + out[1]);
                    part->pos[2] = e->ofs[2] + out[2];
                    part->rot = x.rot;
                    part->scale = x.scale;
                    part->origin[0] = part->origin[1] = part->origin[2] = 1.0f;
                    part->unk1C = part->unk20 = 0;
                }
            }
            e->timer2 += 2;
            break;
        case 2:
            parts = (ChildPartsView *)e->partIds;
            if (owner->active == 0) {
                e->act[1] = e->act[1] + 1;
                e->unkD0 = 0.0f;
                e->unkDC = 0.0f;
                Eff_StepBoneFollow65Children(e);
                goto step_parts;
            }
            for (i = 0; i < e->nparts; i++) {
                part = parts->objs[i];
                x2.trans.x = x2.trans.y = x2.trans.z = 0.0f;
                x2.scale.x = x2.scale.y = x2.scale.z = 1.0f;
                x2.rot.x = x2.rot.y = x2.rot.z = 0;
                Effect_SampleTrackPose(e, &x2, e->unk206, parts->ids[i] - 1);
                Eff_SamplePieceChannels(e, part);
                if (e->mtx != NULL) {
                    x2.trans.x += e->unkD8;
                    x2.trans.y = owner->pos.y;
                    x2.trans.z += e->unkE0;
                    flvecApplyMat33(out2, &x2.trans.x, (f32 *)e->mtx);
                } else {
                    out2[0] = x2.trans.x + e->unkD8;
                    out2[1] = x2.trans.y + e->unkDC;
                    out2[2] = x2.trans.z + e->unkE0;
                }
                part->pos[0] = e->ofs[0] + out2[0];
                part->pos[1] = e->ofs[1] + out2[1];
                part->pos[2] = e->ofs[2] + out2[2];
                Effect_PushPartTowardCamera(e, part, 15.0f);
            }
            e->timer2 += 2;
            break;
        }
        break;
    }
}
