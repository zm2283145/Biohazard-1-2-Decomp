/* BOTH GAMES | engine > drawing > drawlist.c */
/* Sending the frame's draw lists to the GS. There are two: the main list, which the font and the 2D primitives are
   added to as the frame is drawn, and a second list that GAME.BIN fills. Each frame the main one is closed with an
   end tag, queued on the VIF1 channel and flipped to its other buffer (DrawList_PublishMain); the second one, when it
   is on, goes straight to the GIF through DMA channel 2. The function that sends the frame picks which of these
   happens. */
#include "system.h"
#include "capcom/render_state.h"
#include "ps2mem.h"
#include "drawlist.h"
#include "options.h"
/* File 2's symbol list still names this function by its address; frame.c, its caller, does the same. */
#ifdef VERSION_F2
#define DrawList_SendFrame func_001B5920
#endif

s32 Render_ApplyState(u8 cmd, u32 arg);
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q);
void func_6AC010(void);          /* GAME.BIN */
s32 flPS2DmaWait(void);
void Loading_Request(void);

#define D2_CHCR 0x1000A000       /* DMA channel 2 (GIF) */

extern u8 *gDoubleByteForms;            /* double-byte forms of the single-byte characters */
void Text_WidenToDoubleByte(u8 *src, u8 *dst);

#ifdef VERSION_F2
char D_002435C0[264] = "\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201@\201I"
    "\201h\201\224\201\220\201\223\201\225\201f\201i\201j\201\226\201{\201C\201|\201D\201^\202O\202P"
    "\202Q\202R\202S\202T\202U\202V\202W\202X\201F\201G\201\203\201\201\201\204\201H\201\227\202`\202a"
    "\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t"
    "\202u\202v\202w\202x\202y\201m\201\217\201n\201O\201Q\201e\202\201\202\202\202\203\202\204\202"
    "\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202"
    "\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201o\201b\201p\201`"
    "\201E";

u8 *gDoubleByteForms = (u8 *)D_002435C0;
#endif

#ifndef VERSION_F2
extern unsigned char D_00231DD0[];
#endif

#ifndef VERSION_F2
u8 *gDoubleByteForms = (u8 *)D_00231DD0;
#endif

/* Chooses the list that text and primitives are added to: 0 the main list, anything else the second one.
   Both games. */
/* match: static and defined before DrawList_BuildSecond, as in the original unit: the compiler then knows this function
   only writes v1, so DrawList_BuildSecond keeps v0 free of its own temporaries (a call to an unknown function would
   have taken v0 for them). */
static void select_draw_list(s32 alt) {
    if (alt == 0) {
        gTextDrawList = &gDrawList;
    } else {
        gTextDrawList = &D_0029CCD0;
    }
}

/* Closes the main draw list (the one the font and 2D primitives are added to) with an end tag, queues it on the VIF1
   channel when it holds anything, and flips it to its other buffer. It does nothing until the font is ready (or
   unk2A is set).
   Both games. */
