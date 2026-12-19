// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > effects > effect_random_yaw_and_spinner_f2.c */
/* Effects (File 2): the update of an effect with a random yaw, and the update of a particle that spins and falls. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"

/* The effect's child records: their ids, then their parts. */
typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2;
    u8 kind;            /* 0x003 */
    u8 pad4[4];
    u8 state;           /* 0x008 */
    u8 delay;           /* 0x009 */
    u8 padA;
    u8 flightTime;      /* 0x00B */
    u8 padC[2];
    s16 life;           /* 0x00E */
    s16 age;            /* 0x010 */
    u8 pad12[0x31 - 0x12];
    u8 nparts;          /* 0x031 */
    u8 pad32[0x38 - 0x32];
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[0x9A - 0x96];
    s16 yawVel;         /* 0x09A */
    u8 pad9C[0xC0 - 0x9C];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0xF4 - 0xD8];
    s8 sampled[0x20];   /* 0x0F4 */
    PartList list;      /* 0x114 */
    u8 pad174[0x1F4 - 0x174];
    u8 *def;            /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 pad1FC[4];
    u32 flags;          /* 0x200 */
} DropFx;
u16 random_number(s32 which);
s32 Effect_Free(Obj250L *p);
void Effect_ReleaseParts(Obj250L *e);
s8 Eff_SampleChildTrack(Obj250L *e, void *part, s16 id, s16 flags);

/* Starts an effect on its first frame (puts it at its offset, with a random yaw when its random-yaw flag is set),
   then samples all its parts each frame until its lifetime runs out and releases it.
   File 2 only. */
void Effect_UpdateSimple(Obj250L *e) {
    PartList *list;
    s32 i;

    if (e->act[0] == 0) {
        e->act[0]++;
        e->visible = 1;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        if (e->unk23E & 0x80) {
            e->unk92 = random_number(1);
            e->unk23E |= 2;
        }
    }
    list = (PartList *)e->partIds;
    if (e->timer1 < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    for (i = 0; i < e->nparts; i++) {
        s32 id = list->id[i];

        e->unkF4[i] = Eff_SampleChildTrack(e, list->part[i], id, e->unk23E);
    }
    e->timer1 -= 2;
    e->timer2 += 2;
}

/* A particle that waits a random delay, then spins and falls under gravity; an optional sideways flight runs for
   flightTime frames and re-rolls the fall speed when it ends. It is released when its life runs out.
   File 2 only. */
void Effect_UpdateFallingSpinner(DropFx *e) {
    PartList *list;
    s32 i;

    switch (e->state) {
    case 0:
        e->state++;
        e->delay = (u16)random_number(1) % 5;
        e->kind = 0x12;
        e->visible = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)(e->def + 0x18);
        e->pos = *(Vec3 *)e->ofs;
        e->rot[2] = 0;
        e->rot[0] = 0;
        e->rot[1] = random_number(1);
        e->yawVel = ((u16)random_number(1) & 0xFFF) - 0x800;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        e->state = 2;
        e->visible = 1;
    case 2:
        if (e->life < 0) {
            Effect_ReleaseParts((Obj250L *)e);
            Effect_Free((Obj250L *)e);
            return;
        }
        e->rot[1] += e->yawVel;
        e->ofs[1] += e->vel[1];
        e->vel[1] += e->acc[1];
        if (e->flightTime != 0) {
            e->ofs[0] += e->vel[0];
            e->vel[0] += e->acc[0];
            e->ofs[2] += e->vel[2];
            e->vel[2] += e->acc[2];
            if (--e->flightTime == 0) {
                e->vel[1] = (f32)(((u16)random_number(1) & 0x3F) + 0x30) / -30.0f;
                e->acc[1] = (f32)((u16)random_number(1) & 0x3F) / -300.0f;
            }
        }
        list = &e->list;
        for (i = 0; i < e->nparts; i++) {
            s32 id = list->id[i];

            e->sampled[i] = Eff_SampleChildTrack((Obj250L *)e, list->part[i], id, 0xA);
        }
        e->life -= 2;
        e->age += 2;
        break;
    }
}
