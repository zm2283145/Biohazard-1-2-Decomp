/* FILE 2 ONLY | menus > inventory map and files > file_screen_pages_f2.c */
/* The file pages (File 2): draw_file_reader_page, draw_special_item_list_page and the virus percentage. */
#include "common.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "object.h"
#include "uiscreen.h"
#include "options.h"
#include "enemy.h"

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

typedef struct {
    u8 pad0[0x3074];
    s8 unk3074;
    s8 unk3075;
    u8 row;             /* 0x3076: the selected row of the visible window */
    u8 pad3077[3];
    s16 count;          /* 0x307A: the number of entries */
    s16 scroll;         /* 0x307C: the first entry of the visible window */
    u8 page_count;      /* 0x307E: the pages of the open file */
    u8 page;            /* 0x307F: the page being read */
    u8 title[0x3100 - 0x3080]; /* 0x3080: the open file's title */
    s32 *pages;         /* 0x3100: start offsets of the file's pages in the text bank */
    u8 *bank_end;       /* 0x3104: end of the text bank */
    u8 unk3108;
} ListView;

extern UiSprite D_006FEAD0[];
extern s32 D_0076A6B8[];
extern DrawObjFull gPlayers[];
extern UiSprite D_0073FF8C[];
extern UiSprite D_0073FBFC[];
extern s16 D_24A212;
extern s16 D_24A214;
extern u16 D_00491166[];
extern u8 D_00720BE0[];
extern u8 *D_0023BFB4;
extern u8 D_00491364[];
extern u8 gGamePlayerNo[];
extern u8 D_00723F95[];
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x14]; s32 v[1]; } f_D_00723EB4;
    struct { u8 _pad[0x18]; s32 v[1]; } f_D_00723EB8;
    struct { u8 _pad[0x1C]; s32 v[1]; } f_D_00723EBC;
    struct { u8 _pad[0x20]; s32 v[1]; } f_D_00723EC0;
} D_00723EA0;
#undef D_00723EB4
#define D_00723EB4 (D_00723EA0.f_D_00723EB4.v)
#undef D_00723EB8
#define D_00723EB8 (D_00723EA0.f_D_00723EB8.v)
#undef D_00723EBC
#define D_00723EBC (D_00723EA0.f_D_00723EBC.v)
#undef D_00723EC0
#define D_00723EC0 (D_00723EA0.f_D_00723EC0.v)
extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x1C0]; u8 v[1]; } f_D_00755258;
} D_00755098;
#undef D_00755258
#define D_00755258 (D_00755098.f_D_00755258.v)
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void set_font_square_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void append_file_icon_sprite(s32 n);
void enqueue_file_icon_packet(void);
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
void draw_text_at_cursor(char *s);
s32 disabled_feature_query_zero(s32 id);
s32 FlagBank_Test(u32 n);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
void queue_menu_background(s32 n);
s32 rescache_lookup_current(s32 id);
f32 Player_GetVirusPercent(void);
s32 fptodp(f32 v);
s32 sprintf(void *buf, void *fmt, ...);
s32 strlen(void *s);
void draw_menu_border(void);
u8 *copy_file_title_text(s32 id);
u8 *copy_file_description_text(s32 id);
void func_006C5F60(void);

UiSprite D_0073FE70[12] = {
    { 126, 0, 0, 120, 80, 24, 24 },
    { 126, 0, 1, 496, 80, 24, 24 },
    { 127, 0, 0, 120, 296, 24, 24 },
    { 127, 0, 1, 496, 296, 24, 24 },
    { 128, 0, 0, 144, 83, 352, 234 },
    { 128, 0, 0, 125, 104, 19, 192 },
    { 128, 0, 0, 496, 104, 19, 192 },
    { 121, 0, 0, 120, 80, 24, 24 },
    { 121, 0, 1, 496, 80, 24, 24 },
    { 122, 0, 0, 120, 296, 24, 24 },
    { 122, 0, 1, 496, 296, 24, 24 },
    { 124, 0, 0, 144, 80, 352, 8 },
};