void DrawList_PublishMain(void) {
    DrawList *dl;
    u32 *p;

    if (gOptions.fontReady != 0 || gOptions.unk2A != 0) {
        dl = &gDrawList;
        if (dl->count != 0) {
            Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
            Render_ApplyState(RS_ALPHA_REF, 0);
            if (dl->unkA0 != 0) {
                Render_ApplyState(RS_ZWRITE, 1);
            } else {
                Render_ApplyState(RS_ZWRITE, 0);
            }
            p = dl->ptr;
#ifdef VERSION_F2_PAL
            *p++ = 0xF0000000;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
#else
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
#endif
            flPS2DmaAddQueue(dl->head[dl->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
        }
        dl->cur ^= 1;
        dl->ptr = dl->buf[dl->cur];
        dl->lastCount = dl->count;
        dl->count = 0;
    }
}

/* Builds the second list (GAME.BIN fills it) and closes it.
   Both games. */
#ifdef VERSION_F2_PAL
void DrawList_BuildSecond(void) {
    if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    func_6AC010();
}
#else
void DrawList_BuildSecond(void) {
    DrawList *gl = &D_0029CCD0;
    u32 *p;

    if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 != 2) {
        select_draw_list(1);
        func_6AC010();
        p = gl->ptr;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        select_draw_list(0);
    } else {
        func_6AC010();
    }
#else
    select_draw_list(1);
    func_6AC010();
    p = gl->ptr;
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    select_draw_list(0);
#endif
}
#endif

/* Sends the frame's draw lists. In the order the code tests:
   - the main list's unk0 set: only its buffers flip (unk50 takes unk9C), nothing is sent;
   - the main list's mode 7: only DrawList_PublishMain runs;
   - otherwise the alpha test and depth write are set, and nothing more happens until the font is ready (or unk2A);
   - unk88 above 0 (counts up from the first frame): with unk2A set, the second list is built and sent straight to the
     GIF (File 2 first waits for the VIF1 queue to empty and then asks for the loading picture); without it, the main
     list is closed, queued and flipped;
   - unk88 at 0: with unk2A set, the second list is built and sent the same way (File 2 waits for the VIF1 queue
     first); otherwise unk88 goes to 1.
   Every path but the first two ends by asking for the loading picture. What unk0, unk88 and unk2A stand for is not
   known yet.
   Both games. */
#ifdef VERSION_F2_PAL
/* PAL File 2 draws all its text through the one list, so the second list only gets its packet ended here. */
void DrawList_SendFrame(void) {
    DrawList *l = &gDrawList;
    u32 *p;

    if (gOptions.fontTbp == 0) {
        return;
    }
    if (l->sendNow != 0) {
        l->bytesLeft = l->bufferBytes;
        goto flip;
    }
    if (l->mode == 7) {
        DrawList_PublishMain();
        return;
    }
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    Render_ApplyState(RS_ALPHA_REF, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (l->unk88 > 0) {
        if (gOptions.unk2A != 0) {
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            DrawList_BuildSecond();
            if (l->count != 0) {
                p = l->ptr;
                *p++ = 0xF0000000;
                *p++ = 0;
                *p++ = 0;
                *p++ = 0;
                flPs2State.dmaChan[2]->chcr.TTE = 1;
                flPs2State.dmaChan[2]->chcr.TIE = 1;
                FlushCache(0);
                while (HW_REG32(D2_CHCR) & 0x100) {
                }
                sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            }
        } else if (l->count != 0) {
            p = l->ptr;
            *p++ = 0xF0000000;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            flPS2DmaAddQueue(l->head[l->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
            Render_ApplyState(RS_ZWRITE, 1);
        }
    flip:
        l->cur ^= 1;
        l->start = l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
        Loading_Request();
        return;
    }
    if (gOptions.unk2A == 0 && gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    Loading_Request();
}
#else
void DrawList_SendFrame(void) {
    DrawList *l;
    u32 *p;

    l = &gDrawList;
    if (gDrawList.sendNow != 0) {
        l->bytesLeft = l->bufferBytes;
        goto flip;
    }
    if (l->mode == 7) {
        DrawList_PublishMain();
        return;
    }
    Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    Render_ApplyState(RS_ALPHA_REF, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (l->unk88 > 0) {
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
        if (gOptions.unk2A != 0) {
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            if (gOptions.unk3 != 2) {
                l = &D_0029CCD0;
                DrawList_BuildSecond();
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
                return;
            }
            DrawList_BuildSecond();
            if (l->count != 0) {
                p = l->ptr;
                p[0] = 0xF0000000;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                flPs2State.dmaChan[2]->chcr.TTE = 1;
                flPs2State.dmaChan[2]->chcr.TIE = 1;
                FlushCache(0);
                while (HW_REG32(D2_CHCR) & 0x100) {
                }
                sceDmaSend(flPs2State.dmaChan[2], (void *)l->head[l->cur]);
            }
            goto flip;
        }
#else
        if (gOptions.unk2A != 0) {
            l = &D_0029CCD0;
            if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
                flPS2DmaWait();
            }
            DrawList_BuildSecond();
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
#endif
        if (l->count != 0) {
            p = l->ptr;
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            flPS2DmaAddQueue(l->head[l->cur] & 0x0FFFFFFF, &flPs2VIF1Control);
            Render_ApplyState(RS_ZWRITE, 1);
        }
    flip:
        l->cur ^= 1;
        l->ptr = l->buf[l->cur];
        l->lastCount = l->count;
        l->count = 0;
        Loading_Request();
        return;
    }
    if (gOptions.unk2A != 0) {
        l = &D_0029CCD0;
#ifdef VERSION_F2
        if (flPs2VIF1Control.count[0] != 0 || flPs2VIF1Control.count[1] != 0) {
            flPS2DmaWait();
        }
#endif
        DrawList_BuildSecond();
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
    } else if (gDrawList.unk88 == 0) {
        gDrawList.unk88++;
    }
    Loading_Request();
}
#endif

/* Copies Shift-JIS text to dst, turning each single-byte character into its double-byte form (gDoubleByteForms) and
   copying double-byte characters as they are, and ends dst with 0.
   Both games. */
void Text_WidenToDoubleByte(u8 *src, u8 *dst) {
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
            p = &gDoubleByteForms[*src * 2];
            src++;
            dst[0] = p[0];
            dst[1] = p[1];
            dst += 2;
        }
    }
    *dst = 0;
}

#ifndef VERSION_F2
#undef gTextDrawList
DrawList *gTextDrawList = (DrawList *)&gDrawList;
#endif

#ifdef VERSION_F2
#undef gTextDrawList
DrawList *gTextDrawList = (DrawList *)&gDrawList;
#endif
