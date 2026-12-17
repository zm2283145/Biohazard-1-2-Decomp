// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | menus > title screen > title_f2.c */
/* DEMO.BIN, File 2: its own title screen functions that compile from the C of File 1's in
   src/menus/title_screen/title.c,
   renamed and pointed at File 2's own callees. The declarations and notes below are that file's. */
#include "common.h"
#include "demoui.h"

/* The work of a screen task: only its step is used here. */
typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
} ScreenWork;

f32 func_00191B60(f32 x);   /* sin */
extern f32 D_002491B4;      /* a turn of 0x10000 in radians */
void request_bank_twelve_sound_by_event(s32 snd);
s32 disabled_feature_query_zero(s32 key);
void func_0034E220(void);
void clr_eft_work(void);
void func_00551840(ScreenWork *w);
void func_00552660(ScreenWork *w);
void func_0055BAE0(ScreenWork *w);
void func_0055BC70(ScreenWork *w);

/* As func_00541240. */
void func_0054FAD0(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        func_0034E220();
    }
}

/* A screen task step (as func_00541FB0). */
void func_00550C20(ScreenWork *w) {
    switch (w->step) {
    case 0:
        clr_eft_work();
        func_00551840(w);
        w->step++;
        break;
    case 1:
        func_00552660(w);
        break;
    }
}

/* The same for another screen. */
void func_00550C90(ScreenWork *w) {
    switch (w->step) {
    case 0:
        clr_eft_work();
        func_0055BAE0(w);
        w->step++;
        break;
    case 1:
        func_0055BC70(w);
        break;
    }
}

/* The wheel screen's work: how many entries it has, the one picked, and its elements. */
typedef struct {
    u8 unk0[0x260];
    s32 count;              /* 0x260 */
    s32 cur;                /* 0x264 */
    u8 unk268[0x998 - 0x268];
    UiElem elems[0x64];     /* 0x998 */
} WheelWork;

/* Where the 0x23 shown entries go: x, y, width and height. */
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};

/* Lays the wheel out from the picked entry (those off screen hidden, the picked one in its own colour), and
   shows the entry before it when it reaches onto the screen. Static: func_0055AAF0 keeps w in t9 over it. */
static void func_0055A1B0(WheelWork *w) {
    UiElem *e;
    s32 i;
    s32 k;
    s16 *x;
    s16 *y;
    s16 *wd;
    s16 *ht;

    k = w->cur;
    x = D_005593B0;
    y = D_00559400;
    wd = D_00559450;
    ht = D_005594A0;
    for (i = 0; i < 35; i++) {
        e = &w->elems[k];
        if (e->used != 0) {
            e->visible = 1;
            e->bx = *x++;
            e->by = *y++;
            e->bw = *wd++;
            e->bh = *ht++;
            if (e->bx < 0) {
                if (e->bx + e->bw <= 0) {
                    e->visible = 0;
                }
            } else if (e->bx >= 0x280) {
                e->visible = 0;
            }
            if (k == w->cur) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            k++;
            if (k == 0x23) {
                k = 0;
            }
        }
    }
    k = w->cur - 1;
    if (k >= 0) {
        e = &w->elems[k];
        if (e->bx + e->bw > 0 && e->used == 1) {
            e->visible = 1;
            e->color = 0xFF808080;
        }
    }
}

/* Fades element 0x24 or 0x25 in and out (as func_005440C0). */
void func_0055A8A0(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* Lays the wheel out, then shows entries 0x24 on for as many as there are, 0x23-0x3D, and hides 0x3E-0x63
   and the two fading ones (0x24, 0x25). */
void func_0055AAF0(WheelWork *w) {
    s32 i;
    UiElem *e;

    func_0055A1B0(w);
    e = &w->elems[36];
    for (i = 0; i < w->count; i++, e++) {
        e->visible = 1;
    }
    for (; i < 35; i++, e++) {
        e->visible = 0;
    }
    for (; i < 59; i++, e++) {
        e->visible = 1;
    }
    e = &w->elems[62];
    for (i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    w->elems[99].visible = 0;
    e = &w->elems[35];
    for (i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    w->elems[36].visible = 0;
    w->elems[37].visible = 0;
}

/* The same for element 0x18 or 0x19. */
void func_0055B870(UiElem *e, s32 n) {
    if (n == 0x18 || n == 0x19) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * func_00191B60(D_002491B4 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

/* Moves a cursor by step with buttons 1 and 2, within 0 to n - 1. */
s32 func_0055D3C0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* The same with buttons 4 and 8. */
s32 func_0055D4B0(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 8) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}
