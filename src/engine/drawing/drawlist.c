/* BOTH GAMES | engine > drawing > drawlist.c */
/* Sending the frame's packet lists. */
#include "system.h"
#include "ps2mem.h"
#include "drawlist.h"
#include "options.h"
#ifdef VERSION_F2   /* File 2's name for it */
#define send_frame_draw_lists func_001B5920
#endif

void func_00195970(u8 cmd, ...);
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void func_6AC010(void);          /* GAME.BIN */
s32 flPS2DmaWait(void);
void Loading_Request(void);

#define D2_CHCR 0x1000A000       /* DMA channel 2 (GIF) */

extern u8 *D_00239F84;            /* double-byte forms of the single-byte characters */
void copy_multibyte_font_pairs(u8 *src, u8 *dst);

/* Chooses the list that text and primitives are added to: 0 the main list, anything else the second one.
 * Static and defined before build_second_draw_list, as in the original unit: the compiler then knows this function only
 * writes v1, so build_second_draw_list keeps v0 free of its own temporaries (a call to an unknown function would have
 * taken v0 for them). */
static void select_draw_list(s32 alt) {
    if (alt == 0) {
        D_00239F80 = &D_0029CD80;
    } else {
        D_00239F80 = &D_0029CCD0;
    }
}

/* Closes the main list and queues it, then flips its buffers. */
void publish_font_packet_chain(void) {
    DrawList *dl;
    u32 *p;

    if (D_00306590.unk16 != 0 || D_00306590.unk2A != 0) {
        dl = &D_0029CD80;
        if (dl->count != 0) {
            func_00195970(0x5F, 5);
            func_00195970(0x60, 0);
            if (dl->unkA0 != 0) {
                func_00195970(0x6C, 1);
            } else {
                func_00195970(0x6C, 0);
            }
            p = dl->ptr;
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            flPS2DmaAddQueue(dl->head[dl->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
        }
        dl->cur ^= 1;
        dl->ptr = dl->buf[dl->cur];
        dl->lastCount = dl->count;
        dl->count = 0;
    }
}

/* Builds the second list (GAME.BIN fills it) and closes it. */
void build_second_draw_list(void) {
    DrawList *gl = &D_0029CCD0;
    u32 *p;

    if (D_0029CD80.unk88 == 0) {
        D_0029CD80.unk88++;
    }
    select_draw_list(1);
    func_6AC010();
    p = gl->ptr;
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    select_draw_list(0);
}

/* Sends the frame's lists. When the second list is on, it goes straight to the GIF now and the main list waits. */
void send_frame_draw_lists(void) {
    DrawList *l;
    u32 *p;

    l = &D_0029CD80;
    if (D_0029CD80.unk0 != 0) {
        l->unk50 = l->unk9C;
        goto flip;
    }
    if (l->mode == 7) {
        publish_font_packet_chain();
        return;
    }
    func_00195970(0x5F, 5);
    func_00195970(0x60, 0);
    func_00195970(0x6C, 0);
    if (D_00306590.unk16 == 0 && D_00306590.unk2A == 0) {
        return;
    }
    if (l->unk88 > 0) {
        if (D_00306590.unk2A != 0) {
            l = &D_0029CCD0;
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            build_second_draw_list();
            flPs2State.dmaChan[2]->chcr.TTE = 1;
            flPs2State.dmaChan[2]->chcr.TIE = 1;
            FlushCache(0);
            while (HW_REG32(D2_CHCR) & 0x100) {
            }
            sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            l->cur ^= 1;
            l->ptr = l->buf[l->cur];
            l->lastCount = l->count;
            l->count = 0;
#ifdef VERSION_F2
            Loading_Request();
#endif
            return;
        }
        if (l->count != 0) {
            p = l->ptr;
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            flPS2DmaAddQueue(l->head[l->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
            func_00195970(0x6C, 1);
        }
    flip:
        l->cur ^= 1;
        l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
        Loading_Request();
        return;
    }
    if (D_00306590.unk2A != 0) {
        l = &D_0029CCD0;
#ifdef VERSION_F2
        if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
            flPS2DmaWait();
        }
#endif
        build_second_draw_list();
        flPs2State.dmaChan[2]->chcr.TTE = 1;
        flPs2State.dmaChan[2]->chcr.TIE = 1;
        FlushCache(0);
        while (HW_REG32(D2_CHCR) & 0x100) {
        }
        sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
        l->cur ^= 1;
        l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
    } else if (D_0029CD80.unk88 == 0) {
        D_0029CD80.unk88++;
    }
    Loading_Request();
}

/* Copies Shift-JIS text, turning single-byte characters into their double-byte forms (D_00239F84). */
void copy_multibyte_font_pairs(u8 *src, u8 *dst) {
    u8 *p;
    s32 c;

    while (*src != 0) {
        c = *(volatile u8 *)src; /* match: the original reads the byte again here instead of reusing the test's read */
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } else {
            p = &D_00239F84[*src * 2];
            src++;
            dst[0] = p[0];
            dst[1] = p[1];
            dst += 2;
        }
    }
    *dst = 0;
}
