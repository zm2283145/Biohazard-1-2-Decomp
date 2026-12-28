/* FILE 2 ONLY | online > lobby > friends and mail > friend_picker_f2.c */
/* NETWK.BIN, File 2: the friend picker's list. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"

typedef struct { u8 unk0[8]; s8 on; s8 unk9; s16 frames; } F2Mark; /* 0xC */

extern u8 *D_005DC3A4[];
extern char D_005FD050[], D_005FD058[], D_005FD068[], f2_D_005FD060[];
extern char **D_005DCD9C[], **D_005DCDA0[];
extern char *D_005DCF50[], *f2_D_005DCF40[];
extern NetF2Friend tmp_friend_data[];
extern F2Mark f2_D_006AE420[];

void draw_text_items();
void draw_text_item();
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
void *memset(void *, int, unsigned int);
void *strncpy(void *dst, const void *src, u32 n);

char D_005F1050[16] = "  \220\332\221\261\222\206";

char D_005F1060[16] = "  \226\242\220\332\221\261";

char f2_D_005F1040[16] = "  \216\346\223\276\222\206";

char f2_D_005F1070[16] = "\203Q\201[\203\200\222\206";

char *f2_D_005DCF40[4] = {
    (char *)f2_D_005F1040, (char *)D_005F1050, (char *)D_005F1060, (char *)f2_D_005F1070,
};

char D_005F1080[16] = "\216\346\223\276\216\270\224s";

char *D_005DCF50[4] = {
    (char *)D_005F1080, NULL, NULL, NULL,
};

s16 D_005EBAE0[8] = {
    127, 159, 191, 223, 255, 287, 319, 0,
};

char D_005FD050[16] = {
    37, 115, 37, 51, 100, 37, 115, 0, 37, 100, 0, 0, 0, 0, 0, 0,
};

char f2_D_005FD060[16] = {
    37, 52, 100, 37, 115, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

/* Widget task: draws seven rows of the friend list from the first row shown: each friend's id, name, row number, a
   count (at most 9999) and state; a list with no friends shows its empty-list caption.
   File 2 only. */
void FriendPicker_DrawRows(NetWidget *w) {
    s32 i;
    NetF2Dialog *d = w->unk10;
    u8 *l;
    char buf[0x80];

    l = D_005DC3A4[0];
    draw_text_items(l);
    sprintf(buf, D_005FD050, *(s32 *)(l + 0x44), d->count, *(s32 *)(l + 0x50));
    draw_text_item(l + 0x3C, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (d->count == 0) {
        draw_lobby_text(0xF8, 0xC8, 0, *D_005DCD9C[0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (d->count > 6 || i < d->count) {
            s32 n;
            s8 k;

            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].id, 8);
            draw_lobby_text(0x70, D_005EBAE0[i], 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].name, 0x10);
            draw_lobby_text(0xD8, D_005EBAE0[i], 0, buf);
            if (d->sel == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FD058, i + 1 + d->top);
            draw_lobby_text(0x40, D_005EBAE0[i], 0, buf);
            n = *(s32 *)&tmp_friend_data[i + d->top].name[16];
            if (n > 9999) {
                n = 9999;
            }
            sprintf(buf, f2_D_005FD060, n, *D_005DCDA0[0]);
            draw_lobby_text(0x194, D_005EBAE0[i], 0, buf);
            k = f2_D_006AE420[i + d->top].unk9;
            if (k < 0) {
                sprintf(buf, D_005FD068, D_005DCF50[0]);
                ui_draw_set_color(2);
            } else {
                sprintf(buf, D_005FD068, f2_D_005DCF40[k]);
                if (k == 2) {
                    ui_draw_set_color(7);
                } else {
                    ui_draw_set_color(0);
                }
            }
            draw_lobby_text(0x1F4, D_005EBAE0[i], 0, buf);
        }
    }
}

#undef D_005EF8F0
u32 D_005EF8F0[2] = {
    0xD491F38FU, 0x00000000U,
};
