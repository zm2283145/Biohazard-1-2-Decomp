/* FILE 2 ONLY | online > lobby > friends and mail > player_list_f2.c */
/* NETWK.BIN, File 2: the player list: up to 100 players met online (not the 50-row friend list), which the player
   can flag. PlayerList_MarkSeen records each player met; the player list screen copies the list for showing, lets the
   player flag entries and writes the flags back when it closes (PlayerList_Leave). The file also holds the
   opening of the friends page (FriendPage_Open, FriendPage_BuildRows, FriendRows_Build). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"
#include "netwk_f2_mail.h"

/* one player of the player list (D_005FE6C0) and of the shown copy (D_00695410) */
typedef struct {
#if defined(NETFRONT_REGIONAL)
    char name[0x14];                /* the US and PAL discs: the name, then the 16-byte player id */
    char id[0x14];
#define SEEN_ID(p) ((p)->id)
#else
    char name[0x18 + NETF2_ID_LEN]; /* the player id (8 bytes), then the name */
#define SEEN_ID(p) ((p)->name)
#endif
    u32 key;                        /* 0x20: D_0062E210 when the player was last seen */
    u32 flag;                       /* 0x24: bit 0 set by the player, bit 7 that it changed */
} F2SeenPlayer; /* 0x28 */
typedef struct { u32 flag; u8 unk4[0x1C + NETF2_ID_LEN]; } F2PlayerFlag;

typedef struct {
    u8 state;                       /* 0x0 */
    u8 unk1[7];
    s16 shown;                      /* 0x8: entries copied */
    s16 count;                      /* 0xA */
    s16 sel;                        /* 0xC: the cursor's line */
    s16 top;                        /* 0xE: the first line shown */
} F2PlayerView;

extern F2SeenPlayer D_00695410[100], D_005FE6C0[100];
extern F2PlayerFlag D_00695434[];

void *memcpy(void *, const void *, unsigned int);
int strncmp(const char *, const char *, unsigned int);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void Menu_MoveListCursor(s16 *, s16 *, u8, s32, s32);
void PlayerList_Build(F2PlayerView *);
void PlayerList_AddShown(F2PlayerView *d, F2SeenPlayer *e);

extern s16 D_005E8118[], D_005E8128[];
extern NetListLine *D_005DC728[];
extern f32 kTwoPi;           /* match: the float literal in small data, kept as data */
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
int sprintf(char *, const char *, ...);
f32 flSin(f32);

extern u8 D_005FE640[];

extern u8 tmp_friend_data[];
s32 count_nonempty_names(u8 *, s32);
void FriendRows_Build(u8 *owner, s32 kind);

extern WidgetDef *D_0024AB00[2];

s16 D_005E8118[7] = {
    120, 152, 184, 216, 248, 280, 312,
};

s16 D_005E8128[7] = {
    124, 156, 188, 220, 252, 284, 316,
};

s16 D_005E8138[7] = {
    120, 152, 184, 216, 248, 280, 312,
};

NetMenuPos D_005EBAC0[8] = {
    { 0, 0 },
    { 40, 120 },
    { 40, 152 },
    { 40, 184 },
    { 40, 216 },
    { 40, 248 },
    { 40, 280 },
    { 40, 312 },
};

char f2_D_005F8C90[16] = "%D";

/* Leaves the screen: writes the changed flags back into the player list, by the player id.
   File 2 only. */
void PlayerList_Leave(NetF2Work *w) {
    s32 i;
    s32 j;
    F2SeenPlayer *f;
    F2SeenPlayer *e;
#if defined(NETFRONT_REGIONAL)
    char *id;
#endif
    u32 *flag;

    w->unk1 = 0;
    w->step = 0;
    w->step2 = 0;
    w->step3 = 0;
    w->step4 = 0;
    for (i = 0; i < 100; i++) {
        e = &D_00695410[i];
        if (*(flag = &e->flag) & 0x80) {
#if defined(NETFRONT_REGIONAL)
            id = e->id;
#endif
            f = D_005FE6C0;
            for (j = 0; j < 100; j++, f++) {
                /* the id follows the name on the US and PAL discs */
                if (strncmp(SEEN_ID(f), F2_WEST(e->name, id), NETF2_ID_LEN) == 0) {
                    f->flag = *flag & 0x7F;
                }
            }
        }
    }
}

/* Builds the shown player list: adds the players the player flagged, then the others that have been seen.
   PlayerList_AddShown moves a new entry one place up when it was seen before the one above it, so an unflagged player
   can end up above a flagged one.
   File 2 only. */
