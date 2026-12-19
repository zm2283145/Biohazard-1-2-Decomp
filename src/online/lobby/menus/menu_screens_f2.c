/* FILE 2 ONLY | online > lobby > menus > menu_screens_f2.c */
/* NETWK.BIN, File 2: building the widgets of its menu screens from tables, and their captions. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"

/* one widget of a menu table: its picture, place and task */
typedef struct {
    s32 pic;                        /* 0x00: the widget's pic */
    s32 unk4;                       /* 0x04: unk34 when set */
    s32 unk8;                       /* 0x08: unk30 */
    void *task;                     /* 0x0C */
    s32 x;                          /* 0x10 */
    s32 y;                          /* 0x14 */
} F2MenuDef; /* 0x18 */

/* as F2MenuDef with the widget's channel */
typedef struct {
    s32 pic;                        /* 0x00 */
    s32 unk4;                       /* 0x04 */
    s32 unk8;                       /* 0x08 */
    void *task;                     /* 0x0C */
    s32 unk10;                      /* 0x10: the widget's channel */
    s32 x;                          /* 0x14 */
    s32 y;                          /* 0x18 */
} F2MenuDef2; /* 0x1C */

extern F2MenuDef D_005E8520[10];
extern F2MenuDef2 D_005E8610[12], D_005E8760[12];
extern s8 gNetFront[];
extern s8 gNetFrontStep4[];
extern u8 D_0062EBB0[];

NetWidget *allocate_first_free_overlay_callback(void);
void clear_overlay_callback_pool(void);
void func_0054F080(s32, s32, s8 *);
void enable_special_black_overlay_pass(void);

void ListWidget_Setup(s32 unused, NetWidget *w);
void Screen_BuildWidgets(void *unused, s32 kind);

/* Builds the menu screen from D_005E8520 with its cursor (rows 0xE or 0xD when unk976).
   File 2 only. */
void func_005AF620(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < 10; i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef *d = &D_005E8520[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->x = d->x;
            t->y = d->y;
        }
    }
    if ((t = allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            func_0054F080(9, 2, &w->menuCursor);
        } else {
            t->pic = 0x56;
            func_0054F080(0xA, 2, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0xE, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0xD, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* Builds the menu screen from D_005E8610 with its cursor (rows 0x1E or 0x1D when unk976).
   File 2 only. */
void func_005AF780(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < 12; i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef2 *d = &D_005E8610[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
        }
    }
    if ((t = allocate_first_free_overlay_callback()) != NULL) {
        t->inUse = 1;
        t->drawn = 1;
        if (w->unk976 != 0) {
            t->pic = 0x55;
            func_0054F080(7, 4, &w->menuCursor);
        } else {
            t->pic = 0x56;
            func_0054F080(8, 4, &w->menuCursor);
        }
        t->unk30 = 1;
        if (w->unk976 != 0) {
            spawn_menu_widgets_from_table(0x1E, 0, &w->menuCursor, 4);
        } else {
            spawn_menu_widgets_from_table(0x1D, 0, &w->menuCursor, 3);
        }
        enable_special_black_overlay_pass();
    }
}

/* Widget task: greys the entry's picture, and shows picture 0x10A on the send entries while a kept line has text.
   File 2 only. */
/* match: the two ways into the line count; separate copies or early returns give other bytes */
void func_005AF8F0(NetWidget *w) {
    s32 i;
    s32 n;

    if (gNetFrontStep4[0] != 0 || w->channel != 0) {
        w->flags |= 0x80;
        w->colour = 0xFF808080;
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
            goto count;
        }
    } else {
        if ((u16)w->pic != 0x107 && (u16)w->pic != 0x109 && (u16)w->pic != 0x10A) {
            w->flags |= 0x80;
            w->colour = 0xFF808080;
        }
        if ((u16)w->pic == 0x109 || (u16)w->pic == 0x10A) {
        count:
            for (i = 0, n = 0; i < D_0062EBB0[0]; i++) {
                if ((u8)((NetF2Work *)gNetFront)->line[i].text[0] != 0) {
                    n++;
                }
            }
            if (n != 0) {
                w->pic = 0x10A;
            } else {
                w->pic = 0x109;
            }
        }
    }
}

/* Builds the menu screen from D_005E8760, with the cursor at the first row.
   File 2 only. */
void func_005B00C0(NetF2Work *w) {
    s32 i;
    NetWidget *t;

    w->unk43D = -1;
    w->menuCursor = w->unk901;
    clear_overlay_callback_pool();
    for (i = 0; i < 12; i++) {
        t = allocate_first_free_overlay_callback();
        if (t != NULL) {
            F2MenuDef2 *d = &D_005E8760[i];

            t->inUse = 1;
            t->drawn = 1;
            t->pic = d->pic;
            if ((u16)t->pic == 0x67) {
                t->unk3 = 1;
            }
            if (d->unk4 != 0) {
                t->unk34 = d->unk4;
            }
            t->unk30 = d->unk8;
            t->task = d->task;
            t->channel = d->unk10;
            t->x = d->x;
            t->y = d->y;
        }
    }
    func_0054F080(0xD, 4, &w->menuCursor);
    w->menuCursor = 0;
    spawn_menu_widgets_from_table(0x1C, 0, &w->menuCursor, 3);
    enable_special_black_overlay_pass();
}

/* Starts a list screen: sets its list widget up and makes the widgets of its first list.
   File 2 only. */
s32 func_005BF880(void *work, s8 *step) {
    step[0]++;
    step[4] = 0;
    ListWidget_Setup((s32)work, (NetWidget *)step);
    Screen_BuildWidgets(work, 0);
    return 1;
}

/* Goes to screen 10, at its first step.
   File 2 only. */
void MenuScreen_Open(NetF2Work *work) {
    work->unk0 = 0xA;
    work->unk1 = 0;
    work->step4 = 0;
    work->step3 = 0;
    work->step2 = 0;
    work->step = 0;
}
