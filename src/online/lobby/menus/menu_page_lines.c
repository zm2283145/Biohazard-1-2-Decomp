/* BOTH GAMES | online > lobby > menus > menu_page_lines.c */
/* NETWK.BIN: the fixed text lines of the online menu pages. */
/* File 2 has other data at these File 1 addresses. */
#ifdef VERSION_F2
#define D_005F6900 D_005F5790
#define D_005F69D0 D_005F5860
#define D_005F69F0 D_005F5880
#define D_005F6DD0 D_005F5C50
#define D_005F73F0 D_005F60B0
#define D_005F74D0 D_005F6160
#define D_005F74F0 D_005F6180
#define D_005F7950 D_005F6580
#define D_005F7960 D_005F6590
#endif

#include "common.h"

/* One line's place and look. */
typedef struct {
    s16 x;                          /* -1: centred */
    s16 y;
    s16 size;
    s16 color;
} NetPageRow;

extern NetPageRow *D_005E6700[];    /* per page: the lines' places */
extern char **D_005E67F0[];         /* per page: the lines' text */
extern s32 D_005E6740[];            /* per page: how many lines */
extern u32 D_005E6AA0[];            /* the text colours */
extern s8 D_0035EEEE[];
extern s8 gDefaultLoginId[];

s32 ncm_center_x(u8 *s, s32 width);
void set_font_glyph_sizes(s32 width, s32 height);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_second_font_clut(s32);
void set_second_font_color(u32);
void draw_formatted_default_font_text(char *);

extern u8 D_005E67B8[];
extern u8 D_005E67C8[];
extern u8 D_005E67D8[];
extern u8 D_005F5AC0[];
extern u8 D_005F7878[];
extern u8 D_005F78E8[];
extern u8 D_005F7938[];
extern u8 D_005F7978[];
extern u8 D_005F7988[];
extern u8 D_005F7A08[];

#ifndef VERSION_F2
u32 D_005E65C0[8] = {
    0x007EFFFFU, 0x00000014U, 0x00A2FFFFU, 0x00000014U, 0x00C6FFFFU, 0x00000014U, 0x00EAFFFFU, 0x00000014U,
};
#endif

