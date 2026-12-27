/* BOTH GAMES | game > effects > effect_texture_offsets_and_spinners.c */
/* Effects. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "thing.h"

/* partIds and parts as one table. */
typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

/* A scene track's channel: where its keys are, how many, and what it drives. */
typedef struct TrackChannel {
    s32 keys;           /* 0x00: offset from the track data */
    s16 count;          /* 0x04 */
    s16 kind;           /* 0x06: 9 texture u offset, 10 texture v offset */
} TrackChannel;

/* A group of channels (the count is the byte at 7). */
typedef struct TrackGroup {
    s32 channels;       /* 0x00: offset from the track data */
    u8 unk4[3];
    u8 count;           /* 0x07 */
} TrackGroup;

/* A model's per-node matrices (pointers) from 0x820. */
typedef struct BoneModel {
    u8 unk0[0x820];
    f32 *node[128];     /* 0x820 */
} BoneModel;

/* A falling, spinning effect's own members. */
typedef struct SpinFx {
    u8 unk0[0x90];
    s16 unk90;          /* 0x90 */
    s16 unk92;          /* 0x92: heading */
    s16 unk94;          /* 0x94 */
    u8 unk96[4];
    s16 spin;           /* 0x9A: turn per frame */
    u8 unk9C[0xC0 - 0x9C];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} SpinFx;

/* The scene effect's texture offsets (a larger record; only these are written). */
typedef struct TextureOffsets {
    u8 unk0[0x1C];
    f32 u;              /* 0x1C */
    f32 v;              /* 0x20 */
} TextureOffsets;

s32 Effect_Free(Obj250L *p);
void Effect_ReleaseParts(Obj250L *e);
u8 Eff_SampleChildTrack(Obj250L *p, void *part, s16 id, s16 a);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs);
f32 flFraction(f32 x);
f32 Key_Interpolate(void *keys, s32 frame, s32 n);

Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
extern u32 gEventFlags[];
extern f32 D_00239DB0;
void Effect_UpdateStandard(Obj250L *e);
void Effect_AdjustPartFade(Obj250L *e, f32 delta);

