/* BOTH GAMES | game > effects > effects_3.c */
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

void func_00620530(Obj250L *p);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
u8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *p, void *part, s16 id, s16 a);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(s32 owner, s32 kind, f32 *pos);
f32 flFraction(f32 x);
f32 Key_Interpolate(void *keys, s32 frame, s32 n);

extern u8 D_006DE490[];
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
                                                                               s32 variant, s32 flags);
extern u32 D_0048AD90[];
extern f32 D_00239DB0;
void update_sampled_effect(Obj250L *e);
void add_delta_clamped_to_channels(Obj250L *e, f32 delta);

/* The texture offsets of a scene effect: the u and v channels of a track group, each key value over 4096 reduced to
   its fractional part. */
void sample_texture_offsets(Obj250L *p, TextureOffsets *uv, u16 track, s32 group) {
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
            uv->u = flFraction(Key_Interpolate(keys, p->unk10, c->count) / 4096.0f);
            break;
        case 10:
            uv->v = flFraction(Key_Interpolate(keys, p->unk10, c->count) / 4096.0f);
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Puts surface effect `kind` (dust, a splash) where a model node, moved by the offset rot when given, stands over
   the floor: in mode 0 only on a kind 0x81 floor, in mode 1 on any. vel, when given, sets its scale or speed (0xB4). */
void spawn_node_surface_effect(DrawObjFull *o, s32 node, f32 *rot, f32 *vel, s32 kind, s32 mode) {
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
        effect = allocate_actor_owned_surface_effect_from_mode_table_candidate(0, kind, pos);
        if (vel != NULL) {
            *(Vec3 *)effect->unkB4 = *(Vec3 *)vel;
            effect->unk23E |= 4;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effects_16_f2.c. */
/* Update of a falling, spinning effect: it waits a random 0 to 4 frames, then turns by a fixed random step while
   moving along its velocity and gravity; when its horizontal flight ends it gets a new random fall speed. */
void update_spinning_fall_effect(Obj250L *p) {
    SpinFx *fx = (SpinFx *)p;
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;
    u8 left;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk8[1] = random_number(1) % 5;
        p->kind = 0x12;
        p->unk1 = 0;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
#ifdef VERSION_F2
        /* match: File 2 copies the three coordinates as a vector. */
        p->pos = *(Vec3 *)p->ofs;
#else
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
#endif
        fx->unk94 = 0;
        fx->unk90 = 0;
        fx->unk92 = random_number(1);
        fx->spin = (random_number(1) & 0xFFF) - 0x800;
    case 1:
        if (p->unk8[1] != 0) {
            p->unk8[1]--;
            break;
        }
        p->unk8[0] = 2;
        p->unk1 = 1;
    case 2:
        if (p->unkE < 0) {
            release_render_work_child_matrix_records_candidate(p);
            func_00620530(p);
            break;
        }
        fx->unk92 += fx->spin;
        p->ofs[1] += fx->vel[1];
        fx->vel[1] += fx->acc[1];
        if (p->unk8[3] != 0) {
            p->ofs[0] += fx->vel[0];
            fx->vel[0] += fx->acc[0];
            p->ofs[2] += fx->vel[2];
            fx->vel[2] += fx->acc[2];
            left = p->unk8[3] - 1;
            p->unk8[3] = left;
            if (left == 0) {
                fx->vel[1] = ((random_number(1) & 0x3F) + 0x30) / -30.0f;
                fx->acc[1] = (random_number(1) & 0x3F) / -300.0f;
            }
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            id = table->ids[i];
            part = table->parts[i];
            p->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(p, part, id, 0xA);
        }
        p->unkE -= 2;
        p->unk10 += 2;
        break;
    }
}

/* Update of an effect that copies the matrix and position of the effect it follows while that one is alive and of
   kind 0xF, adding effect 0x10 at the followed position each frame; otherwise it ends. */
void follow_parent_and_emit_effect10(Obj250L *e) {
    Obj250L *parent;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0] = 1;
        e->unk1 = 1;
    case 1:
        parent = e->target;
        if (parent->unk0 == 0 || parent->unk4 != 0xF) {
            e->unk8[0] = 2;
            e->unk1 = 0;
            return;
        }
        e->unk50 = parent->unk50;
        e->unk50.m[3][0] = parent->pos.x;
        e->unk50.m[3][1] = parent->pos.y;
        e->unk50.m[3][2] = parent->pos.z;
        create_child_render_work_with_default_callback_tail_adapter_candidate(0, &parent->pos.x, D_006DE490[0], 0x10,
                                                                              -1, 0x1A193);
        return;
    default:
    case 2:
        func_00620530(e);
        return;
    }
}

/* NOT USED BY FILE 2: its own is in game/effects/effects_16_f2.c. */
/* Update of an effect that samples its parts until its time (unkE, down by 2 a frame) is below 0 and then frees it;
   the first call places it at its offset and, with flag 0x80, gives it a random heading. */
void update_effect_with_random_yaw(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    s32 id;
    s32 i;

    if (p->unk8[0] == 0) {
        p->unk8[0]++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        if (p->unk23E & 0x80) {
            p->unk92 = random_number(1);
            p->unk23E |= 2;
        }
    }
    if (p->unkE < 0) {
        release_render_work_child_matrix_records_candidate(p);
        func_00620530(p);
        return;
    }
    table = (EffectPartTable *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        id = table->ids[i];
        part = table->parts[i];
        p->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(p, part, id, p->unk23E);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

/* Waits for an event flag, plays a sound, then fades the effect out at an accelerating rate and releases it. */
void tick_flag_fade_effect(Obj250L *e) {
    update_sampled_effect(e);
    if (e->unk8[3] == 0) {
        s16 id = e->unk12;
        u32 word = D_0048AD90[id >> 5];

        if (word & (1 << (id & 0x1F))) {
            e->unk8[3] = 1;
            e->unk12 = 0x1E;
            e->unkF0 = D_00239DB0;
            request_bank2_sound_remapped(NULL, 0xC4);
        }
    } else if (e->unk12-- != 0) {
        FIELD(e, f32, 0x214) -= e->unkF0;
        e->unkF0 += D_00239DB0;
        if (FIELD(e, f32, 0x214) < 0.0f) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
        } else {
            add_delta_clamped_to_channels(e, -e->unkF0);
        }
    }
}
