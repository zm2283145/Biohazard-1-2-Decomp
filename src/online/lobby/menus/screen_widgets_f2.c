/* FILE 2 ONLY | online > lobby > menus > screen_widgets_f2.c */
/* NETWK.BIN, File 2: widgets of the lobby screens: message boxes, the yes/no cursor, the clock, text lines, list
   widgets and the tables they are built from. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"

void ListWidget_Setup(s32 unused, NetWidget *w);
void Screen_BuildWidgets(void *unused, s32 kind);
extern s32 D_005EC1E8[];
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
s32 ui_draw_set_color(s32);
s32 ui_draw_set_size(s32);
typedef struct { u8 unk0[0x430]; s8 step; s8 timer; } TwinMsgBox;
extern char **D_005DCDE4[];
void create_modal_for_tagged_text();
void create_predefined_modal_text_callback();
s32 input_pressed(s32);
extern u8 f2_D_006354A0[];
s32 PlazaTable_IsChanged(void);
extern s32 D_005DE070[][2], D_005DE090[][2];
extern s8 f2_D_0062E230[];
s32 Widget_ChannelMatches(NetWidget *);
void release_overlay_callback_record(NetWidget *);
void clock_widget_cb(void);
extern u32 D_0062E210[];
void frames_to_clock_time(u32 frames, u32 *hours, u32 *minutes, u32 *seconds);
int sprintf(char *, const char *, ...);
extern s8 D_24AA2C;
extern s8 D_24AA30;
extern WidgetDef *D_005E8B98[];
extern NetMenuPos D_005E8BA8[];
NetWidget *alloc_menu_widget_obj(WidgetDef *);
extern s32 f2_D_005F94A8[];
extern u8 *D_005DC3AC[];
void draw_text_items();
void func_005CDE80(NetWidget *o);

extern u8 D_0062E66E[], D_0062E66F[];
NetWidget *allocate_first_free_overlay_callback(void);
extern s8 gModalCloseId[];
void func_005511B0();

s32 D_005DE070[4][2] = {
    { 166, 346 }, { 166, 346 }, { 200, 200 }, { 0, 0 },
};

s32 D_005DE090[4][2] = {
    { 274, 274 }, { 300, 300 }, { 234, 278 }, { 0, 0 },
};

u8 f2_D_005F1370[16] = {
    37, 48, 50, 100, 58, 37, 48, 50, 100, 58, 37, 48,
    50, 100, 0, 0,
};

extern u32 D_005E8A90[];
void func_005B8390();
void func_005B8CF0();
void func_005B8E60();

u32 D_005E8A90[76] = {
    0x00800095U, 0x00000000U, (u32)func_005B8390, 0x00800095U, 0x00000100U, (u32)func_005B8390, 0x00800095U,
    0x00000200U, (u32)func_005B8390, 0x00810095U, 0x00000000U, (u32)func_005B8390, 0x00810095U, 0x00000100U,
    (u32)func_005B8390, 0x00810095U, 0x00000200U, (u32)func_005B8390, 0x00820095U, 0x00000000U,
    (u32)func_005B8390, 0x00820095U, 0x00000100U, (u32)func_005B8390, 0x00820095U, 0x00000200U,
    (u32)func_005B8390, 0x00830095U, 0x00000000U, (u32)func_005B8390, 0x00830095U, 0x00000100U,
    (u32)func_005B8390, 0x00830095U, 0x00000200U, (u32)func_005B8390, 0x00840095U, 0x00000000U,
    (u32)func_005B8390, 0x00840095U, 0x00000100U, (u32)func_005B8390, 0x00840095U, 0x00000200U,
    (u32)func_005B8390, 0x00850095U, 0x00000000U, (u32)func_005B8390, 0x00850095U, 0x00000100U,
    (u32)func_005B8390, 0x00850095U, 0x00000200U, (u32)func_005B8390, 0x00000099U, 0x00000000U, 0x00000000U,
    0x0000009AU, 0x00000000U, (u32)func_005B8CF0, 0x0000013CU, 0x00000000U, (u32)func_005B8E60, 0x0000FFFFU,
    0x00000000U, 0x00000000U, (u32)D_005E8A90, (u32)D_005E8A90, (u32)D_005E8A90, 0x00000000U, 0x00000000U,
    0x00180020U, 0x00200130U, 0x00000000U, 0x00000000U, 0x00000000U,
};

extern u32 D_005DC350[];
extern u8 D_005DC388[];
extern u8 D_005EF8C8[];
extern u8 D_005EF8D0[];
extern u8 D_005EF8F0[];
extern u8 D_005EF918[];
extern u8 D_005F12C8[];
extern u8 D_005F12D0[];
extern u8 D_005F12E8[];
extern u8 D_005F1310[];
extern u8 D_00640194[];
extern u8 D_00640220[];
extern u8 f2_D_005DC378[];
extern u8 f2_D_00640035[];
extern u8 f2_D_00640070[];
extern u8 f2_D_006400D8[];

u32 D_005DC2B0[16] = {
    0x00001000U, 0x00440030U, (u32)D_005F12C8, 0x00001000U, 0x004400F8U, (u32)D_005F12D0, 0x00001001U,
    0x006C0030U, (u32)D_005EF8C8, 0x00001402U, 0x00460064U, (u32)D_005EF8D0, 0x00001402U, 0x00880046U,
    (u32)D_005EF8D0, 0x00000000U,
};

u32 D_005F1418[2] = {
    0x00006C90U, 0x00000000U,
};

char f2_D_005EF8E0[16] = "\203v\203\214\203C\211\361\220\224";

u32 D_005DC2F0[24] = {
    0x00151000U, (u32)f2_D_00640035, (u32)D_005F12E8, 0x00151000U, (u32)f2_D_00640070, (u32)D_005F12C8,
    0x00151000U, (u32)f2_D_006400D8, (u32)D_005F12D0, 0x00151000U, (u32)D_00640194, (u32)f2_D_005EF8E0,
    0x00151001U, (u32)D_00640220, (u32)D_005EF8F0, 0x00001002U, 0x004001C8U, (u32)D_005F1310, 0x00001002U,
    0x004001C8U, (u32)D_005F1418, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_005EF910[16] =
    "NO.\0\0\0\0\0"
    "ID.";

char f2_D_005EF920[16] = "\214\237\215\365\214\213\211\312";

u32 D_005DC350[28] = {
    0x00001000U, 0x00440035U, (u32)D_005EF910, 0x00001000U, 0x00440098U, (u32)D_005EF918, 0x00001001U,
    0x00440100U, (u32)D_005F12D0, 0x00000000U, 0x00001001U, 0x00AC003CU, (u32)D_005EF8C8, 0x00000000U,
    0x00001001U, 0x00AC0038U, (u32)f2_D_005EF920, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_005DC2B0,
    (u32)D_005DC2F0, (u32)D_005DC350, (u32)f2_D_005DC378, (u32)D_005DC388, 0x00000000U, 0x00000000U,
    0x00000000U,
};

/* Widget callback: the plaza list's title, "AREA select" (Japanese on screen).
   File 2 only. */
