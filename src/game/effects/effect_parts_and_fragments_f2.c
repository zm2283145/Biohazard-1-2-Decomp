// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_parts_and_fragments_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's effects made of parts that follow a matrix, a shower of fragments, falling flares, and the sound of a
   thing that swings. */

#include "common.h"
#include "effect_parts_and_fragments_f2.h"

FivePoints D_00717BE0 = {
    {
        {3.0f, 0.0f, 0.0f},
        {0.9271f, 0.0f, 2.8532f},
        {-2.4271f, 0.0f, 1.7634f},
        {-2.4271f, 0.0f, -1.7634f},
        {0.9271f, 0.0f, -2.8532f},
    },
};

/* Updates an effect of parts that follows its target's matrix, two frames at a time; at its end it starts again or is
   freed.
   instantiate_table_driven_render_effect_or_delayed_effect_spawner hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_UpdateTimedParts(Obj250L *e) {
    Mat44 turn;
    TimedPartSlots *l;
    s32 i;

    if (e->act[0] == 0) {
        e->act[0] = 1;
        e->visible = 1;
    }
    if (e->unk23C & 1) {
        e->mtxCopy = *(Mat44 *)e->target;
        if (e->unk23C & 8) {
            flmatInit(&turn);
            func_00340310(((ActorF2 *)e)->rot[0], ((ActorF2 *)e)->rot[1], ((ActorF2 *)e)->rot[2], &turn);
            flmatMul33_2(&e->mtxCopy, &turn);
        }
        flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
    }
    if (e->unk23C & 0x2000) {
        e->mtxCopy = *(Mat44 *)e->target;
        flvecApplyMat33(e->ofs, e->boneOfs, &e->mtxCopy);
        func_003404F0(e->ofs, &e->mtxCopy.m[3][0], e->ofs);
        flmatInit(&e->mtxCopy);
    }
    if (e->timer1 < 0 && (e->unk23C & 2)) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    l = (TimedPartSlots *)e->partIds;
    if (e->timer1 < 0) {
        if (!(e->unk23C & 4)) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        }
    } else {
        for (i = 0; i < e->nparts; i++) {
            e->unkF4[i] = func_00661AF0(e, l->parts[i], l->ids[i], e->unk23E);
        }
        e->timer1 -= 2;
        e->timer2 += 2;
    }
}

/* Throws a fragment every 1 to 10 frames until 80 frames have gone.
   Effect_StartPairAtPoint hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_UpdateFragmentShower(Obj250L *e) {
    Obj250L *p;

    if (--e->timer0 < 0) {
        if ((p = Effect_AllocForId(0x75)) != NULL) {
            Effect_SelectVariant(p, 0x75, 0);
            p->active = 1;
            p->visible = 0;
            p->update = Effect_UpdateTumblingFragment;
            p->draw = func_00341EB0;
            p->kind = 0x24;
            p->mtx = NULL;
            p->flags = 0x8193;
            p->unk1F4 = D_00363950;
            p->unk30 = random_number(1) & 3;
            p->pos.x = e->pos.x + (random_number(1) & 0x1F) - 16.0f;
            p->pos.y = e->pos.y;
            p->pos.z = e->pos.z + (random_number(1) & 0x1F) - 16.0f;
            p->tumbleSpeed = 5.0f + (random_number(1) & 3);
            p->riseSpeed = (random_number(1) & 0x7F) / 10.0f;
            p->unkD0 = -0.98f;
            p->timer0 = 0;
            p->timer3 = 3;
            p->unkF0 = 0.05f;
        }
        e->timer0 = random_number(1) % 10 + 1;
        e->timer1 += e->timer0;
        if (e->timer1 >= 80) {
            Effect_Free(e);
        }
    }
}

/* Falls, turning, from one of five points of its source, then fades out.
   Effect_StartFiveFlares hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_UpdateFallingFlare(ActorF2 *o) {
    FivePoints offs = D_00717BE0;
    FlareSource *from;

    if (o->act[0] == 0) {
        o->act[0] = 1;
        o->visible = 1;
        from = o->target;
        o->pos[0] = from->at.x + offs.v[o->unk4].x;
        o->pos[1] = from->at.y + offs.v[o->unk4].y;
        o->pos[2] = from->at.z + offs.v[o->unk4].z;
        o->velocity[1] = 0.0f;
        o->unkD0 = -0.45f - (random_number(1) % 11) / 10.0f;
        o->rot[0] = 0x4000;
        o->unk98 = (random_number(1) & 0x1FFF) - 0x1000;
    } else {
        o->pos[1] += o->velocity[1];
        o->velocity[1] += o->unkD0;
        o->rot[0] += o->unk98;
        if (--o->timer1 < 0) {
            o->unk214 -= 0.25f;
            if (o->unk214 < 0.0f) {
                o->unk214 = 0.0f;
            }
        }
    }
    if (o->unk214 == 0.0f || --o->timer2 < 0) {
        Effect_Free(o);
    }
}

/* Makes one of two sounds when an effect that swings passes a point: up or down, in one of its two directions.
   Sound_StartEffectTasks hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_SoundWhenSwingPasses(ActorF2 *t) {
    Obj250L *e;
    Vec3 at;

    switch (t->act[0]) {
    case 0:
        e = Effect_FindByKind(t->unk4);
        t->target = e;
        t->mtx[9] = e->swingA;
        t->mtx[10] = e->swingB;
        t->act[0]++;
    case 1:
        e = t->target;
        flmatGetTrans(&at, e->mtx);
        switch (t->act[3]) {
        case 0:
            if (e->swingA <= t->mtx[8] && t->mtx[9] > t->mtx[8]) {
                request_bank2_sound_remapped(&at, t->unk5 + (random_number(1) & 1));
            }
            break;
        case 1:
            if (e->swingA >= t->mtx[8] && t->mtx[9] < t->mtx[8]) {
                request_bank2_sound_remapped(&at, t->unk5 + (random_number(1) & 1));
            }
            break;
        case 2:
            if (e->swingB <= t->mtx[8] && t->mtx[10] > t->mtx[8]) {
                request_bank2_sound_remapped(&at, t->unk5 + (random_number(1) & 1));
            }
            break;
        case 3:
            if (e->swingB >= t->mtx[8] && t->mtx[10] < t->mtx[8]) {
                request_bank2_sound_remapped(&at, t->unk5 + (random_number(1) & 1));
            }
            break;
        }
        t->mtx[9] = e->swingA;
        t->mtx[10] = e->swingB;
        break;
    default:
        Task_Free(t);
        break;
    }
}
