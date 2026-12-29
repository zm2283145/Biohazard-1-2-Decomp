/* BOTH GAMES | menus > inventory map and files > files_and_map_3.c */
/* The options screen (drawing and input), the map's room marks, the message subtitle, the storage cells of the item
   screen and the position records. File 2 draws the options screen from here too. */

#include "common.h"
s32 measure_text_width(const char *s);
#include "menu_ver.h"
#include "ver.h"
#include "sce.h"
#include "options.h"
#include "ctrl.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"

/* An entry of the map table (0x5C bytes). */
typedef struct {
    u8 unk0[0x48];
    s16 scale;   /* 0x48 */
    s16 originX; /* 0x4A: (-1 in all three: none) */
    s16 unk4C;   /* 0x4C */
    s16 originZ; /* 0x4E */
    u8 unk50[0x5C - 0x50];
} MapInfo;

/* The map screen's state: its map table. */
typedef struct {
    u8 unk0[0x78];
    MapInfo *maps; /* 0x78 */
} MapScreen;

/* The map view: the map it shows, that map's scale and the zoom. */
typedef struct {
    u8 unk0[0x14];
    u8 map;    /* 0x14 */
    u8 unk15[0x1C - 0x15];
    f32 scale; /* 0x1C */
    f32 zoom;  /* 0x20 */
} MapView;

extern s32 D_00720B18[];
extern MapScreen gMapScreen;

/* One marker entry (8 bytes); the map screen shows it once marked. */
typedef struct {
    u8 pad0[6];
    u8 marked; /* 0x06 */
    u8 pad7;
} MarkerEntry;

/* A group of marker entries: the number of entries and then the entries themselves. */
typedef struct {
    s32 count;
    MarkerEntry entries[1];
} MarkerGroup;

/* The loaded marker records: where the groups start and end. */
typedef struct {
    s32 loaded;
    MarkerGroup *end;    /* 0x04 */
    MarkerGroup *groups; /* 0x08 */
    u8 padC[0x0C];
    u8 *admitted;        /* 0x18 */
} MarkerTable;

extern MarkerTable gMapData[];
extern void reload_map_if_loaded(void);
extern void list_room_map_parts(s32 room, s32 *groups);

/* Admits the map room and marks every entry of the marker groups its door records point to. */
void mark_room_seen(s32 room);

/* The subtitle window: how long it is still shown, the glyph buffers of its two lines and their texts. */
typedef struct {
    s32 active;         /* 0x00 */
    s32 count;          /* 0x04: how many texts the load message file has */
    s32 timer;          /* 0x08 */
    s32 index;          /* 0x0C: the text of the file shown */
    u8 *rooms;          /* 0x10: per text of the file, its room */
    u8 *kinds;          /* 0x14: per text of the file, its kind */
    char *en;           /* 0x18: the file's English texts, 0x40 bytes each */
    char *jp;           /* 0x1C: the file's Japanese texts, 0x80 bytes each */
    s32 speakerGlyphs;  /* 0x20 */
    s32 textGlyphs;     /* 0x24 */
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindowState;

extern TextWindowState D_007209B0;

char *strchr(const char *s, s32 c);
void on_text_window_ended(void);
void set_active_font_draw_order(s32 order);
void set_font_square_size(s32 size);
void set_active_font_palette_index(s32 index);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
s32 draw_expanded_glyphs_with_shadow(char *text, s32 buf,
                                                                                       s32 vertical);

/* One cell of the extra storage panel (stride 0x98). */
typedef struct {
    u8 flags;           /* 0x00: bit 0 filled, bit 7 marked */
    u8 pad1[0x48 - 1];
    u32 info;           /* 0x48 */
    u8 itemId;          /* 0x4C */
    u8 pad4D;
    s8 unk4E;
    s8 unk4F;
    u8 pad50[0x94 - 0x50 + INVCELL_EXTRA];
    u8 *mark;           /* 0x94: bit 0 of its third byte marks the cell */
} StorageCell;

/* The actor whose extra storage the panel shows. */
typedef struct {
    u8 pad0[3];
    u8 player;          /* 0x03 */
    u8 pad4[CHR_VER(0xC7C, 0xC8C) - 4];
    u8 selected;        /* the selected item id */
    u8 padNext[11];
    u8 items[32];       /* the item ids of the thirty-two cells */
} StorageOwner;

typedef struct {
    u8 pad0[MENU_AT(0x304C)];
    u16 cursor[4];      /* 0x304C: the selected item per player */
} StoragePanel;

typedef struct {
    s32 word0;
    u8 pad4[0xC - 4];
    s8 unk0C;
    u8 pad0D[3];
    s8 unk10;
} ItemInfo;

/* One entry of an inventory list: used flag, content id and a flag word. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 pad1;
    u16 id;             /* 0x02 */
    u8 pad4[0x48 - 4];
    u32 flags;          /* 0x48 */
} InvEntry;

/* A record of the 64-entry position pool at gPositionRecords: the first halfword holds the type (bit 7 set while the
   record
   is in use) and the id, then three coordinates. */
typedef struct {
    s16 head;
    s16 x;
    s16 y;
    s16 z;
} PosRecord;

/* The same record seen as bytes. */
typedef struct {
    u8 type;
    u8 id;
    u8 pad[6];
} PosRecordBytes;

extern PosRecord gPositionRecords[];
void deactivate_first_position_record(s32 id);
extern u8 gRoomItems[];

ItemInfo *ItemSlot_GetInfo(u8 id);
void fill_item_cell_text(u8 *a, StorageCell *out);