void TextLine_Draw(NetWidget *widget) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x1C);
#ifdef VERSION_F2_PAL
    draw_lobby_text(0x30, 0x14, 0, PalLobby_GetText8(0x15));
#else
    draw_lobby_text(0x30, 0x14, 0, D_005EC1E8);
#endif
    widget->flags |= 0x80;
    widget->colour = 0xFF000000;
}

/* Shows the server's message, or a fixed one when there is none, until a button closes it.
   File 2 only. */
void ServerMessageBox_Run(u8 *w) {
    TwinMsgBox *m = (TwinMsgBox *)w;

    switch (m->step) {
    case 0:
        m->step++;
        m->timer = 0x10;
        if ((s8)w[F2_WEST(0x66B0, 0x5194)] != 0) {
            create_modal_for_tagged_text(F2_REG(0x14, 0x14, 0x8014), w + F2_WEST(0x66B0, 0x5194));
        } else if ((s8)w[F2_WEST(0x4E3C, 0x4096)] != 0) {
            create_modal_for_tagged_text(F2_REG(0x14, 0x14, 0x8014), w + F2_WEST(0x4E3C, 0x4096));
        } else {
            create_predefined_modal_text_callback(-0x70);
        }
        break;
    case 1:
        m->timer--;
        if (m->timer < 0) {
            m->step++;
        }
        break;
    case 2:
        if (input_pressed(0x8000 | PAD_BACK) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
#ifdef VERSION_F2_PAL
        {
            s32 len = measure_text_width(PalLobby_GetText8(0x21));

            draw_lobby_text(0x140 - len * 10 / 2, 0x177, 2, PalLobby_GetText8(0x21));
        }
#else
        draw_lobby_text(F2_WEST(0xDC, 0xE1), 0x160, 2, *D_005DCDE4[0]);
#endif
        break;
    case 3:
        m->timer--;
        if (m->timer < 0) {
            clear_task_busy_flag(w);
        }
        break;
    }
}

/* Takes the server's answer: when the plaza settings changed, raises a flag and fetches the server's message.
   File 2 only. */
void PlazaSettings_TakeChanged(NetResult res) {
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs do not compare the tables first */
    memset(f2_D_006354A0, 0, 0xC);
    f2_D_006354A0[0] = 1;
    cnLBS_Get_ServerMessage(gNetFrontServerMessage);
#else
    if (PlazaTable_IsChanged() != 0) {
        memset(f2_D_006354A0, 0, 0xC);
        f2_D_006354A0[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
#endif
}

/* Widget callback: the cursor of a yes/no box, beside the answer chosen.
   File 2 only. */
void draw_yes_no_cursor(NetWidget *w) {
    s8 *page = w->unk10;

    if (Widget_ChannelMatches(w) != 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        if ((u8)w->unk38 != 0) {
            w->flags |= 0x400;
            w->colour = 0xFF00FF00;
            w->fadeSpeed = 1;
        }
    case 1:
        w->step++;
        w->drawn = 1;
    case 2:
        w->x = D_005DE070[w->unk3][page[0]];
        w->y = D_005DE090[w->unk3][page[0]];
        if ((u8)w->unk38 != 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        if (f2_D_0062E230[0] != 0) {
            release_overlay_callback_record(w);
        }
        break;
    }
}

/* Starts the clock widget.
   File 2 only. */
void spawn_clock_widget(void) {
    NetWidget *widget;

    widget = allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->inUse = 1;
        widget->task = clock_widget_cb;
    }
}

/* clock_widget_cb: clock widget callback.
   Draws the time at the bottom of the screen.
   File 2 only. */
void clock_widget_cb(void) {
    s32 h, m, s;
    char text[0x80];

    frames_to_clock_time(D_0062E210[0], (u32 *)&h, (u32 *)&m, (u32 *)&s);
    ui_draw_set_size(0x10);
    ui_draw_set_color(0);
    sprintf(text, (char *)f2_D_005F1370, h, m, s);
    draw_lobby_text(0x30, 0x194, 2, text);
}

/* Sets a list widget up for its kind of list: which rows it shows and how far it can scroll.
   File 2 only. */
void ListWidget_Setup(s32 unused, NetWidget *w) {
    w->unk5[2] = 0;
    w->unk8 = 6;
    /* match: the two tables sit in the small data, which a scalar declaration reaches by the global pointer; an
       array of unknown size does not. */
    w->unk9 = *(&D_24AA30 + w->step);
    w->unkA = *(&D_24AA2C + w->step);
    w->unk16 = (w->unk9 - (s8)w->unkA) - 1;
    w->unk14 = 0;
}

/* Makes a screen's widgets from its list, with its heading.
   File 2 only. */
void Screen_BuildWidgets(void *unused, s32 kind) {
    WidgetDef *entry;
    NetWidget *w;
    s32 place;

    clear_overlay_callback_pool();
    for (entry = D_005E8B98[kind]; entry->kind >= 0; entry++) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w->channel = kind;
        place = entry->pos;
        if ((place & 0x80) == 0) {
            w->x = D_005E8BA8[place].x;
            w->y = D_005E8BA8[entry->pos].y;
        } else {
            w->unk38 = place & 0x7F;
        }
    }
    spawn_room_header_widget(kind + 0x16);
    enable_special_black_overlay_pass();
}

/* Widget callback: the "NO RECORD" line above the widget.
   File 2 only. */
void Widget_DrawTitle(s32 unused, NetWidget *w) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    draw_lobby_text(w->x, (s16)(w->y - 0x18), 0, f2_D_005F94A8);
}

/* Moves the widget up a little from where it would be drawn.
   File 2 only. */
void Widget_SetOffset(NetWidget *widget) {
    widget->unk30 = 0;
    widget->unk34 = -0x1A;
}

/* Draws the picture of the widget's number.
   File 2 only. */
void Widget_DrawDisplayList(NetWidget *w) {
#ifdef VERSION_F2_PAL
    draw_text_items(PalLobby_GetText3(w->unk3 + 3));
#else
    draw_text_items(D_005DC3AC[w->unk3]);
#endif
}

/* Starts a widget that draws a picture for the target on the given channel.
   File 2 only. */
void ui_alloc_render_record(s32 target, s8 channel) {
    NetWidget *widget;

    widget = allocate_first_free_overlay_callback();
    if (widget != NULL) {
        widget->inUse = 1;
        widget->drawn = 0;
        widget->unk3 = channel;
        widget->task = func_005CDE80;
        widget->unk10 = (void *)target;
    }
}

/* Resets the widget's animation: how fast it moves back, its colour and its visibility.
   File 2 only. */
void ui_task_anim_reset(NetWidget *widget) {
    widget->fadeSpeed = 0;
    widget->colour = -1;
    widget->flags |= 0x80;
    widget->unk9 = 0;
}

/* Makes the two cursor widgets of a yes/no box; owner 2 uses the other pair of pictures.
   File 2 only. */
void create_two_modal_choice_cursor_callbacks(s32 owner, s32 kind, s32 obj) {
    NetWidget *w;
    u32 ownerSide; /* match: the sign-extended owner lives in its own local, declared between w and k */
    u8 k;

    D_0062E66F[0] = 0;
    w = allocate_first_free_overlay_callback();
    if (w != NULL) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        ownerSide = (s8)owner;
        if ((s8)owner == 2) {
            w->pic = 0x7F;
        } else {
            w->pic = 0x7B;
        }
        k = kind;
        w->channel = kind;
        w->unk3 = owner;
        w->unk10 = (void *)obj;
        w->task = draw_yes_no_cursor;
        w = allocate_first_free_overlay_callback();
        if (w != NULL) {
            w->inUse = 1;
            w->unk30 = 0;
            w->unk34 = -0x1A;
            if (ownerSide == 2) {
                w->pic = 0x80;
            } else {
                w->pic = 0x7C;
            }
            w->channel = k;
            w->unk3 = owner;
            w->unk38 = 1;
            w->unk10 = (void *)obj;
            w->task = draw_yes_no_cursor;
        }
    }
}

