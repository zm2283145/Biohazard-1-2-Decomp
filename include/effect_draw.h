/* BOTH GAMES | include > effect_draw.h */
#ifndef EFFECT_DRAW_H
#define EFFECT_DRAW_H

#include "common.h"
#include "room.h"

/* What the drawing of an effect reads: the effect's model and def, the effect itself as the drawing sees it, and a
   material (engine/drawing/effect_draw.c and ingame.c). */
typedef struct {
    u8 unk0[8];
    u16 materialIds[0x400];     /* 0x008: which of gMaterials each of the model's textures uses */
    RoomPart *parts;            /* 0x808 */
    u8 unk80C[0x1024 - 0x80C];
    s16 frameParts[1][16];      /* 0x1024: per frame, the part numbers (as many frames as the model has) */
} EffModel;

typedef struct {
    u8 unk0[0x18];
    u8 *model;          /* 0x18: (an EffModel; its frames' part tables at 0x1024) */
} EffDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[0x30 - 2];
    u8 part;            /* 0x030 */
    u8 unk31[0x38 - 0x31];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0x90 - 0x44];
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    u8 unkC0[0x1F0 - 0xC0];
    Mat44 *mtx;         /* 0x1F0 */
    EffDef *def;        /* 0x1F4 */
    u8 unk1F8[8];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208: r, g, b, a */
    f32 uv[2];          /* 0x218 */
    f32 uvScale[2];     /* 0x220 */
    f32 uvOfs[2];       /* 0x228 */
    f32 uvRot;          /* 0x230 */
    u8 unk234[4];
    u8 unk238;          /* 0x238 */
    u8 unk239;
    s16 frame;          /* 0x23A */
} EffDraw;

typedef struct {
    s32 unk0;
    f32 col[4];         /* 0x04 */
    u8 unk14[0x44 - 0x14];
    s32 tex;            /* 0x44 */
    s32 unk48;
} EffMat;

void Effect_Draw(void *e0);
f32 flConvertStoR(u32 a);
void Mtx_RotAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void apply_part_render_state(RoomPart *p, s32 *a);

#endif
