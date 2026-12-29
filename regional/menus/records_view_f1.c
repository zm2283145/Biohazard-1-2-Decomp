// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY, US AND PAL DISCS | menus > records_view_f1.c */
#include "common.h"

/* Draws a records page and the five category button labels over it (fixed English labels on the US discs,
   centred per-language labels on the PAL disc). */

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MenuText;

typedef struct {
    s16 x;
    s16 y;
} MenuPos;

typedef struct {
    u8 unk0[0x158];
    s32 lines;
    u8 unk15C[0x170 - 0x15C];
    f32 bar;
    f32 step;
} MenuList;

typedef struct {
    u8 unk0;
    u8 step;
    u8 unk2[2];
    u16 kind;
    u16 page;
    u16 scroll;
    u8 unkA[0x158 - 0xA];
    s32 lines;
} RecordsScreenWork;

typedef union {
    MenuList list;
    RecordsScreenWork records;
} DemoScreenWork;

extern void *D_0023BE40;
extern u32 D_0023A44C;
extern MenuText D_0055A660[];
extern MenuPos D_0055A5A0[];
extern char *D_0055A5D0[];
extern char gRecordPageLines[][0x100];
extern MenuPos gUsRecordLabelPlaces[];
extern char *gUsRecordLabels[];

void func_0054BFF0(MenuText *t, s32 n, u32 color);
void set_active_font_draw_order(s32 a);
void set_font_square_size(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 c);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(const char *s);
void draw_text_with_colour_tags(const char *s, s32 x, s32 y, s32 size);

#ifdef VERSION_F1_PAL
char **get_records_page_labels(void);
char **get_records_button_labels(void);
s32 measure_text_width(const char *s);
void func_1B5090(const char *s);
#define RECORD_LABELS text
#define RECORD_TEXT(s) func_1B5090(s)
#else
#define RECORD_LABELS D_0055A5D0
#define RECORD_TEXT(s) draw_text_at_cursor(s)
#endif

void func_00552840(DemoScreenWork *work) {
    MenuText box;
    s32 line;
    s32 n;
    s32 y;
    s32 j;
    s32 first;
    s16 down;
    s32 i;
#ifdef VERSION_F1_PAL
    char **text;
    s32 x;
#endif

    func_0054BFF0(D_0055A660, 0x14, -1);
    for (i = 0; i < 5; i++) {
        if (i == (&((DemoScreenWork *)D_0023BE40)->records)->page) {
            box = D_0055A660[i + 0x14];
            func_0054BFF0(&box, 1, D_0023A44C);
        }
    }
    func_0054BFF0(&D_0055A660[30], 5, -1);
    box = D_0055A660[35];
    n = (s32)((DemoScreenWork *)D_0023BE40)->list.bar;
    if (n >= 0) {
        down = (f32)(u32)(&((DemoScreenWork *)D_0023BE40)->records)->scroll * ((DemoScreenWork *)D_0023BE40)->list.step;
        box.y = box.y + down;
        box.h = 0x10;
        for (;;) {
            func_0054BFF0(&box, 1, -1);
            if (n - 0x10 <= 0) {
                if (n <= 0) {
                    break;
                }
                box.h = n;
                n = 0;
            } else {
                n -= 0x10;
            }
            box.y += 0x10;
        }
    }
#ifdef VERSION_F1_PAL
    text = get_records_page_labels();
#endif
    set_active_font_draw_order(-2);
    set_font_square_size(0x18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    i = (&((DemoScreenWork *)D_0023BE40)->records)->kind;
#ifdef VERSION_F1_PAL
    n = measure_text_width(text[i + 1]);
    set_active_font_cursor_xy((0x280 - n * 12) / 2, D_0055A5A0[i + 8].y);
    func_1B5090(text[i + 1]);
#else
    set_active_font_cursor_xy(D_0055A5A0[i + 8].x, D_0055A5A0[i + 8].y);
    draw_text_at_cursor(D_0055A5D0[i + 1]);
#endif
    set_font_square_size(0x14);
    for (i = 4; i < 6; i++) {
        set_active_font_cursor_xy(D_0055A5A0[i].x, D_0055A5A0[i].y);
        RECORD_TEXT(RECORD_LABELS[i]);
    }
    set_font_square_size(0x14);
    y = 0x86;
    first = (&((DemoScreenWork *)D_0023BE40)->records)->scroll;
    set_active_font_cursor_xy(0x28, y);
    set_active_font_packed_rgba(0x80808080);
    draw_text_with_colour_tags(gRecordPageLines[0], 0x28, y, 0x14);
    y += 0x14;
    for (j = 1; j < 13; j++) {
        line = first + j;
        if (!(line < work->records.lines)) {
            break;
        }
        set_active_font_cursor_xy(0x28, y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_with_colour_tags(gRecordPageLines[line], 0x28, y, 0x14);
        y += 0x14;
    }
#ifdef VERSION_F1_PAL
    text = get_records_button_labels();
    set_font_square_size(0x12);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 5; i++) {
        x = gUsRecordLabelPlaces[i].x;
        y = gUsRecordLabelPlaces[i].y;
        n = (0x68 - measure_text_width(text[i]) * 9) / 2;
        set_active_font_cursor_xy(x + n, y);
        func_1B5090(text[i]);
    }
#else
    for (i = 0; i < 5; i++) {
        set_active_font_cursor_xy(gUsRecordLabelPlaces[i].x, gUsRecordLabelPlaces[i].y);
        set_active_font_packed_rgba(0x80808080);
        draw_text_at_cursor(gUsRecordLabels[i]);
    }
#endif
}
