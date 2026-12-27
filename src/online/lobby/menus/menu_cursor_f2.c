/* FILE 2 ONLY | online > lobby > menus > menu_cursor_f2.c */
/* NETWK.BIN, File 2: highlighted menu row widgets, the cursor over a row and the scrolling backdrop. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

/* a widget as the row highlight tasks use it (NetWidget's layout, with the fade fields after it) */
typedef struct {
    u8 unk0[3];
    s8 unk3;                        /* 0x3: the row */
    u8 unk4;
    s8 mode;                        /* 0x5: fading in (1) or out (0) next */
    s8 sub;                         /* 0x6 */
    u8 unk7;
    s8 frames;                      /* 0x8 */
    u8 unk9[0x2C - 0x9];
    u32 color;                      /* 0x2C */
    u8 unk30[0x4C - 0x30];
    f32 step;                       /* 0x4C */
    f32 alpha;                      /* 0x50 */
} F2FadeWidget;

typedef struct { u16 pos[10][2]; } F2RowPos;
typedef struct { NetWidget w; u8 unk48[0x54 - 0x48]; } NetF2Widget; /* 0x54 */

extern F2RowPos D_005D41F0, D_005D4100;
extern f32 D_0024A630[2];
extern NetF2Widget D_006357F0[2];
void *memset(void *, int, unsigned int);

void widget_alpha_fade_out(F2FadeWidget *w);
void widget_alpha_fade_in(F2FadeWidget *w);

F2RowPos D_005D4100 = {
    {
        { 34, 65 },
        { 34, 121 },
        { 34, 177 },
        { 34, 233 },
        { 34, 289 },
        { 474, 65 },
        { 474, 121 },
        { 474, 177 },
        { 474, 233 },
        { 474, 289 },
    },
};

F2RowPos D_005D41F0 = {
    {
        { 272, 176 },
        { 272, 304 },
        { 337, 304 },
        { 361, 193 },
        { 280, 73 },
        { 416, 128 },
        { 208, 112 },
        { 336, 272 },
        { 192, 224 },
        { 432, 232 },
    },
};

/* Widget task: the cursor beside the chosen row; widget 0 scrolls it.
   File 2 only. */
void func_00546CA0(NetWidget *w) {
    F2RowPos at = D_005D4100;

    switch (w->step) {
    case 0:
        if (w->unk3 == 0) {
            w->flags |= 0x400;
            w->fadeSpeed = 2;
            w->colour = 0x1EC86400;
            w->pic = 0x137;
        }
        w->step++;
    case 1:
        if (w->unk3 == 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        } else {
            if (gLobbySelection.m.unk7 < 5) {
                w->pic = 0x133;
            } else {
                w->pic = 0x134;
            }
        }
        /* match: the row through .b, then through .m; by one expression mwcc reuses the first read */
        w->x = at.pos[gLobbySelection.b[7]][0];
        w->y = at.pos[gLobbySelection.m.unk7][1];
        break;
    }
}

/* widget_cb_row_highlight: widget callback row highlight.
   Widget task: a row's highlight, bright while it is the chosen row. unk5 says which way it fades.
   File 2 only. */
void widget_cb_row_highlight(NetWidget *w) {
    F2RowPos at = D_005D41F0;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk5[1] = 0;
        w->flags |= 0x80;
        if (w->unk3 == gLobbySelection.m.unk7) {
            w->colour = -1;
            w->unk5[0] = 0;
        } else {
            w->colour = 0xFFFFFF;
            w->unk5[0] = 1;
        }
        w->x = at.pos[w->unk3][0];
        w->y = at.pos[w->unk3][1];
        break;
    case 1:
        if (((s8 *)w->unk5)[0] == 0) {
            widget_alpha_fade_out((F2FadeWidget *)w);
        } else {
            widget_alpha_fade_in((F2FadeWidget *)w);
        }
        break;
    }
}

/* Once the row is left, fades the highlight out over 16 frames.
   File 2 only. */
void widget_alpha_fade_out(F2FadeWidget *f) {
    switch (f->sub) {
    case 0:
        if (f->unk3 != gLobbySelection.m.unk7) {
            f->sub++;
            f->alpha = 255.0f;
            f->step = 16.0f;
            f->frames = 0x10;
        }
        break;
    case 1:
        if (--f->frames <= 0) {
            f->color = 0xFFFFFF;
            f->mode = 1;
            f->sub = 0;
        } else {
            f->alpha -= f->step;
            f->color = (((u32)f->alpha & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
}

/* Once the row is chosen, fades the highlight in over 16 frames.
   File 2 only. */
void widget_alpha_fade_in(F2FadeWidget *f) {
    switch (f->sub) {
    case 0:
        if (f->unk3 == gLobbySelection.m.unk7) {
            f->sub++;
            f->alpha = 0.0f;
            f->step = 16.0f;
            f->frames = 0x10;
        }
        break;
    case 1:
        if (--f->frames <= 0) {
            f->color = -1;
            f->mode = 0;
            f->sub = 0;
        } else {
            f->alpha += f->step;
            f->color = (((u32)f->alpha & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
}

/* Widget task: the backdrop, scrolled up one line every frame.
   File 2 only. */
void func_00547640(NetWidget *w) {
    switch (w->step) {
    case 0:
        w->step++;
        w->flags |= 0x400;
        w->flags |= 0x80;
        w->fade = 0;
        w->unk8 = 1;
        w->pic = 0x12F;
        w->colour = 0xD0FFFFFF;
    case 1:
        w->unk42 = 0;
        w->unk44 = 0x200;
        w->unk46 = 0x160;
        if (--w->unk8 <= 0) {
            w->unk8 = 1;
            w->fade--;
            w->fade &= 0x1FF;
        }
        break;
    }
}

/* Sets up File 2's two backdrop widgets at D_006357F0.
   File 2 only. */
void Menu_SetUpBackdropWidgets(void) {
    memset(D_006357F0, 0, sizeof(D_006357F0));
    D_006357F0[0].w.unk3 = 0;
    D_006357F0[0].w.unk34 = -0x4A;
    D_006357F0[1].w.unk34 = -0x4A;
    D_006357F0[0].w.colour = -1;
    D_006357F0[1].w.unk3 = 1;
    D_006357F0[1].w.colour = -1;
    D_006357F0[0].w.pic = 0;
    D_006357F0[1].w.pic = 0;
}

/* Widget task: scrolls its texture by D_0024A630 for its row each frame, back to 0 past 0x200.
   File 2 only. */
void func_005499C0(NetWidget *w) {
    F2FadeWidget *f = (F2FadeWidget *)w;

    switch (w->step) {
    case 0:
        f->step = D_0024A630[w->unk3];
        w->step++;
        f->alpha = w->fade = 0;
        w->unk42 = 0;
        w->unk44 = 0x200;
        w->unk46 = 0x200;
        w->flags |= 0x400;
    case 1:
        f->alpha += f->step;
        w->fade = (s16)f->alpha;
        if (w->fade > 0x1FF) {
            w->fade = 0;
            f->alpha = 0.0f;
        }
        break;
    }
}