/* One 2D UI sprite (12 bytes): a picture of the UI atlas, or (kind not 0) a plain box. */
typedef struct {
    s16 id; /* 0x0: in the UI atlas; negative ends a list */
    s8 kind; /* 0x2: 0 a picture, else a box */
    s8 flip; /* 0x3: mirrored */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* The options screen's state at D_00720BE0. */
typedef struct {
    u8 step;            /* 0x0: 0 set-up, 1 running */
    u8 row;             /* 0x1: 0 to 7 settings, 8 reset to defaults, 9 the quit question, 10 leave, 11 closing */
    u8 phase;           /* 0x2: 0 browsing, 1 answering the quit question, else the closing countdown */
    u8 choice;          /* 0x3: the quit answer under the cursor, 0 leave and 1 stay */
} OptionsMenu;

/* An array so that the compiler addresses it as ordinary data, not as small data. */
extern OptionsMenu D_00720BE0[];
extern Ctrl gMenuPad;
extern s32 D_0048C020[];   /* button bits (0x20: confirm) */
extern u8 D_00306659[];
extern DrawObjFull gPlayers[];

void hide_virus_meter(void);
void register_menu_draw(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
s32 get_session_mode_byte(void);
void close_status_menu(void);
#ifdef VERSION_F2
void func_0063DA40(void *player);
s32 func_1B3820(s32 a);
#else
void func_00637ED0(void *player);
#endif
void copy_saved_settings(void);
void apply_stereo_mono_option(s32 sound);
void apply_se_volume(s32 vol);
void apply_bgm_volume(s32 vol);
void set_screen_adjust(s32 x, s32 y);
void draw_text_at_cursor(char *text);
void draw_ui_sprites(UiSprite *list, s32 count, u32 color);
void draw_menu_border(void);
void flSetRenderState(s32 cmd, u32 arg);

#ifdef VERSION_F2
extern UiSprite D_00740000[]; /* the screen's frame sprites */
extern UiSprite D_00740160[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_007402E2[]; /* its second entry */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern s16 D_00740302[]; /* its second entry */
extern u8 D_00740320[][3]; /* the three button names of each controller layout */
extern char D_00755260[]; /* a plain number */
extern char D_00755268[]; /* brightness at its default */
extern char D_00755270[]; /* brightness above the default */
extern char D_00755278[]; /* screen X offset at zero */
extern char D_00755280[]; /* screen X offset to the right */
extern char D_00755288[]; /* screen X offset to the left */
extern char D_00755290[]; /* screen Y offset at zero */
extern char D_00755298[]; /* screen Y offset down */
extern char D_007552A0[]; /* screen Y offset up */
char **func_1C1D40(void); /* the quit question's lines */
char **get_button_hint_text(void); /* the button names */
char **get_in_game_options_text(void); /* the row labels and setting names */
char *get_plain_yes_no_label_unchecked(s32 n);
#else
extern UiSprite D_006FF1F0[]; /* the screen's frame sprites */
extern UiSprite D_006FF350[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_006FF4B0[][2]; /* where each of the seven row labels is drawn */
extern char *D_006FF4D0[]; /* the row labels */
extern s16 D_006FF4F0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_006FF4F2[]; /* its second entry */
extern s16 D_006FF510[]; /* positions of the values of the other rows */
extern s16 D_006FF512[]; /* its second entry */
extern char *D_006FF530[]; /* the button names */
extern u8 D_006FF540[][3]; /* the three button names of each controller layout */
extern char *D_006FFE90[]; /* the five lines of the quit question */
extern char D_0070DEA0[]; /* the layout line, its letter filled in at index 5 */
extern char D_0070DEA8[]; /* the vibration label */
extern char D_0070DEB8[]; /* vibration on */
extern char D_0070DEC0[]; /* vibration off */
extern char D_0070DEC8[]; /* sound: stereo */
extern char D_0070DED0[]; /* sound: mono */
extern char D_0070DEE0[]; /* the music volume label */
extern char D_0070DEF0[]; /* a plain number */
extern char D_0070DEF8[]; /* the sound effects volume label */
extern char D_0070DF08[]; /* brightness at its default */
extern char D_0070DF10[]; /* brightness above the default */
extern char D_0070DF18[]; /* screen X offset at zero */
extern char D_0070DF20[]; /* screen X offset to the right */
extern char D_0070DF28[]; /* screen X offset to the left */
extern char D_0070DF30[]; /* screen Y offset at zero */
extern char D_0070DF38[]; /* screen Y offset down */
extern char D_0070DF40[]; /* screen Y offset up */
#endif

#ifndef VERSION_F2
extern u8 D_0070D928[];
#endif

#ifndef VERSION_F2
UiSprite D_006FF1F0[29] = {
    { 12, 0, 0, 280, 24, 80, 24 },
    { 129, 0, 0, 296, 28, 50, 16 },
    { 126, 0, 0, 120, 56, 24, 24 },
    { 126, 0, 1, 496, 56, 24, 24 },
    { 127, 0, 0, 120, 400, 24, 24 },
    { 127, 0, 1, 496, 400, 24, 24 },
    { 128, 0, 0, 144, 59, 352, 361 },
    { 128, 0, 0, 125, 80, 19, 320 },
    { 128, 0, 0, 496, 80, 19, 320 },
    { 121, 0, 0, 120, 56, 24, 24 },
    { 121, 0, 1, 496, 56, 24, 24 },
    { 122, 0, 0, 120, 400, 24, 24 },
    { 122, 0, 1, 496, 400, 24, 24 },
    { 124, 0, 0, 144, 56, 352, 8 },
    { 123, 0, 0, 120, 80, 8, 64 },
    { 123, 0, 0, 120, 144, 8, 64 },
    { 123, 0, 0, 120, 208, 8, 64 },
    { 123, 0, 0, 120, 272, 8, 64 },
    { 123, 0, 0, 120, 336, 8, 64 },
    { 123, 0, 1, 512, 80, 8, 64 },
    { 123, 0, 1, 512, 144, 8, 64 },
    { 123, 0, 1, 512, 208, 8, 64 },
    { 123, 0, 1, 512, 272, 8, 64 },
    { 123, 0, 1, 512, 336, 8, 64 },
    { 125, 0, 0, 144, 416, 352, 8 },
    { 22, 0, 0, 272, 98, 18, 16 },
    { 24, 0, 0, 272, 118, 18, 16 },
    { 23, 0, 0, 272, 138, 18, 16 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_006FF350[29] = {
    { 142, 0, 0, 264, 24, 112, 24 },
    { 141, 0, 0, 280, 28, 80, 16 },
    { 126, 0, 0, 120, 56, 24, 24 },
    { 126, 0, 1, 496, 56, 24, 24 },
    { 127, 0, 0, 120, 400, 24, 24 },
    { 127, 0, 1, 496, 400, 24, 24 },
    { 128, 0, 0, 144, 59, 352, 361 },
    { 128, 0, 0, 125, 80, 19, 320 },
    { 128, 0, 0, 496, 80, 19, 320 },
    { 121, 0, 0, 120, 56, 24, 24 },
    { 121, 0, 1, 496, 56, 24, 24 },
    { 122, 0, 0, 120, 400, 24, 24 },
    { 122, 0, 1, 496, 400, 24, 24 },
    { 124, 0, 0, 144, 56, 352, 8 },
    { 123, 0, 0, 120, 80, 8, 64 },
    { 123, 0, 0, 120, 144, 8, 64 },
    { 123, 0, 0, 120, 208, 8, 64 },
    { 123, 0, 0, 120, 272, 8, 64 },
    { 123, 0, 0, 120, 336, 8, 64 },
    { 123, 0, 1, 512, 80, 8, 64 },
    { 123, 0, 1, 512, 144, 8, 64 },
    { 123, 0, 1, 512, 208, 8, 64 },
    { 123, 0, 1, 512, 272, 8, 64 },
    { 123, 0, 1, 512, 336, 8, 64 },
    { 125, 0, 0, 144, 416, 352, 8 },
    { 22, 0, 0, 272, 98, 18, 16 },
    { 24, 0, 0, 272, 118, 18, 16 },
    { 23, 0, 0, 272, 138, 18, 16 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

s16 D_006FF4B0[8][2] = {
    { 144, 60 },
    { 144, 180 },
    { 144, 260 },
    { 144, 300 },
    { 144, 360 },
    { 144, 380 },
    { 144, 400 },
    { 0, 0 },
};

char D_0070D8A0[24] = "CONTROLLER SETTINGS";

char D_0070D8B8[] = "SOUND SETTINGS";

char D_0070D8D0[24] = "BRIGHTNESS ADJUST";

char D_0070D8E8[] = "SCREEN ADJUST";

char D_0070D900[16] = "DEFAULT SETTING";

char D_0070D910[16] = "\203Q\201[\203\200\217I\227\271";

u32 D_0070D920[8] = {
    0x54495845U, 0x00000000U, 0x8341833AU, 0x838A8368U, 0x00000075U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_006FF4D0[8] = {
    (char *)D_0070D8A0, (char *)D_0070D8B8, (char *)D_0070D8D0, (char *)D_0070D8E8, (char *)D_0070D900,
    (char *)D_0070D910, (char *)D_0070D910, (char *)D_0070D920,
};

s16 D_006FF4F0[16] = {
    264, 80, 296, 100, 296, 120, 296, 140, 264, 160, 384, 160, 0, 0, 0, 0,
};

s16 D_006FF510[16] = {
    264, 200, 264, 220, 408, 220, 264, 240, 408, 240, 336, 280, 283, 320, 283, 340,
};

char D_0070D940[24] = ":\203L\203\203\203\223\203Z\203\213/\203_\203b\203V\203\205";

char D_0070D958[] = ":\214\210\222\350/\215U\214\202";

char *D_006FF530[4] = {
    (char *)D_0070D928, (char *)D_0070D940, (char *)D_0070D958, NULL,
};

u8 D_006FF540[10][3] = {
    { 0, 1, 2 },
    { 1, 0, 2 },
    { 0, 2, 1 },
    { 1, 2, 0 },
    { 2, 0, 1 },
    { 2, 1, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

char D_0070DE10[32] = "\203Q\201[\203\200\202\360\223r\222\206\202\305\217I\227\271\202\265\202\304";

char D_0070DE30[32] = "\203g\203b\203v\203\201\203j\203\205\201[\202\311\226\337\202\350\202\334\202"
    "\267\202\251\201H";

char D_0070DE50[32] = "\203\215\203r\201[\203g\203b\203v\202\311\226\337\202\350\202\334\202\267\202"
    "\251\201H";

char D_0070DE70[32] = "(\203Q\201[\203\200\203I\201[\203o\201[\210\265\202\242\202\311\202\310\202\350"
    "\202\334\202\267)";

char D_0070DE90[16] = "\202\315\202\242/\202\242\202\242\202\246";

char *D_006FFE90[8] = {
    (char *)D_0070DE10, (char *)D_0070DE30, (char *)D_0070DE50, (char *)D_0070DE70, (char *)D_0070DE90, NULL, NULL,
    NULL,
};
#endif

char D_0070DD60[16] = "%5d \261\262\303\321";

char D_0070DD70[16] = "%5d \274\305\330\265\261\262\303\321";

char D_0070DD80[16] = {
    37, 115, 0, 0, 0, 0, 0, 0, 10, 32, 37, 115, 32, 37, 100, 0,
};

char D_0070DD90[16] = "\n %s %3d";

char D_0070DDA0[16] = {
    -127, 72, -127, 72, -127, 72, 0, 0, 10, 37, 115, 0, 0, 0, 0, 0,
};

char D_0070DDB0[32] =
    "/\0\0\0\0\0\0\0"
    "<< EMPTY >>\0\0\0\0\0"
    "%03d";

#ifdef VERSION_F2
UiSprite D_00740000[29] = {
    { 12, 0, 0, 280, 24, 80, 24 },
    { 129, 0, 0, 296, 28, 50, 16 },
    { 126, 0, 0, 120, 56, 24, 24 },
    { 126, 0, 1, 496, 56, 24, 24 },
    { 127, 0, 0, 120, 400, 24, 24 },
    { 127, 0, 1, 496, 400, 24, 24 },
    { 128, 0, 0, 144, 59, 352, 361 },
    { 128, 0, 0, 125, 80, 19, 320 },
    { 128, 0, 0, 496, 80, 19, 320 },
    { 121, 0, 0, 120, 56, 24, 24 },
    { 121, 0, 1, 496, 56, 24, 24 },
    { 122, 0, 0, 120, 400, 24, 24 },
    { 122, 0, 1, 496, 400, 24, 24 },
    { 124, 0, 0, 144, 56, 352, 8 },
    { 123, 0, 0, 120, 80, 8, 64 },
    { 123, 0, 0, 120, 144, 8, 64 },
    { 123, 0, 0, 120, 208, 8, 64 },
    { 123, 0, 0, 120, 272, 8, 64 },
    { 123, 0, 0, 120, 336, 8, 64 },
    { 123, 0, 1, 512, 80, 8, 64 },
    { 123, 0, 1, 512, 144, 8, 64 },
    { 123, 0, 1, 512, 208, 8, 64 },
    { 123, 0, 1, 512, 272, 8, 64 },
    { 123, 0, 1, 512, 336, 8, 64 },
    { 125, 0, 0, 144, 416, 352, 8 },
    { 22, 0, 0, 272, 102, 18, 16 },
    { 24, 0, 0, 272, 122, 18, 16 },
    { 23, 0, 0, 272, 142, 18, 16 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_00740160[29] = {
    { 142, 0, 0, 264, 24, 112, 24 },
    { 141, 0, 0, 280, 28, 80, 16 },
    { 126, 0, 0, 120, 56, 24, 24 },
    { 126, 0, 1, 496, 56, 24, 24 },
    { 127, 0, 0, 120, 400, 24, 24 },
    { 127, 0, 1, 496, 400, 24, 24 },
    { 128, 0, 0, 144, 59, 352, 361 },
    { 128, 0, 0, 125, 80, 19, 320 },
    { 128, 0, 0, 496, 80, 19, 320 },
    { 121, 0, 0, 120, 56, 24, 24 },
    { 121, 0, 1, 496, 56, 24, 24 },
    { 122, 0, 0, 120, 400, 24, 24 },
    { 122, 0, 1, 496, 400, 24, 24 },
    { 124, 0, 0, 144, 56, 352, 8 },
    { 123, 0, 0, 120, 80, 8, 64 },
    { 123, 0, 0, 120, 144, 8, 64 },
    { 123, 0, 0, 120, 208, 8, 64 },
    { 123, 0, 0, 120, 272, 8, 64 },
    { 123, 0, 0, 120, 336, 8, 64 },
    { 123, 0, 1, 512, 80, 8, 64 },
    { 123, 0, 1, 512, 144, 8, 64 },
    { 123, 0, 1, 512, 208, 8, 64 },
    { 123, 0, 1, 512, 272, 8, 64 },
    { 123, 0, 1, 512, 336, 8, 64 },
    { 125, 0, 0, 144, 416, 352, 8 },
    { 22, 0, 0, 272, 102, 18, 16 },
    { 24, 0, 0, 272, 122, 18, 16 },
    { 23, 0, 0, 272, 142, 18, 16 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

s16 D_007402C0[8][2] = {
    { 144, 60 },
    { 144, 180 },
    { 144, 240 },
    { 144, 280 },
    { 144, 340 },
    { 144, 360 },
    { 144, 380 },
    { 0, 0 },
};

s16 D_007402E0[16] = {
    264, 80, 296, 100, 296, 120, 296, 140, 264, 160, 384, 160, 0, 0, 0, 0,
};

s16 D_00740300[16] = {
    264, 200, 428, 200, 264, 220, 428, 220, 336, 260, 283, 300, 283, 320, 0, 0,
};

u8 D_00740320[10][3] = {
    { 0, 1, 2 },
    { 1, 0, 2 },
    { 0, 2, 1 },
    { 1, 2, 0 },
    { 2, 0, 1 },
    { 2, 1, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

char D_00755260[16] = {
    37, 100, 0, 0, 0, 0, 0, 0, 32, 37, 100, 0, 0, 0, 0, 0,
};

char D_00755270[16] =
    "+%d\0\0\0\0\0"
    "X: %d";

char D_00755280[16] =
    "X:+%d\0\0\0"
    "X:%d";

char D_00755290[16] =
    "Y: %d\0\0\0"
    "Y:+%d";

char D_007552A0[16] = "Y:%d";
#else
char D_0070DEA0[32] =
    "TYPE \0\0\0"
    "VIBRATION\0\0\0\0\0\0\0"
    "ON";

char D_0070DEC0[16] =
    "OFF\0\0\0\0\0"
    "STEREO";

char D_0070DED0[16] = "MONAURAL";

char D_0070DEE0[16] = "BGM VOLUME";

char D_0070DEF0[32] =
    "%d\0\0\0\0\0\0"
    "SE VOLUME\0\0\0\0\0\0\0"
    " %d";

char D_0070DF10[16] =
    "+%d\0\0\0\0\0"
    "X: %d";

char D_0070DF20[16] =
    "X:+%d\0\0\0"
    "X:%d";

char D_0070DF30[16] =
    "Y: %d\0\0\0"
    "Y:+%d";

char D_0070DF40[16] = "Y:%d";

char D_0070DFA0[] = "\214\273\215\335\202\314\203Q\201[\203\200\217\363\213\265\202\360\203Z\201[\203u\202\265\202\304";

char D_0070DFC0[] = "\203^\203C\203g\203\213\211\346\226\312\202\311\226\337\202\350\202\334\202\267\202\251\201H\201@";

char D_0070DFE0[16] =
    "YES\0\0\0\0\0"
    "/NO";

char D_0070DFF0[16] = {
    89, 69, 83, 47, 0, 0, 0, 0, 78, 79, 0, 0, 0, 0, 0, 0,
};
#endif

/* Turns a world position into the map view's units, from the scale and origin of the map it shows; returns 0 when the
   map screen is off or that map has no origin.
   Both games. */
s32 project_integer_world_xz(MapView *view, s32 x, s32 z, f32 *out) {
    MapScreen *screen = &gMapScreen;
    MapInfo *map;
    s16 originX;
    u8 i;

    if (D_00720B18[0] == 0) {
        return 0;
    }
    i = view->map;
    map = screen->maps;
    map += i;
    view->scale = (f32)map->scale;
    originX = map->originX;
    if (originX == -1 && map->unk4C == -1 && map->originZ == -1) {
        return 0;
    }
    out[0] = view->zoom * (view->scale * (((f32)x - (f32)originX) / 100.0f));
    out[1] = view->zoom * (view->scale * (((f32)z - (f32)map->originZ) / 100.0f));
    return 1;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/files_background_f2.c. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet.
   File 2 (File 1 keeps a static copy in files_sparks_f1.c).
   File 2 only. */
void *append_sprite_geometry(u8 *p, s32 *s, void **uv) {
    ((u64 *)p)[0] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[1] = 0x535310;
    ((u64 *)p)[2] = 0x156;
    ((u64 *)p)[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 0x20;
    }
    ((u64 *)p)[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    ((u64 *)p)[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    ((u64 *)p)[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    ((u64 *)p)[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 0x40;
}
#endif

/* Finds the index-th marker group. With countOut it returns the group's entries and stores how many there are;
   without, it marks every entry of the group and returns NULL.
   Both games. */
void *get_or_mark_marker_group(s32 index, s32 *countOut) {
    s32 count;
    s32 i;
    MarkerTable *tab = gMapData;
    MarkerGroup *g;
    MarkerEntry *e;
    s32 j;

    if (countOut != NULL) {
        *countOut = 0;
    }
    if (tab->loaded == 0) {
        return NULL;
    }
    g = tab->groups;
    for (i = 0; i < index; i++) {
        e = g->entries;
        g = (MarkerGroup *)(e + g->count);
    }
    if (g >= tab->end) {
        return NULL;
    }
    count = g->count;
    e = g->entries;
    if (e == NULL) {
        return NULL;
    }
    if (countOut != NULL) {
        *countOut = count;
        return e;
    }
    for (j = 0; j < count; j++) {
        e->marked = 1;
        e++;
    }
    return NULL;
}
/* Marks a room as admitted on the map (reloading the map first if it is loaded) and marks every entry of the door
   record groups that belong to the room.
   Both games. */
/* match: opt_dead_assignments off keeps the unused group count in $s1, as in the original. */
#pragma push
#pragma opt_dead_assignments off
void mark_room_seen(s32 room) {
    s32 i;
    MarkerEntry *e;
    s32 used;
    s32 k;
    MarkerTable *tab;
    MarkerGroup *g;
    s32 idx;
    s32 groups[16];
    s32 count;
    s32 j;

    reload_map_if_loaded();
    used = 0;
    tab = gMapData;
    if (gMapData[0].loaded != 0) {
        tab->admitted[room] = 1;
        for (i = 15; i >= 0; i--) {
            groups[i] = -1;
        }
        list_room_map_parts(room, groups);
        for (i = 0; i < 16; i++) {
            if (groups[i] != -1) {
                used++;
            }
        }
        for (k = 0; k < 16; k++) {
            idx = groups[k];
            if (idx != -1) {
                g = tab->groups;
                for (j = 0; j < idx; j++) {
                    g = (MarkerGroup *)((s32)g->entries + g->count * 8);
                }
                if (g < tab->end) {
                    e = g->entries;
                    count = g->count;
                    if (e != NULL && *(s16 *)e != -1) {
                        for (j = 0; j < count; j++) {
                            e->marked = 1;
                            e++;
                        }
                    }
                }
            }
        }
    }
}
#pragma pop


/* Draws the current message as subtitles: one or two centred lines at the bottom, the second text in vertical
   layout on the right, fading out in the last 20 frames.
   Both games. */
void draw_message_subtitle(void) {
    char line[0x100];
    TextWindowState *w;
    char *eol;
    s32 next;
    s32 width;
    s32 len;

    w = &D_007209B0;
    if (w->active != 0) {
        if (w->timer == 0) {
            on_text_window_ended();
            gOptions.unk2A = 0;
            gOptions.unk3E = 0;
            return;
        }
        w->timer--;
        if (gOptions.unk2A == 0) {
            w->timer = 0;
            return;
        }
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US_200)
        if (gOptions.unk3 != 2) {
#endif
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        if (w->timer >= 0x15) {
            set_active_font_packed_rgba(0x80808080);
        } else {
            set_active_font_packed_rgba(((u8)(w->timer * 6) << 24) | 0x808080);
        }
        set_active_font_cursor_xy(0x40, 0x154);
        strcpy(line, w->speaker);
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
#ifdef VERSION_F1_PAL
            len = measure_text_width(line);
#else
            len = strlen(line);
#endif
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x150);
            next = draw_expanded_glyphs_with_shadow(
                    line, w->speakerGlyphs, 0);
            strcpy(line, strchr(w->speaker, 0xA) + 1);
#ifdef VERSION_F1_PAL
            len = measure_text_width(line);
#else
            len = strlen(line);
#endif
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x168);
            draw_expanded_glyphs_with_shadow(line, next, 0);
        } else {
#ifdef VERSION_F1_PAL
            len = measure_text_width(w->speaker);
#else
            len = strlen(w->speaker);
#endif
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x150);
            draw_expanded_glyphs_with_shadow(
                    w->speaker, w->speakerGlyphs, 0);
        }
        set_active_font_cursor_xy(0x228, 0x40);
        draw_expanded_glyphs_with_shadow(w->text, w->textGlyphs, 1);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US_200)
        } else {
            set_active_font_draw_order(-2);
            set_font_square_size(0x18);
            set_active_font_palette_index(0);
            if (w->timer >= 0x15) {
                set_active_font_packed_rgba(0x80808080);
            } else {
                set_active_font_packed_rgba(((u8)(w->timer * 6) << 24) | 0x808080);
            }
            set_active_font_cursor_xy(0x40, 0x154);
            strcpy(line, w->speaker);
            eol = strchr(line, 0xA);
            if (eol != NULL) {
                *eol = 0;
#ifdef VERSION_F1_PAL
                len = measure_text_width(line);
#else
                len = strlen(line);
#endif
                width = 0x280 - len * 0xC;
                set_active_font_cursor_xy(width / 2, 0x150);
                draw_text_at_cursor(line);
                strcpy(line, strchr(w->speaker, 0xA) + 1);
#ifdef VERSION_F1_PAL
                len = measure_text_width(line);
#else
                len = strlen(line);
#endif
                width = 0x280 - len * 0xC;
                set_active_font_cursor_xy(width / 2, 0x168);
                draw_text_at_cursor(line);
            } else {
#ifdef VERSION_F1_PAL
                len = measure_text_width(w->speaker);
#else
                len = strlen(w->speaker);
#endif
                width = 0x280 - len * 0xC;
                set_active_font_cursor_xy(width / 2, 0x150);
                draw_text_at_cursor(w->speaker);
            }
            set_active_font_cursor_xy(0x228, 0x40);
            draw_text_at_cursor(w->text);
        }
#endif
    }
}

/* Copies the local player's thirty-two storage items into the panel's cells, with their item information.
   Both games. */
void load_storage_cells(StorageOwner *owner) {
    StorageCell *cell;
    s32 i;
    ItemInfo *info;
    s32 mark;

    if (owner->player == gGamePlayerNo[0]) {
        cell = (StorageCell *)D_0023BFBC->storage;
        for (i = 0; i < 32; i++, cell++) {
            cell->flags = owner->items[i] != 0;
            if (cell->flags != 0) {
                cell->itemId = owner->items[i];
                fill_item_cell_text(gRoomItems + cell->itemId * 0x3C, cell);
                info = ItemSlot_GetInfo(cell->itemId);
                if (info == NULL) {
                    cell->flags = 0;
                } else {
                    cell->info = info->word0;
                    cell->unk4F = info->unk0C;
                    cell->unk4E = info->unk10;
                    if (cell->mark != NULL) {
                        mark = cell->mark[2];
                    } else {
                        mark = 0;
                    }
                    cell->flags |= (u8)(((u8)mark & 1) << 7);
                    if (cell->itemId == owner->selected) {
                        ((StoragePanel *)D_0023BFBC)->cursor[owner->player] = owner->selected;
                    }
                }
            }
        }
    }
}

/* Tells whether the two inventory entries hold the same content in a way that lets them stack or pair up.
   Both games. */
s32 test_same_content_inventory_pair(InvEntry *a, InvEntry *b) {
    s32 id;

    if (b->used == 0) {
        return 0;
    }
    if ((a->flags & 2) && b->used != 0 && (b->flags & 2) && a->id == b->id) {
        return 1;
    }
    id = a->id;
    if (id == 0x136 || id == 0x137 || (id >= 0x13A && id < 0x13E)) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id == 0x72) {
        if (id == b->id) {
            return 1;
        }
    }
    return 0;
}

extern InvCell *D_00720B84[];
extern InvCell *D_00720B88[];
extern u8 D_00389740[];
extern u8 D_0048C014[];
extern u8 D_00720BA1[];
extern u8 D_00720BA3[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern s32 D_00723EE0[];
extern u8 D_00723F96[];
extern u8 D_00723F97[];
extern char D_0070DD60[];
extern char D_0070DD70[];
extern char D_0070DD80[];
extern char D_0070DD88[];
extern char D_0070DD90[];
extern char D_0070DDA0[];
extern char D_0070DDA8[];
extern char D_0070DDB0[];
extern char D_0070DDB8[];
s32 is_item_page_ready(void);
s32 item_shows_count(s32 flags, u16 id);
s32 is_countable_item(s32 id);
char *get_inventory_action_help_text_unchecked(s32 id);
char *get_plain_yes_no_label_unchecked(s32 n);

#define FORMAT_CELL_NAME(buf, c) \
    do { \
        if ((c)->name == NULL) { \
            if ((c)->fromScene == 0) { \
                sprintf(buf, D_0070DD60, (c)->content); \
            } else { \
                sprintf(buf, D_0070DD70, (c)->content); \
            } \
        } else { \
            sprintf(buf, D_0070DD80, (c)->name); \
        } \
    } while (0)

/* The item screen's info area as the US and PAL discs draw it. SLES_515.89 also starts the item's description two
   dots further left. */
#ifdef VERSION_F1_PAL
#define PAL_INFO_TEXT_X 0x98
#else
#define PAL_INFO_TEXT_X 0x9A
#endif
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define WEST_INFO_AREA 1
#else
#define WEST_INFO_AREA 0
#endif

/* Draws the bottom info area of the item screen: the picked item's name, the highlighted item's name, count or
   ammo, the combine or exchange prompt (including the yes/no choice), and the item's description line.
   Both games. */
void func_006B4C70(void) {
    char buf1[256];
    char buf2[256];
    InvCell *held;
    s32 y;
    s32 hasHeld;
    InvCell *sel;
    InvCell *c;
    s32 cnt;
    s32 part;

    if (D_0023BFBC->unk3073 != 0) {
        D_0023BFBC->unk3073--;
        return;
    }
    y = 0x14A;
    set_font_square_size(20);
    held = &D_0023BFBC->unk1CA0;
    hasHeld = D_0023BFBC->unk1CA0.present & 1;
    if (is_item_page_ready() != 1) {
        if (hasHeld != 0) {
            if (D_0023BFBC->canTake == 0) {
                return;
            }
            set_active_font_cursor_xy(0x9A, y);
            set_active_font_packed_rgba(0x80508080);
            FORMAT_CELL_NAME(buf1, held);
            draw_text_at_cursor(buf1);
            y += 20;
        }
        if ((sel = D_00720B84[0]) == NULL) {
            return;
        }
        cnt = D_0023BFBC->itemCursor[D_0023BFBC->sel];
        if ((sel->present & 1) && D_00389740[0] != cnt) {
            if (sel->name != NULL) {
                FORMAT_CELL_NAME(buf1, sel);
                if (hasHeld == 0 && item_shows_count(sel->flags, sel->content) == 1) {
                    set_active_font_packed_rgba(0x80808080);
                    set_active_font_cursor_xy(0x9A, y);
                    if (is_countable_item(sel->content) == 1) {
                        sprintf(buf2, D_0070DD88, get_inventory_action_help_text_unchecked(18), sel->count);
                    } else {
                        sprintf(buf2, D_0070DD90, get_inventory_action_help_text_unchecked(13), sel->count);
                    }
                    draw_text_at_cursor(buf2);
                }
            } else {
                strcpy(buf1, D_0070DDA0);
            }
            if (D_00720BA3[0] != 0) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
                if (D_00720B88[0] != NULL && D_00720B88[0]->name != NULL) {
                    sprintf(buf1, D_0070DDA8, D_00720B88[0]->name);
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80508080);
                    draw_text_at_cursor(buf1);
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80808080);
                    if (D_00720BA1[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(20));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(16));
                    }
                } else {
                    set_active_font_cursor_xy(0x9A, y);
                    set_active_font_packed_rgba(0x80808080);
                    if (D_00720BA1[0] == 9) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(21));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(17));
                    }
                }
                return;
            }
            if (hasHeld != 0) {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723F96[0] != 0) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    if (D_0048C014[0] >= 2) {
                        if (D_00723F97[0] == 0) {
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                            draw_text_at_cursor(D_0070DDB0);
                            set_active_font_packed_rgba(0x80000080);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                            set_active_font_packed_rgba(0x80808080);
                        } else {
                            set_active_font_packed_rgba(0x80000080);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                            set_active_font_packed_rgba(0x80808080);
                            draw_text_at_cursor(D_0070DDB0);
                            draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                        }
                    }
#if WEST_INFO_AREA
                    /* These discs draw the item's name under the prompt only where the prompt is not the question,
                       and for the items 0x190 to 0x1C1 they only say that the two cannot go together. */
                } else if (test_same_content_inventory_pair((InvEntry *)sel, (InvEntry *)held) != 0) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80508080);
                    draw_text_at_cursor(buf1);
                } else if (sel->content < 0x190 || sel->content >= 0x1C2) {
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(10));
                    set_active_font_cursor_xy(0x9A, y + 20);
                    set_active_font_packed_rgba(0x80508080);
                    draw_text_at_cursor(buf1);
                } else {
                    set_active_font_cursor_xy(0x9A, y);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(get_inventory_action_help_text_unchecked(11));
                }
#else
                } else {
                    if (test_same_content_inventory_pair((InvEntry *)sel, (InvEntry *)held) != 0) {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(9));
                    } else {
                        draw_text_at_cursor(get_inventory_action_help_text_unchecked(10));
                    }
                }
                set_active_font_cursor_xy(0x9A, y + 20);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
#endif
            } else {
                set_active_font_cursor_xy(0x9A, y);
                set_active_font_packed_rgba(0x80508080);
                draw_text_at_cursor(buf1);
            }
        } else {
            set_active_font_cursor_xy(0x9A, y);
            if (hasHeld != 0) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor(get_inventory_action_help_text_unchecked(11));
            } else {
                set_active_font_packed_rgba(0x80508080);
#ifndef VERSION_F1_PAL
                draw_text_at_cursor(D_0070DDB8);    /* not on SLES_515.89 */
#endif
            }
        }
        part = D_00720BE1[0];
        if ((part == 1 && D_00720BE2[0] == 0) ||
            (part == 2 && (D_00720BE2[0] == 0 || D_00720BE2[0] == 2))) {
            if (sel->present != 0 && sel->text != NULL) {
                set_active_font_cursor_xy(PAL_INFO_TEXT_X, y + 40);
                set_active_font_packed_rgba(0x80808080);
                if (D_00723EE0[0] == 0) {
                    draw_text_at_cursor(sel->text);
                }
            }
        }
        set_active_font_cursor_xy(0x9A, y);
        set_active_font_packed_rgba(0x80808080);
    } else {
        c = D_00720B84[0];
        if (c != NULL) {
            if (c->present & 1) {
                if (c->name != NULL) {
                    FORMAT_CELL_NAME(buf1, c);
                } else {
                    strcpy(buf1, D_0070DDA0);
                }
            }
            set_active_font_cursor_xy(0x9A, 0x14A);
            set_active_font_packed_rgba(0x80508080);
            draw_text_at_cursor(buf1);
        }
    }
}

/* How many sprites there are in the list (it ends with a negative id). Static and defined before its caller:
   the original keeps the caller's sprite list in a2 across the call.
   Both games. */
static s32 count_sprites(UiSprite *s) {
    s32 n = 0;

    while (s->id >= 0) {
        n++;
        s++;
    }
    return n;
}

#ifdef VERSION_F2
/* Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in
   bright colours. While the quit question is up (or the screen is closing) it draws the question's lines instead.
   File 2 only. */
void draw_options_screen(void) {
    char text[0x88];
    char letter[8]; /* match: the buffer's size sets where it sits in the frame */
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    if ((D_00720BE0->row == 9 && D_00720BE0->phase != 0) || D_00720BE0->row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_00740160;
        } else {
            frame = D_00740000;
        }
        draw_ui_sprites(frame, count_sprites(frame) - 3, -1);
        draw_menu_border();
        set_active_font_packed_rgba(0x80808080);
        y = 0xB4;
        /* match: the loop counter is set before the loop, not in its head */
        line = 0;
        for (; line < 5; line++) {
            if (line == 0 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 1 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line >= 3 && gOptions.scenario == 0x14) {
                y += 0x14;
                continue;
            }
            if (line == 2) {
                set_active_font_cursor_xy(0x136, y);
                if (D_00720BE0->choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    draw_text_at_cursor(D_0070DDB0);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(D_0070DDB0);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                }
            } else {
                if (line >= 3) {
                    set_active_font_packed_rgba(0x80008080);
                }
                set_active_font_cursor_xy(0x96, y);
                draw_text_at_cursor(func_1C1D40()[line]);
                set_active_font_packed_rgba(0x80808080);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_00740160;
    } else {
        frame = D_00740000;
    }
    draw_ui_sprites(frame, count_sprites(frame), -1);
    draw_menu_border();
    labelPos = D_007402C0[0];
    /* match: the row counter is set before the label index, outside the loop head, and the position goes through x and
       y */
    row = 0;
    label = 0;
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0->row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0->row >= 2 && D_00720BE0->row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0->row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0->row >= 6 && D_00720BE0->row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0->row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0->row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0->row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        draw_text_at_cursor(get_in_game_options_text()[label]);
        label++;
    }
    layoutPos = D_007402E0;
    set_active_font_cursor_xy(D_007402E0[0], D_007402E2[0]);
    if (D_00720BE0->row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, get_in_game_options_text()[8]);
    letter[0] = ' ';
    letter[2] = 0;
    letter[1] = (s8)gOptions.buttonType + 'A';
    draw_text_at_cursor(text);
    draw_text_at_cursor(letter);
    buttons = D_00740320[gOptions.buttonType];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    draw_text_at_cursor(get_button_hint_text()[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    draw_text_at_cursor(get_button_hint_text()[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    draw_text_at_cursor(get_button_hint_text()[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0->row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[15]);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (gOptions.vibration != 0) {
        draw_text_at_cursor(get_in_game_options_text()[9]);
    } else {
        draw_text_at_cursor(get_in_game_options_text()[10]);
    }
    valuePos = D_00740300;
    set_active_font_cursor_xy(D_00740300[0], D_00740302[0]);
    if (D_00720BE0->row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[13]);
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    sprintf(text, D_00755260, gOptions.bgmVol);
    draw_text_at_cursor(text);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    if (D_00720BE0->row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[14]);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    sprintf(text, D_00755260, gOptions.seVol);
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    value = gOptions.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_00755268, value);
    } else if (value > 0) {
        sprintf(text, D_00755270, value);
    } else {
        sprintf(text, D_00755260, value / 2);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    if (gOptions.adjustX == 0) {
        sprintf(text, D_00755278, gOptions.adjustX);
    } else if (gOptions.adjustX > 0) {
        sprintf(text, D_00755280, gOptions.adjustX);
    } else {
        sprintf(text, D_00755288, gOptions.adjustX);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    value = gOptions.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_00755290, value);
    } else if (value > 0) {
        sprintf(text, D_00755298, value);
    } else {
        sprintf(text, D_007552A0, value);
    }
    draw_text_at_cursor(text);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}
#elif defined(VERSION_F1_PAL)
char **func_1C1D40(void); /* the quit question's lines */
char **get_button_hint_text(void); /* the button names */
char **get_in_game_options_text(void); /* the row labels and setting names */

/* Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in
   bright colours. While the quit question is up (or the screen is closing) it draws the question's lines instead.
   SLES_515.89: File 1's screen with its texts taken from the language tables, as File 2 does. */
void draw_options_screen(void) {
    char text[0x88];
    char letter[8]; /* match: the buffer's size sets where it sits in the frame */
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    if ((D_00720BE0->row == 9 && D_00720BE0->phase != 0) || D_00720BE0->row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_006FF350;
        } else {
            frame = D_006FF1F0;
        }
        draw_ui_sprites(frame, count_sprites(frame) - 3, -1);
        draw_menu_border();
        set_active_font_packed_rgba(0x80808080);
        x = 0x96;
        y = 0xB4;
        line = 0;
        for (; line < 5; line++) {
            if (line == 1 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 2 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line == 4) {
                x += 0xA0;
                set_active_font_cursor_xy(x, y);
                if (D_00720BE0->choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    draw_text_at_cursor(D_0070DDB0);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(D_0070DDB0);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                }
            } else {
                /* A line is left free above the fourth line. */
                if (line == 3) {
                    y += 0x14;
                }
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(func_1C1D40()[line]);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_006FF350;
    } else {
        frame = D_006FF1F0;
    }
    draw_ui_sprites(frame, count_sprites(frame), -1);
    draw_menu_border();
    labelPos = D_006FF4B0[0];
    /* match: the row counter is set before the label index, outside the loop head, and the position goes through x and
       y */
    row = 0;
    label = 0;
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0->row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0->row >= 2 && D_00720BE0->row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0->row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0->row >= 6 && D_00720BE0->row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0->row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0->row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0->row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        draw_text_at_cursor(get_in_game_options_text()[label]);
        label++;
    }
    layoutPos = D_006FF4F0;
    set_active_font_cursor_xy(D_006FF4F0[0], D_006FF4F2[0]);
    if (D_00720BE0->row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, get_in_game_options_text()[8]);
    letter[0] = ' ';
    letter[2] = 0;
    letter[1] = (s8)gOptions.buttonType + 'A';
    draw_text_at_cursor(text);
    draw_text_at_cursor(letter);
    buttons = D_006FF540[gOptions.buttonType];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    draw_text_at_cursor(get_button_hint_text()[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    draw_text_at_cursor(get_button_hint_text()[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    draw_text_at_cursor(get_button_hint_text()[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0->row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[15]);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (gOptions.vibration != 0) {
        draw_text_at_cursor(get_in_game_options_text()[9]);
    } else {
        draw_text_at_cursor(get_in_game_options_text()[10]);
    }
    valuePos = D_006FF510;
    set_active_font_cursor_xy(D_006FF510[0], D_006FF512[0]);
    if (D_00720BE0->row == 2) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    if (gOptions.sound == 0) {
        draw_text_at_cursor(get_in_game_options_text()[11]);
    } else {
        draw_text_at_cursor(get_in_game_options_text()[12]);
    }
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    if (D_00720BE0->row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[13]);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    sprintf(text, D_0070DEF0, gOptions.bgmVol);
    draw_text_at_cursor(text);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    if (D_00720BE0->row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[14]);
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    sprintf(text, D_0070DEF0, gOptions.seVol);
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    value = gOptions.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_0070DF08, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF10, value);
    } else {
        sprintf(text, D_0070DEF0, value / 2);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    /* The picture moves the other way on this disc, and sideways in steps of two. */
    value = gOptions.adjustX / 2;
    if (value == 0) {
        sprintf(text, D_0070DF18, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF20, -value);
    } else {
        sprintf(text, D_0070DF28, -value);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[14], valuePos[15]);
    value = gOptions.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_0070DF30, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF38, -value);
    } else {
        sprintf(text, D_0070DF40, -value);
    }
    draw_text_at_cursor(text);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}
#else
/* Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in
   bright colours. While the quit question is up (or the screen is closing) it draws the question's lines instead.
   File 1 only. */
void draw_options_screen(void) {
    /* match: the order of the locals' declarations decides the saved registers */
    char text[0x80];
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    char *split5;
    char *split4;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    if ((D_00720BE0->row == 9 && D_00720BE0->phase != 0) || D_00720BE0->row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_006FF350;
        } else {
            frame = D_006FF1F0;
        }
        draw_ui_sprites(frame, count_sprites(frame) - 3, -1);
        draw_menu_border();
        set_active_font_packed_rgba(0x80808080);
        x = 0x96;
        y = 0xB4;
        /* match: the cut points are held in registers across the loop, set up after the loop counter */
        line = 0;
        /* The answers are five and four bytes on the Japanese disc; the US disc's are a byte shorter. */
        split5 = &text[JP_US(5, 4)];
        split4 = &text[JP_US(4, 3)];
        for (; line < 5; line++) {
            if (line == 1 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 2 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line == 4) {
                x += 0xA0;
                set_active_font_cursor_xy(x, y);
                if (D_00720BE0->choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line]);
                    *split5 = 0;
                    draw_text_at_cursor(text);
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line] + JP_US(5, 4));
                    draw_text_at_cursor(text);
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line]);
                    *split4 = 0;
                    draw_text_at_cursor(text);
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line] + JP_US(4, 3));
                    draw_text_at_cursor(text);
                }
            } else {
#ifdef VERSION_F1_US
                /* The US disc leaves a line free above the fourth line. */
                if (line == 3) {
                    y += 0x14;
                }
#endif
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(D_006FFE90[line]);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_006FF350;
    } else {
        frame = D_006FF1F0;
    }
    draw_ui_sprites(frame, count_sprites(frame), -1);
    draw_menu_border();
    labelPos = D_006FF4B0[0];
    /* match: the row counter is set before the label index, outside the loop head, and the position goes through x and
       y */
    row = 0;
    label = 0;
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0->row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0->row >= 2 && D_00720BE0->row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0->row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0->row >= 6 && D_00720BE0->row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0->row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0->row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0->row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        draw_text_at_cursor(D_006FF4D0[label]);
        label++;
    }
    layoutPos = D_006FF4F0;
    set_active_font_cursor_xy(D_006FF4F0[0], D_006FF4F2[0]);
    if (D_00720BE0->row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, D_0070DEA0);
    text[6] = 0;
    text[5] = (s8)gOptions.buttonType + 'A';
    draw_text_at_cursor(text);
    buttons = D_006FF540[gOptions.buttonType];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    draw_text_at_cursor(D_006FF530[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    draw_text_at_cursor(D_006FF530[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    draw_text_at_cursor(D_006FF530[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0->row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(D_0070DEA8);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (gOptions.vibration != 0) {
        draw_text_at_cursor(D_0070DEB8);
    } else {
        draw_text_at_cursor(D_0070DEC0);
    }
    valuePos = D_006FF510;
    set_active_font_cursor_xy(D_006FF510[0], D_006FF512[0]);
    if (D_00720BE0->row == 2) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    if (gOptions.sound == 0) {
        draw_text_at_cursor(D_0070DEC8);
    } else {
        draw_text_at_cursor(D_0070DED0);
    }
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    if (D_00720BE0->row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(D_0070DEE0);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    sprintf(text, D_0070DEF0, gOptions.bgmVol);
    draw_text_at_cursor(text);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    if (D_00720BE0->row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(D_0070DEF8);
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    sprintf(text, D_0070DEF0, gOptions.seVol);
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    value = gOptions.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_0070DF08, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF10, value);
    } else {
        sprintf(text, D_0070DEF0, value / 2);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    if (gOptions.adjustX == 0) {
        sprintf(text, D_0070DF18, gOptions.adjustX);
    } else if (gOptions.adjustX > 0) {
        sprintf(text, D_0070DF20, gOptions.adjustX);
    } else {
        sprintf(text, D_0070DF28, gOptions.adjustX);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0->row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[14], valuePos[15]);
    value = gOptions.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_0070DF30, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF38, value);
    } else {
        sprintf(text, D_0070DF40, value);
    }
    draw_text_at_cursor(text);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}
#endif

/* Frees every type-four record, then packs the pool so that the used records come first.
   Both games. */
void deactivate_type_four_position_records(void) {
    PosRecord *src;
    PosRecord *dst;
    PosRecordBytes *entry;
    s32 j;
    s32 i;
    PosRecord *slot;

    entry = (PosRecordBytes *)gPositionRecords;
    for (i = 0; i < 64; i++, entry++) {
        if ((entry->type & 0x80) && (entry->type & 0x7F) == 4) {
            deactivate_first_position_record(entry->id);
        }
    }
    slot = gPositionRecords;
    for (i = 0; i < 64; i++, slot++) {
        dst = slot;
        if (!(((PosRecordBytes *)slot)->type & 0x80)) {
            src = slot + 1;
            for (j = i; j < 63; j++) {
                *dst++ = *src++;
            }
            ((PosRecordBytes *)dst)->type = 0;
        }
    }
}

/* The screen position option: how far it goes either way, and its step across. SLES_515.89 goes to 16 by 2. */
#ifdef VERSION_F1_PAL
#define ADJUST_LIMIT 16
#define ADJUST_X_STEP 2
#else
#define ADJUST_LIMIT 10
#define ADJUST_X_STEP 1
#endif

/* Runs one frame of the options screen: moves between rows, changes the selected setting, resets all
   settings to their defaults, and handles the quit question and the closing countdown.
   Both games. */
void update_options_screen(void) {
    OptionsMenu *menu;
    u16 pressed;
    u16 buttons;
    u16 action;
    s32 fromDefault;
    s32 value;
    s32 phase;
    s32 before;

    menu = D_00720BE0;
    /* match: buttons is built before pressed is read into its own variable. */
    buttons = (u16)gMenuPad.repeat | (u16)gMenuPad.pressed;
    pressed = gMenuPad.pressed;
    action = D_0048C020[0];
    switch (D_00720BE0->step) {
    case 0:
        hide_virus_meter();
        menu->step++;
        menu->row = 10;
        menu->phase = 0;
        register_menu_draw();
        break;
    case 1:
        if (get_session_mode_byte() == 1 && (pressed & 0x4000)) {
            close_status_menu();
            gGame.mapOpen = 0;
            load_item_message_files(0);
            return;
        }
        phase = menu->phase;
        if (phase == 0) {
            if (buttons & 1) {
                if (menu->row == 0) {
                    menu->row = 10;
                } else {
                    menu->row--;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 1;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
            if (buttons & 2) {
                if (menu->row == 10) {
                    menu->row = 0;
                } else {
                    menu->row++;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 3;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
        }
        switch (menu->row) {
        case 0:
            if (buttons & 8) {
                if (gOptions.buttonType == 5) {
                    gOptions.buttonType = 0;
                } else {
                    gOptions.buttonType++;
                }
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                if (gOptions.buttonType == 0) {
                    gOptions.buttonType = 5;
                } else {
                    gOptions.buttonType--;
                }
                request_bank_zero_sound_event_two();
            }
            break;
        case 1:
            before = gOptions.vibration;
            if (buttons & 8) {
                gOptions.vibration = (before + 1) & 1;
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                gOptions.vibration = (before - 1) & 1;
                request_bank_zero_sound_event_two();
            }
            if (before != gOptions.vibration && gOptions.vibration == 1) {
                start_pad0_vibration(2);
            }
            break;
        case 2:
            if (buttons & 8) {
                gOptions.sound = (gOptions.sound + 1) & 1;
                apply_stereo_mono_option(gOptions.sound);
                request_bank_zero_sound_event_two();
            } else if (buttons & 4) {
                gOptions.sound = (gOptions.sound - 1) & 1;
                apply_stereo_mono_option(gOptions.sound);
                request_bank_zero_sound_event_two();
            }
            break;
        case 3:
            if ((buttons & 8) && gOptions.bgmVol != 7) {
                gOptions.bgmVol++;
                apply_bgm_volume(gOptions.bgmVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && gOptions.bgmVol != 0) {
                gOptions.bgmVol--;
                apply_bgm_volume(gOptions.bgmVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 4:
            if ((buttons & 8) && gOptions.seVol != 7) {
                gOptions.seVol++;
                apply_se_volume(gOptions.seVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && gOptions.seVol != 0) {
                gOptions.seVol--;
                apply_se_volume(gOptions.seVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 5:
            if (buttons & 8) {
                value = gOptions.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value++;
                    gOptions.brightness = value;
                } else if (fromDefault > 0) {
                    value++;
                    if (value < 0xA4) {
                        gOptions.brightness = value;
                    }
                } else {
                    value += 2;
                    if (value < 0xA4) {
                        gOptions.brightness = value;
                    }
                }
                if (fromDefault != gOptions.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            } else if (buttons & 4) {
                value = gOptions.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value -= 2;
                    gOptions.brightness = value;
                } else if (fromDefault > 0) {
                    value--;
                    if (value > 0x38) {
                        gOptions.brightness = value;
                    }
                } else {
                    value -= 2;
                    if (value > 0x38) {
                        gOptions.brightness = value;
                    }
                }
                if (fromDefault != gOptions.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            }
            break;
        case 6:
            if ((buttons & 8) && gOptions.adjustX < ADJUST_LIMIT) {
                gOptions.adjustX += ADJUST_X_STEP;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && gOptions.adjustX > -ADJUST_LIMIT) {
                gOptions.adjustX -= ADJUST_X_STEP;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 7:
            if ((buttons & 8) && gOptions.adjustY < ADJUST_LIMIT) {
                gOptions.adjustY += 2;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & 4) && gOptions.adjustY > -ADJUST_LIMIT) {
                gOptions.adjustY -= 2;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 8:
            if (action & 0x20) {
                gOptions.buttonType = 0;
                gOptions.vibration = 1;
                gOptions.sound = 0;
                gOptions.bgmVol = 7;
                gOptions.brightness = 0x80;
                gOptions.seVol = 7;
                gOptions.adjustX = 0;
                gOptions.adjustY = 0;
                apply_stereo_mono_option(gOptions.sound);
                apply_bgm_volume(gOptions.bgmVol);
                apply_se_volume(gOptions.seVol);
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_zero();
            }
            break;
        case 9:
            switch ((u8)phase) {
            case 0:
                if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero();
                    menu->phase++;
                    menu->choice = 1;
                }
                break;
            case 1:
                if (buttons & 8) {
                    if (menu->choice == 0) {
                        menu->choice = 1;
                        request_bank_zero_sound_event_two();
                    }
                } else if (buttons & 4) {
                    if (menu->choice == 1) {
                        menu->choice = 0;
                        request_bank_zero_sound_event_two();
                    }
                } else if (action & 0x20) {
                    D_0048C020[0] &= ~0x20;
                    request_bank_zero_sound_event_zero();
                    if (menu->choice == 0) {
                        menu->phase = 10;
                        menu->row = 11;
                    } else {
                        menu->phase = 0;
                    }
                } else if (buttons & 0x10) {
                    request_bank_zero_sound_event_one();
                    menu->phase = 0;
                }
                break;
            }
            break;
        case 10:
            if (action & 0x20) {
                D_0048C020[0] &= ~0x20;
                request_bank_zero_sound_event_zero();
                close_status_menu();
                gGame.mapOpen = 0;
                load_item_message_files(0);
            }
            break;
        case 11:
            if (--menu->phase == 0) {
#ifdef VERSION_F2
                func_0063DA40(&gPlayers[gGame.playerNo]);
#else
                func_00637ED0(&gPlayers[gGame.playerNo]);
#endif
                gGame.unkA7 = 1;
                gGame.unkA6 = 1;
#ifdef VERSION_F2
                gGame.unk2A = 1;
#endif
                close_status_menu();
                if (get_session_mode_byte() == 0) {
                    D_00306659[0] = 1;
                }
            }
            break;
#ifdef VERSION_F2
        case 12:
            if ((u8)phase == 0) {
                if (action & 0x20) {
                    menu->phase = 1;
                }
            } else if (func_1B3820(menu->phase) != 0) {
                menu->phase = 0;
            }
            break;
#endif
        }
        copy_saved_settings();
        break;
    }
}

#ifdef VERSION_F1
/* The suspend question's state, in the menu state at D_00720BE0. */
typedef struct {
    u8 step;               /* 0x0: 0 set-up, 1 asking, 2 saving, 3 done */
    u8 choice;             /* 0x1: the answer under the cursor, 0 yes and 1 no */
#ifdef VERSION_F1_US
    u8 unk2[0x3DE1 - 2];   /* the US menu state is 0xA20 longer before this */
#else
    u8 unk2[0x33C1 - 2];
#endif
    u8 autosave;           /* 0x33C1: gAutosaveOn when the save started */
} SuspendMenu;
#ifdef VERSION_F1_US
extern u16 gOptionsScenario[];
extern u8 gSuspendedFile[];     /* 0x323B0D on v1.01: the suspended game's file plus 1, 0 for none */
s32 func_0034B080();
#endif

extern u8 gHasSuspendedGame[];
extern u8 gAutosaveOn[];
extern char *D_0023B238[2]; /* the two lines of the question */
extern char D_0070DFE0[];   /* "YES" */
extern char D_0070DFE8[];   /* "/NO" */
extern char D_0070DFF0[];   /* "YES/" */
extern char D_0070DFF8[];   /* "NO" */
void func_34E1C0(void); /* submain capture_game_state; game code reaches it by address */
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
s32 McActResult(void);
void load_item_message_files(s32 a);

/* Runs one frame of the suspend question (menu screen 5): asks whether to suspend the game; on yes, saves it to the
   memory card and marks it suspended, on no, closes the menu.
   File 1 only. */
void update_suspend_screen(void) {
    SuspendMenu *menu;
    Ctrl *pad;
    u16 action;
    u32 buttons;

    pad = &gMenuPad;
    menu = (SuspendMenu *)D_00720BE0;
    action = D_0048C020[0];
    switch (D_00720BE0->step) {
    case 0:
        hide_virus_meter();
        register_menu_draw();
        gHasSuspendedGame[0] = 0;
        func_34E1C0();
        menu->choice = 1;
        menu->step++;
    case 1:
        buttons = pad->pressed | pad->repeat;
        if ((buttons & 8) && menu->choice == 0) {
            request_bank_zero_sound_event_two();
            menu->choice = 1;
        } else if ((buttons & 4) && menu->choice == 1) {
            request_bank_zero_sound_event_two();
            menu->choice = 0;
        } else if (action & 0x20) {
            if (menu->choice == 1) {
                request_bank_zero_sound_event_one();
                gGame.unk_C7 = 0;
                gGame.mapOpen = 0;
                close_status_menu();
                load_item_message_files(0);
                return;
            }
            gGame.filesScreenLoaded = 0;
            gGame.itemMessagesLoaded = 0;
            gGame.mapLoaded = 0;
            request_bank_zero_sound_event_zero();
            gHasSuspendedGame[0] = 1;
#ifdef VERSION_F1_US
            gSuspendedFile[0] = func_0034B080(gOptionsScenario[0]) + 1;     /* the US discs note which file */
#endif
            menu->autosave = gAutosaveOn[0];
            func_001C0940(3, 1);
            menu->step++;
        }
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x96, 0xB8);
        draw_text_at_cursor(D_0023B238[0]);
        set_active_font_cursor_xy(0x96, 0xCC);
        draw_text_at_cursor(D_0023B238[1]);
        if (menu->choice == 0) {
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor(D_0070DFE0);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor(D_0070DFE8);
        } else {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor(D_0070DFF0);
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor(D_0070DFF8);
        }
        break;
    case 2:
        if (func_001C0C20() != 0) {
            break;
        }
        if (McActResult() >= 0 && menu->autosave == gAutosaveOn[0]) {
            gGame.unk_C7 = 2;
            menu->step++;
            break;
        }
        gHasSuspendedGame[0] = 0;
#ifdef VERSION_F1_US
        gSuspendedFile[0] = 0;
#endif
        menu->step = 0;
        break;
    case 3:
        break;
    }
}
#endif
