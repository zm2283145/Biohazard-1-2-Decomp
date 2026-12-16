// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > effects.c */
/* Effects: choosing their model and colour, the splashes a character makes in water, and the steps some of them share.
   */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "effect_parts.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

struct EffectPart {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0xC: its effect's */
};

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} EffectPartTab;

/* A bone that makes splashes. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: the band, from the water */
    f32 hi;             /* 0x08 */
    f32 vel[3];         /* 0x0C: the splash's */
} SplashBone;           /* 0x18 */

/* What the splash effect keeps between frames. */
typedef struct {
    f32 prev[11][3];    /* 0x00: each bone's position last frame */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[11];       /* 0x8F */
} SplashState;

extern u8 D_003639B0[];
extern s8 D_00363BB0[];
extern f32 D_0048BE14[4];
extern u8 *D_0036396C[];        /* match: one pointer; declared as an array so it is not gp-addressed */
extern u8 D_00343030[];
extern s8 D_0023A940[4][2];     /* per kind: its first SplashBone, how many */
extern SplashBone D_006D8220[];
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
s16 func_003426E0(s32 id);     /* match: s32, because the callers extend their s16 id for the call */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void update_region_admitted_effect_from_character_joint_with_table_height_offset(Obj250L *p);
void func_005B99B0(Obj250L *p);
void func_00620530(Obj250L *p);
void func_005BA250(Obj250L *p);
void update_effect_with_random_yaw(Obj250L *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attenuate_spatial_sound_and_request(s32 a, s32 b, u8 c, s32 d, s32 e, s32 f, u8 g);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);

/* t's matrix from its angles and position. */
void build_render_work_matrix_from_short_angles_and_position_candidate(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
    t->mtx[15] = 1.0f;
}

/* Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40). */
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b) {
    EffectPartTab *tab;
    EffectPart *e;
    s32 i;

    if (p != NULL) {
        tab = (EffectPartTab *)p->partIds;
        p->flags |= 0x40;
        FIELD(p, f32, 0x208) = r;
        FIELD(p, f32, 0x20C) = g;
        FIELD(p, f32, 0x210) = b;
        FIELD(p, f32, 0x214) = 1.0f;
        for (i = 0; i < p->nparts; i++) {
            e = tab->parts[i];
            if (e != NULL) {
                e->unk4 |= 0x40;
                e->colour[0] = r;
                e->colour[1] = g;
                e->colour[2] = b;
                e->colour[3] = 1.0f;
            }
        }
    }
}

/* Gives effect e the colour in the first three floats of D_0048BE14 and the size in the fourth (flag 0x100). */
void func_005BA250(Obj250L *e) {
    set_render_work_and_children_three_float_parameter_override_candidate(e, D_0048BE14[0], D_0048BE14[1],
        D_0048BE14[2]);
    e->scale = D_0048BE14[3];
    e->unk23E |= 0x100;
}

/* Sets an effect's kind and its variant (-1: a random one of the kind's). */
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant) {
    s8 *counts = D_00363BB0;
    u8 *first = D_003639B0;

    p->id = id;
    p->unk23A = func_003426E0((s16)id);
    if (variant == -1) {
        variant = counts[id];
        if (variant > 0) {
            variant = (s16)((random_number(1) & 0xFFFF) % (s16)(s32)variant);
        }
    }
    p->unk206 = variant + first[id];
}

/* The definition (and its parts) of effect n. */
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n) {
    s32 *def = (s32 *)(D_0036396C[0] + n * 0x14);
    u8 *part = D_0036396C[0] + def[0];

    out[0] = def;
    out[1] = part;
}

/* In scenario 0x18, makes three of effect 0x21 that follow a player, each a different joint. */
void construct_up_to_three_parent_bound_resource21_effect_variants_in_scenario18(DrawObjFull *player) {
    void *def[2];
    void *d0;
    void *d1;
    Obj250L *p;
    s32 i;

    if (D_00306590.scenario != 0x18) {
        return;
    }
    if (func_003426E0(0x21) == -1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((p = func_00620280(NULL, 0, 1)) == NULL) {
            return;
        }
        select_render_work_resource_variant_candidate(p, 0x21, 0);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
        d0 = def[0];
        d1 = def[1];
        p->update = update_region_admitted_effect_from_character_joint_with_table_height_offset;
        p->kind = 0xC;
        p->draw = D_00343030;
        p->mtx = NULL;
        p->target = player;
        p->flags = 0x1AB93;
        initialize_render_work_child_matrix_records_candidate(p, d0, d1, -1);
        p->unk5 = i;
        p->unk1FF = 0;
    }
}
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update);
#ifdef NON_MATCHING   /* s-register numbering; the original reads p[1] through an address register */
/* The splashes a character makes: for each of its bones in D_006D8220 (e's unk4 picks the set in D_0023A940), one where
   the bone is in the water's band and one where it crosses its surface (or moves along it), each with its own wait. */
