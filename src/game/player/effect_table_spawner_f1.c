// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > effect_table_spawner_f1.c */
/* Spawns a table-driven render effect or delayed effect spawner from D_006DFAB0, binding its random model variant,
   part instances, parent matrix, offset, and camera-facing update callback. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "vu0.h"

typedef struct {
    s16 id;         /* 0x00 */
    u8 mask;        /* 0x02 */
    u8 delay;       /* 0x03 */
    u16 flags;      /* 0x04 */
} EffectTableRow;

typedef struct {
    s32 partOfs;    /* 0x00 */
    u8 pad4[8];     /* 0x04 */
    u16 count;      /* 0x0C */
    u8 padE[4];     /* 0x0E */
    s16 duration;   /* 0x12 */
} EffectModelHdr;

typedef struct {
    u8 pad0[4];
    u8 resIdx;      /* 0x04 */
    u8 row;         /* 0x05 */
    u8 partId;      /* 0x06 */
    u8 pad7;        /* 0x07 */
} EffectPartDef;

typedef struct {
    u8 pad0;
    u8 row;         /* 0x01 */
    u16 resId;      /* 0x02 */
    u32 flags;      /* 0x04 */
    Obj250L *owner; /* 0x08 */
} EffectPartInst;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} PartAngles;

typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTable;

extern u8 *D_003065DC[];
extern EffectTableRow D_006DFAB0[];
extern f32 D_00239E94;
extern f32 D_00239CDC;

Obj250L *allocate_render_work(s16 id);
s32 random_number(s32 n);
void bind_effect_resource_id_model_index(Obj250L *e, u16 id, s16 variant);
void tick_follow_effect(Obj250L *e);
void tick_delayed_effect_spawner(Obj250L *e);
void Effect_TickFacingCamera(Obj250L *e);
void Effect_DrawQueuedPart(Obj250L *e);
EffectPartInst *Effect_TakePart(void);
u16 find_resource_id(u8 idx);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_003404F0(f32 *out, f32 *base, f32 *ofs);

EffectTableRow D_006DFAB0[77] = {
    {0, 0, 0, 16},        {1, 0, 0, 16},        {3, 0xFF, 0, 4},        {4, 0xFF, 0, 4},        {6, 0xFF, 0, 4},
    {8, 0, 0, 32},        {9, 0xFF, 0, 128},    {10, 1, 0, 32},         {12, 1, 0, 64},         {200, 7, 0, 0},
    {201, 0xFF, 0, 0},    {202, 0, 0, 1},       {203, 0, 0, 0},         {204, 0, 0, 3},         {205, 0, 0, 1},
    {206, 0, 0, 1},       {207, 0, 0, 0},       {208, 0, 0, 16},        {210, 0xFF, 0, 5},      {31, 0, 0, 272},
    {35, 0xFF, 0, 0},     {130, 0, 0x0F, 272},  {211, 0xFF, 0, 3},      {212, 0xFF, 0, 4},      {213, 0xFF, 0, 4},
    {214, 0xFF, 0, 513},  {215, 0, 0, 0},       {216, 0xFF, 0, 5},      {217, 0xFF, 0, 4},      {218, 0xFF, 0, 4},
    {219, 0xFF, 0, 513},  {51, 0x0E, 0, 0},     {52, 0x0E, 0, 0},       {54, 0xFF, 0x0A, 2304}, {160, 0, 0x14, 1539},
    {161, 0, 0x14, 1539}, {162, 0, 0x14, 1539}, {163, 0, 0x14, 1539},   {164, 0, 0x14, 1539},   {165, 0, 0x14, 1539},
    {166, 0, 0x14, 1539}, {167, 0, 0x14, 1539}, {168, 0, 0x14, 1539},   {169, 0, 0x14, 1539},   {170, 0, 0x14, 1539},
    {171, 0, 0x14, 1539}, {172, 0, 0x14, 1539}, {173, 0, 0x14, 1539},   {174, 0, 0x14, 1539},   {175, 0, 0x14, 1539},
    {176, 0, 0x14, 1539}, {177, 0, 0x14, 1539}, {178, 0, 0x14, 1539},   {179, 0, 0x14, 1539},   {180, 0, 0x14, 1539},
    {181, 0, 0x14, 1539}, {182, 0, 0x14, 1539}, {183, 0, 0x14, 1539},   {184, 0, 0x14, 1539},   {185, 0, 0x14, 1539},
    {186, 0, 0x14, 1539}, {187, 0, 0x14, 1539}, {220, 0xFF, 0x18, 257}, {221, 0xFF, 0x18, 257}, {222, 0xFF, 0, 513},
    {129, 0x0B, 0, 0},    {224, 0xFF, 0, 0},    {225, 0xFF, 0, 3},      {226, 0xFF, 0, 0},      {227, 0, 0, 0x1000},
    {228, 0, 0, 0x1000},  {229, 0, 0, 0x1000},  {230, 0, 0, 0x1000},    {231, 0, 0, 0x1000},    {-1, 0, 0, 0},
    {0, 0, 0, 0},         {0, 0, 0, 0},
};

