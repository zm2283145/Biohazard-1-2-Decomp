// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_start_from_table_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 starts an effect from its table. */

#include "common.h"
#include "effect_start_from_table_f2.h"

EffectTableRow D_00720B70[29] = {
    {0, 0, 0, 16},     {1, 0, 0, 16},     {4, 0xFF, 0, 4},   {232, 0xFF, 0, 4},   {235, 2, 0, 0},
    {236, 0x0C, 0, 4}, {237, 0xFF, 0, 4}, {238, 0xFF, 0, 0}, {239, 0xFF, 0, 0},   {251, 0xFF, 0, 0},
    {240, 0xFF, 0, 5}, {241, 0xFF, 0, 0}, {242, 0xFF, 0, 0}, {243, 0, 0, 0x2000}, {244, 0xFF, 0, 0},
    {245, 0xFF, 0, 0}, {246, 0xFF, 0, 0}, {247, 0xFF, 0, 0}, {248, 0xFB, 0, 0},   {249, 0xFF, 0, 0x1000},
    {250, 0xFF, 0, 0}, {36, 0, 0, 0},     {37, 0, 0, 0},     {38, 0, 0, 0},       {146, 2, 0, 0},
    {233, 0x0C, 0, 0}, {234, 0xFF, 0, 0}, {-1, 0, 0, 0},     {0, 0, 0, 0},
};

/* Makes the effect of a row: its parts with their models and motions, or, for a row with a delay, a task that starts
   it later.
   File 2 only. */
Obj250L *Effect_StartFromTable(s32 id, Mat44 *m, Vec3 *pos, EffectTurn *rot) {
    u8 *counts = (u8 *)(D_3137FC[0] + WORK_EFFECT_MODEL_COUNTS);
    EffectTurn turn;
    Mat44 r;
    s32 now;
    EffectTableRow *row;
    Obj250L *e;
    EffectPack *pack;
    EffectTrack *t;
    StartedPartDef *d;
    StartedPartList *l;
    EffectPartNow *p;
    s32 i;

    if ((s16)id < 0) {
        now = 1;
        id = (s16)-id;
    } else {
        now = 0;
    }
    row = D_00720B70;
    row--;
    do {
        row++;
        if (row->id < 0) {
            return NULL;
        }
    } while (row->id != (s16)id);
    if ((e = Effect_AllocFromId(row->id)) != NULL) {
        bind_effect_resource_id_model_index(e, row->id, (u16)((u16)random_number(1) % counts[row->id]));
        pack = (EffectPack *)(D_3137FC[0] + WORK_EFFECTS);
        t = &pack->tracks[(u16)e->unk206];
        d = (StartedPartDef *)((u8 *)pack->tracks + t->parts);
        e->active = 1;
        e->visible = 0;
        e->timer0 = 0;
        e->unk240 = t->time;
        e->timer1 = t->time;
        e->timer2 = 0;
        e->timer3 = row->delay;
        e->update = Effect_UpdateTimedParts;
        e->kind = 0xDE;
        e->unk4 = id;
        e->draw = Effect_DrawQueuedPart;
        e->unk23C = row->flags & ~0x100;
        e->unk1F4 = pack;
        e->unk1F8 = (s32)pack->models;
        e->ofs[0] = e->ofs[1] = e->ofs[2] = 0.0f;
        if ((row->flags & 0x100) && now == 0) {
            e->timer0 = 0;
            if (row->delay != 0) {
                e->timer1 = row->delay;
            } else {
                e->timer1 = e->timer1 / 2;
            }
            e->unk23E = -(s16)id;
            if (pos != NULL) {
                e->pos = *pos;
            } else {
                e->pos.x = e->pos.y = e->pos.z = 0.0f;
            }
            if (rot != NULL) {
                *(EffectTurn *)e->unk90 = *rot;
            } else {
                ((EffectTurn *)e->unk90)->x = ((EffectTurn *)e->unk90)->y = ((EffectTurn *)e->unk90)->z = 0;
            }
            e->mtx = m;
            e->update = tick_delayed_effect_spawner;
            return NULL;
        }
        if (m != NULL) {
            e->mtxCopy = *m;
            e->mtx = &e->mtxCopy;
            e->target = m;
        } else {
            flmatInit(&e->mtxCopy);
            e->mtx = NULL;
            e->unk23C &= ~0x2001;
        }
        if (row->flags & 0x800) {
            turn.y = random_number(1);
            if (rot == NULL) {
                turn.x = turn.z = 0;
                rot = &turn;
            } else {
                rot->y += turn.y;
            }
        }
        if (rot != NULL && (rot->x != 0 || rot->y != 0 || rot->z != 0)) {
            e->unk23C |= 8;
            *(EffectTurn *)e->unk90 = *rot;
            flmatInit(&r);
            Mtx_SetAngles(rot->x, rot->y, rot->z, &r);
            flmatMul33_2(&e->mtxCopy, &r);
            if (m == NULL) {
                e->mtx = &e->mtxCopy;
            }
        }
        e->flags = 0x5A193;
        e->nparts = 0;
        l = (StartedPartList *)e->partIds;
        for (i = 0; i < t->nparts; i++, d++) {
            if ((p = (EffectPartNow *)Effect_TakePart()) != NULL) {
                p->owner = e;
                p->id = IdList_IndexOf(d->id);
                p->kind = d->kind;
                p->flags = e->flags;
                l->ids[i] = d->bone;
                l->parts[i] = p;
                e->nparts++;
                if (!(row->partsOn & (1 << i))) {
                    p->flags |= 0x800;
                }
            } else {
                l->ids[i] = -1;
                l->parts[i] = NULL;
            }
        }
        e->unk23E = 0;
        if (pos != NULL) {
            *(Vec3 *)e->ofs = *pos;
            if (m != NULL) {
                *(Vec3 *)e->boneOfs = *pos;
                if (e->unk23C & 0x80) {
                    Vec3_Add(e->ofs, &((f32 *)m)[12], (f32 *)pos);
                    flmatInit(&e->mtxCopy);
                } else {
                    flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
                }
            }
        } else {
            e->ofs[0] = e->ofs[1] = e->ofs[2] = e->boneOfs[0] = e->boneOfs[1] = e->boneOfs[2] = 0.0f;
        }
        if (row->flags & 0x1000) {
            e->velocity[0] = e->velocity[1] = e->velocity[2] = 0.5f + (f32)((u16)random_number(1) % 6) / 10.0f;
            e->unk23E |= 4;
        }
        if ((e->unk23C & 0x10) && m != NULL) {
            flmatInit(&e->mtxCopy);
            ((f32 *)&e->mtxCopy)[12] = ((f32 *)m)[12];
            ((f32 *)&e->mtxCopy)[13] = ((f32 *)m)[13];
            ((f32 *)&e->mtxCopy)[14] = ((f32 *)m)[14];
        }
        if (row->flags & 0x60) {
            flmatInit(&r);
            flmatRotY33(&r, D_00249334);
            if (row->flags & 0x40) {
                flmatRotX33(&r, D_00249138);
            }
            flmatMul33(&e->mtxCopy, &r, &e->mtxCopy);
        }
    }
    return e;
}