void func_005B99B0(Obj250L *e) {
    DrawObjFull *o = e->target;
    SplashState *st = (SplashState *)&e->partIds;
    SplashBone *d;
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];
    s32 n;

    if (o->active == 0 || o->visible == 0) {
        func_00620530(e);
        return;
    }
    n = D_0023A940[e->unk4][1];
    if (e->unk8[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            func_00620530(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->unk8[0] = 1;
    }
    *(Vec3 *)p = *(Vec3 *)o->unk38;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    top = 3.0f + w;
    d = &D_006D8220[D_0023A940[e->unk4][0]];
    for (i = 0; i < n; i++, d++) {
        fl = 0;
        m = ((Mat44 **)((u8 *)o->model + 0x820))[d->bone];
        *(Vec3 *)p = *(Vec3 *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(p[1] < lo) && p[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            if ((st->prev[i][1] <= hi && !(p[1] <= hi)) || (!(st->prev[i][1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                if (!(func_00341860((p[0] - st->prev[i][0]) * (p[0] - st->prev[i][0]) +
                                    (p[2] - st->prev[i][2]) * (p[2] - st->prev[i][2])) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        *(Vec3 *)st->prev[i] = *(Vec3 *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        if (e->unk4 == 1) {
            flvecApplyMat33(p, D_006D8580[i], (f32 *)m);
            c[0] += p[0];
            c[2] += p[2];
        }
        r = random_number(1);
        if (fl & 1) {
            x = create_child_render_work_and_optional_parent_matrix_candidate(NULL, c, D_006DE4B6[0], 0x36, 0,
                0x1A193, update_effect_with_random_yaw);
            if (x != NULL) {
                *(Vec3 *)x->unkB4 = *(Vec3 *)d->vel;
                x->unk92 = r;
                x->unk23E = 6;
                func_005BA250(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = create_child_render_work_and_optional_parent_matrix_candidate(NULL, c, D_006DE4B3[0], 0x33, 0,
                0x1A193, update_effect_with_random_yaw);
            if (x != NULL) {
                *(Vec3 *)x->unkB4 = *(Vec3 *)d->vel;
                x->unk23E = 4;
                func_005BA250(x);
                st->waitB[i] = 15;
            }
        }
    }
}
#endif

/* Shows effect p while its bit (unk30) in D_003AEF6C is set, and hides it otherwise. */
void set_work_visibility_from_selected_bit_of_global_effect_mask_candidate(Obj250L *p) {
    if (D_003AEF6C[0] & (1 << p->unk30)) {
        p->unk1 = 1;
    } else {
        p->unk1 = 0;
    }
}

/* Plays sound a of bank 0xC at position b, for an owner whose unk554 or variant is set. */
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, s32 b) {
    s32 k = t->unk554;

    if (k != 0 || t->variant != 0) {
        attenuate_spatial_sound_and_request(0xC, a, k, b, 1, 0, t->variant);
    }
}

/* Turns the vector v round the y axis by ang (0x10000 a turn). */
void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s32 ang) {
    Mat44 m;

    flmatInit(&m);
    flmatRotY33(&m, flConvertStoR((u16)ang));
    flvecApplyMat33_2(v, (f32 *)&m);
}

/* An effect's update: samples every part's transform (unkF4 keeps the results), moves unk10 up and unkE down by 2, and
   goes to step 2 once unkE is below 0. */
void advance_room_gated_effect_channels_and_countdown_by_two_candidate(Obj250L *e) {
    EffectPartTab *tab = (EffectPartTab *)e->partIds;
    s32 i;
    EffectPart *part;
    s32 id;

    for (i = 0; i < e->nparts; i++) {
        id = tab->ids[i];
        part = tab->parts[i];
        e->unkF4[i] = Eff_SampleChildTrack(e, (ChildTrackPart *)part, id, e->unk23E);
    }
    e->unk10 += 2;
    e->unkE -= 2;
    if (e->unkE < 0) {
        e->unk8[0] = 2;
    }
}

/* Samples every type-11 channel of a piece's track list at the effect's frame as 1 - value / 16 into scale. */
void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st) {
    PieceTrackSets *sets = e->unk1F4;
    PieceTrackSetB *b;
    PieceTrackSetA *a;
    u32 i;
    s32 off;

    a = sets->a;
    b = sets->b;
    off = a->table[st->block][st->row] * 0x98;
    for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
        PieceTrackChan *ch = (PieceTrackChan *)((u8 *)b + b->channelBase);
        u8 *keys;

        ch += ((PieceChanList *)(off + (s32)a->lists))->channel[i];
        keys = (u8 *)b + ch->keys;
        switch (ch->type) {
        case 11:
            st->scale[i] = 1.0f - Key_Interpolate((LightKey *)keys, e->unk10, ch->count) / 16.0f;
            break;
        }
    }
}

/* Frees a facing effect when its lifetime ends, otherwise samples its parts and offsets their yaw by camera angle. */
void Eff_StepFacingParts(Obj250L *e) {
    Vec3 v = D_006DE5B0;
    f32 l1;
    EffectPartTab *tab;
    ChildPartYaw *part;
    s32 i;
    s32 ang;
    s16 raw;
    s16 add;
    f32 l2;
    f32 len;

    if (e->unk8[0] == 0) {
        e->unk8[0]++;
        e->kind = 0x33;
        e->unk1 = 1;
        *(f32 *)&e->unkC0[8] = 1.0f;
        flvecApplyMat33_2((f32 *)e->unkC0, (f32 *)&e->unk50);
        *(f32 *)&e->unkC0[4] = 0.0f;
    }
    e->unkE -= 2;
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    flvecApplyMat33_2(&v.x, (f32 *)&D_003062E0);
    v.y = 0.0f;
    l1 = flvecCalcLength((f32 *)e->unkC0);
    l2 = flvecCalcLength(&v.x);
    len = l2 * l1;
    if (len != 0.0f) {
        raw = 0.5f + 65536.0f * flArcCos(flvecInnerProduct(&v.x, (f32 *)e->unkC0) / len) / D_00239D30;
        ang = (u16)raw;
    }
    if (ang > 0x4000) {
        ang = 0x8000 - ang;
    }
    add = ang * 5 / 9;
    tab = (EffectPartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        part = (ChildPartYaw *)tab->parts[i];
        if ((e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, part, tab->ids[i])) != 0) {
            part->yaw += add;
        }
    }
    e->unk10 += 2;
}