u32 D_005E65E0[8] = {
    0x007EFFFFU, 0x00000014U, 0x00C6FFFFU, 0x00000014U, 0x010EFFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

#ifndef VERSION_F2
u32 D_005E6600[12] = {
    0x007EFFFFU, 0x00000014U, 0x00A2FFFFU, 0x00000014U, 0x00C6FFFFU, 0x00000014U,
    0x00EAFFFFU, 0x00000014U, 0x010EFFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};
#endif

u32 D_005E6630[4] = {
    0x01020104U,
    0x00000014U,
    0x012E0104U,
    0x00000014U,
};

u32 D_005E6640[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};

#ifndef VERSION_F2
u32 D_005E6650[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};

u32 D_005E6660[8] = {
    0x0118FFFFU, 0x00000014U, 0x0144FFFFU, 0x00000014U, 0x0170FFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};
#endif

u32 D_005E6680[4] = {
    0x0144FFFFU,
    0x00000014U,
    0x0170FFFFU,
    0x00000014U,
};

u32 D_005E6690[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};

#ifndef VERSION_F2
u32 D_005E66A0[8] = {
    0x0118FFFFU, 0x00000014U, 0x0144FFFFU, 0x00000014U, 0x0170FFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

u32 D_005E66C0[4] = {
    0x0094FFFFU,
    0x00000014U,
    0x00C0FFFFU,
    0x00000014U,
};

u32 D_005E66D0[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};
#endif

u32 D_005E66E0[8] = {
    0x00ECFFFFU, 0x00000014U, 0x0118FFFFU, 0x00000014U, 0x0144FFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

#ifdef VERSION_F2
u32 f2_D_005E5110[8] = {
    0x007EFFFFU, 0x00000014U, 0x00A2FFFFU, 0x00000014U, 0x00C6FFFFU, 0x00000014U, 0x00EAFFFFU, 0x00000014U,
};

u32 f2_D_005E5150[12] = {
    0x007EFFFFU, 0x00000014U, 0x00A2FFFFU, 0x00000014U, 0x00C6FFFFU, 0x00000014U,
    0x00EAFFFFU, 0x00000014U, 0x010EFFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

u32 f2_D_005E5190[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};

u32 f2_D_005E51B0[8] = {
    0x0118FFFFU, 0x00000014U, 0x0144FFFFU, 0x00000014U, 0x0170FFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

u32 f2_D_005E51E0[4] = {
    0x0118FFFFU,
    0x00000014U,
    0x0144FFFFU,
    0x00000014U,
};

u32 f2_D_005E51F0[8] = {
    0x0118FFFFU, 0x00000014U, 0x0144FFFFU, 0x00000014U, 0x0170FFFFU, 0x00000014U, 0x00000000U, 0x00000000U,
};

u32 f2_D_005E5210[4] = {
    0x0094FFFFU,
    0x00000014U,
    0x00C0FFFFU,
    0x00000014U,
};

NetPageRow *D_005E6700[16] = {
    (NetPageRow *)f2_D_005E5110,
    (NetPageRow *)D_005E65E0,
    (NetPageRow *)f2_D_005E5150,
    (NetPageRow *)D_005E6630,
    (NetPageRow *)f2_D_005E5190,
    (NetPageRow *)D_005E6640,
    (NetPageRow *)f2_D_005E51B0,
    (NetPageRow *)D_005E6680,
    (NetPageRow *)f2_D_005E51E0,
    (NetPageRow *)f2_D_005E51F0,
    (NetPageRow *)f2_D_005E5210,
    (NetPageRow *)D_005E6690,
    (NetPageRow *)D_005E66E0,
    NULL,
    NULL,
    NULL,
};
#else
NetPageRow *D_005E6700[16] = {
    (NetPageRow *)D_005E65C0,
    (NetPageRow *)D_005E65E0,
    (NetPageRow *)D_005E6600,
    (NetPageRow *)D_005E6630,
    (NetPageRow *)D_005E6640,
    (NetPageRow *)D_005E6650,
    (NetPageRow *)D_005E6660,
    (NetPageRow *)D_005E6680,
    (NetPageRow *)D_005E6690,
    (NetPageRow *)D_005E66A0,
    (NetPageRow *)D_005E66C0,
    (NetPageRow *)D_005E66D0,
    (NetPageRow *)D_005E66E0,
    NULL,
    NULL,
    NULL,
};
#endif

s32 D_005E6740[16] = {
    4, 3, 5, 2, 2, 2, 3, 2, 2, 3, 2, 2, 3, 0, 0, 0,
};

#ifdef VERSION_F2
u32 D_005F53E0[24] = {
    0x8D837583U, 0x68835B81U, 0x93836F83U, 0xDA906883U, 0x0000B191U, 0x00000000U, 0x43202121U, 0x49545541U,
    0x21204E4FU, 0x00000021U, 0x64826D82U, 0x74837382U, 0x43834083U, 0x00008B83U, 0x00000000U, 0x00000000U,
    0xB191DA90U, 0xED8A408BU, 0x898FF082U, 0xBB89FA8AU, 0xC482B582U, 0xDC82A282U, 0x4281B782U, 0x00000000U,
};

char D_005F6470[24] = "\203_\203C\203\204\203\213\203A\203b\203v\220\332\221\261";
#else
char D_005F6530[32] = "\203u\203\215\201[\203h\203o\203\223\203h\220\332\221\261";

char D_005F6550[32] = "\203_\203C\203\204\203\213\203A\203b\203v\220\332\221\261";
#endif

char D_005F7890[32] = "\203p\203C\203\215\203b\203g\226\274\202\360\225\317\215X";

#ifdef VERSION_F2
u32 f2_D_005E52D0[4] = {
    (u32)D_005F53E0,
    (u32)D_005F6470,
    (u32)D_005F7878,
    (u32)D_005F7890,
};

char f2_D_005F64C0[32] = "\203l\203b\203g\203\217\201[\203N\220\332\221\261";

char f2_D_005F64E0[24] = "\203\215\203O\203C\203\223\202h\202c\217\301\213\216";

u32 f2_D_005E52E0[4] = {
    (u32)f2_D_005F64C0,
    (u32)D_005F7878,
    (u32)f2_D_005F64E0,
    0x00000000U,
};
#else
u32 D_005E6780[4] = {
    (u32)D_005F6530,
    (u32)D_005F6550,
    (u32)D_005F7878,
    (u32)D_005F7890,
};

char D_005F78B0[32] = "\203l\203b\203g\203\217\201[\203N\220\332\221\261";

char D_005F78D0[24] = "\203\215\203O\203C\203\223\202h\202c\217\301\213\216";

u32 D_005E6790[4] = {
    (u32)D_005F78B0,
    (u32)D_005F7878,
    (u32)D_005F78D0,
    0x00000000U,
};

u32 D_005F6570[16] = {
    0xFC904F8AU, 0x4D90AD94U, 0x868DD494U, 0xDD90CC82U, 0x0000E892U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xB191DA90U, 0xED8A408BU, 0x898FF082U, 0xBB89FA8AU, 0xC482B582U, 0xDC82A282U, 0x4281B782U, 0x00000000U,
};
#endif

char D_005F7900[32] = "\222\312\220M\203Q\201[\203\200\227\230\227p\213K\226\361";

#ifndef VERSION_F2
char D_005F7920[24] = "\203\206\201[\203U\201[\223o\230^\201^\225\317\215X";
#endif

u32 D_005F7970[12] = {
    0xFC93C48DU, 0x0000CD97U, 0xD388AF93U, 0xE982B782U, 0x00000000U, 0x00000000U,
    0xD388AF93U, 0xC882B582U, 0x0000A282U, 0x00000000U, 0x00000000U, 0x00000000U,
};

#ifdef VERSION_F2
char f2_D_005F6530[32] = "\203\206\201[\203U\201[\223o\230^\201^\225\317\215X";

char f2_D_005F6550[24] = "\212O\220\374\224\255\220M\224\324\215\206\202\314\220\335\222\350";

u32 f2_D_005F65D0[32] = {
    0x4D90CA92U, 0x5B815183U, 0x98978083U, 0x4B8B7097U, 0xF082F196U, 0xDE82E682U, 0x00000000U, 0x00000000U,
    0xB582C882U, 0x00000000U, 0xE882A082U, 0x00000000U, 0x4F4D454DU, 0x43205952U, 0x8D445241U, 0x8C9E8DB7U,
    0x005082FBU, 0x00000000U, 0x00000000U, 0x00000000U, 0x4F4D454DU, 0x43205952U, 0x8D445241U, 0x8C9E8DB7U,
    0x005182FBU, 0x00000000U, 0x5E986F93U, 0xE982B782U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 f2_D_005E52F0[20] = {
    (u32)D_005F78E8, (u32)f2_D_005F64C0, (u32)D_005F7900,    (u32)f2_D_005F6530, (u32)f2_D_005F6550,
    0x00000000U,     (u32)D_005F7938,    (u32)D_005F7970,    (u32)D_005F5AC0,    0x00000000U,
    (u32)D_005F7978, (u32)D_005F7988,    (u32)f2_D_005F65D0, 0x00000000U,        (u32)D_005F7A08,
    (u32)D_005F7970, (u32)D_005F5AC0,    0x00000000U,        0x00000000U,        0x00000000U,
};

char **D_005E67F0[16] = {
    (char **)f2_D_005E52D0,
    (char **)f2_D_005E52E0,
    (char **)f2_D_005E52F0,
    (char **)0x24a988,
    (char **)0x24a990,
    (char **)0x24a998,
    (char **)D_005E67B8,
    (char **)0x24a9a0,
    (char **)0x24a990,
    (char **)D_005E67C8,
    (char **)0x24a9a8,
    (char **)0x24a9b0,
    (char **)D_005E67D8,
    NULL,
    NULL,
    NULL,
};
#else
u32 D_005F79A0[32] = {
    0x4D90CA92U, 0x5B815183U, 0x98978083U, 0x4B8B7097U, 0xF082F196U, 0xDE82E682U, 0x00000000U, 0x00000000U,
    0xB582C882U, 0x00000000U, 0xE882A082U, 0x00000000U, 0x4F4D454DU, 0x43205952U, 0x8D445241U, 0x8C9E8DB7U,
    0x005082FBU, 0x00000000U, 0x00000000U, 0x00000000U, 0x4F4D454DU, 0x43205952U, 0x8D445241U, 0x8C9E8DB7U,
    0x005182FBU, 0x00000000U, 0x5E986F93U, 0xE982B782U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005E67A0[20] = {
    (u32)D_005F78E8, (u32)D_005F78B0, (u32)D_005F7900, (u32)D_005F7920, (u32)D_005F6570,
    0x00000000U,     (u32)D_005F7938, (u32)D_005F7970, (u32)D_005F5AC0, 0x00000000U,
    (u32)D_005F7978, (u32)D_005F7988, (u32)D_005F79A0, 0x00000000U,     (u32)D_005F7A08,
    (u32)D_005F7970, (u32)D_005F5AC0, 0x00000000U,     0x00000000U,     0x00000000U,
};

char **D_005E67F0[16] = {
    (char **)D_005E6780,
    (char **)D_005E6790,
    (char **)D_005E67A0,
    (char **)0x23b758,
    (char **)0x23b760,
    (char **)0x23b768,
    (char **)D_005E67B8,
    (char **)0x23b770,
    (char **)0x23b760,
    (char **)D_005E67C8,
    (char **)0x23b778,
    (char **)0x23b780,
    (char **)D_005E67D8,
    NULL,
    NULL,
    NULL,
};
#endif

u8 D_005F7878[15] = {
    0x91, 0x4F, 0x89, 0xF1, 0x82, 0xC6, 0x93, 0xAF, 0x82, 0xB6, 0x90, 0xDA, 0x91, 0xB1, 0,
};

u8 D_005F78E8[9] = {
    0x90, 0x56, 0x8B, 0x4B, 0x90, 0xDA, 0x91, 0xB1, 0,
};

u8 D_005F7938[5] = {
    0x8E, 0x9F, 0x82, 0xD6, 0,
};

#include "netwk_connection_text.h"

char D_005F6890[] = NET_TEXT_BEFORE_SERVICE;

char D_005F68C0[] = NET_TEXT_AFTER_SERVICE;

char D_005F6900[] = NET_TEXT_SERVICE_ENDED;

char D_005F6990[] = NET_TEXT_SERVICE_ERROR;

char D_005F69B0[] = NET_TEXT_SERVER_ERROR;

char D_005F69D0[] = NET_TEXT_DOWNLOAD_ERROR;

char D_005F69F0[] = NET_TEXT_DEVICE_ERROR;

char D_005F6A10[] = NET_TEXT_CONNECTION_ERROR;

char D_005F6A30[] = NET_TEXT_ID_ERROR;

char D_005F6A50[] = NET_TEXT_CANCELED;

char D_005F6DD0[] = NET_TEXT_CONTINUE;

char D_005F73F0[] = NET_TEXT_SAVE_PROMPT;

char D_005F74D0[] = NET_TEXT_TRADEMARK_NAMES;

char D_005F74F0[] = NET_TEXT_TRADEMARK_NOTICE;

#ifndef VERSION_F2
char D_005F7740[] = NET_TEXT_CANCEL_LOAD;
#endif

char D_005F7950[] = NET_TEXT_ERASE;

char D_005F7960[] = NET_TEXT_KEEP;

/* Draws a page's lines. On page 1 the lines of options the player does not have are greyed.
   match: the line's text is read at its byte offset in the page's list (`off = i * 4`, worked out with the row),
   which is how the original has i * 4 ready before page 1's tests and the list's address only after them; with
   `D_005E67F0[page][i]` the index and the row's registers change places.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_menu_page_lines(u32 page) {
    NetPageRow *row;
    char *text;
    s32 i;
    s32 off;
    s16 x;
    s16 y;
    s16 size;
    s16 color;

    switch (page) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
#ifdef VERSION_F1_US    /* US File 1 has four more pages */
    case 13:
    case 14:
    case 15:
    case 16:
#endif
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            off = i * 4;
            text = *(char **)((u8 *)D_005E67F0[page] + off);
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    case 1:
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            off = i * 4;
            if (i == 1) {
                if (D_0035EEEE[0] == 0) {
                    color = 4;
                }
            } else if (i == 2) {
                if (gDefaultLoginId[0] == 0) {
                    color = 4;
                }
            }
            text = *(char **)((u8 *)D_005E67F0[page] + off);
            if (x == -1) {
                x = ncm_center_x((u8 *)text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    }
}
