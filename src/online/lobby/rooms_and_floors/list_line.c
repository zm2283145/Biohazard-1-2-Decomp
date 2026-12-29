/* BOTH GAMES | online > lobby > rooms and floors > list_line.c */
/* NETWK.BIN: one line of a numbered list on a lobby screen. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

/* a listed entry (0x30 bytes) */
typedef struct {
    char name[F1_US(8, 0x10)];                   /* 0x0 */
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

s8 read_profile_signed_mode_byte(void);
void ui_draw_set_size(s32 size);
void ui_draw_set_color(s32 color);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
int sprintf(char *, const char *, ...);
void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
int strlen(const char *);

char D_005FA830[16] = {
    37, 68, 0, 0, 0, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

/* Widget task: the line's mark, then its number, name, second string and state caption. */
/* @bug: when the list is hidden, the line's x position is set from a local that was never written.
   Both games. */
void UserList_DrawLine(NetWidget *w) {
    char buf[0x40];
    s16 x;
    s8 *mark;
    s32 n;
    s16 len;

    w->unk30 = 0;
    n = (s16)(D_0062EB07[0] + w->unk3);
    w->x = 0x28;
    w->y = D_005E9C30[w->unk3];
    mark = &D_006A72F0[n];
    if (*mark == 0) {
        w->drawn = 0;
    } else if (read_profile_signed_mode_byte()) {
        w->drawn = 1;
        w->pic = *mark + BY_GAME(0x5F, 0x63);
    } else {
        w->drawn = 0;
    }
    if (D_0062EB05[0] != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, D_005FA830, n + 1);
        draw_lobby_text(w->x + F1_US(0x38, 0x21), w->y + 7, 0, buf);
#ifdef VERSION_F1_US
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].second, 0x10);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
#else
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].name, 8);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_006A7330[n].second, 0x10);
        draw_lobby_text(w->x + 0xD8, w->y + 7, 0, buf);
#endif
        len = (s16)strlen(buf); /* match: the length is its own local */
        x = w->x + 0xDE + len * 9;
        if (D_0062EB06[0] == w->unk3) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DDFD4[0]; /* match: the caption's offset is added in a second step */
        l = l + D_006A7330[n].state;
        ui_draw_set_size(l->size);
        draw_lobby_text(l->x, w->y + 7, l->align, l->text);
    }
    w->x = x;
    w->y += 8;
}