u32 D_0073FF00[24] = {
    0x0000007BU, 0x00680078U, 0x00400008U, 0x0000007BU, 0x00A80078U, 0x00400008U, 0x0000007BU, 0x00E80078U,
    0x00400008U, 0x0100007BU, 0x00680200U, 0x00400008U, 0x0100007BU, 0x00A80200U, 0x00400008U, 0x0100007BU,
    0x00E80200U, 0x00400008U, 0x0000007DU, 0x01380090U, 0x00080160U, 0x0000FFFFU, 0x00000000U, 0x00000000U,
};

u32 D_0073FF60[4] = {
    0x023101FFU, 0x0051001FU, 0x00C90097U, 0x0141010FU,
};

s16 D_0073FF70[8] = {
    128, 152, 176, 200, 224, 248, 0, 0,
};

UiSprite D_0073FF80[5] = {
    { 52, 0, 0, 144, 96, 16, 16 },
    { 53, 0, 0, 144, 288, 16, 16 },
    { 54, 0, 0, 96, 184, 16, 16 },
    { 54, 0, 1, 528, 184, 16, 16 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_0073FFC0[4] = {
    { 114, 0, 0, 132, 124, 16, 32 },
    { 115, 0, 0, 148, 124, 344, 32 },
    { 116, 0, 0, 492, 124, 16, 32 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

s16 D_0073FFF0[8] = {
    124, 148, 172, 196, 220, 244, 0, 0,
};

/* Draws the file reader page: the frame, then the open file's icon and text (page 3), or else up to six file titles
   taken from the scenario's document pack (the text bank D_0023BFB4) with the selection bars on the chosen row and
   the scroll arrows.
   File 2 only. */
void draw_file_reader_page(void) {
    UiSprite s;
    u8 text[0x100];
    UiSprite *q;
    s16 *py;
    s32 j;
    s32 size;
    s32 shown;
    u8 *base;
    s32 *p;
    s16 *ys;
    s32 i;
    s32 count;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    i = count_sprites(q) - 1;
    draw_ui_sprites(q, i, -1);
    q += i;
    s = *q;
    s.x = D_24A214;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_0073FE70, count_sprites(D_0073FE70), -1);
    if (D_00720BE0[0] == 3) {
        append_file_icon_sprite(((ListView *)D_0023BFBC)->unk3108);
        enqueue_file_icon_packet();
        func_006C5F60();
        return;
    }
    if (D_0076A6B8[0] != 0) {
        p = (s32 *)D_0023BFB4;
        base = (u8 *)p;
        if (p != NULL) {
            set_font_square_size(0x14);
            count = p[0];
            ys = D_0073FF70;
            shown = 0;
            i = 0;
            py = &s.y;
            p++;
            for (; i < count; i++) {
                size = *p;
                if (disabled_feature_query_zero(0x5B) != 0 || FlagBank_Test(i) != 0) {
                    if (shown >= ((ListView *)D_0023BFBC)->scroll) {
                        if (shown > ((ListView *)D_0023BFBC)->scroll + 5) {
                            break;
                        }
                        decode_message_text_range(text, base, p[2], p[3]);
                        set_active_font_cursor_xy(0x90, *ys++);
                        draw_text_at_cursor((char *)text);
                        if (shown == ((ListView *)D_0023BFBC)->row + ((ListView *)D_0023BFBC)->scroll) {
                            for (j = 0; j < 3; j++) {
                                s = D_0073FFC0[j];
                                *py = D_0073FFF0[((ListView *)D_0023BFBC)->row];
                                draw_ui_sprites(&s, 1, -1);
                            }
                        }
                    }
                    shown++;
                }
                p = (s32 *)(base + size);
            }
            if (((ListView *)D_0023BFBC)->scroll != 0) {
                draw_ui_sprites(D_0073FF80, 1, -1);
            }
            if (shown < ((ListView *)D_0023BFBC)->count && shown != 0) {
                draw_ui_sprites(D_0073FF8C, 1, -1);
            }
        }
    }
}

/* Draws the item message background (unless D_00723F95 is set), then the local player's virus percentage as sprite
   digits, unless the player's flag 0x1000 is set or one of the four textures is missing.
   File 2 only. */
void Inventory_DrawVirusPercent(void) {
    UiSprite s;
    u8 text[0x20];
    s32 len;
    s32 i;
    s32 x;
    s32 dot;
    s16 *px;
    s16 *pw;
    s16 *ph;
    s16 *py;
    s32 d;
    s32 pad;
    s8 c;

    if (D_00491364[0] == 0 && !(gPlayers[gGamePlayerNo[0]].flags & 0x1000)) {
        flSetRenderState(0x6C, 1);
        if (D_00723F95[0] == 0) {
            queue_menu_background(1);
        }
        flSetRenderState(0x6C, 0);
        set_blend_mode(4, 5);
        D_00723EB4[0] = rescache_lookup_current(0x2600);
        D_00723EB8[0] = rescache_lookup_current(0x2601);
        D_00723EBC[0] = rescache_lookup_current(0x2602);
        D_00723EC0[0] = rescache_lookup_current(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        draw_ui_sprites(D_0073FBFC, 1, -1);
        sprintf(text, D_00755258, fptodp(Player_GetVirusPercent()));
        len = strlen(text);
        x = 0x214;
        pad = 6 - len;
        if (pad > 0) {
            x += pad * 0xE;
        }
        s.kind = 0;
        dot = 0;
        s.flip = 0;
        i = 0;
        px = &s.x;
        pw = &s.w;
        ph = &s.h;
        py = &s.y;
        for (; i < len; i++) {
            c = text[i];
            if (c == 0x2E) {
                d = 0xA;
                dot = 1;
            } else {
                d = c - 0x30;
            }
            s.id = d + 0x26;
            *px = x;
            if (dot == 0) {
                *pw = 0xE;
                *ph = 0x18;
                *py = 0x190;
            } else {
                *pw = 0xA;
                *ph = 0x10;
                *py = 0x198;
            }
            draw_ui_sprites(&s, 1, -1);
            if (dot == 0) {
                x += 0xE;
            } else {
                x += 0xA;
            }
        }
        s.id = 0x31;
        *px = x;
        draw_ui_sprites(&s, 1, -1);
        flSetRenderState(0x6C, 1);
    }
}

/* Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the
   list from the scroll position, with the selection bars and the scroll arrows. Unlike the reader page it takes the
   names and descriptions from the message table (copy_file_title_text, copy_file_description_text).
   File 2 only. */
void draw_special_item_list_page(void) {
    UiSprite s;
    UiSprite *q;
    s16 *py;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;

    set_font_square_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    count = count_sprites(q) - 1;
    draw_ui_sprites(q, count, -1);
    q += count;
    s = *q;
    s.x = D_24A212;
    draw_ui_sprites(&s, 1, -1);
    draw_ui_sprites(D_0073FE70, count_sprites(D_0073FE70), -1);
    if (D_00720BE0[0] == 3) {
        id = ((ListView *)D_0023BFBC)->row + ((ListView *)D_0023BFBC)->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = D_00491166[id];
        }
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x6C);
        draw_text_at_cursor((char *)copy_file_title_text(id));
        set_active_font_cursor_xy(0x8C, 0x94);
        draw_text_at_cursor((char *)copy_file_description_text(id));
    } else {
        if (((ListView *)D_0023BFBC)->count == 0) {
            return;
        }
        set_font_square_size(0x14);
        ys = D_0073FF70;
        k = 0;
        count = ((ListView *)D_0023BFBC)->count;
        i = ((ListView *)D_0023BFBC)->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)copy_file_title_text(i));
                } else {
                    /* match: the address is D_00491166[i]; by that name one instruction differs */
                    draw_text_at_cursor((char *)copy_file_title_text(*(u16 *)((u8 *)&D_0048AC10 + (i << 1) + 0x12F6)));
                }
                if (k == ((ListView *)D_0023BFBC)->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_0073FFC0[j];
                        *py = D_0073FFF0[((ListView *)D_0023BFBC)->row];
                        draw_ui_sprites(&s, 1, -1);
                    }
                }
            }
        }
        if (((ListView *)D_0023BFBC)->scroll != 0) {
            draw_ui_sprites(D_0073FF80, 1, -1);
        }
        if (k > 6) {
            draw_ui_sprites(D_0073FF8C, 1, -1);
        }
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}
