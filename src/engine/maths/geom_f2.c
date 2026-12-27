/* FILE 2 ONLY | engine > maths > geom_f2.c */
/* SUBMAIN.BIN, File 2: room object models, the angles between two characters and the crossing of two lines, File 2's
   forms of File 1 functions in src/engine/maths/geom.c. */
#include "common.h"
#include "model.h"
#include "object.h"
#include "vu0.h"

void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*fn)(void));
void start_message_queue(void);
void draw_message_screen(void);

Vec3 D_00353200 = {
    0.0f,
    0.0f,
    1.0f,
};

/* Opens the message screen: clears the effect work, then starts its drawing and the interface's.
   File 2 only. */
void func_00344C80(void) {
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_message_screen);
    start_message_queue();
}

/* A 0x40-byte block of the room object model. */
typedef struct {
    s32 v[0x10];
} Block64;

/* File 2's room object model, as far as this reads it: blocks per set, and the objects' ids with their sets. */
typedef struct {
    u8 unk0[0x820];
    Block64 blocks[0xC0][6];    /* 0x820: per set */
    s16 nroots;             /* 0x12820 */
    u8 unk12822[2];
    s16 nBlocks[0x60];      /* 0x12824: per set */
    struct {
        s16 id;
        s8 set;
        u8 unk3;
    } root[0x60];           /* 0x128E4 */
} RoomObjModel2;

extern RoomObjModel2 D_0039B740;

/* What func_00345610 fills of its caller's work. */
typedef struct {
    u8 unk0[0x30];
    u8 on[0x10];            /* 0x30 */
    Block64 blocks[8];      /* 0x40 */
    u8 unk240[2];
    s16 set;                /* 0x242 */
} ModelBlocks;

/* Copies object id's set of blocks from the room object model into w; the set (-1: no such object).
   File 2 only. */
s32 func_00345610(ModelBlocks *w, s16 id) {
    s32 i;
    s32 j;

    for (i = 0; i < D_0039B740.nroots; i++) {
        if (id == D_0039B740.root[i].id) {
            w->set = D_0039B740.root[i].set;
            for (j = 0; j < D_0039B740.nBlocks[w->set]; j++) {
                w->on[j] = 1;
                w->blocks[j] = D_0039B740.blocks[w->set][j];
            }
            return w->set;
        }
    }
    return -1;
}

/* As SUBMAIN's func_00342450: which of the room's object models is id (-1: none).
   File 2 only. */
s16 func_00345710(s16 id) {
    s32 i;

    for (i = 0; i < D_0039B740.nroots; i++) {
        if (id == D_0039B740.root[i].id) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 a, b, c, d;
} Angles4;

void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

/* File 2 only. */
static inline s32 HasBones(DrawObjFull *o) {
    s32 has = 0;

    if (o->model != NULL && *(FlBone **)&o->model->unk0[0x820] != NULL) {
        has = 1;
    }
    return has;
}

/* As SUBMAIN's get_angles_between_bones (the angles from one character's bone to another's, their positions
   while they have no bones), for two active characters only.
   File 2 only. */
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang) {
    Angles4 out;
    const f32 *from;
    const f32 *to;

    if (ang != NULL && o != NULL && p != NULL && o->active != 0 && p->active != 0) {
        if (HasBones(o)) {
            from = ((FlBone **)&o->model->unk0[0x820])[bone]->world[3];
        } else {
            from = o->pos;
        }
        if (HasBones(p)) {
            to = ((FlBone **)&p->model->unk0[0x820])[pbone]->world[3];
        } else {
            to = p->pos;
        }
        Geom_PitchAndHeadingTo((s16 *)&out, from, to);
        *(Angles4 *)ang = out;
    }
}

extern Vec3 D_00353200;         /* up */

/* Where the line from p along d crosses the one from q along e, on the ground plane: 1 with it in out (z 0),
   0 when either direction is zero or they are parallel.
   File 2 only. */
s32 func_00344340(f32 *out, const f32 *p, const f32 *d, const f32 *q, const f32 *e) {
    Vec3 a;
    f32 t;
    Vec3 b;
    Vec3 n;
    f32 c;
    f32 end;
    f32 off;
    Vec3 up = D_00353200;

    if (d[0] == 0.0f && d[1] == 0.0f && d[2] == 0.0f) {
        return 0;
    }
    if (e[0] == 0.0f && e[1] == 0.0f && e[2] == 0.0f) {
        return 0;
    }
    a = *(const Vec3 *)d;
    b = *(const Vec3 *)e;
    flvecNormalize(&a.x);
    flvecNormalize(&b.x);
    c = flvecInnerProduct(&a.x, &b.x);
    if (c == 1.0f || c == -1.0f) {
        return 0;
    }
    flvecOuterProduct(&n.x, &up.x, &b.x);
    off = flvecInnerProduct(p, &n.x);
    end = flvecInnerProduct(q, &n.x);
    t = (end - off) / flvecInnerProduct(d, &n.x);
    out[0] = p[0] + t * d[0];
    out[1] = p[1] + t * d[1];
    out[2] = 0.0f;
    return 1;
}
