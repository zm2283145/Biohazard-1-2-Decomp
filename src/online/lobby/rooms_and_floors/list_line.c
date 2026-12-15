/* BOTH GAMES | online > lobby > rooms and floors > list_line.c */
/* NETWK.BIN: one line of a numbered list on a lobby screen. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

/* a listed entry (0x30 bytes) */
typedef struct {
    char name[8];                   /* 0x0 */
    char second[0x10];              /* 0x8 */
    s32 state;                      /* 0x18: picks the caption */
    u8 unk1C[0x30 - 0x1C];
} NetEntryLine;

extern s8 D_006A72F0[];             /* per entry: 0 none, else the mark's kind */
extern NetEntryLine D_006A7330[];
extern s16 D_005E9C30[];            /* the lines' rows */
extern s8 D_0062EB05[];             /* the list is shown */
extern s8 D_0062EB06[];             /* the line picked */
extern s8 D_0062EB07[];             /* the first entry shown */
extern NetListLine *D_005DDFD4[];
extern char D_005FA830[];

int func_005432C0(void);
void ui_draw_set_size(s32 size);
void ui_draw_set_color(s32 color);
void func_00542BF0(s32 x, s32 y, s32 align, char *text);
int sprintf(char *, const char *, ...);
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
int strlen(const char *);

/* Widget task: the line's mark, then its number, name, second string and state caption. */
/* @bug: when the list is hidden, the line's x position is set from a local that was never written. */
void UserList_DrawLine(NetWidget *w) {
    char buf[0x40];
    s16 x;
    s8 *mark;
    s32 n;
    s16 len;

    w->unk30 = 0;
    n = (s16)(D_0062EB07[0] + w->unk3);
    w->unk26 = 0x28;
    w->unk28 = D_005E9C30[w->unk3];
    mark = &D_006A72F0[n];
    if (*mark == 0) {
        w->unk1 = 0;
    } else if (func_005432C0()) {
        w->unk1 = 1;
        w->unk22 = *mark + BY_GAME(0x5F, 0x63);
    } else {
        w->unk1 = 0;
    }
    if (D_0062EB05[0] != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, D_005FA830, n + 1);
        func_00542BF0(w->unk26 + 0x38, w->unk28 + 7, 0, buf);
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].name, 8);
        func_00542BF0(w->unk26 + 0x70, w->unk28 + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].second, 0x10);
        func_00542BF0(w->unk26 + 0xD8, w->unk28 + 7, 0, buf);
        len = (s16)strlen(buf); /* match: the length is its own local */
        x = w->unk26 + 0xDE + len * 9;
        if (D_0062EB06[0] == w->unk3) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DDFD4[0]; /* match: the caption's offset is added in a second step */
        l = l + D_006A7330[n].state;
        ui_draw_set_size(l->size);
        func_00542BF0(l->x, w->unk28 + 7, l->align, l->text);
    }
    w->unk26 = x;
    w->unk28 += 8;
}
