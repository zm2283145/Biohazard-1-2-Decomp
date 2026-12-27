/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_cursor_f2.c */
/* NETWK.BIN, File 2: the plaza list's selection bar and cursor widgets. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { s16 y[10]; } F2BarRows;
typedef struct { u16 pos[10][2]; } F2CursorRows;
/* NetWidget with the slide fields after it */
typedef struct {
    NetWidget w;
    u8 unk48[4];
    f32 step;                       /* 0x4C */
    f32 at;                         /* 0x50 */
} F2SlideWidget;

F2BarRows D_005D40E0 = {
    { 0, -168, -32, -128, 0, -64, -128, 0, -168, -32 },
};

F2CursorRows D_005D41C0 = {
    {
        { 280, 184 },
        { 280, 312 },
        { 345, 312 },
        { 369, 200 },
        { 288, 80 },
        { 424, 136 },
        { 216, 120 },
        { 344, 280 },
        { 200, 232 },
        { 440, 240 },
    },
};

/* Widget task: the bar behind the chosen floor row, eased to a new row over 8 frames and pulsing while it stays.
   File 2 only. */
void PlazaList_DrawBar(NetWidget *w) {
    F2BarRows rows = D_005D40E0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->step) {
    case 0:
        w->pic = 0x130;
        w->flags |= 0x80;
        w->colour = 0x4CFFFFFF;
        w->step++;
        w->y = rows.y[gLobbySelection.m.unk7];
    case 1:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            f->step = (w->y - (f32)rows.y[gLobbySelection.m.unk7]) / 8.0f;
            /* match: the row reread through .b where mwcc would reuse a read */
            w->unk38 = gLobbySelection.b[7];
            w->step++;
            w->unk9 = 8;
            w->unkA = 8;
            w->fadeSpeed = 0x16;
        }
        break;
    case 2:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->step++;
            w->colour = -1;
            w->unk8 = 0xE;
            w->unk9 = 8;
            *(u16 *)&w->fadeSpeed = 0xFFEA;
        } else {
            u32 c = (w->colour & 0xFF000000) >> 24;

            c += (u16)w->fadeSpeed;
            w->colour = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    case 3:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk8 < 0) {
            w->step++;
        }
        break;
    case 4:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->colour = 0x4CFFFFFF;
            w->step = 1;
            f->step = (w->y - (f32)rows.y[gLobbySelection.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->step = 1;
            w->colour = 0x4CFFFFFF;
        } else {
            u32 c = (w->colour & 0xFF000000) >> 24;

            c += w->fadeSpeed;
            w->colour = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
    if (*(s8 *)&w->unkA != 0) {
        (*(s8 *)&w->unkA)--;
        w->y = w->y - f->step;
        if (*(s8 *)&w->unkA == 0) {
            w->y = rows.y[gLobbySelection.m.unk7];
        }
    }
}

/* Widget task: one of the two cursor lines (widget 0 follows the row's y, widget 1 its x), eased over 8 frames.
   File 2 only. */
void PlazaList_DrawCursorLine(NetWidget *w) {
    F2CursorRows rows = D_005D41C0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->step) {
    case 0:
        w->pic = w->unk3 + 0x138;
        w->step++;
        if (w->unk3 == 0) {
            w->x = 0;
            w->y = rows.pos[gLobbySelection.m.unk7][1];
        } else {
            w->x = rows.pos[gLobbySelection.m.unk7][0];
            w->y = 0;
        }
        w->colour = 0x80FF0000;
        /* match: the row reread through .b, so it is loaded again */
        w->unk38 = gLobbySelection.b[7];
    case 1:
    check:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            w->unk38 = gLobbySelection.m.unk7;
            w->step++;
            if (w->unk3 == 0) {
                w->unk8 = 5;
                w->unk9 = 8;
                f->at = w->y;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][1] - w->y) / 16.0f;
            } else {
                w->unk8 = 0;
                w->unk9 = 8;
                f->at = w->x;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][0] - w->x) / 16.0f;
            }
        }
        break;
    case 2:
        if ((u8)w->unk38 != gLobbySelection.m.unk7) {
            if (w->unk3 == 0) {
                w->y = rows.pos[gLobbySelection.m.unk7][1];
            } else {
                w->x = rows.pos[gLobbySelection.m.unk7][0];
            }
            w->step = 1;
            /* match: the row reread through .b, so it is loaded again */
            w->unk38 = gLobbySelection.b[7];
            /* match: state 2 runs state 1's test again through the goto; a copy of the test differs by one
               instruction */
            goto check;
        } else if (w->unk8 != 0) {
            w->unk8--;
        } else if (--w->unk9 <= 0) {
            if (w->unk3 == 0) {
                w->y = rows.pos[(u8)w->unk38][1];
            } else {
                w->x = rows.pos[(u8)w->unk38][0];
            }
            w->step = 1;
        } else {
            f->at += f->step;
            if (w->unk3 == 0) {
                w->y = f->at;
            } else {
                w->x = f->at;
            }
        }
        break;
    }
}
