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
extern s16 D_005EBAE0[];
extern char *D_005DCF50[], *f2_D_005DCF40[];
extern NetF2Friend tmp_friend_data[];
extern F2Mark f2_D_006AE420[];

void draw_displaylist_loop(u8 *);
void draw_displaylist_entry(u8 *, char *);
int sprintf(char *, const char *, ...);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void func_00542BF0(s32, s32, s32, char *);
void *memset(void *, int, unsigned int);
char *strncpy(char *, const char *, unsigned int);

/* Widget task: draws seven rows of the friend list from the first row shown: each friend's id, name, row number, a
   count (at most 9999) and state; a list with no friends shows its empty-list caption. */
void FriendPicker_DrawRows(NetWidget *w) {
    s32 i;
    NetF2Dialog *d = w->unk10;
    u8 *l;
    char buf[0x80];

    l = D_005DC3A4[0];
    draw_displaylist_loop(l);
    sprintf(buf, D_005FD050, *(s32 *)(l + 0x44), d->count, *(s32 *)(l + 0x50));
    draw_displaylist_entry(l + 0x3C, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (d->count == 0) {
        func_00542BF0(0xF8, 0xC8, 0, *D_005DCD9C[0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (d->count > 6 || i < d->count) {
            s32 n;
            s8 k;

            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].id, 8);
            func_00542BF0(0x70, D_005EBAE0[i], 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, tmp_friend_data[i + d->top].name, 0x10);
            func_00542BF0(0xD8, D_005EBAE0[i], 0, buf);
            if (d->sel == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FD058, i + 1 + d->top);
            func_00542BF0(0x40, D_005EBAE0[i], 0, buf);
            n = *(s32 *)&tmp_friend_data[i + d->top].name[16];
            if (n > 9999) {
                n = 9999;
            }
            sprintf(buf, f2_D_005FD060, n, *D_005DCDA0[0]);
            func_00542BF0(0x194, D_005EBAE0[i], 0, buf);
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
            func_00542BF0(0x1F4, D_005EBAE0[i], 0, buf);
        }
    }
}
