/* FILE 2 ONLY | menus > title screen > objmot_f2.c */
/* File 2's own demo copies of character code (GAME.BIN's object and character movement, SUBMAIN.BIN's ingame.c
   and skel.c): functions with no File 1 twin, written from those and pointed at File 2's own callees and data. */
#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "vu0.h"
#include "collection.h"

#define R(o) ((f32 *)(o)->unk4E4)

void func_00547B20(DrawObjFull *o);

/* Marks every motion layer of o (both copies, 0x1F0 and 0x370) to start over. */
void func_00547B20(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        ((u8 *)o)[0x1F0 + i * 0x20] = 1;
        ((u8 *)o)[0x370 + i * 0x20] = 1;
    }
}

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

/* As GAME's advance_animation_track_frame_and_boundary_flags: moves a motion layer on by speed frames. */
s8 func_00547300(ObjLayer *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

typedef struct {
    u8 unk0[0x1E4];
    ObjLayer l[4];
} ObjLayers;

void func_00192BD0(void *anim, f32 frame, u16 layer);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
u8 func_00547860(DrawObjFull *o, u16 layer);
void func_00547AA0(DrawObjFull *o, ObjAnim *a);

/* match: x itself. Reading a value through it makes MW load that operand first (the original's order). */
static inline f32 Value(f32 x) {
    return x;
}

f32 plFCVFcurveInterpolateHermite(f32 t, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);

/* As GAME's func_0055C190: mixes layer's blend in (and, on layer 0, the root's place, from the saved place
   while 0x10 is set) and counts its frames down. Returns the frames left (0 when not blending). */
u8 func_00547860(DrawObjFull *o, u16 layer) {
    void **m;
    ObjLayer *l;
    f32 w;
    f32 inv;

    if (!(((ObjLayer *)&o->unk1E4)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}

/* As GAME's func_0055BE60; in File 2's demo, a motion running past its end while the demo work's
   0xD5 is set also puts the character back at its starting place. */
s32 func_005474E0(DrawObjFull *o, u16 layer, f32 speed) {
    f32 end;
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((ObjLayers *)o)->l[layer];
    m = (ObjAnim **)o->model;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    end = l->start + speed;
    if (end >= l->unk4 && layer == 0 && D_0024B074->unkD5 != 0 && end > l->unk4) {
        o->unk38[2] = 0.0f;
        o->unk38[0] = 0.0f;
        o->unk38[1] = -110.0f;
        R(o)[0] = 0.0f;
        R(o)[1] = 0.0f;
        R(o)[2] = 0.0f;
    }
    prev = l->start;
    r = func_00547300(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            func_00192BD0((*m)->anim, l->start, layer);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            func_00547860(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    func_00192BD0((*m)->anim, l->start, layer);
    if (layer == 0) {
        func_00547AA0(o, *m);
    }
    func_00547860(o, layer);
    return r;
}

/* As GAME's tick_actor_animation_tracks_candidate, without its first call: advances o's motion layers by speed (layer 0 last). */
s8 func_00547710(DrawObjFull *o, f32 speed) {
    s8 i;
    s8 r;

    for (i = 1; i < (u8)o->unk524; i++) {
        if (!(((u8 *)o)[0x1FE + i * 0x20] & 1)) {
            func_005474E0(o, i, speed);
        }
    }
    if (((u8 *)o)[0x1FE] & 1) {
        r = -1;
    } else {
        r = func_005474E0(o, 0, speed);
    }
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = (o->unk1E4 >= (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (u8)((o->ctrl.cur & 0xF3F) ? 0x40 : 0);
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}

/* As GAME's consume_model_root_translation_delta: the root bone's motion since last frame into R(o)[0-2]. */
void func_00547AA0(DrawObjFull *o, ObjAnim *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

/* As GAME's copy_track_specific_model_node_transforms_to_secondary_bank_candidate: copies the layer's bones from the second set to the first. */
#pragma push
#pragma optimization_level 4
void func_00547B60(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}
#pragma pop

extern s32 D_003137FC[];        /* File 2's D_00306590 (Options) at 0x5C; include/options.h lacks File 2's layout */
typedef struct {
    s16 a, b, c, d;
} Angles4;

extern u8 D_0047F4D0[][0x1468];
extern u8 D_004912BD[];
extern u8 D_00491359[];
extern u8 D_004C4290[][0x4C];
extern f32 D_00249214;
extern f32 D_00249218;
extern f32 D_00313548[];
extern f32 D_00313554[];
extern f32 D_00313590[];
extern f32 D_00568730[][5];
f32 D_005687A0[5][5] = {
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, -50.0f, 0.0f, -50.0f, 0.0f },
};
f32 D_00568810[8][3] = {
    { 1.04999995f, 1.04999995f, 1.04999995f },
    { 1.10000002f, 1.10000002f, 1.10000002f },
    { 1.00999999f, 1.00999999f, 1.00999999f },
    { 1.01999998f, 1.01999998f, 1.01999998f },
    { 1.05999994f, 1.05999994f, 1.05999994f },
    { 1.01999998f, 1.01999998f, 1.01999998f },
    { 0.949999988f, 0.949999988f, 0.949999988f },
    { 1.00999999f, 1.00999999f, 1.00999999f },
};
void flCalcTransSI(void *anim, f32 *out);
void clear_motion_links_over_node_tree(void *anim);
void flSetSkinTransMatrixList(s32 h, u32 a);
void flSetSkinTrans(u32 a);
void flSetMatrixList(void *p, s32 h);
s32 flExecuteClay(u32 n, s32 unused);
void flSetRenderState(s32 cmd, u32 arg);
void initialize_render_state_if_flag_clear(void);
void func_00345740(void);
void func_00548690(void);
s32 disabled_feature_query_zero(s32 flag);
void *memset(void *p, s32 c, u32 n);
void func_00547230(DrawObjFull *o, s32 motion, f32 start, f32 blend);
s8 func_00547710(DrawObjFull *o, f32 speed);
s32 func_00548FF0(u8 n);
void func_00548BA0(DrawObjFull *o);
void func_00548C30(DrawObjFull *o);
void func_00548E00(DrawObjFull *o, u8 *shown, s32 a, s32 b, s32 color);
void func_00549180(DrawObjFull *o);
void func_00549480(void);
void func_00549610(DrawObjFull *o);

char D_0056BC90[] = "data/edit/test/mp%03d_tbl.bin";       /* the model files' path formats */
char D_0056BCB0[] = "data/rom/motion/player/pl%02d_pc_%03d.bin";
char D_0056BCE0[] = "data/rom/motion/player/pc_%03d.bin";
char D_0056BD10[] = "data/edit/test/pl%02d_pc_%03d.bin";
char D_0056BD40[] = "data/rom/motion/player/sm_%03d.bin";
char D_0056BD70[] = "data/rom/motion/player/pl%02d_sm_%03d.bin";
char D_0056BDA0[] = "data/rom/motion/npc/rn%02d_tbl.bin";
char D_0056BDD0[] = "data/edit/test/e%02d/mp%03d_tbl.bin";
char D_0056BE00[] = "data/rom/motion/enemy/e%02d_%03d.bin";
extern u8 D_0047BD30[];         /* eight viewer characters */
int sprintf(char *s, const char *fmt, ...);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void release_char_motion_record(void *p);
void flCompact(void);
void construct_sparse_motion_rows(void *file, void *out, void *data, s32 size, s32 base);
void decode_roster_into_grid8(void *file, void *out, s32 size, s32 per, s32 base);
void init_model_pointer_cache_700(void);
void init_motion_token_cache_64(void);
void func_001B0230(void);
void func_001B02B0(void);
void zero_motion_stores_reset_id_map(void);
void func_00548840(void);
void func_00547E10(s32 all);
void func_00547F40(s32 k);
void func_005480C0(void);
s32 func_00548210(void);

/* Starts the viewer: all 1 only resets it; else its choices, models (D_0047F4D0), characters
   (D_0047BD30) and the first file. */
void func_00547C50(s32 all) {
    s32 i;
    DrawObjFull *o;

    if (D_0024B074 != NULL) {
        if (all == 1) {
            init_model_pointer_cache_700();
            init_motion_token_cache_64();
            func_001B0230();
            func_001B02B0();
            func_00345480();
            func_00549650();
            for (o = D_0024B074->objs, i = 0; i < 8; i++, o++) {
                o->unk92 = 0;
            }
            func_00547E10(all);
        } else {
            D_0024B074->unkCC = 0;
            D_0024B074->unkCD = 0;
            D_0024B074->unkCE = 0;
            D_0024B074->unkCF = 0;
            D_0024B074->unkD0 = 0;
            D_0024B074->unkD3 = 0;
            D_0024B074->unkDE = 0;
            D_0024B074->unkD1 = 0;
            D_0024B074->unkD2 = 0;
            D_0024B074->unkD4 = 0;
            D_0024B074->unkD5 = 0;
            D_0024B074->unkD6 = 0;
            D_0024B074->unkD7 = 0;
            D_0024B074->unkD8 = 0;
            D_0024B074->unkD9 = 0;
            D_0024B074->unkE2 = 1;
            D_0024B074->unkDA = 1;
            D_0024B074->unkE4 = 1;
            func_00548840();
            D_0024B074->slots = (ModelSlot *)D_0047F4D0;
            memset(D_0024B074->slots, 0, 0xA340);
            zero_motion_stores_reset_id_map();
            init_model_pointer_cache_700();
            init_motion_token_cache_64();
            func_001B0230();
            func_001B02B0();
            func_00345480();
            func_00549650();
            D_0024B074->objs = (DrawObjFull *)D_0047BD30;
            memset(D_0024B074->objs, 0, 0x8800);
            func_00547E10(all);
            func_00548210();
        }
    }
}

/* Sets up the Collection viewer's characters (D_0024B074's objs): all of them, or only the first
   (the rest hidden), standing at their places of row unk3E - 1 (D_00568730's x, D_005687A0's z). */
void func_00547E10(s32 all) {
    DrawObjFull *o = D_0024B074->objs;
    s32 n = D_0024B074->unk3E;
    f32 *x;
    f32 *z;
    s32 k;
    s32 i;
    s32 j;

    k = n - 1;
    if (k > 5) {
        k = 4;
    }
    if (k < 0) {
        k = 0;
    }
    x = D_00568730[k];
    z = D_005687A0[k];
    if (all == 0) {
        n = 5;
    }
    for (i = 0; i < n; i++, o++) {
        j = i;
        if (i >= 5) {
            j = 0;
        }
        o->active = 1;
        if (all == 0 && i != 0) {
            o->active = 0;
        }
        o->kind = i;
        o->model = (ObjModel *)D_0047F4D0[i];
        o->motions[0] = D_0024B074->unk16C;
        o->unk38[0] = x[j];
        o->unk38[1] = 0.0f;
        o->unk38[2] = z[j];
        o->unkF0 = 1.0f;
        o->unkB4[0] = 1.0f;
        o->unkB4[1] = 1.0f;
        o->unkB4[2] = 1.0f;
        o->unkAA8 = 0.0f;
    }
    for (; i < 8; i++, o++) {
        o->active = 0;
    }
}

/* The picked model file's name (into name) by unkDB. */
void func_00547F40(s32 k) {
    char *name = D_0024B074->name;

    switch (k) {
    case 0:
    case 1:
        sprintf(name, D_0056BC90, D_0024B074->unkDC);
        break;
    case 2:
        {
            s32 other = D_0024B074->unkD2 == 1 || D_0024B074->unkD2 == 4;

            sprintf(name, D_0056BCB0, other ? (s32)D_0024B074->unkD0 : (s32)D_0024B074->unkCF, D_0024B074->unkDE);
        }
        break;
    case 3:
    case 4:
        sprintf(name, D_0056BCE0, D_0024B074->unkDE);
        break;
    case 5:
        sprintf(name, D_0056BD10, D_0024B074->unkCF, D_0024B074->unkDE);
        break;
    case 6:
    case 7:
        sprintf(name, D_0056BD40, D_0024B074->unkE4);
        break;
    case 8:
        sprintf(name, D_0056BD70, D_0024B074->unkCF, D_0024B074->unkE4);
        break;
    case 10:
        sprintf(name, D_0056BDA0, D_0024B074->unkE2);
        break;
    case 11:
        sprintf(name, D_0056BDD0, D_0024B074->unkCF, D_0024B074->unkDC);
        break;
    case 12:
        sprintf(name, D_0056BE00, D_0024B074->unkCF, D_0024B074->unkDE);
        break;
    }
}

/* Picks unkDB from unkD2 and unkD3 and hands it to func_00547F40. */
void func_005480C0(void) {
    CollectionWork *w;

    D_0024B074->name[0] = 0;
    w = D_0024B074;
    switch (w->unkD2) {
    case 0:
    case 3:
        switch (w->unkD3) {
        case 0:
            w->unkDB = 0;
            break;
        case 1:
            w->unkDB = 1;
            break;
        case 2:
            w->unkDB = 2;
            break;
        case 3:
            w->unkDB = 3;
            break;
        case 4:
            w->unkDB = 4;
            break;
        case 5:
            w->unkDB = 5;
            break;
        }
        break;
    case 1:
    case 4:
        switch (w->unkD3) {
        case 0:
            w->unkDB = 0;
            break;
        case 1:
            w->unkDB = 1;
            break;
        case 2:
            w->unkDB = 2;
            break;
        case 3:
            w->unkDB = 3;
            break;
        case 4:
            w->unkDB = 4;
            break;
        case 5:
            w->unkDB = 5;
            break;
        case 6:
            w->unkDB = 10;
            break;
        }
        break;
    default:
        return;
    }
    func_00547F40(D_0024B074->unkDB);
}

/* Loads the picked model file and gives the first five characters its motions and (by unkDB) its
   roster; 1 once it is in. */
s32 func_00548210(void) {
    DrawObjFull *o;
    s32 size;
    s32 i;
    s32 *head;

    if (D_0024B074->unkE8 != 0) {
        return 1;
    }
    size = 0;
    func_005480C0();
    if (D_0024B074->name[0] != 0) {
        size = gfx_decode_image_dispatch(D_0024B074->name, D_0024B074->unk2270, 0x10001, 0);
        if (size > 0) {
            release_char_motion_record(D_0024B074->unk16C);
            flCompact();
            for (i = 0, o = D_0024B074->objs; i < 5; i++, o++) {
                head = (s32 *)D_0024B074->unk2270;
                ((u8 *)o->motions[0])[0] = head[0];
                ((u8 *)o->motions[0])[1] = head[1];
                o->unk524 = ((u8 *)o->motions[0])[1];
                switch (D_0024B074->unkDB) {
                case 0:
                case 2:
                case 3:
                case 5:
                case 6:
                case 8:
                case 10:
                    construct_sparse_motion_rows(head, o->motions[0], head + 2, size, 0);
                    break;
                case 1:
                case 4:
                case 7:
                    construct_sparse_motion_rows(head, o->motions[0], head + 0x2A, size, 0);
                    break;
                case 11:
                case 12:
                    decode_roster_into_grid8(head, o->motions[0], size, 0xC8, 0);
                    break;
                }
            }
            D_0024B074->unkE8 = 1;
        }
    }
    return size;
}

/* A viewer character's size (D_00567EA0 by kind, D_005674C0 by file until -1). */
typedef struct {
    s32 id;
    f32 scale;
    f32 unk8;
} ViewSize;

ViewSize D_00567EA0[8] = {
    { 0, 1.04999995f, 0.0f },
    { 1, 1.10000002f, -5.0f },
    { 2, 1.00999999f, 0.0f },
    { 3, 1.01999998f, 0.0f },
    { 4, 1.05999994f, 0.0f },
    { 5, 1.01999998f, 0.0f },
    { 6, 0.949999988f, 0.0f },
    { 7, 1.00999999f, 0.0f },
};
ViewSize D_005674C0[210] = {
    { 0, 1.03999996f, 0.0f },
    { 1, 1.0f, 0.0f },
    { 2, 1.02999997f, 0.0f },
    { 3, 1.03999996f, 0.0f },
    { 4, 1.03999996f, 0.0f },
    { 5, 1.03999996f, 0.0f },
    { 6, 1.0f, 0.0f },
    { 7, 1.0f, 0.0f },
    { 8, 1.0f, 0.0f },
    { 9, 1.05999994f, 0.0f },
    { 10, 1.01999998f, 0.0f },
    { 11, 1.04999995f, 0.0f },
    { 12, 1.05999994f, -2.20000005f },
    { 13, 1.05999994f, -2.20000005f },
    { 14, 1.05999994f, -2.79999995f },
    { 15, 1.0f, 0.0f },
    { 16, 1.04999995f, -7.5f },
    { 17, 1.05999994f, 0.0f },
    { 18, 1.04999995f, 0.0f },
    { 19, 1.03999996f, 0.0f },
    { 20, 1.05999994f, 0.0f },
    { 21, 1.03999996f, 0.0f },
    { 22, 1.03999996f, -6.4000001f },
    { 23, 1.03999996f, -6.4000001f },
    { 24, 1.04999995f, 0.0f },
    { 25, 1.04999995f, 0.0f },
    { 26, 1.02999997f, 0.0f },
    { 27, 1.03999996f, -2.79999995f },
    { 28, 1.03999996f, 0.0f },
    { 29, 1.0f, -9.80000019f },
    { 30, 1.0f, 0.0f },
    { 31, 1.04999995f, 0.0f },
    { 32, 1.02999997f, 0.0f },
    { 33, 1.0f, 0.0f },
    { 34, 1.02999997f, -2.25f },
    { 35, 1.02999997f, -2.25f },
    { 36, 1.04999995f, 0.0f },
    { 37, 1.0f, 0.0f },
    { 38, 1.07000005f, 0.0f },
    { 39, 1.04999995f, 0.0f },
    { 40, 1.0f, 0.0f },
    { 41, 1.0f, 0.0f },
    { 42, 1.04999995f, -2.0999999f },
    { 43, 1.02999997f, 0.0f },
    { 44, 1.03999996f, -4.30000019f },
    { 45, 0.949999988f, -2.5f },
    { 46, 0.949999988f, -2.5f },
    { 47, 1.02999997f, -2.75f },
    { 48, 1.02999997f, -2.75f },
    { 49, 1.02999997f, -2.75f },
    { 50, 1.03999996f, 0.0f },
    { 51, 0.600000024f, -2.79999995f },
    { 52, 1.0f, -2.5f },
    { 53, 1.0f, -2.5f },
    { 54, 1.0f, 0.0f },
    { 55, 1.01999998f, 0.0f },
    { 56, 1.00999999f, -2.5f },
    { 57, 1.0f, 0.0f },
    { 58, 1.00999999f, -4.5f },
    { 59, 1.01999998f, 0.0f },
    { 60, 1.0f, 0.0f },
    { 61, 1.0f, 0.0f },
    { 62, 1.03999996f, -3.0f },
    { 63, 1.03999996f, -3.0f },
    { 64, 1.05999994f, -5.9000001f },
    { 65, 1.05999994f, -5.9000001f },
    { 66, 1.0f, 0.0f },
    { 67, 1.0f, 0.0f },
    { 68, 1.0f, 0.0f },
    { 69, 1.0f, 0.0f },
    { 70, 1.0f, 0.0f },
    { 71, 1.0f, 0.0f },
    { 72, 1.0f, 0.0f },
    { 73, 1.05999994f, -2.29999995f },
    { 74, 1.0f, 0.0f },
    { 75, 1.00999999f, -7.0f },
    { 76, 1.00999999f, -7.0f },
    { 77, 1.0f, 0.0f },
    { 78, 1.03999996f, 0.0f },
    { 79, 1.07000005f, 0.0f },
    { 80, 1.02999997f, 0.0f },
    { 81, 1.02999997f, 0.0f },
    { 82, 1.02999997f, 0.0f },
    { 83, 1.02999997f, -2.75f },
    { 84, 1.0f, 0.0f },
    { 85, 1.01999998f, 0.0f },
    { 86, 1.0f, -3.0f },
    { 87, 1.0f, 0.0f },
    { 88, 1.0f, 0.0f },
    { 89, 1.0f, 0.0f },
    { 90, 0.949999988f, 0.0f },
    { 91, 1.0f, 0.0f },
    { 92, 1.0f, 0.0f },
    { 93, 1.0f, 0.0f },
    { 94, 1.0f, 0.0f },
    { 95, 1.0f, 0.0f },
    { 96, 1.00999999f, 0.0f },
    { 97, 1.00999999f, -3.0f },
    { 98, 1.0f, 0.0f },
    { 99, 1.0f, -11.1999998f },
    { 100, 1.02999997f, 0.0f },
    { 101, 1.03999996f, 0.0f },
    { 102, 1.09000003f, -2.79999995f },
    { 103, 1.04999995f, -1.79999995f },
    { 104, 1.05999994f, -2.70000005f },
    { 105, 1.03999996f, -1.79999995f },
    { 106, 1.02999997f, -2.5999999f },
    { 107, 1.0f, -11.1999998f },
    { 108, 1.0f, -11.1999998f },
    { 109, 1.0f, -11.1999998f },
    { 110, 1.0f, -11.1999998f },
    { 111, 1.0f, -11.1999998f },
    { 112, 1.03999996f, 0.0f },
    { 113, 1.03999996f, 0.0f },
    { 114, 1.03999996f, 0.0f },
    { 115, 1.0f, 0.0f },
    { 116, 1.0f, -10.5f },
    { 117, 1.0f, -10.5f },
    { 118, 1.0f, -10.5f },
    { 119, 1.03999996f, -3.0f },
    { 120, 1.02999997f, 0.0f },
    { 121, 1.02999997f, 0.0f },
    { 122, 1.0f, 0.0f },
    { 123, 1.0f, 0.0f },
    { 124, 1.02999997f, 0.0f },
    { 125, 1.02999997f, 0.0f },
    { 126, 1.0f, 0.0f },
    { 127, 1.02999997f, 0.0f },
    { 128, 1.0f, 0.0f },
    { 129, 1.0f, 0.0f },
    { 130, 1.04999995f, -2.29999995f },
    { 131, 1.04999995f, -2.29999995f },
    { 132, 1.03999996f, -2.29999995f },
    { 133, 1.03999996f, -2.29999995f },
    { 134, 1.05999994f, -2.29999995f },
    { 135, 1.05999994f, -2.29999995f },
    { 136, 1.0f, 0.0f },
    { 137, 1.0f, 0.0f },
    { 138, 1.00999999f, 0.0f },
    { 139, 1.00999999f, 0.0f },
    { 140, 1.02999997f, 0.0f },
    { 141, 1.0f, 0.0f },
    { 142, 1.0f, 0.0f },
    { 143, 1.0f, 0.0f },
    { 144, 1.0f, 0.0f },
    { 145, 0.949999988f, -2.5f },
    { 146, 0.949999988f, -2.5f },
    { 147, 1.02999997f, -2.75f },
    { 148, 1.10000002f, -3.0f },
    { 149, 1.0f, 0.0f },
    { 150, 1.03999996f, 0.0f },
    { 151, 0.699999988f, 0.0f },
    { 152, 1.0f, -2.53999996f },
    { 153, 1.0f, 0.0f },
    { 154, 1.0f, 0.0f },
    { 155, 1.0f, 0.0f },
    { 156, 1.0f, 0.0f },
    { 157, 1.0f, 0.0f },
    { 158, 1.00999999f, 0.0f },
    { 159, 1.0f, 0.0f },
    { 160, 1.0f, 0.0f },
    { 161, 1.0f, 0.0f },
    { 162, 1.03999996f, -3.0f },
    { 163, 1.03999996f, -3.0f },
    { 164, 1.15999997f, 6.5f },
    { 165, 1.15999997f, 6.5f },
    { 166, 1.0f, 0.0f },
    { 167, 1.0f, 0.0f },
    { 168, 1.0f, 0.0f },
    { 169, 1.0f, 0.0f },
    { 170, 1.0f, 0.0f },
    { 171, 1.0f, 0.0f },
    { 172, 1.0f, 0.0f },
    { 173, 1.0f, 0.0f },
    { 174, 1.0f, 0.0f },
    { 175, 1.00999999f, -7.0f },
    { 176, 1.00999999f, -7.0f },
    { 177, 1.0f, 0.0f },
    { 178, 1.03999996f, 0.0f },
    { 179, 1.0f, 0.0f },
    { 180, 1.0f, 0.0f },
    { 181, 1.0f, 0.0f },
    { 182, 1.0f, 0.0f },
    { 183, 1.0f, 0.0f },
    { 184, 1.0f, 0.0f },
    { 185, 1.0f, 0.0f },
    { 186, 1.00999999f, -3.0f },
    { 187, 1.0f, 0.0f },
    { 188, 1.0f, 0.0f },
    { 189, 1.0f, 0.0f },
    { 190, 1.0f, 0.0f },
    { 191, 1.0f, 0.0f },
    { 192, 1.0f, 0.0f },
    { 193, 1.0f, 0.0f },
    { 194, 1.0f, 0.0f },
    { 195, 1.0f, 0.0f },
    { 196, 1.00999999f, 0.0f },
    { 197, 1.0f, 0.0f },
    { 198, 1.0f, 0.0f },
    { 199, 1.0f, 0.0f },
    { 200, 1.04999995f, 0.0f },
    { 201, 1.10000002f, -5.0f },
    { 202, 1.00999999f, 0.0f },
    { 203, 1.01999998f, 0.0f },
    { 204, 1.05999994f, 0.0f },
    { 205, 1.01999998f, 0.0f },
    { 206, 0.930000007f, 0.0f },
    { 207, 1.00999999f, 0.0f },
    { 208, 0.930000007f, 0.0f },
    { -1, 0.0f, 0.0f },
};
void set_current_asset_registry_key(s32 id);
void func_001AA1F0(s32 file, DrawObjFull *o);
void func_00549290(s32 d, DrawObjFull *o);

/* Gives a viewer character the picked model (unkA9: its costume and file, 0xFF the kind's own), its
   size, slot and render states, then its first motion; -1 for the kinds with unkD2 set. */
s32 func_00548370(DrawObjFull *o) {
    ViewSize *e;
    Slot1468 *m;
    s32 file;
    s32 id;
    u8 *shown;
    s32 i;

    id = (o->kind << 3) + 0x1000;
    o->costume = D_0024B074->unkA9[0];
    if (D_0024B074->unkA9[1] == 0xFF) {
        o->unkBB4 = 0;
        o->unk30 = D_0024B074->unkA8;
        file = o->unk30;
        D_0024B074->unkD2 = 0;
        e = &D_00567EA0[D_0024B074->unkA8];
    } else {
        file = D_0024B074->unkA9[1] | 0x8000;
        o->unk30 = D_0024B074->unkA8;
        o->unkBB4 = D_0024B074->unkA9[1] + 1;
        D_0024B074->unkD2 = 0;
        for (e = D_005674C0; e->id != D_0024B074->unkA9[1];) {
            e++;
            if (e->id == -1) {
                e = NULL;
            }
        }
    }
    if (e != NULL) {
        o->unkB4[0] = e->scale;
        o->unkB4[1] = e->scale;
        o->unkB4[2] = e->scale;
        o->unkAA8 = e->unk8;
    }
    m = (Slot1468 *)&D_0024B074->slots[o->kind];
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)((Slot1468 *)&D_0024B074->slots[o->kind])->unkA20;
    m->unk818 = ((Slot1468 *)&D_0024B074->slots[o->kind])->unkC20;
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0);
    flSetRenderState(2, 0);
    if (D_0024B074->unkD2 != 0) {
        return -1;
    }
    o->unk54D = 0;
    set_current_asset_registry_key(id);
    func_001AA1F0(file, o);
    D_0024B074->unkCC = 0;
    D_0024B074->unkCC = 0;
    memset((u8 *)o + 0x1E4, 0, 0x180);
    for (shown = o->unkF4, i = 0; i < ((Slot1468 *)o->model)->nparts; i++) {
        *shown++ = 1;
    }
    o->unkF4[1] = 0;
    D_0024B074->unkE0 = D_0024B074->unkD2 == 6 ? 1 : 0x65;
    func_00549290(-1, o);
    return 0;
}

/* Raises a value to low when it is below it. */
static inline void ClampLow(f32 *v, f32 low) {
    if (*v < low) {
        *v = low;
    }
}

/* Lowers a value to high when it is above it. */
static inline void ClampHigh(f32 *v, f32 high) {
    if (!(*v <= high)) {
        *v = high;
    }
}

/* The viewer's camera: the stick moves in and out, the held buttons shift it. */
void func_005488F0(void) {
    if (D_0024B074->stick & 1) {
        D_0024B074->dist -= 2.0f;
        ClampLow(&D_0024B074->dist, 200.0f);
    }
    if (D_0024B074->stick & 2) {
        D_0024B074->dist += 2.0f;
        ClampHigh(&D_0024B074->dist, 900.0f);
    }
    if (D_0024B074->unk36 & 1) {
        D_0024B074->unk20E4[1] += 1.0f;
        ClampHigh(&D_0024B074->unk20E4[1], 65.0f);
    }
    if (D_0024B074->unk36 & 2) {
        D_0024B074->unk20E4[1] -= 1.0f;
        ClampLow(&D_0024B074->unk20E4[1], -75.0f);
    }
    if (D_0024B074->unk36 & 8) {
        D_0024B074->unk20E4[0] += 1.0f;
        ClampHigh(&D_0024B074->unk20E4[0], 50.0f);
    }
    if (D_0024B074->unk36 & 4) {
        D_0024B074->unk20E4[0] -= 1.0f;
        ClampLow(&D_0024B074->unk20E4[0], -50.0f);
    }
}

/* Resets a viewer's character: its draw flags, status and the camera, then its first step. */
void func_00548AC0(DrawObjFull *o) {
    o->unk190 = 0x1FFFF;
    *(s32 *)o->unk194 = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    o->unkBB5[1] = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    o->unkBA0 &= 0xFBFF77FF;
    o->unkBA4 &= ~0x40;
    o->unk553 = 0;
    o->unk31[1] = 0;
    D_004912BD[0] = 0;
    o->unkBA4 &= 0xFA9DFFFF;
    func_00548BA0(o);
    o->unkC53 = 0;
    o->unk10A9 = 0;
    o->unkBA0 |= 0x10000000;
    D_00491359[0] = 0;
    func_00549610(o);
    flCalcTransSI(((ObjAnim *)((u8 *)o->model + 0x820))->anim, (f32 *)o->unk50);
    func_00549480();
}

/* A viewer character's frame: keeps where it was, then its step and func_00549180. */
void func_00548BA0(DrawObjFull *o) {
    *(Vec3f *)o->unk44 = *(Vec3f *)o->unk38;
    *(Angles4 *)o->unkA0 = *(Angles4 *)&o->unk90;
    o->unkBA0 &= ~0x2000;
    o->unkBA4 &= ~0x10100;
    func_00548C30(o);
    func_00549180(o);
}

/* The character's step (act[2]): the first starts motion 0x64, the next (0x63) plays it on unless
   flag 0x37 is set or unkCC holds it. */
void func_00548C30(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0;
        o->unkD10[0] = 0;
        o->unkC0[0] = 0.0f;
        o->unkC0[1] = 0.0f;
        o->unkC0[2] = 0.0f;
        o->unkBA8 = 1.0f;
        o->act[2] = 0x63;
        func_00547230(o, 0x64, 0.0f, 0.0f);
        func_00547B20(o);
        break;
    case 0x63:
        if (disabled_feature_query_zero(0x37) == 0 && D_0024B074->unkCC == 0) {
            func_00547710(o, 1.0f);
        }
        break;
    }
}

/* The draw buffers: eight passes of 0x2000 bytes a block. */
typedef u8 PassBlock[8][0x2000];

/* Draws the viewer's characters (the drawing callback). */
void func_00548CE0(void) {
    f32 pos[4];
    DrawObjFull *o;
    s32 i;

    D_0024B074->unk20BC = 0;
    D_0024B074->unk20C0 = 0;
    /* match: the second block after the passes; as one sum MW folds the two offsets together. */
    D_0024B074->unk20C4 = (s32)&((PassBlock *)(D_003137FC[0] + 0x2BF000))[1];
    initialize_render_state_if_flag_clear();
    func_00548690();
    D_00313590[0] = 35.0f;
    func_00345740();
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x67, -1);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    for (i = 0, o = D_0024B074->objs; i < D_0024B074->unk3E; i++, o++) {
        flmatGetTrans(pos, (void *)o->model->unk82C);
        func_00548E00(o, o->unkF4, 0, 0, -1);
    }
}

/* Draws o's shown model parts (as SUBMAIN's func_003435F0, without its sorted and env parts);
   a, b and color aren't used. */
void func_00548E00(DrawObjFull *o, u8 *shown, s32 a, s32 b, s32 color) {
    Mat44 m;
    s32 i;
    s32 h;
    Slot1468 *model = (Slot1468 *)o->model;
    ModelPart *part;
    s32 k;

    flmatMakeTrans((f32 *)&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
    flSetRenderState(0x5E, 0x32);
    h = func_00548FF0(0xFF);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(h, *model->unk0);
        part = (ModelPart *)model->buf;
    } else {
        flSetSkinTrans(*model->unk0);
        part = (ModelPart *)model->buf;
    }
    for (i = 0; i < model->nparts; i++, part++, shown++) {
        if (part->group != -1 && part->group != 0 && *shown != 0) {
            for (k = 0; k < part->nmats; k++) {
                flSetRenderState((u8)(k + 0x3A), (u32)D_004C4290[model->ids[part->mats[k]]]);
            }
            flSetRenderState(0x5E, 0x32);
            flSetRenderState(0xD, 0);
            flSetRenderState(0x5F, 5);
            flSetRenderState(0x60, 0);
            flSetRenderState(0x67, -1);
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 1);
            if (model->unk818 != NULL) {
                flSetMatrixList(model->unk818 + i * 0x42, h);
            }
            flExecuteClay(part->group, 0);
        }
    }
}

void func_005490B0(DrawObjFull *o);
void func_00346B30(void *o);

/* As SUBMAIN's func_00344AB0, with the current pass in the demo work. */
s32 func_00548FF0(u8 n) {
    n = n == 0xFF ? (u8)D_0024B074->unk20BC : n;
    if (n >= 8) {
        return 0;
    }
    return D_003137FC[0] + 0x2BF000 + (n << 13);
}

/* As SUBMAIN's func_00346AD0, also keeping the position at 0x80. */
void func_00549040(DrawObjFull *o) {
    if (o->active != 0) {
        o->unk80[0] = o->unk38[0];
        o->unk80[1] = o->unk38[1];
        o->unk80[2] = o->unk38[2];
        flmatMakeScale((f32 *)(*(u8 **)((u8 *)o->model + 0x820) + 0x40), o->unkB4[0], o->unkB4[1], o->unkB4[2]);
        func_005490B0(o);
        func_00346B30(o);
    }
}

void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* As GAME's Char_UpdateMatrix, without its pose call: the character's world matrix (at 0x50) from its angles
   and position, with the frame's pushes applied. */
void func_00549180(DrawObjFull *o) {
    f32 d[4];
    f32 z[4];
    f32 r[16];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    flmatInit(m);
    flmatInit(r);
    func_00340310(0, o->unk92, 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    flvecApplyMat33((f32 *)&o->unkA8, z, r);
    func_00340210(o->unk90, o->unk92, o->unk94, m);
    flvecApplyMat33(d, o->unkD8, m);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[2] = 0.0f;
    o->unkD8[1] = 0.0f;
    o->unkD8[0] = 0.0f;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    m[12] = o->unk38[0];
    m[13] = o->unk38[1];
    m[14] = o->unk38[2];
}

/* Moves a viewer character's root up while its bone 21 is above it (by its model's height, or
   unkAA8 alone for type 2). */
void func_005490B0(DrawObjFull *o) {
    ObjAnim *a = (ObjAnim *)((u8 *)o->model + 0x820);
    FlBone *b = ((FlBone **)a)[21];
    f32 lift;
    f32 scale;
    f32 v;

    lift = (b->world[3][1] - o->unk38[1]) - D_00249214;
    if (lift <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        scale = o->unkAA8 * (o->unkB4[1] / D_00568810[o->unkB98][0]);
        break;
    case 2:
        scale = o->unkAA8;
        break;
    default:
        scale = 0.0f;
        break;
    }
    v = lift * scale / D_00249218;
    if (v < scale) {
        v = scale;
    }
    a->root->delta.y = v;
}

/* A motion set: byte 1 its layers; at 0xFA4 each motion's first track (bit 15 apart). Whether any
   of the layers has a track for motion. */
static inline s32 HasTracks(u8 *set, s32 motion) {
    s16 all = 0;
    s16 i;

    for (i = 0; i < set[1]; i++) {
        all |= *(s16 *)(set + ((*(u16 *)(set + motion * 2 + 0xFA4) & 0x7FFF) + i) * 2 + 4);
    }
    return all != 0;
}

/* Steps the viewer's motion by d (100 steps become one) to the next one o has; past either end
   twice, the motion is cleared. */
#ifdef NON_MATCHING   /* the original keeps the loop's constants (100, -100, 1999) in registers */
void func_00549290(s32 d, DrawObjFull *o) {
    u8 *set = o->motions[0];
    u8 ends = 0;
    s16 i;

    switch (D_0024B074->unkD2) {
    case 0:
    case 3:
    case 1:
        ends = 0;
    case 4:
        for (;;) {
            D_0024B074->unkE0 += (s16)d;
            if (d == 100 || d == -100) {
                d /= 100;
            }
            if (D_0024B074->unkE0 >= 0x7CF) {
                D_0024B074->unkE0 = 0x7CF;
                d = -1;
                ends++;
            }
            if (D_0024B074->unkE0 <= 0) {
                D_0024B074->unkE0 = 0;
                d = 1;
                ends++;
            }
            if (ends < 2) {
                if (!HasTracks(set, D_0024B074->unkE0)) {
                    continue;
                }
                func_00547230(o, D_0024B074->unkE0, 0.0f, 0.0f);
                func_00547B20(o);
            } else {
                clear_motion_links_over_node_tree(((ObjAnim *)((u8 *)o->model + 0x820))->anim);
                o->unk4E4[0] = 0;
                o->unk4E4[1] = 0;
                o->unk4E4[2] = 0;
                for (i = 0; i < 12; i++) {
                    memset((u8 *)o + i * 0x20 + 0x1E4, 0, 0x20);
                }
            }
            break;
        }
        break;
    }
}
#endif

/* Puts the viewer's eye dist away from D_00568730 (level with it) and points the camera
   (D_00313548, D_00313554) from there. */
void func_00549480(void) {
    f32 d[3];
    f32 *y = &d[1];
    f32 *z = &d[2];
    u8 j = 2;

    d[0] = D_0024B074->eye[0] - D_00568730[0][0];
    *y = D_0024B074->eye[1] - D_00568730[0][1];
    *z = D_0024B074->eye[2] - D_00568730[0][2];
    /* match: indexing d through a u8 keeps the compiler from turning these into reads and writes through y and z */
    d[(u8)1] = 0.0f;
    flvecNormalize(d);
    d[0] *= D_0024B074->dist;
    *y *= D_0024B074->dist;
    *z *= D_0024B074->dist;
    D_0024B074->eye[0] = D_00568730[0][0] + d[0];
    D_0024B074->eye[2] = D_00568730[0][2] + d[j];
    D_0024B074->unk20CC[0] = D_0024B074->eye[0];
    D_0024B074->unk20CC[2] = D_0024B074->eye[2] - 100.0f;
    D_0024B074->unk20CC[1] = D_0024B074->eye[1];
    D_00313554[0] = D_0024B074->unk20CC[0] + D_0024B074->unk20E4[0];
    D_00313554[1] = D_0024B074->unk20CC[1] + D_0024B074->unk20E4[1];
    D_00313554[2] = D_0024B074->unk20CC[2] + D_0024B074->unk20E4[2];
    D_00313548[0] = D_0024B074->eye[0] + D_0024B074->unk20E4[0];
    D_00313548[1] = D_0024B074->eye[1] + D_0024B074->unk20E4[1];
    D_00313548[2] = D_0024B074->eye[2] + D_0024B074->unk20E4[2];
}

/* As SUBMAIN's skeleton scaling, when the model has its first block. */
void func_00549610(DrawObjFull *o) {
    u8 *block = ((Slot1468 *)o->model)->unk820;

    if (block != NULL) {
        flmatMakeScale((f32 *)(*(u8 **)block + 0x40), o->unkB4[0], o->unkB4[1], o->unkB4[2]);
    }
}

/* A loaded motion set: the motion ids per (motion, layer). */
typedef struct {
    u8 first;           /* 0x0: its first layer */
    u8 nlayers;         /* 0x1 */
    u8 kind;            /* 0x2: 0 and 2 by frame/100 and frame%100; 1 through an index */
    u8 pad3;
    u16 ids[1];         /* 0x4 */
} MotionSet;

void func_00547B60(DrawObjFull *o, u16 layer);
void find_and_clear_animation_track_links(void *anim, u16 layer);
void flSetMotionEx(void *anim, s32 id, u16 layer);
f32 flGetMotionSetTime(s32 id);
s32 flGetMotionSetLoopInfo(s32 id, f32 *start);
void *memset(void *dst, s32 c, u32 n);

/* Starts motion on layer of o from frame start, blending over blend frames. 1 when there's no such motion (the
   layer is then cleared). */
s32 func_00546DB0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);
void MotionEvents_005661C0(DrawObjFull *o, f32 speed);
void MotionEvents_0056A440(DrawObjFull *o, f32 speed);
void MotionEvents_005BB880(DrawObjFull *o, f32 speed);
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_five_motion_events(DrawObjFull *o, f32 speed);
void dispatch_ce_six_primary(DrawObjFull *o, f32 speed);
void emit_motion212_specific_frame_events_set(DrawObjFull *o, f32 speed);
void dispatch_ce_eight_motion_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void MotionEvents_00570310(DrawObjFull *o, f32 speed);
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(DrawObjFull *o, f32 speed);
void dispatch_twenty_three_active_entity_category_callbacks_candidate(DrawObjFull *o, f32 speed);
void lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(DrawObjFull *o, s32 m, s32 x);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, f32 speed);
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 unused, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(DrawObjFull *o, f32 speed);

/* Starts motion (in ms) on layer of o from frame start, blending over blend frames. 1 when
   there's no such motion (layer 2's is then cleared).
   match: the layer's address and the index-table read (the 0x7D0 entries behind ids) are written as byte-address sums so the
   operands join in the original's order; the type test is a switch. */
s32 func_00546DB0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    ObjLayer *l = (ObjLayer *)((s32)o + ((u32)layer << 5) + 0x1E4);
    ObjAnim *a = *(ObjAnim **)o->model;
    f32 speed;
    f32 scale;
    u32 id;

    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 2000) {
        return 1;
    }
    switch (ms->kind) {
    case 0:
    case 2:
        id = ms->ids[(layer - ms->first) + (motion / 100 * 200 + motion % 100 * ms->nlayers)];
        break;
    case 1:
        id = ms->ids[(*(u16 *)((u8 *)ms + 0xFA4 + (motion & 0x7FFF) * 2) & 0x7FFF) + layer];
        break;
    }
    if (id == 0) {
        find_and_clear_animation_track_links(a->anim, layer);
        memset(l, 0, sizeof(ObjLayer));
        return 1;
    }
    l->motion = motion;
    l->start = start;
    if (D_00306590.unkC) {
        speed = 2.0f;
    } else {
        speed = 1.0f;
    }
    blend /= speed;
    l->blendFrames = blend;
    l->flags &= ~8;
    l->flags &= ~0x10;
    if (blend != 0.0f) {
        if (blend < 0.0f) {
            l->flags |= 0x10;
            blend = flAbs(blend);
            l->blendFrames = blend;
        }
        l->flags |= 8;
        l->blendStep = 1.0f / (1.0f + blend);
        l->blendPos = 0.0f;
        func_00547B60(o, layer);
        if (layer == 0) {
            *(Vec3f *)&R(o)[6] = *(Vec3f *)&R(o)[0];
        }
    }
    id = (u16)id;
    flSetMotionEx(a->anim, id, layer);
    func_00192BD0(a->anim, start, layer);
    if (layer == 0) {
        if (start < speed) {
            R(o)[9] = 0.0f;
            R(o)[10] = 0.0f;
            R(o)[11] = 0.0f;
            func_00547AA0(o, a);
        } else {
            switch (o->type) {
            case 0:
            case 1:
                scale = o->unkBA8;
                break;
            default:
                scale = 1.0f;
            }
            flCalcTransVelocity(start - speed * scale, start, R(o), a->root);
            *(Vec3f *)&R(o)[9] = a->root->delta;
            a->root->delta.x = 0.0f;
            a->root->delta.y = 0.0f;
            a->root->delta.z = 0.0f;
        }
        *(Vec3f *)&R(o)[3] = *(Vec3f *)&R(o)[0];
    }
    func_00547860(o, layer);
    l->unk4 = flGetMotionSetTime(id);
    l->unkC = flGetMotionSetLoopInfo(id, &l->unk8);
    if (l->unk8 < 0.0f) {
        l->unk8 = 0.0f;
    }
    if ((s32)l->unk4 % 2 != 0) {
        l->unk4 -= 1.0f;
    }
    if (l->unkC % 2 != 0) {
        l->unkC -= 1.0f;
    }
    return 0;
}

/* Starts motion on o's layers from its first motion set (both for kinds 3 and 4: 2). */
void func_00547230(DrawObjFull *o, s32 motion, f32 start, f32 blend) {
    u32 i;
    u32 n;

    switch (o->unkFAC) {
    case 3:
    case 4:
        n = 2;
        break;
    default:
        n = ((u8 *)o->motions[0])[1];             /* anims per motion (MotionSet) */
        break;
    }
    for (i = 0; i < n; i++) {
        func_00546DB0(o, o->motions[0], motion, i, start, blend);
        *(s16 *)((u8 *)o + 0x1F2 + i * 0x20) = motion;
    }
}
