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

extern F2BarRows D_005D40E0;
extern F2CursorRows D_005D41C0;

/* Widget task: the bar behind the chosen floor row, eased to a new row over 8 frames and pulsing while it stays. */
void PlazaList_DrawBar(NetWidget *w) {
    F2BarRows rows = D_005D40E0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->unk4) {
    case 0:
        w->unk22 = 0x130;
        w->unk24 |= 0x80;
        w->unk2C = 0x4CFFFFFF;
        w->unk4++;
        w->unk28 = rows.y[D_0062EB00.m.unk7];
    case 1:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            f->step = (w->unk28 - (f32)rows.y[D_0062EB00.m.unk7]) / 8.0f;
            /* match: the row reread through .b where mwcc would reuse a read */
            w->unk38 = D_0062EB00.b[7];
            w->unk4++;
            w->unk9 = 8;
            w->unkA = 8;
            w->unk3A = 0x16;
        }
        break;
    case 2:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            w->unk38 = D_0062EB00.m.unk7;
            w->unk2C = 0x4CFFFFFF;
            w->unk4 = 1;
            f->step = (w->unk28 - (f32)rows.y[D_0062EB00.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->unk4++;
            w->unk2C = -1;
            w->unk8 = 0xE;
            w->unk9 = 8;
            *(u16 *)&w->unk3A = 0xFFEA;
        } else {
            u32 c = (w->unk2C & 0xFF000000) >> 24;

            c += (u16)w->unk3A;
            w->unk2C = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    case 3:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            w->unk38 = D_0062EB00.m.unk7;
            w->unk2C = 0x4CFFFFFF;
            w->unk4 = 1;
            f->step = (w->unk28 - (f32)rows.y[D_0062EB00.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk8 < 0) {
            w->unk4++;
        }
        break;
    case 4:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            w->unk38 = D_0062EB00.m.unk7;
            w->unk2C = 0x4CFFFFFF;
            w->unk4 = 1;
            f->step = (w->unk28 - (f32)rows.y[D_0062EB00.b[7]]) / 8.0f;
            w->unkA = 8;
        } else if (--w->unk9 <= 0) {
            w->unk4 = 1;
            w->unk2C = 0x4CFFFFFF;
        } else {
            u32 c = (w->unk2C & 0xFF000000) >> 24;

            c += w->unk3A;
            w->unk2C = ((c & 0xFF) << 24) | 0xFFFFFF;
        }
        break;
    }
    if (*(s8 *)&w->unkA != 0) {
        (*(s8 *)&w->unkA)--;
        w->unk28 = w->unk28 - f->step;
        if (*(s8 *)&w->unkA == 0) {
            w->unk28 = rows.y[D_0062EB00.m.unk7];
        }
    }
}

/* Widget task: one of the two cursor lines (widget 0 follows the row's y, widget 1 its x), eased over 8 frames. */
void PlazaList_DrawCursorLine(NetWidget *w) {
    F2CursorRows rows = D_005D41C0;
    F2SlideWidget *f = (F2SlideWidget *)w;

    switch (w->unk4) {
    case 0:
        w->unk22 = w->unk3 + 0x138;
        w->unk4++;
        if (w->unk3 == 0) {
            w->unk26 = 0;
            w->unk28 = rows.pos[D_0062EB00.m.unk7][1];
        } else {
            w->unk26 = rows.pos[D_0062EB00.m.unk7][0];
            w->unk28 = 0;
        }
        w->unk2C = 0x80FF0000;
        /* match: the row reread through .b, so it is loaded again */
        w->unk38 = D_0062EB00.b[7];
    case 1:
    check:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            w->unk38 = D_0062EB00.m.unk7;
            w->unk4++;
            if (w->unk3 == 0) {
                w->unk8 = 5;
                w->unk9 = 8;
                f->at = w->unk28;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][1] - w->unk28) / 16.0f;
            } else {
                w->unk8 = 0;
                w->unk9 = 8;
                f->at = w->unk26;
                f->step = ((f32)(u32)rows.pos[(u8)w->unk38][0] - w->unk26) / 16.0f;
            }
        }
        break;
    case 2:
        if ((u8)w->unk38 != D_0062EB00.m.unk7) {
            if (w->unk3 == 0) {
                w->unk28 = rows.pos[D_0062EB00.m.unk7][1];
            } else {
                w->unk26 = rows.pos[D_0062EB00.m.unk7][0];
            }
            w->unk4 = 1;
            /* match: the row reread through .b, so it is loaded again */
            w->unk38 = D_0062EB00.b[7];
            /* match: state 2 runs state 1's test again through the goto; a copy of the test differs by one
               instruction */
            goto check;
        } else if (w->unk8 != 0) {
            w->unk8--;
        } else if (--w->unk9 <= 0) {
            if (w->unk3 == 0) {
                w->unk28 = rows.pos[(u8)w->unk38][1];
            } else {
                w->unk26 = rows.pos[(u8)w->unk38][0];
            }
            w->unk4 = 1;
        } else {
            f->at += f->step;
            if (w->unk3 == 0) {
                w->unk28 = f->at;
            } else {
                w->unk26 = f->at;
            }
        }
        break;
    }
}
