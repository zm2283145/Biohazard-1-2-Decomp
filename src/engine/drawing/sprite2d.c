// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > drawing > sprite2d.c */
/* Capcom's fl 2D primitives (rectangles, sprites, triangles and 3D lines as GS packets built on the scratchpad), and
   the flat rectangles the fades and the screen clear draw. Most come in pairs that differ by coordinates: the "Game"
   ones take the game's pixel coordinates (through flPS2ConvScreenX and Y), the "Screen" ones a fixed 640x448 screen
   (scaled to the display's width here). */
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"
#include "fltex.h"
#include "vu0.h"

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

u32 gScreenRectPacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u64 gScreenClearPacket[16] = {
    0x70000007ULL, 0x0ULL, 0x1000000000008006ULL, 0xEULL,
    0x0ULL, 0x47ULL, 0x6ULL, 0x0ULL,
    0x0ULL, 0x1ULL, 0x0ULL, 0x5ULL,
    0x0ULL, 0x5ULL, 0x0ULL, 0x47ULL,
};
u32 gScreenTexturedRectPacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gScreenTexturedTrianglePacket[24] = {
    0x70000005U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x84000000U, 0x53535310U, 0x00000000U,
    0x00000153U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gScreenGradientRectPacket[28] = {
    0x70000006U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x94000000U, 0x15151510U, 0x00000005U,
    0x0000004CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gFlatRectPacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000041U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gTexturedRectPacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gFlatTrianglePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x54000000U, 0x00055510U, 0x00000000U,
    0x0000004BU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gTexturedTrianglePacket[24] = {
    0x70000005U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x84000000U, 0x53535310U, 0x00000000U,
    0x00000153U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gFloatSpritePacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gFloatTexturedSpritePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00525210U, 0x00000000U,
    0x00000056U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gWorldLinePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x54000000U, 0x00051510U, 0x00000000U,
    0x00000049U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gWorldSpritePacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gWorldTexturedSpritePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00525210U, 0x00000000U,
    0x00000056U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
u32 gWorldTexturedTrianglePacket[28] = {
    0x70000006U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0xA4000000U, 0x15215210U, 0x00000052U,
    0x0000005BU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);   /* copy n quadwords (assembly) */

    /* sprite packet: tags, PRIM, RGBAQ, XYZ2 x2 */
    /* full-screen packet */
extern s32 flHeight;
extern s32 flWidth;
    /* textured sprite packet: tags, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
 /* textured triangle packet: tags, PRIM, RGBAQ, (UV, XYZ2) x3 */
extern s32 gScreenOffsetX[]; /* the screen's x offset */
extern s32 gScreenOffsetY[]; /* and y */
extern f32 gSysZMax[]; /* (an array: read absolutely) */
/* flPs2State.zMax read straight from its address (not through the structure's base), as the screen
   primitives below do. */
#define ZMAX_ABS (*(f32 *)&flPs2State.zMax)

/* The words of a packet that change, written one after the other into the scratchpad. PAL File 2 has a later version
   of this library, which goes through them with a pointer. */
#ifdef VERSION_F2_PAL
#define PACKET_POINTER u64 *word;
#define PACKET_START() word = (u64 *)PS2_SPR(0x70000028)
#define PACKET_WORD(address) *word++
#else
#define PACKET_POINTER
#define PACKET_START()
#define PACKET_WORD(address) *(u64 *)PS2_SPR(address)
#endif

/* GS packet templates (DMA tag, GIF tag, PRIM), one per primitive. */



extern u16 D_0023BAA8;      /* the current texture */
extern f32 gProjViewportMatrix[];    /* the third of the three matrices a 3D point goes through */

s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
s16 flPS2ConvScreenX(s16 x);
s16 flPS2ConvScreenY(s16 y);
f32 flPS2ConvScreenFX(f32 x);
f32 flPS2ConvScreenFY(f32 y);
f32 flPS2ConvScreenFZ(f32 z);
void flPS2CheckUV(s16 *t, u16 *u, u16 *v);

/* RGBAQ from a 0xAARRGGBB colour and Q's bits. */
#define PRIM_RGBAQ(c, q)                                                                                               \
    ((u64)(((c) >> 16) & 0xFF) | ((u64)(((c) >> 8) & 0xFF) << 8) | ((u64)((c) & 0xFF) << 16) |                         \
     ((u64)(((c) >> 24) & 0xFF) << 24) | ((u64)(q) << 32))
/* XYZ2 from screen coordinates, at the far end of the depth range. */
#define PRIM_XYZ(x, y)                                                                                                 \
    (((u64)(u32)flPs2State.zMax << 32) |                                                                               \
     (((flPs2State.offsetX + (s16)(x)) << 4) | ((u64)((flPs2State.offsetY + (s16)(y)) << 4) << 16)))
#define PRIM_XYZF(x, y, z)                                                                                             \
    (((u64)(u32)(z) << 32) | (((s32)((f32)flPs2State.offsetX + (x)) << 4) |                                            \
                              ((u64)((s32)((f32)flPs2State.offsetY + (y)) << 4) << 16)))
#define PRIM_ST(s, t) ((u64)(s) | ((u64)(t) << 32))

// src: MH1 0x00175120
/* Closes a GS packet built in scratchpad (a flush and a direct-mode header), copies it to temporary memory and
   queues it on the VIF1 DMA channel, which sends it to the GS.
   Both games. */
s32 flPS2psAddQueue(u32 *pkt) {
    s32 n = (pkt[0] & 0x7FFF) + 1;
    u32 dst = flPS2GetSystemTmpBuff(n * 16, 16);

    pkt[0] |= 0x80000000;
    pkt[2] = 0x13000000;            /* FLUSHA */
    pkt[3] = (n - 1) | 0x51000000;  /* DIRECT n - 1 */
    flPS2_Mem_move16_16A((u128 *)pkt, (u128 *)dst, n);
    DmaQueue_AddChain(0, (dst & 0x0FFFFFFF) | 0x40000000, (u32 *)dst, &flPs2VIF1Control);
    return 1;
}

/* Whether (x, y, z), after the screen offset, is on the 4096x4096 drawing area and in depth.
   Both games. */
static s32 test_offset_xy_in_gs_range(f32 x, f32 y, f32 z) {
    s32 lim = 0xFFF;

    x += (f32)gScreenOffsetX[0];
    y += (f32)gScreenOffsetY[0];
    if ((f32)lim < x) {
        return 0;
    }
    if (!(0.0f <= x)) {
        return 0;
    }
    if ((f32)lim < y) {
        return 0;
    }
    if (!(0.0f <= y)) {
        return 0;
    }
    if (z < 0.0f) {
        return 0;
    }
    return !(gSysZMax[0] < z);
}

// src: mh1-xbox flps0.c flps0002
/* Queues a flat rectangle between two corners (x0,y0) and (x1,y1) in game pixels. Returns 0 when a corner is outside
   the GS range, else 1 (also when drawing is off).
   Both games. */
s32 Sprite2D_DrawRectGame(Rect2D *r) {
    u32 c;
    s32 x;
    s32 y;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gFlatRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(r->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    x = flPS2ConvScreenX(r->x0);
    y = flPS2ConvScreenY(r->y0);
    if (!test_offset_xy_in_gs_range((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    PACKET_WORD(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(r->x1);
    y = flPS2ConvScreenY(r->y1);
    if (!test_offset_xy_in_gs_range((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

// src: mh1-xbox flps0.c flps0008
/* Queues a textured rectangle in game pixels from a sprite descriptor: texture corners (u0,v0) and (u1,v1) over the
   box at x, y of size w by h. The coordinates are not clamped to the texture.
   Both games. */
s32 Sprite2D_DrawTexRectGame(Sprite2D *s) {
    u32 c;
    s32 x;
    s32 y;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gTexturedRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000030) = (s64)(s->u0 << 4) | ((s64)(s->v0 << 4) << 16);
    x = flPS2ConvScreenX(s->x);
    y = flPS2ConvScreenY(s->y);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    PACKET_WORD(0x70000040) = (s64)(s->u1 << 4) | ((s64)(s->v1 << 4) << 16);
    x = flPS2ConvScreenX(s->x + s->w);
    y = flPS2ConvScreenY(s->y + s->h);
    PACKET_WORD(0x70000048) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

// src: mh1-xbox flps0.c flps0009
/* Queues a single-colour triangle from three points in game pixels.
   Both games. */
s32 emit_flat_screen_triangle(FlatTri2D *t) {
    u32 c;
    s32 x;
    s32 y;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gFlatTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(t->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    PACKET_WORD(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    PACKET_WORD(0x70000040) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

// src: mh1-xbox flps0.c flps000C
/* Queues a triangle of the current texture from three points in game pixels, each with its texture coordinates
   clamped to the texture (flPS2CheckUV).
   Both games. */
s32 Sprite2D_DrawTexTriGame(TexTri2D *t) {
    FlTexture *tex;
    s32 x;
    s32 y;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    tex = &flTexture[D_0023BAA8 - 1];
    PACKET_START();
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(0x80808080, 1);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u0, (u16 *)&t->v0);
    PACKET_WORD(0x70000030) = (s64)(t->u0 << 4) | ((s64)(t->v0 << 4) << 16);
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u1, (u16 *)&t->v1);
    PACKET_WORD(0x70000040) = (s64)(t->u1 << 4) | ((s64)(t->v1 << 4) << 16);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    PACKET_WORD(0x70000048) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u2, (u16 *)&t->v2);
    PACKET_WORD(0x70000050) = (s64)(t->u2 << 4) | ((s64)(t->v2 << 4) << 16);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    PACKET_WORD(0x70000058) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Queues a flat sprite between two corners given as floats in game pixels, with a depth each.
   Both games. */
// src: mh1-xbox flps0.c flps0D00
s32 emit_float_screen_sprite(Sprite3D *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gFloatSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(l->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&l->q0);
    x = flPS2ConvScreenFX(l->x0);
    y = flPS2ConvScreenFY(l->y0);
    z = flPS2ConvScreenFZ(l->z0);
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    x = flPS2ConvScreenFX(l->x1);
    y = flPS2ConvScreenFY(l->y1);
    z = flPS2ConvScreenFZ(l->z1);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Queues a textured sprite between two corners given as floats in game pixels, with a depth each, moved to GS
   coordinates here instead of by the convert helpers.
   Both games. */
// src: mh1-xbox flps0.c flps0F00
s32 emit_float_textured_sprite(TexSprite3D *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gFloatTexturedSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&s->q0);
    st = s->s0 * s->q0;
    tt = s->t0 * s->q0;
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = s->x0 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y0 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y0 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z0 - 1.0f) * flPs2State.zMax;
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    st = s->s1 * s->q1;
    tt = s->t1 * s->q1;
    PACKET_WORD(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = s->x1 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y1 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y1 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z1 - 1.0f) * flPs2State.zMax;
    PACKET_WORD(0x70000048) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A 3D line through the world, view and projection matrices, dropped when an end is clipped.
   Both games. */
// src: mh1-xbox flps0.c flps1300
s32 project_and_emit_gouraud_line(WorldLine *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gWorldLinePacket, (u128 *)PS2_SPR(0x70000000), 3);
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    PACKET_START();
    flvecApplyMatTrans(v, l->v0, m);
    v[3] = 1.0f / v[3];
    c = convert_color_to_half_intensity(l->color[0], 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_range(x, y, z)) {
        return 0;
    }
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    c = convert_color_to_half_intensity(l->color[1], 1);
    PACKET_WORD(0x70000038) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_range(x, y, z)) {
        return 0;
    }
    PACKET_WORD(0x70000040) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A 3D sprite through the matrices.
   Both games. */
// src: mh1-xbox flps0.c flps1300
s32 project_and_emit_flat_sprite(WorldSprite *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gWorldSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    PACKET_START();
    flvecApplyMatTrans(v, l->v0, m);
    v[3] = 1.0f / v[3];
    c = convert_color_to_half_intensity(l->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A textured 3D sprite through the matrices.
   Both games. */
// src: mh1-xbox flps0.c flps1400
s32 project_and_emit_textured_sprite(TexWorldSprite *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gWorldTexturedSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    flvecApplyMatTrans(v, s->v0, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = s->s0 * v[3];
    tt = s->t0 * v[3];
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, s->v1, m);
    v[3] = 1.0f / v[3];
    st = s->s1 * v[3];
    tt = s->t1 * v[3];
    PACKET_WORD(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000048) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A Gouraud-shaded, textured 3D triangle through the matrices.
   Both games. */
// src: mh1-xbox flps0.c flps1600
s32 project_textured_triangle_packet(WorldTri *t) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gWorldTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    PACKET_START();
    c = convert_color_to_half_intensity(t->color[0], 0);
    flvecApplyMatTrans(v, t->v0, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[0][0] * v[3];
    tt = t->st[0][1] * v[3];
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    c = convert_color_to_half_intensity(t->color[1], 0);
    flvecApplyMatTrans(v, t->v1, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000040) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[1][0] * v[3];
    tt = t->st[1][1] * v[3];
    PACKET_WORD(0x70000048) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000050) = PRIM_XYZF(x, y, z);
    c = convert_color_to_half_intensity(t->color[2], 0);
    flvecApplyMatTrans(v, t->v2, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000058) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[2][0] * v[3];
    tt = t->st[2][1] * v[3];
    PACKET_WORD(0x70000060) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000068) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Turns a 0xAARRGGBB colour's 0-255 channels into the GS's 0-128 (255 becomes 128, others are halved, a non-zero one
   stays at least 1): the alpha only when alphaOnly is not 0, every channel when it is 0.
   Both games. */
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly) {
    u8 b[4];
    s32 i;

    b[0] = c >> 16;
    b[1] = c >> 8;
    b[2] = c;
    b[3] = c >> 24;
    if (alphaOnly == 0) {
        for (i = 0; i < 4; i++) {
            if (b[i] == 0xFF) {
                b[i] = 0x80;
            } else if (b[i] != 0) {
                b[i] >>= 1;
                if (b[i] == 0) {
                    b[i] = 1;
                }
            }
        }
    } else {
        if (b[3] == 0xFF) {
            b[3] = 0x80;
        } else if (b[3] != 0) {
            b[3] >>= 1;
            if (b[3] == 0) {
                b[3] = 1;
            }
        }
    }
    return b[2] | ((b[1] << 8) | ((b[3] << 24) | (b[0] << 16)));
}

/* The drawn picture's size, as the 2D drawing scales to it: PAL File 2 takes the frame buffer's. */
#ifdef VERSION_F2_PAL
#define DRAWN_WIDTH flWidth
#define DRAWN_HEIGHT flHeight
#else
#define DRAWN_WIDTH flPs2State.width
#define DRAWN_HEIGHT flPs2State.dispHeight
#endif

/* Queues a flat rectangle given in 640x448 screen units, its x scaled to the display's width.
   Both games. */
s32 Sprite2D_DrawRectScreen(Rect2D *r) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x0 = 16.0f * (r->x0 * sx);
    y0 = r->y0 * 16;
    x1 = 16.0f * (r->x1 * sx);
    y1 = r->y1 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
    }
    x0 += ox;
    x1 += ox;
    y0 += oy;
    y1 += oy;
    flPS2_Mem_move16_16A((u128 *)gScreenRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(r->color, 1);
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    PACKET_WORD(0x70000030) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x0 | ((s64)y0 << 16));
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x1 | ((s64)y1 << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Queues a screen-sized rectangle of colour c with its own TEST setting, then restores the saved one. The packet's
   alpha is 0. Mode 0 writes TEST 0x3200F: the alpha test passes only a non-zero alpha and a failed pixel updates
   the depth buffer only, so this clears the depth. Mode 1 writes 0x30003: the alpha test always passes, so it clears
   the colour too. Both set the depth test to always. Any other mode does nothing. It always returns 0 (its siblings
   return 1).
   Both games. */
s32 Sprite2D_FillScreenRect(u8 mode, u32 c) {
    switch (mode) {
    case 0:
        gScreenClearPacket[4] = 0x3200F;
        break;
    case 1:
        gScreenClearPacket[4] = 0x30003;
        break;
    default:
        return 0;
    }
    gScreenClearPacket[8] =
        ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16)) | ((u64)1 << 32);
    gScreenClearPacket[10] = (flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 16);
    gScreenClearPacket[12] =
        ((flPs2State.offsetX + flWidth) << 4) | ((u64)((flPs2State.offsetY + flHeight) << 4) << 16);
    gScreenClearPacket[14] = flPs2State.test[0];
    flPS2psAddQueue((u32 *)gScreenClearPacket);
    return 0;
}

/* Queues a rectangle of the current texture in 640x448 screen units; the texture coordinates are not clamped.
   Both games. */
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x = 16.0f * (s->x * sx);
    y = s->y * 16;
    w = 16.0f * (s->w * sx);
    h = s->h * 16;
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x += ox;
    y += oy;
    flPS2_Mem_move16_16A((u128 *)gScreenTexturedRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    PACKET_WORD(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x | ((s64)y << 16));
    PACKET_WORD(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
    PACKET_WORD(0x70000048) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Queues a triangle of the current texture in 640x448 screen units; the texture coordinates are not clamped.
   Both games. */
s32 Sprite2D_DrawTexTriScreen(Tri2D *t) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x0 = 16.0f * (t->x0 * sx);
    y0 = t->y0 * 16;
    x1 = 16.0f * (t->x1 * sx);
    y1 = t->y1 * 16;
    x2 = 16.0f * (t->x2 * sx);
    y2 = t->y2 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    x2 += ox;
    y1 += oy;
    y2 += oy;
    flPS2_Mem_move16_16A((u128 *)gScreenTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    c = convert_color_to_half_intensity(t->color, 0);
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    PACKET_WORD(0x70000030) = (s64)(t->u0 * 16 + 8) | ((s64)(t->v0 * 16 + 8) << 16);
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x0 | ((s64)y0 << 16));
    PACKET_WORD(0x70000040) = (s64)(t->u1 * 16 + 8) | ((s64)(t->v1 * 16 + 8) << 16);
    PACKET_WORD(0x70000048) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x1 | ((s64)y1 << 16));
    PACKET_WORD(0x70000050) = (s64)(t->u2 * 16 + 8) | ((s64)(t->v2 * 16 + 8) << 16);
    PACKET_WORD(0x70000058) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x2 | ((s64)y2 << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

   /* the four-colour rectangle's packet */

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color[4];       /* 0x08: top left, top right, bottom left, bottom right */
} GradientRect2D;

/* XYZ2 from coordinates already in the GS's 1/16 pixels, at the far end of the depth range. */
#define PRIM_XYZ_FIXED(x, y) (((u64)(u32)ZMAX_ABS << 32) | ((s64)(x) | ((s64)(y) << 16)))

/* Queues a screen rectangle shaded between four corner colours.
   Both games. */
s32 Sprite2D_DrawGradientRect(GradientRect2D *r) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    f32 scale;
    u32 c;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)gScreenGradientRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    ox = (0x1000 - DRAWN_WIDTH) / 2 << 4;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 << 4;
    scale = (f32)DRAWN_WIDTH / 640.0f;
    /* match: each corner's x before its y */
    x0 = (s32)(16.0f * (r->x0 * scale));
    y0 = r->y0 << 4;
    x1 = (s32)(16.0f * (r->x1 * scale));
    y1 = r->y1 << 4;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
    }
    x0 += ox;
    x1 += ox;
    y0 += oy;
    y1 += oy;
    PACKET_START();
    c = convert_color_to_half_intensity(r->color[0], 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000030) = PRIM_XYZ_FIXED(x0, y0);
    c = convert_color_to_half_intensity(r->color[1], 1);
    PACKET_WORD(0x70000038) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000040) = PRIM_XYZ_FIXED(x1, y0);
    c = convert_color_to_half_intensity(r->color[2], 1);
    PACKET_WORD(0x70000048) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000050) = PRIM_XYZ_FIXED(x0, y1);
    c = convert_color_to_half_intensity(r->color[3], 1);
    PACKET_WORD(0x70000058) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000060) = PRIM_XYZ_FIXED(x1, y1);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