void func_005A42B0(F2PlayerView *d) {
    s32 i;

    d->count = 0;
    memset(D_00695410, 0, sizeof(D_00695410));
    d->shown = 0;
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag != 0) {
            PlayerList_AddShown(d, &D_005FE6C0[i]);
        }
    }
    for (i = 0; i < 100; i++) {
        if (D_005FE6C0[i].flag == 0 && D_005FE6C0[i].key != 0) {
            PlayerList_AddShown(d, &D_005FE6C0[i]);
        }
    }
    d->state++;
    PlayerList_Build(d);
}

/* Steps the player list screen: up and down move the cursor, left or right flags or unflags the chosen player, and
   cancel leaves the screen (returns 1).
   File 2 only. */
s32 func_005A43A0(F2PlayerView *d) {
    s32 n;

    Menu_MoveListCursor(&d->top, &d->sel, d->count, 7, 2);
    if (input_pressed(0x40004) != 0 || input_pressed(0x80008) != 0) {
        n = d->sel + d->top;
        if (D_00695410[n].name[0] != 0) {
            D_00695434[n].flag ^= 1;
            /* match: the sum sits in n for the name test and the first update, and the second update adds the
               offsets again; one n for all three, or the sum written out each time, gives other code */
            D_00695434[d->sel + d->top].flag |= 0x80;
            request_bank12_sound_by_event(0);
        }
    }
    if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        return 1;
    }
    return 0;
}

/* Adds a player to the end of the shown player list, then moves it before the player above it when that one was seen
   later. */
/* @bug: the loop never moves its pointers on, so e goes up by one place at most and the list is not fully sorted.
   File 2 only. */
void PlayerList_AddShown(F2PlayerView *d, F2SeenPlayer *e) {
    F2SeenPlayer tmp;
    s32 i;
    s32 n;
    u32 *kp;
    F2SeenPlayer *prev;
    F2SeenPlayer *cur;

    if (d->count < 100) {
        memcpy(&D_00695410[d->count], e, sizeof(F2SeenPlayer));
        d->count++;
        d->shown++;
        i = d->shown - 2;
        if (i >= 0) {
            n = d->shown - 1;
            cur = &D_00695410[n];
            prev = &D_00695410[n - 1];
            /* match: the key of the entry before cur is read through a pointer made from cur. */
            kp = (u32 *)((u8 *)cur - 8);
            do {
                if (!(e->key < *kp)) {
                    break;
                }
                memcpy(&tmp, prev, sizeof(F2SeenPlayer));
                memcpy(prev, e, sizeof(F2SeenPlayer));
                memcpy(cur, &tmp, sizeof(F2SeenPlayer));
            } while (--i >= 0);
        }
    }
}

NetWidget *allocate_first_free_overlay_callback(void);
void clear_overlay_callback_pool(void);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);
extern s16 D_005E8138[];
extern NetListLine *D_005DC724[];

/* Widget task of the players page: two widgets at the cursor line's height, shown when a player is listed; the first
   also draws the page's captions, the second scrolls its picture.
   File 2 only. */
