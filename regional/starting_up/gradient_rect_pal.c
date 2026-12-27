/* The shaded rectangles behind the PAL games' two setup screens. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"

extern u128 gGradientRectPacket[3];     /* the DMA tag, the GIF tag and the primitive */
#ifdef VERSION_F2_PAL
extern s32 gScreenWidth;
extern s32 gScreenHeight;
#endif

s32 flPS2psAddQueue(u32 *pkt);

/* PAL File 2 goes through the packet's changing words with a pointer. */
#ifdef VERSION_F2_PAL
#define PACKET_POINTER u64 *word;
#define PACKET_START() word = (u64 *)PS2_SPR(0x70000028)
#define PACKET_WORD(address) *word++
#else
#define PACKET_POINTER
#define PACKET_START()
#define PACKET_WORD(address) *(u64 *)PS2_SPR(address)
#endif

#define SCREEN_WIDTH 640.0f
#define SCREEN_HEIGHT 512.0f

/* Colour and Q, as RGBAQ takes them: full alpha, Q's bits 1. */
#define RGBAQ(r, g, b) ((s64)(r) | ((s64)(g) << 8) | ((s64)(b) << 16) | ((u64)0x80 << 24) | ((u64)1 << 32))
#define XYZ(x, y) (((u64)(u32)flPs2State.zMax << 32) | ((x) | ((u64)(y) << 16)))

/* Queues a rectangle between (x0, y0) and (x1, y1), in pixels of a 640 by 512 screen, shaded from the first colour in
   the top left corner to the second in the bottom right one. id is not read. */
void draw_gradient_rect(s32 id, s32 x0, s32 y0, s32 x1, s32 y1, s32 r0, s32 g0, s32 b0, s32 r1, s32 g1, s32 b1) {
    s32 left;
    s32 top;
    f32 sx;
    f32 sy;
    s32 ax;
    s32 ay;
    s32 dx;
    s32 dy;
    s32 bx;
    s32 by;
    s32 cx;
    s32 cy;
    u64 mid;
    s32 mr;
    s32 mg;
    s32 mb;
    PACKET_POINTER

    if (flPs2State.drawOff != 0) {
        return;
    }
#ifdef VERSION_F2_PAL
    left = flPs2State.offsetX << 4;
    top = flPs2State.offsetY << 4;
    sx = (f32)gScreenWidth / SCREEN_WIDTH;
    ax = (s32)(16.0f * ((f32)x0 * sx));
    sy = (f32)gScreenHeight / SCREEN_HEIGHT;
    ay = (s32)(16.0f * ((f32)y0 * sy));
    dx = (s32)(16.0f * ((f32)x1 * sx));
    dy = (s32)(16.0f * ((f32)y1 * sy));
    bx = ax;
    by = dy;
    cx = dx;
    cy = ay;
#else
    left = (0x1000 - flPs2State.width) / 2 << 4;
    top = (0x1000 - flPs2State.dispHeight) / 2 << 4;
    sx = (f32)flPs2State.width / SCREEN_WIDTH;
    ax = (s32)(16.0f * ((f32)x0 * sx));
    sy = (f32)flPs2State.dispHeight / SCREEN_HEIGHT;
    ay = (s32)((f32)y0 * sy);
    dx = (s32)(16.0f * ((f32)x1 * sx));
    dy = (s32)((f32)y1 * sy);
    bx = ax;
    by = dy;
    cx = dx;
    cy = ay;
    ay <<= 4;
    dy <<= 4;
    by <<= 4;
    cy <<= 4;
#endif
    if (flPs2State.field == 0) {
        ay >>= 1;
        dy >>= 1;
        by >>= 1;
        cy >>= 1;
    }
    ax += left;
    ay += top;
    dx += left;
    dy += top;
    by += top;
    cy += top;
    bx += left;
    cx += left;
    mr = (r1 - r0) / 2;
    mr = (r0 + mr) & 0xFF;
    mg = (g1 - g0) / 2;
    mg = (g0 + mg) & 0xFF;
    mb = (b1 - b0) / 2;
    mb = (b0 + mb) & 0xFF;
    flPS2_Mem_move16_16A(gGradientRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    PACKET_START();
    PACKET_WORD(0x70000028) = RGBAQ(r0, g0, b0);
    PACKET_WORD(0x70000030) = XYZ(ax, ay);
    mid = RGBAQ(mr, mg, mb);
    PACKET_WORD(0x70000038) = mid;
    PACKET_WORD(0x70000040) = XYZ(bx, by);
    PACKET_WORD(0x70000048) = mid;
    PACKET_WORD(0x70000050) = XYZ(cx, cy);
    PACKET_WORD(0x70000058) = RGBAQ(r1, g1, b1);
    PACKET_WORD(0x70000060) = XYZ(dx, dy);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
}