#ifdef VERSION_F2
u8 D_006DE490[80] = {
    0, 0, 0, 1, 0, 0, 0, 0, 0, 0xFF, 0, 0, 0, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFC, 0xFE, 0xFE,
    0xFC, 0, 0xFE, 0xFE, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0xC0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0x0B,
};
#else
u8 D_006DE490[288] = {
    0, 0, 0, 1, 0, 0, 0, 0, 0, 0xFF, 0, 0, 0, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFC, 0xFE, 0xFE,
    0xFC, 0, 0xFE, 0xFE, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0xFF, 1, 0, 0, 0xC0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0x18, 2, 0xC0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x0C, 0xFF, 0xFF, 0, 0x0B, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

/* The texture offsets of a scene effect: the u and v channels of a track group, each key value over 4096 reduced to
   its fractional part.
   Both games. */
void Effect_SampleTextureOffsets(Obj250L *p, TextureOffsets *uv, u16 track, s32 group) {
    u8 *data = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    TrackGroup *g;
    TrackChannel *c;
    u8 *keys;
    s32 i;

    g = (TrackGroup *)(data + *(s32 *)(data + track * 20 + 8));
    g = &g[group];
    c = (TrackChannel *)(data + g->channels);
    for (i = 0; i < g->count; i++, c++) {
        keys = data + c->keys;
        switch (c->kind) {
        case 9:
            uv->u = flFraction(Key_Interpolate(keys, p->timer2, c->count) / 4096.0f);
            break;
        case 10:
            uv->v = flFraction(Key_Interpolate(keys, p->timer2, c->count) / 4096.0f);
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Puts surface effect `kind` (dust, a splash) where a model node, moved by the offset rot when given, stands over
   the floor: in mode 0 only on a kind 0x81 floor, in mode 1 on any. vel, when given, sets its scale or speed (0xB4).
   File 1 only. */
void Effect_SpawnSurfaceEffectAtBone(DrawObjFull *o, s32 node, f32 *rot, f32 *vel, s32 kind, s32 mode) {
    BoneModel *model = (BoneModel *)o->model;
    f32 pos[3];
    f32 off[3];
    u8 floor;
    Obj250L *effect;

    pos[0] = model->node[node][12];
    pos[1] = model->node[node][13];
    pos[2] = model->node[node][14];
    if (rot != NULL) {
        flvecApplyMat33(off, model->node[node], rot);
        pos[0] = pos[0] + off[0];
        pos[1] = pos[1] + off[1];
        pos[2] = pos[2] + off[2];
    }
    if (mode == 0) {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0x81);
    } else {
        pos[1] = Coll_GetFloorHeight(pos, &floor, 0xFF);
    }
    if (floor == 0x81 || (mode == 1 && floor != 0xFF)) {
        effect = Effect_SpawnSurfaceEffect(0, kind, pos);
        /* @bug: the spawn returns NULL when the effect pool is full; the write below has no test. */
        if (vel != NULL) {
            *(Vec3 *)effect->velocity = *(Vec3 *)vel;
            effect->unk23E |= 4;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_yaw_and_spinner_f2.c. */
/* Update of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step while
   moving along its velocity and gravity; when its horizontal flight ends it gets a new random fall speed.
   File 1 only. */
void Effect_UpdateFallingSpinner(Obj250L *p) {
    SpinFx *fx = (SpinFx *)p;
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;
    u8 left;

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->act[1] = random_number(1) % 5;
        p->kind = 0x12;
        p->visible = 0;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        fx->unk94 = 0;
        fx->unk90 = 0;
        fx->unk92 = random_number(1);
        fx->spin = (random_number(1) & 0xFFF) - 0x800;
    case 1:
        if (p->act[1] != 0) {
            p->act[1]--;
            break;
        }
        p->act[0] = 2;
        p->visible = 1;
    case 2:
        if (p->timer1 < 0) {
            Effect_ReleaseParts(p);
            Effect_Free(p);
            break;
        }
        fx->unk92 += fx->spin;
        p->ofs[1] += fx->vel[1];
        fx->vel[1] += fx->acc[1];
        if (p->act[3] != 0) {
            p->ofs[0] += fx->vel[0];
            fx->vel[0] += fx->acc[0];
            p->ofs[2] += fx->vel[2];
            fx->vel[2] += fx->acc[2];
            left = p->act[3] - 1;
            p->act[3] = left;
            if (left == 0) {
                fx->vel[1] = ((random_number(1) & 0x3F) + 0x30) / -30.0f;
                fx->acc[1] = (random_number(1) & 0x3F) / -300.0f;
            }
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            id = table->ids[i];
            part = table->parts[i];
            p->unkF4[i] = Eff_SampleChildTrack(p, part, id, 0xA);
        }
        p->timer1 -= 2;
        p->timer2 += 2;
        break;
    }
}

/* Update of an effect that copies the matrix and position of the effect it follows while that one is alive and of
   kind 0xF, adding effect 0x10 at the followed position each frame; otherwise it ends.
   Both games. */
void Effect_UpdateTrailAfterParent(Obj250L *e) {
    Obj250L *parent;

    switch (e->act[0]) {
    case 0:
        e->act[0] = 1;
        e->visible = 1;
    case 1:
        parent = e->target;
        if (parent->active == 0 || parent->unk4 != 0xF) {
            e->act[0] = 2;
            e->visible = 0;
            return;
        }
        e->mtxCopy = parent->mtxCopy;
        e->mtxCopy.m[3][0] = parent->pos.x;
        e->mtxCopy.m[3][1] = parent->pos.y;
        e->mtxCopy.m[3][2] = parent->pos.z;
        Effect_SpawnStandard(0, &parent->pos.x, D_006DE490[0], 0x10,
                                                                              -1, 0x1A193);
        return;
    default:
    case 2:
        Effect_Free(e);
        return;
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effect_random_yaw_and_spinner_f2.c. */
/* Updates an effect that samples its parts until its time is below 0 and then frees it; the first call places it
   at its offset and, with the random-yaw flag, gives it a random heading.
   File 1 only. */
void Effect_UpdateSimple(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;

    if (p->act[0] == 0) {
        p->act[0]++;
        p->visible = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        if (p->unk23E & 0x80) {
            p->unk92 = random_number(1);
            p->unk23E |= 2;
        }
    }
    if (p->timer1 < 0) {
        Effect_ReleaseParts(p);
        Effect_Free(p);
        return;
    }
    table = (EffectPartTable *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        id = table->ids[i];
        part = table->parts[i];
        p->unkF4[i] = Eff_SampleChildTrack(p, part, id, p->unk23E);
    }
    p->timer1 -= 2;
    p->timer2 += 2;
}

/* Waits for an event flag, plays a sound, then fades the effect out at an accelerating rate and releases it.
   File 1 only. */
void Effect_UpdateThenFadeOnEventFlag(Obj250L *e) {
    Effect_UpdateStandard(e);
    if (e->act[3] == 0) {
        s16 id = e->timer3;
        u32 word = gEventFlags[id >> 5];

        if (word & (1 << (id & 0x1F))) {
            e->act[3] = 1;
            e->timer3 = 0x1E;
            e->unkF0 = D_00239DB0;
            request_bank2_sound_remapped(NULL, 0xC4);
        }
    } else if (e->timer3-- != 0) {
        FIELD(e, f32, 0x214) -= e->unkF0;
        e->unkF0 += D_00239DB0;
        if (FIELD(e, f32, 0x214) < 0.0f) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            Effect_AdjustPartFade(e, -e->unkF0);
        }
    }
}

s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_SetTint(Obj250L *e, f32 r, f32 g, f32 b);

/* Samples a parent-bound effect's parts until its timer expires, holds, then fades out and frees it; when bound to a
   kind-0x1E parent it also spawns rising tinted particles around its offset.
   Both games. */
void Effect_UpdateParentBoundFadeAndEmit(Obj250L *e) {
    Vec3 pos;
    s16 rnd;
    EffectPartTable *pt;
    s32 i;
    Obj250L *t = (Obj250L *)e->target;
    Obj250L *c;

    if (t == NULL) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    switch (e->act[0]) {
    case 0:
        e->act[0] = 1;
        e->act[1] = 0;
        e->visible = 1;
        e->timer0 = 0x38;
        e->timer3 = 0x1E;
        if (t->kind == 0x37) {
            e->unk5 = FIELD(t, u8, 0x188);
        }
        /* fallthrough */
    case 1:
        if (e->timer1 > 0) {
            pt = (EffectPartTable *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose(e, pt->parts[i], pt->ids[i]);
            }
            e->timer1 -= 2;
            e->timer2 += 2;
        } else {
            e->act[0] = 2;
            if (e->unk5 == 0) {
                e->timer1 = 0x12C;
            } else {
                e->timer1 = 0x1E;
            }
        }
        break;
    case 2:
        if (--e->timer1 < 0) {
            e->act[0] = 3;
            e->unkF0 = -0.01f;
            e->timer1 = 0x64;
        }
        break;
    case 3:
        if (--e->timer1 < 0) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            Effect_AdjustPartFade(e, e->unkF0);
        }
        break;
    }
    if (e->active != 0 && t->kind == 0x1E) {
        if (e->act[1] == 1 && --e->timer3 < 0) {
            e->act[1] = 2;
        }
        if (--e->timer0 < 0 && e->act[1] != 2) {
            e->act[1] = 1;
            rnd = random_number(1);
            e->timer0 = (rnd & 3) + 6;
            pos = *(Vec3 *)e->ofs;
            pos.x += (f32)(rnd & 0x1F) - 15.0f;
            pos.z += (f32)((rnd >> 8) & 0x1F) - 15.0f;
            c = Effect_Spawn(NULL, &pos.x, 0, 0x73, 0, 0x1A193, Effect_UpdateSimple);
            if (c != NULL) {
                f32 s = 0.8f + (f32)((u16)random_number(1) % 4) / 10.0f;
                c->velocity[2] = s;
                c->velocity[1] = s;
                c->velocity[0] = s;
                c->unk23E = 4;
                c->unk4 = 2;
                Effect_SetTint(c, 0.2f, 0.0f, 0.0f);
            }
        }
    }
}