/* Looks up `abs(id)` in D_006DFAB0 and allocates either a delayed spawner (when bit 0x100 is set and id >= 0) or
   an active multi-part render effect attached to `on` at `pos` and `rot`; returns 0 on success or -1 on failure.
   File 1 only. */
s32 instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, Mat44 *on, Vec3 *pos, PartAngles *rot) {
    Mat44 m;
    PartAngles rbuf;
    u8 *counts;
    s32 dly;
    s32 absId;
    EffectPartDef *pdef;
    u8 *bank;
    PartTable *pt;
    s32 i;
    u8 *tableBase;
    Obj250L *e;
    EffectTableRow *row;
    EffectModelHdr *hdr;
    s32 neg;
    s16 resId;
    EffectPartInst *part;

    counts = (u8 *)(0x301300 + (s32)D_003065DC[0]);
    if ((s16)id < 0) {
        id = (s16)(-id);
        neg = 1;
    } else {
        neg = 0;
    }
    row = D_006DFAB0;
    absId = (s16)id;
    row--;
    do {
        row++;
        if (row->id < 0) {
            return -1;
        }
    } while (row->id != absId);

    if ((e = allocate_render_work(row->id)) != NULL) {
        u32 f;

        resId = row->id;
        bind_effect_resource_id_model_index(e, resId, (s16)(u16)((random_number(1) & 0xFFFF) % counts[resId]));
        bank = (u8 *)(0x301000 + (s32)D_003065DC[0]);
        tableBase = *(u8 **)(bank + 0x1C);
        hdr = (EffectModelHdr *)(tableBase + (u16)e->unk206 * 20);
        pdef = (EffectPartDef *)(tableBase + hdr->partOfs);

        e->active = 1;
        e->visible = 0;
        e->timer0 = 0;
        e->unk240 = hdr->duration;
        e->timer1 = hdr->duration;
        e->timer2 = 0;
        e->timer3 = row->delay;
        e->update = tick_follow_effect;
        e->kind = 0xDE;
        e->unk4 = id;
        e->draw = Effect_DrawQueuedPart;
        f = row->flags;
        e->unk23C = f & ~0x100;
        e->unk1F4 = bank;
        e->unk1F8 = *(s32 *)(bank + 0x18);
        e->ofs[2] = 0.0f;
        e->ofs[1] = 0.0f;
        e->ofs[0] = 0.0f;

        if ((row->flags & 0x100) && neg == 0) {
            e->timer0 = 0;
            dly = row->delay;
            if (dly != 0) {
                e->timer1 = dly;
            } else {
                e->timer1 = e->timer1 / 2;
            }
            e->unk23E = -absId;
            if (pos != NULL) {
                e->pos = *pos;
            } else {
                e->pos.z = 0.0f;
                e->pos.y = 0.0f;
                e->pos.x = 0.0f;
            }
            if (rot != NULL) {
                *(PartAngles *)e->unk90 = *rot;
            } else {
                *(s16 *)e->unk94 = 0;
                e->unk92 = 0;
                *(s16 *)e->unk90 = 0;
            }
            e->mtx = on;
            e->update = tick_delayed_effect_spawner;
            return 0;
        }

        if (on != NULL) {
            e->mtxCopy = *on;
            e->mtx = &e->mtxCopy;
            e->target = on;
        } else {
            flmatInit((f32 *)&e->mtxCopy);
            e->mtx = NULL;
            e->unk23C &= ~1;
        }

        if ((row->flags & 0x800) != 0) {
            s16 *ry = &rbuf.y;

            *ry = random_number(1);
            if (rot == NULL) {
                rbuf.z = 0;
                rot = &rbuf;
                rbuf.x = 0;
            } else {
                rot->y += *ry;
            }
        }

        if (rot != NULL && (rot->x != 0 || rot->y != 0 || rot->z != 0)) {
            e->unk23C |= 8;
            *(PartAngles *)e->unk90 = *rot;
            flmatInit((f32 *)&m);
            func_00340310(rot->x, rot->y, rot->z, (f32 *)&m);
            flmatMul33_2((f32 *)&e->mtxCopy, (f32 *)&m);
            if (on == NULL) {
                e->mtx = &e->mtxCopy;
            }
        }

        e->flags = 0x5A193;
        pt = (PartTable *)e->partIds;
        e->nparts = 0;
        for (i = 0; i < hdr->count; i++, pdef++) {
            if ((part = Effect_TakePart()) != NULL) {
                part->owner = e;
                part->resId = find_resource_id(pdef->resIdx);
                part->row = pdef->row;
                part->flags = e->flags;
                pt->ids[i] = pdef->partId;
                pt->parts[i] = part;
                e->nparts++;
                if (!(row->mask & (1 << i))) {
                    part->flags |= 0x800;
                }
            } else {
                pt->ids[i] = -1;
                pt->parts[i] = NULL;
            }
        }

        e->unk23E = 0;
        if (pos != NULL) {
            *(Vec3 *)e->ofs = *pos;
            if (on != NULL) {
                *(Vec3 *)(f32 *)&e->unkC0[0x18] = *pos;
                if (e->unk23C & 0x80) {
                    func_003404F0(e->ofs, (f32 *)on + 12, (f32 *)pos);
                    flmatInit((f32 *)&e->mtxCopy);
                } else {
                    flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0x18], (f32 *)&e->mtxCopy);
                }
            }
        } else {
            *(f32 *)&e->unkC0[0x20] = 0.0f;
            *(f32 *)&e->unkC0[0x1C] = 0.0f;
            *(f32 *)(f32 *)&e->unkC0[0x18] = 0.0f;
            e->ofs[2] = 0.0f;
            e->ofs[1] = 0.0f;
            e->ofs[0] = 0.0f;
        }

        if ((e->unk23C & 0x10) && on != NULL) {
            flmatInit((f32 *)&e->mtxCopy);
            e->mtxCopy.m[3][0] = on->m[3][0];
            e->mtxCopy.m[3][1] = on->m[3][1];
            e->mtxCopy.m[3][2] = on->m[3][2];
        }

        if (row->flags & 0x60) {
            flmatInit((f32 *)&m);
            flmatRotY33((f32 *)&m, D_00239E94);
            if (row->flags & 0x40) {
                flmatRotX33((f32 *)&m, D_00239CDC);
            }
            flmatMul33((f32 *)&e->mtxCopy, (f32 *)&m, (f32 *)&e->mtxCopy);
        }

        if (row->flags & 0x1000) {
            e->update = Effect_TickFacingCamera;
            return 0;
        }
        return 0;
    }
    return -1;
}