void PlayerList_DrawCaptions(NetWidget *w) {
    F2PlayerView *d = w->unk10;

    switch (w->step) {
    case 0:
        w->step++;
        if (d->shown != 0) {
            w->drawn = 1;
        } else {
            w->drawn = 0;
        }
        if (w->channel != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF804000;
            w->fadeSpeed = 1;
        }
    case 1:
        w->x = 0x28;
        w->y = D_005E8138[d->sel];
        if (w->channel == 0) {
            NetListLine *l = D_005DC724[0];

            ui_draw_set_size(l->size);
            ui_draw_set_color((s8)l->unk2);
            for (;;) {
                ui_draw_set_size(l->size);
                ui_draw_set_color((s8)l->unk2);
                draw_lobby_text(l->x, l->y, l->align, l->text);
                if ((s8)l->unk0 != 0) {
                    break;
                }
                l++;
            }
        } else {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    }
}

/* Widget task of a row on the players page: shows the row's mark from the first call on.
   File 2 only. */
void PlayerList_ShowRowMark(NetWidget *w) {
    s8 k = w->step;

    switch (k) {
    case 0:
        w->step = k + 1;
    case 1:
        w->drawn = 1;
        break;
    case 2:
        break;
    }
}

void PlayerList_DrawLine(NetWidget *);

/* Builds the players page's widgets: its frame, a line and a mark for each of up to 7 players, the two widgets at the
   cursor line's height and, with players shown, the menu.
   File 2 only. */
void PlayerList_Build(F2PlayerView *d) {
    NetWidget *w;
    s32 i;
    s32 n;

    clear_overlay_callback_pool();
    if ((w = allocate_first_free_overlay_callback()) != NULL) {
        w->inUse = 1;
        w->drawn = 1;
        w->pic = 0x13A;
        w->unk30 = 1;
        w->channel = 0;
        if ((w = allocate_first_free_overlay_callback()) != NULL) {
            w->inUse = 1;
            w->drawn = 1;
            w->pic = 0x13B;
            w->unk34 = -0x1A;
            n = d->shown;
            if (n > 7) {
                n = 7;
            }
            for (i = 0; i < n; i++) {
                if ((w = allocate_first_free_overlay_callback()) == NULL) {
                    return;
                }
                w->inUse = 1;
                w->drawn = 1;
                w->pic = 0x6C;
                w->unk30 = 1;
                w->x = 0x28;
                w->y = D_005E8118[i];
                w->task = PlayerList_ShowRowMark;
                w->unk3 = i;
                w->unk10 = d;
                if ((w = allocate_first_free_overlay_callback()) == NULL) {
                    return;
                }
                w->inUse = 1;
                w->unk30 = 1;
                w->task = PlayerList_DrawLine;
                w->unk3 = i;
                w->unk10 = d;
            }
            if ((w = allocate_first_free_overlay_callback()) != NULL) {
                w->inUse = 1;
                w->drawn = 0;
                w->pic = 0x6D;
                w->unk30 = 1;
                w->channel = 0;
                w->task = PlayerList_DrawCaptions;
                w->unk10 = d;
                if ((w = allocate_first_free_overlay_callback()) != NULL) {
                    w->inUse = 1;
                    w->drawn = 0;
                    w->pic = 0x6E;
                    w->unk30 = 1;
                    w->channel = 1;
                    w->task = PlayerList_DrawCaptions;
                    w->unk10 = d;
                    if (d->shown != 0) {
                        spawn_menu_widgets_from_table(0x22, 0, (s8 *)d, 2);
                    }
                    spawn_room_header_widget(0x24);
                    enable_special_black_overlay_pass();
                }
            }
        }
    }
}

/* Widget task: a blinking mark beside the list's chosen line.
   File 2 only. */
void PlayerList_DrawCursorMark(NetWidget *w) {
    F2PlayerView *d = w->unk10;
    f32 a;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
    case 1:
        w->y = D_005E8128[d->sel];
        w->fadeSpeed = (u16)w->fadeSpeed + 0x400;
        w->fadeSpeed = (u16)w->fadeSpeed & 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        a = 255.0f * flSin(kTwoPi * (f32)(s32)(u16)w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)a << 24;
        break;
    }
}

/* Widget task: one line of the shown player list: its number, player id, name and flag caption. */
/* @bug: with nothing shown, the line's x position takes an unset value.
   File 2 only. */
void PlayerList_DrawLine(NetWidget *w) {
    char buf[0x40];
    F2PlayerView *d;
    s16 x;
    s16 n;
    s16 len;

    w->unk30 = 0;
    d = w->unk10;
    n = d->top + w->unk3;
    w->x = 0x28;
    w->y = D_005E8118[w->unk3];
    w->drawn = 0;
    if (d->shown != 0) {
        NetListLine *l;

        ui_draw_set_size(0x12);
        ui_draw_set_color(0);
        sprintf(buf, f2_D_005F8C90, n + 1);
        draw_lobby_text(w->x + F2_WEST(0x26, 0x21), w->y + 7, 0, buf);
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL discs show one text only */
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_00695410[n].id, 0x10);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
#else
        ui_draw_set_size(0x12);
        ui_draw_set_color(0x10);
        memset(buf, 0, 0x40);
        memcpy(buf, D_00695410[n].name, 8);
        draw_lobby_text(w->x + 0x70, w->y + 7, 0, buf);
        ui_draw_set_color(0x11);
        memset(buf, 0, 0x40);
        memcpy(buf, D_00695410[n].name + 0xC, 0x10);
        draw_lobby_text(w->x + 0xD8, w->y + 7, 0, buf);
#endif
        len = (s16)strlen(buf); /* match: the length is its own local */
        x = w->x + 0xDE + len * 9;
        if (d->sel == w->unk3) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        l = D_005DC728[0]; /* match: the flag's offset is added in a second step */
        l = l + (D_00695434[n].flag & 1);
        ui_draw_set_size(l->size);
        draw_lobby_text(l->x, w->y + 7, l->align, l->text);
    }
    w->x = x;
    w->y += 8;
}

