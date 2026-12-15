/* FILE 2 ONLY | menus > inventory map and files > files_and_map_22_f2.c */
/* GAME.BIN, File 2: the file reader, the virus percentage and the file list. */
#include "common.h"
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
extern DrawObjFull D_00476DD0[];
extern UiSprite D_0073FE70[];
extern UiSprite D_0073FF80[];
extern UiSprite D_0073FF8C[];
extern UiSprite D_0073FFC0[];
extern UiSprite D_0073FBFC[];
extern s16 D_0073FF70[];
extern s16 D_0073FFF0[];
extern s16 D_24A212;
extern s16 D_24A214;
extern u16 D_00491166[];
extern u8 D_00720BE0[];
extern u8 *D_0023BFB4;
extern u8 D_00491364[];
extern u8 D_0048BF7D[];
extern u8 D_00723F95[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern u8 D_00755258[];
s32 count_cbyte_ui_descriptors(UiSprite *s);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *s, s32 n, u32 color);
void set_font_line_and_advance_size(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void append_file_icon_sprite(s32 n);
void enqueue_file_icon_packet(void);
void func_006B6330(void *a, u8 *src, s32 from, s32 to);
void draw_text_at_cursor(char *s);
s32 disabled_feature_query_zero(s32 id);
s32 test_byte_bank_flag_unbounded(u32 n);
void flSetRenderState(s32 cmd, u32 arg);
void publish_combined_render_mode(s32 a, s32 b);
void tick_item_message_background_and_enqueue_selected_packet_candidate(s32 n);
s32 rescache_lookup_current(s32 id);
f32 Player_GetVirusPercent(void);
s32 fptodp(f32 v);
s32 sprintf(void *buf, void *fmt, ...);
s32 strlen(void *s);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
u8 *func_006BB160(s32 id);
u8 *func_006BB1B0(s32 id);
void func_006C5F60(void);

/* Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the
   text bank at D_0023BFB4 with the selection bars on the chosen row and the scroll arrows. */
void func_006B66F0(void) {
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

    set_font_line_and_advance_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    i = count_cbyte_ui_descriptors(q) - 1;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(q, i, -1);
    q += i;
    s = *q;
    s.x = D_24A214;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FE70, count_cbyte_ui_descriptors(D_0073FE70), -1);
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
            set_font_line_and_advance_size(0x14);
            count = p[0];
            ys = D_0073FF70;
            shown = 0;
            i = 0;
            py = &s.y;
            p++;
            for (; i < count; i++) {
                size = *p;
                if (disabled_feature_query_zero(0x5B) != 0 || test_byte_bank_flag_unbounded(i) != 0) {
                    if (shown >= ((ListView *)D_0023BFBC)->scroll) {
                        if (shown > ((ListView *)D_0023BFBC)->scroll + 5) {
                            break;
                        }
                        func_006B6330(text, base, p[2], p[3]);
                        set_active_font_cursor_xy(0x90, *ys++);
                        draw_text_at_cursor((char *)text);
                        if (shown == ((ListView *)D_0023BFBC)->row + ((ListView *)D_0023BFBC)->scroll) {
                            for (j = 0; j < 3; j++) {
                                s = D_0073FFC0[j];
                                *py = D_0073FFF0[((ListView *)D_0023BFBC)->row];
                                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
                            }
                        }
                    }
                    shown++;
                }
                p = (s32 *)(base + size);
            }
            if (((ListView *)D_0023BFBC)->scroll != 0) {
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FF80, 1, -1);
            }
            if (shown < ((ListView *)D_0023BFBC)->count && shown != 0) {
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FF8C, 1, -1);
            }
        }
    }
}

/* Draws the local player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or one of the four
   textures is missing. */
void func_006B7020(void) {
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

    if (D_00491364[0] == 0 && !(D_00476DD0[D_0048BF7D[0]].unkBA4 & 0x1000)) {
        flSetRenderState(0x6C, 1);
        if (D_00723F95[0] == 0) {
            tick_item_message_background_and_enqueue_selected_packet_candidate(1);
        }
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        D_00723EB4[0] = rescache_lookup_current(0x2600);
        D_00723EB8[0] = rescache_lookup_current(0x2601);
        D_00723EBC[0] = rescache_lookup_current(0x2602);
        D_00723EC0[0] = rescache_lookup_current(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FBFC, 1, -1);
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
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
            if (dot == 0) {
                x += 0xE;
            } else {
                x += 0xA;
            }
        }
        s.id = 0x31;
        *px = x;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
        flSetRenderState(0x6C, 1);
    }
}

/* Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of
   the list from the scroll position with the selection bars and the scroll arrows. */
void func_006B8670(void) {
    UiSprite s;
    UiSprite *q;
    s16 *py;
    s32 id;
    s32 count;
    s32 k;
    s32 i;
    s32 j;
    s16 *ys;

    set_font_line_and_advance_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    q = D_006FEAD0;
    count = count_cbyte_ui_descriptors(q) - 1;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(q, count, -1);
    q += count;
    s = *q;
    s.x = D_24A212;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FE70, count_cbyte_ui_descriptors(D_0073FE70), -1);
    if (D_00720BE0[0] == 3) {
        id = ((ListView *)D_0023BFBC)->row + ((ListView *)D_0023BFBC)->scroll;
        if (disabled_feature_query_zero(0x5B) == 0) {
            id = D_00491166[id];
        }
        set_font_line_and_advance_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x8C, 0x6C);
        draw_text_at_cursor((char *)func_006BB160(id));
        set_active_font_cursor_xy(0x8C, 0x94);
        draw_text_at_cursor((char *)func_006BB1B0(id));
    } else {
        if (((ListView *)D_0023BFBC)->count == 0) {
            return;
        }
        set_font_line_and_advance_size(0x14);
        ys = D_0073FF70;
        k = 0;
        count = ((ListView *)D_0023BFBC)->count;
        i = ((ListView *)D_0023BFBC)->scroll;
        py = &s.y;
        for (; i < count; k++, i++) {
            if (k < 6 && i < count) {
                set_active_font_cursor_xy(0x90, *ys++);
                if (disabled_feature_query_zero(0x5B) != 0) {
                    draw_text_at_cursor((char *)func_006BB160(i));
                } else {
                    /* match: the address is D_00491166[i]; by that name one instruction differs */
                    draw_text_at_cursor((char *)func_006BB160(*(u16 *)((u8 *)&D_0048AC10 + (i << 1) + 0x12F6)));
                }
                if (k == ((ListView *)D_0023BFBC)->row) {
                    for (j = 0; j < 3; j++) {
                        s = D_0073FFC0[j];
                        *py = D_0073FFF0[((ListView *)D_0023BFBC)->row];
                        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
                    }
                }
            }
        }
        if (((ListView *)D_0023BFBC)->scroll != 0) {
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FF80, 1, -1);
        }
        if (k > 6) {
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_0073FF8C, 1, -1);
        }
    }
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}