/* Makes a message box widget with its yes/no cursor; ids 0x86, 0x88 and 0xAF use other pictures or cursors.
   File 2 only. */
void spawn_message_widget_with_data(s32 id, s32 arg, void *data) {
    NetWidget *w;
    u8 k;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    w = allocate_first_free_overlay_callback();
    if (w != NULL) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        w->channel = id;
        w->task = func_005511B0;
        k = (s8)id;
        if (k == 0x86 || k == 0x88) {
            w->pic = 0x8E;
        } else {
            w->pic = 0x8D;
        }
        w->unk10 = data;
        if (k == 0x86 || k == 0x88) {
            create_two_modal_choice_cursor_callbacks(1, id, arg);
        } else if (k == 0xAF) {
            create_two_modal_choice_cursor_callbacks(2, id, arg);
        } else {
            create_two_modal_choice_cursor_callbacks(0, id, arg);
        }
    }
}

/* Splits a play time in frames, at 30 a second, into hours (99 at most), minutes and seconds.
   File 2 only. */
void frames_to_clock_time(u32 frames, u32 *hours, u32 *minutes, u32 *seconds) {
#ifdef VERSION_F2_PAL
    u32 fps;
    u32 h;
    u32 s;
    u32 m;
#else
    u32 h;
    u32 m;
    u32 s;
#endif

    if (frames >= 0xA4CB62) {
        m = 0x3B;
        h = 0x63;
        s = m;
    } else {
#ifdef VERSION_F2_PAL
        fps = 30;
        if (gPalVideoMode == 1) {
            fps = 25;
        }
        m = frames;
        h = frames / (fps * 3600);
        m -= h * (fps * 3600);
        if (h > 99) {
            h = 99;
        }
        m /= fps * 60;
        s = frames / fps % 60;
#else
        m = frames;
        h = frames / 108000;
        m -= h * 108000;
        if (h > 99) {
            h = 99;
        }
        m /= 1800;
        s = frames / 30 % 60;
#endif
    }
    *hours = h;
    *minutes = m;
    *seconds = s;
}