extern char D_0062FC0C[];
extern u32 D_0062E210[];

/* File 2 only. */
static inline void SeenName(F2SeenPlayer *e, char *id, char *name) {
#if defined(NETFRONT_REGIONAL)
    memset(e->name, 0, 0x14);
    memset(e->id, 0, 0x14);
    memcpy(e->name, id, 0x10);
    memcpy(e->id, name, 0x10);
#else
    memset(e->name, 0, 0xC);
    memset(e->name + 0xC, 0, 0x14);
    memcpy(e->name, id, 8);
    memcpy(e->name + 0xC, name, 0x10);
#endif
}

/* Records that a player was seen now: a player already in the player list gets the new time, and the return says
   whether that player is flagged. A new player takes a free entry, or else replaces the unflagged player seen most
   recently. The player's own id, or a call with skip set, changes nothing and returns 0.
   File 2 only. */
/* match: only -O4 allocates the second loop's offset and entry registers as the original does. */
#pragma push
#pragma optimization_level 4
s32 PlayerList_MarkSeen(char *id, char *name, s32 skip) {
    s32 i;
    s32 pick;
    u32 latest;
    F2SeenPlayer *e;

    /* the US and PAL discs key the list by the second text, kept at 0x14 */
    if (strncmp(D_0062FC0C, F2_WEST(id, name), NETF2_ID_LEN) == 0) {
        return 0;
    }
    if (skip != 0) {
        return 0;
    }
    for (i = 0, e = D_005FE6C0; i < 100; i++, e++) {
        if (strncmp(SEEN_ID(e), F2_WEST(id, name), NETF2_ID_LEN) == 0) {
            e->key = D_0062E210[0];
            return e->flag != 0;
        }
    }
    for (latest = 0, pick = 0, i = 0; i < 100; i++) {
        e = &D_005FE6C0[i];
        if (e->key == 0) {
            SeenName(&D_005FE6C0[i], id, name);
            D_005FE6C0[i].key = D_0062E210[0];
            D_005FE6C0[i].flag = 0;
            return 0;
        }
        if (e->flag == 0 && latest < e->key) {
            latest = e->key;
            pick = i + 1;
        }
    }
    if (pick != 0) {
        e = &D_005FE6C0[pick - 1];
        SeenName(&D_005FE6C0[pick - 1], id, name);
        D_005FE6C0[pick - 1].key = D_0062E210[0];
        D_005FE6C0[pick - 1].flag = 0;
    }
    return 0;
}
#pragma pop

/* Puts the player list screen back to its first step and clears its state.
   File 2 only. */
void PlayerList_Reset(NetF2Work *work) {
    work->unk1 = 0xA;
    memset(D_005FE640, 0, 0x18);
}

/* Runs one frame of the player list screen: the step it is on.
   File 2 only. */
s32 PlayerList_UiDispatch(void) {
    u8 *step = D_005FE640;

    switch (D_005FE640[0]) {
    case 0:
        func_005A42B0((F2PlayerView *)step);
        break;
    case 1:
        return func_005A43A0((F2PlayerView *)step);
    }
    return 0;
}

/* Makes the friends page the plaza screen's page.
   File 2 only. */
void FriendPage_Open(NetF2Work *work) {
    work->unk1 = 9;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Builds the friend list page's rows.
   File 2 only. */
s32 FriendPage_BuildRows(NetF2Work *w, NetF2Dialog *d) {
    d->state++;
    d->step = 0;
    d->count = count_nonempty_names(tmp_friend_data, 0x32);
    clear_overlay_callback_pool();
    FriendRows_Build((u8 *)d, 0);
    spawn_menu_widgets_from_table(0x23, 0, d, d->count);
    FriendCheck_Reset();
    return -1;
}

/* Builds the widgets of a friend list or recipient list, under header 0 or 1.
   File 2 only. */
void FriendRows_Build(u8 *owner, s32 kind) {
    WidgetDef *d;
    NetWidget *o;

    for (d = D_0024AB00[kind]; d->kind >= 0; d++) {
        o = allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = d->kind;
        o->task = d->fn;
        o->unk3 = d->chan;
        o->unk10 = owner;
        o->x = D_005EBAC0[d->pos].x;
        o->y = D_005EBAC0[d->pos].y;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x23);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}
