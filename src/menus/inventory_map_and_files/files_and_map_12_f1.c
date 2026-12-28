/* FILE 1 ONLY | menus > inventory map and files > files_and_map_12_f1.c */
/* File 1's item screen: the item and file icon buffers, the icons, counts and action buttons, the item combine and
   the page cycle, and draw_inventory_screen, which draws it all. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "sprite2d.h"

/* SLES_515.89 measures these texts with the text drawer's own count (measure_text_width in main) where the other
   discs call strlen. */
#ifdef VERSION_F1_PAL
s32 measure_text_width();
#define TEXT_LENGTH(s) measure_text_width(s)
#else
#define TEXT_LENGTH(s) strlen(s)
#endif

/* The item icon upload buffer: the icons' colour tables and two packet lists that send them to the GS. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    u32 clutCount;          /* 0x14: how many 256-colour tables */
    s32 start;              /* 0x18: where the buffer begins */
    u8 *clut;               /* 0x1C: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0x20: the two upload packet lists */
    u8 *packetEnd[2];       /* 0x28: where each list ends */
    s32 unk30;
    s32 unk34;
    s32 clutBase;           /* 0x38 */
    s32 unk3C;
    s32 used;               /* 0x40: bytes of the buffer in use */
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} ItemIconBuf;

/* The file icon upload buffer; it sits in the same object, 0xA0 bytes on. */
typedef struct {
    u8 pad0[0xA0];
    u32 clutCount;          /* 0xA0: how many 256-colour tables */
    s32 start;              /* 0xA4: where the buffer begins */
    u8 *clut;               /* 0xA8: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0xAC: the two upload packet lists */
    u8 *packetEnd[2];       /* 0xB4: where each list ends */
    s32 unkBC;
    s32 unkC0;
    s32 clutBase;           /* 0xC4 */
    s32 unkC8;
    s32 used;               /* 0xCC: bytes of the buffer in use */
    s32 unkD0;
} FileIconBuf;

extern ItemIconBuf gMapScreen;
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 D_00720AB8[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern s32 D_00720B34[];
extern s32 D_00720B38[];
extern s32 D_00720B3C[];
extern s32 D_00720B40[];
extern s32 D_00720B44[];
extern s32 D_00720B48[];
extern u8 D_0048C00C[];

/* match: the callee reads only its first two arguments; passing the packet start as a third one puts it in a2, as the
   original has it, and makes the `addiu a1,a2,0x50` come early. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p, u8 *start);
u32 *append_file_clut_upload_reference(u8 *o, u32 *p, u8 *start);

extern DrawObjFull gPlayers[];

/* A map's entry. Left and top are -1, with unk4C, for a map that is not placed in the world. */
typedef struct {
    u8 pad0[0x48];
    s16 size;               /* 0x48 */
    s16 left;               /* 0x4A */
    s16 unk4C;
    s16 top;                /* 0x4E */
    u8 pad50[0x5C - 0x50];
} MapDef;

typedef struct {
    u8 pad0[0x78];
    MapDef *defs;           /* 0x78 */
} MapData;

/* The map screen's view of one map. */
typedef struct {
    u8 pad0[0x14];
    u8 map;                 /* 0x14 */
    u8 pad15[7];
    f32 size;               /* 0x1C */
    f32 scale;              /* 0x20 */
} MapView;

/* The sub-page numbers of the item screen: current and previous. */
typedef struct {
    u8 pad[MENU_AT(0x33BE)];
    u8 cur;
    u8 prev;
    s8 unk33C0;
} SubpageView;

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* One entry of the icon atlas table (8 bytes): the picture's size is at +6 and +7. */
typedef struct {
    u8 pad[6];
    u8 w;
    u8 h;
} AtlasEntry;
extern SubpageView D_00720BE0;
extern u8 D_00723FA0[];
extern u8 gGamePlayerNo[];
extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern s16 D_006FEDC2[];
extern u8 *D_0023BFB4;

/* The menu state's members that the text-bank loader fills (see UiScreen). */
typedef struct {
    u8 pad0[MENU_AT(0x3038)];
    u8 unk3038;
    u8 pad3039[0x3078 - 0x3039];
    s16 unk3078;
    u8 pad307A[0x307E - 0x307A];
    u8 unk307E;
    u8 unk307F;
    u8 pad3080[0x3100 - 0x3080];
    u8 *unk3100;
    u8 *unk3104;
    s8 unk3108;
} UiTail;

void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
s32 disabled_feature_query_zero(s32 slot);
s32 FlagBank_Test(u32 n);
extern volatile u8 D_00389742[];
s8 Item_Combine(u8 ia, u8 ib);
void ItemSlot_PutAway(u8 slot);
void Char_TidyItems(DrawObjFull *o);
void play_bank_sound_default(s32 id, s32 bank);
void mark_own_items_changed(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_zero(void);
s32 rescache_lookup_current(s32 id);
s32 flReloadTexture(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
extern u8 D_00720B81[];
extern u8 D_0070DDC8[];
extern u8 D_00720B80[];
extern u8 D_00723F94[];
extern s16 D_0023B208;

s32 item_shows_count(s32 flags, u16 content);
void draw_held_item_marker(s32 n);
s32 count_sprites(UiSprite *s);
void draw_player_item_panel(s32 player, s32 slot);
void draw_item_action_buttons(void);
void send_item_icon_packets(void);
void func_006B4C70(void);
void draw_item_message(void);
void Inventory_DrawVirusPercent(void);
void draw_item_screen_item_model(void);
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two(void);
s32 get_item_name_text(s32 item);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);

extern u8 *D_006FE520[];        /* per action menu: its action list, ended by 0xFF */
extern s16 D_006FED50[][2];     /* the position of each action's row (x, y) */
extern UiSprite D_006FED70[2];
/* the row's background */
/* a UiSprite: the highlight over the chosen row */
extern u8 D_00720B82[];         /* the chosen row */
extern u8 D_00720BA0[];         /* the popup is open */
extern u8 D_00720BA1[];         /* which action menu */
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
u8 *get_inventory_menu_label(s32 n);
void draw_text_at_cursor(u8 *text);

/* Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload
   the picture's colour tables, whose alpha is halved first in video mode 2; returns the first free address, aligned to
   64 bytes. `clutBase` is the GS address the colour tables go to.
   File 1 only. */
#ifdef VERSION_F1_PAL
extern s32 gScreenDataEntries[];    /* SLES_515.89: the loaded screen data's entries, as in File 2 */
#endif

u8 *D_006FE520[20] = {
    (u8 *)0x23b1b0, (u8 *)0x23b1b0, (u8 *)0x23b1b8, (u8 *)0x23b1c0, (u8 *)0x23b1c4, (u8 *)0x23b1b0, (u8 *)0x23b1c8,
    (u8 *)0x23b1cc, (u8 *)0x23b1d0, (u8 *)0x23b1d4, (u8 *)0x23b1d8, (u8 *)0x23b1e0, (u8 *)0x23b1e8, (u8 *)0x23b1f0,
    (u8 *)0x23b1f4, (u8 *)0x23b1f8, (u8 *)0x23b1fc, (u8 *)0x23b200, NULL, NULL,
};

AtlasEntry D_006FE570[66] = {
    { { 0, 0, 0, 0, 0, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0x40, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0x80, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0xC0, 0 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0, 0x40 }, 0x38, 0x38 },
    { { 0, 0, 0, 0, 0x38, 0x40 }, 0x38, 0x38 },
    { { 0, 0, 0, 0, 0x70, 0x40 }, 0x38, 0x40 },
    { { 0, 0, 0, 0, 0xA8, 0x40 }, 0x40, 0x40 },
    { { 0, 0, 0, 0, 0, 0x78 }, 0x70, 0x28 },
    { { 0, 0, 0, 0, 0, 0xA0 }, 0x70, 0x18 },
    { { 0, 0, 0, 0, 0, 0xB8 }, 0x70, 0x18 },
    { { 0, 0, 0, 0, 0, 0xD0 }, 0x50, 0x18 },
    { { 0, 0, 0, 0, 0, 0xE8 }, 0x50, 0x18 },
    { { 0, 0, 0, 0, 0x70, 0xC0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0x98, 0xC0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xD0 }, 0x38, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xE0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0x80, 0xF0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xF0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x60, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x70, 0xD0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x50, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x60, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0x70, 0xE0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xB0, 0x90 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xC8, 0xA0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xD0 }, 0x20, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xE0 }, 0x40, 0x10 },
    { { 0, 0, 0, 0, 0xC8, 0xB0 }, 0x30, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xF0 }, 0x40, 0x10 },
    { { 0, 0, 0, 0, 0xD8, 0xD0 }, 0x28, 0x10 },
    { { 0, 0, 0, 0, 0xB8, 0xC0 }, 0x30, 0x10 },
    { { 3, 0, 0, 0, 0, 0 }, 0x38, 0x10 },
    { { 3, 0, 0, 0, 0, 0x20 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0x38, 0 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0x28, 0x20 }, 0x28, 0x10 },
    { { 3, 0, 0, 0, 0, 0x10 }, 0x68, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x40 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x50 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x60 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xE8, 0x70 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x70 }, 8, 0x10 },
    { { 0, 0, 0, 0, 0xF8, 0x70 }, 8, 0x10 },
    { { 3, 0, 0, 0, 0, 0x30 }, 0x80, 0x10 },
    { { 3, 0, 0, 0, 0, 0x40 }, 0x58, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0x90 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xE0, 0x90 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xF0, 0xC0 }, 0x10, 0x10 },
    { { 0, 0, 0, 0, 0xA8, 0xF0 }, 8, 8 },
    { { 1, 0, 0, 0, 0, 0 }, 0x60, 0x60 },
    { { 1, 0, 0, 0, 0x60, 0 }, 0x10, 0x60 },
    { { 1, 0, 0, 0, 0x70, 0 }, 0x78, 0x30 },
    { { 1, 0, 0, 0, 0xE8, 0 }, 0x10, 0x30 },
    { { 1, 0, 0, 0, 0, 0x60 }, 0x80, 0x80 },
    { { 1, 0, 0, 0, 0x70, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0x80, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0x90, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0xA0, 0x50 }, 0x10, 0x10 },
    { { 1, 0, 0, 0, 0xB0, 0x50 }, 0x10, 0x10 },
};

UiSprite D_006FE9F0[12] = {
    { 111, 0, 0, 144, 320, 24, 24 },
    { 111, 0, 1, 474, 320, 24, 24 },
    { 113, 0, 0, 144, 392, 24, 24 },
    { 113, 0, 1, 474, 392, 24, 24 },
    { 112, 0, 0, 168, 323, 306, 91 },
    { 112, 0, 0, 145, 344, 23, 49 },
    { 112, 0, 0, 474, 344, 23, 49 },
    { 56, 0, 0, 80, 320, 96, 96 },
    { 57, 0, 0, 176, 320, 288, 96 },
    { 56, 0, 1, 464, 320, 96, 96 },
    { -1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_006FEA80[6] = {
    { 58, 0, 0, 80, 280, 120, 45 },
    { 59, 0, 0, 200, 280, 240, 45 },
    { 58, 0, 1, 440, 280, 120, 45 },
    { 70, 0, 0, 464, 296, 28, 12 },
    { 70, 0, 0, 136, 296, 28, 12 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

UiSprite D_006FEAD0[8] = {
    { 12, 0, 0, 200, 24, 80, 24 },
    { 13, 0, 0, 222, 28, 40, 16 },
    { 12, 0, 0, 280, 24, 80, 24 },
    { 15, 0, 0, 293, 28, 56, 16 },
    { 12, 0, 0, 360, 24, 80, 24 },
    { 14, 0, 0, 385, 28, 32, 16 },
    { 11, 0, 0, 160, 24, 80, 24 },
    { -1, 0, 0, 0, 0, 0, 0 },
};

s16 D_006FED50[8][2] = {
    { 396, 96 },
    { 396, 120 },
    { 396, 144 },
    { 396, 168 },
    { 396, 192 },
    { 396, 216 },
    { 0, 0 },
    { 0, 0 },
};

s16 D_006FEDC0[16] = {
    526, 126, 576, 126, 526, 176, 576, 176, 576, 240, 0, 0, 0, 0, 0, 0,
};

UiSprite D_006FEDE0[4] = {
    { 60, 0, 0, 20, 304, 128, 128 },
    { 60, 0, 0, 492, 304, 128, 128 },
    { -1, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

u8 D_0070DBF0[32] = {
    60, 99, 50, 62, 37, 115, 60, 99, 55, 62, 130, 240,
    147, 252, 142, 232, 130, 181, 130, 189, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

u8 D_0070DC10[32] = {
    0x59, 0x6F, 0x75, 0x27, 0x76, 0x65, 0x20, 0x67, 0x6F, 0x74, 0x20, 0x22, 0x3C, 0x63, 0x32, 0x3E, 0x25, 0x73, 0x22,
    0, 0, 0, 0, 0, 0x25, 0x73, 0x25, 0x73, 0, 0, 0, 0,
};

u32 D_006FE780[156] = {
    0x00000001U, 0x101050C0U, 0x00000001U, 0x101050D0U, 0x00000001U, 0x101050E0U, 0x00000001U, 0x101050F0U,
    0x00000001U, 0x0C1C6080U, 0x00000001U, 0x0C346C80U, 0x00000001U, 0x0C347880U, 0x00000001U, 0x0C308480U,
    0x00000001U, 0x0C289080U, 0x00000001U, 0x0C249C80U, 0x00000001U, 0x0C20A880U, 0x00000001U, 0x142860B8U,
    0x00000001U, 0x102078B8U, 0x00000001U, 0x102878D8U, 0x00000001U, 0x104888B8U, 0x00000001U, 0x104898B8U,
    0x00000001U, 0x1060A8A0U, 0x00000001U, 0x1048B8B8U, 0x00000001U, 0x1048C8B8U, 0x00000001U, 0x101060E0U,
    0x00000001U, 0x101060F0U, 0x00000001U, 0x20483070U, 0x00000001U, 0x201030B8U, 0x00000001U, 0x2050E000U,
    0x00000001U, 0x2010E050U, 0x00000001U, 0x1810E860U, 0x00000001U, 0x1818E870U, 0x00000001U, 0x1810E888U,
    0x00000001U, 0x2018D8E8U, 0x00000001U, 0x1010E098U, 0x00000001U, 0x1010E0A8U, 0x00000001U, 0x1010E0B8U,
    0x00000001U, 0x1010F098U, 0x00000001U, 0x1010F0A8U, 0x00000001U, 0x1010F0B8U, 0x00000000U, 0x1009A070U,
    0x00000000U, 0x1009A078U, 0x00000000U, 0x1009A080U, 0x00000000U, 0x1009A088U, 0x00000000U, 0x1009A090U,
    0x00000000U, 0x1009A098U, 0x00000000U, 0x1009A0A0U, 0x00000000U, 0x1008A0A8U, 0x00000000U, 0x1009A0B0U,
    0x00000000U, 0x1009A0B8U, 0x00000001U, 0x1818B880U, 0x00000001U, 0x1010B898U, 0x00000001U, 0x1818D080U,
    0x00000001U, 0x201030C8U, 0x00000001U, 0x201830D8U, 0x00000001U, 0x201030F0U, 0x00000001U, 0x1010D8C8U,
    0x00000001U, 0x1010D8D8U, 0x00000001U, 0x1010E8C8U, 0x00000001U, 0x1010E8D8U, 0x00000002U, 0x18180000U,
    0x00000002U, 0x18181800U, 0x00000002U, 0x40080038U, 0x00000002U, 0x08080018U, 0x00000002U, 0x08082818U,
    0x00000002U, 0x18180020U, 0x00000002U, 0x18181820U, 0x00000002U, 0x10103028U, 0x00000002U, 0x10283000U,
    0x00000003U, 0x10505000U, 0x00000000U, 0x1038B090U, 0x00000003U, 0x104C6000U, 0x00000000U, 0x1810B800U,
    0x00000000U, 0x1810B810U, 0x00000000U, 0x1810B860U, 0x00000000U, 0x1810A000U, 0x00000000U, 0x1810A010U,
    0x00000000U, 0x1810A060U, 0x00000001U, 0x1010C898U, 0x00000001U, 0x1010C8A8U, 0x00000000U, 0x1038E080U,
    0x00000000U, 0x1870B800U, 0x00000000U, 0x00000000U,
};

s32 setup_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    ItemIconBuf *buf = &gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has File 2's form: the picture is already in memory, among the loaded screen data, and only the
       two packet lists go into the buffer. */
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    aligned = gScreenDataEntries[3];
    D_00720AB8[0] = aligned;
    aligned = (aligned + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = aligned;
    if (D_0048C00C[0] == 2) {
#else
    D_00720AB8[0] = base;
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    aligned = (base + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = aligned;
    end = (u8 *)((aligned + (D_00720AB4[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
#endif
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
#ifdef VERSION_F1_PAL
    end = (u8 *)base;
#endif
    listSize = (buf->clutCount * 0x90 + 0x9F + buf->unk44 * 0x120) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unk3C = clutBase + 0x20;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0x20) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0x28) = (s32)append_item_icon_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->unk30 = 0;
    buf->unk34 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
    buf->unk50 = buf->unk4;
    buf->unk58 = 0;
    buf->unk5C = 0;
    buf->unk60 = -2;
    buf->unk64 = 0;
    buf->unk68 = 0x80808080;
#ifdef VERSION_F1_PAL
    return ((u32)end + 0x3F) & ~0x3F;
#else
    return (s32)end;
#endif
}

/* The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the
   first free address after the buffer, aligned to 64 bytes.
   File 1 only. */
s32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    FileIconBuf *buf = (FileIconBuf *)&gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has File 2's form: the picture is already in memory, among the loaded screen data, and only the
       two packet lists go into the buffer. */
    D_00720B34[0] = 0x80;
    D_00720B38[0] = 7;
    D_00720B3C[0] = 0x4000;
    D_00720B40[0] = 7;
    aligned = gScreenDataEntries[2];
    D_00720B44[0] = aligned;
    aligned = (aligned + D_00720B3C[0] * D_00720B38[0] + 0x3F) & ~0x3F;
    D_00720B48[0] = aligned;
    if (D_0048C00C[0] == 2) {
#else
    D_00720B44[0] = base;
    D_00720B34[0] = 0x80;
    D_00720B38[0] = 7;
    D_00720B3C[0] = 0x4000;
    D_00720B40[0] = 7;
    aligned = (base + D_00720B3C[0] * D_00720B38[0] + 0x3F) & ~0x3F;
    D_00720B48[0] = aligned;
    end = (u8 *)((aligned + (D_00720B40[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
#endif
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
#ifdef VERSION_F1_PAL
    end = (u8 *)base;
#endif
    listSize = (buf->clutCount * 0x90 + 0x1BF) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unkC8 = clutBase + 0x40;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0xAC) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0xB4) = (s32)append_file_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->unkD0 = 0;
    buf->unkBC = 0;
    buf->unkC0 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
#ifdef VERSION_F1_PAL
    return ((u32)end + 0x3F) & ~0x3F;
#else
    return (s32)end;
#endif
}

/* Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed.
   File 1 only. */
s32 project_player_to_map_view(MapView *view, s32 player, f32 *out) {
    MapData *map = (MapData *)&gMapScreen;
    MapDef *def;
    s16 left;

    /* match: this test reads through the global, the rest through map */
    if (((MapData *)&gMapScreen)->defs == NULL) {
        return 0;
    }
    def = map->defs;
    def += view->map;
    view->size = def->size;
    left = def->left;
    if (left == -1 && def->unk4C == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->scale * (view->size * ((gPlayers[player].pos[0] - left) / 100.0f));
    out[1] = view->scale * (view->size * ((gPlayers[player].pos[2] - def->top) / 100.0f));
    return 1;
}

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page,
   resets the state of the page it leaves, plays sound 2 of bank 0 and clears the view's unk33C0. Input 0 only clears
   unk33C0.
   File 1 only. */
void cycle_ui_subpage(void) {
    SubpageView *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->prev = v->cur;
        if (v->cur == 2) {
            v->cur = 0;
        } else {
            v->cur++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->unk33C0 = 0;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player.
   File 1 only. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    s32 name;
    s32 x;
    s32 len;

    if (slot == gGamePlayerNo[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = get_item_name_text(item);
        if (gOptions.unk3D == 0) {
            sprintf(D_00720790, D_0070DBF0, name);
        } else {
            sprintf(D_00720790, D_0070DC10, name);
        }
        len = strlen(D_00720790) - 8;
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

/* Combines the item in hand (slot) with the selected inventory item and applies the result: refusal
   sound, the two items merged into one, or one of them consumed.
   File 1 only. */
/* match: D_00389742 (the selected slot) is volatile: the original reads it again for each use instead of
   keeping the first read. */
void combine_selected_items(DrawObjFull *o, u8 *slot) {
    o->itemA = *slot;
    o->itemB = o->extraItems[D_00389742[0]];
    switch (Item_Combine(*slot, o->extraItems[D_00389742[0]])) {
    case 0:
        request_bank_zero_sound_event_three();
        break;
    case 1:
        play_bank_sound_default(5, 0);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        play_bank_sound_default(5, 0);
        if (*slot == o->handItem) {
            ItemSlot_PutAway(*slot);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        *slot = 0;
        o->extraItems[0x1C] = o->extraItems[D_00389742[0]];
        o->extraItems[D_00389742[0]] = 0;
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        play_bank_sound_default(5, 0);
        if (o->extraItems[D_00389742[0]] == o->handItem) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        o->extraItems[D_00389742[0]] = 0;
        if (slot != &o->extraItems[0x1C]) {
            o->extraItems[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent.
   File 1 only. */
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        if (mode == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = n * 0x30;
        s.h = 0x30;
        s.u0 = (id % 5) * 0x30;
        s.v0 = (id / 5) * 0x30;
        s.u1 = s.u0 + 0x30;
        s.v1 = s.v0 + 0x30;
        Sprite2D_DrawTexRectScreen(&s);
    }
}

/* For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with
   append_consecutive_item_icon_uploads, or with draw_item_atlas_icon when the entry's byte 0x4D is
   set. The sixth parameter is passed on unchanged.
   File 1 only. */
void draw_item_icon_entry(s32 unused, s32 x, s32 y, u8 *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e[0] != 0) {
        d = FIELD(e, u8 *, 0x94 + INVCELL_EXTRA);
        if (d != NULL) {
            id = d[1];
            if (id != 0xFF) {
                b = d[0];
                n = d[2];
                if (e[0x4D] == 0) {
                    append_consecutive_item_icon_uploads(id, b, n + 1, x, y, mode);
                } else {
                    draw_item_atlas_icon(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}

/* The cell an item screen cursor is on, for the code that draws its frame: set, the player and the cell. */
typedef struct {
    s16 on;
    s16 player;
    u8 pad4[4];
    InvCell *cell;
} CursorMark;

extern CursorMark D_00723EC8;       /* the item cursor */
extern CursorMark D_00723ED4;       /* the second cursor, while unk3038 is 2 */
extern u32 D_00723EB4[];            /* the icon texture */
extern s16 D_0023B210[4];           /* each row's y */
extern u16 D_0023B220[4];           /* each panel's name x */
extern s16 D_006FF150[];            /* by panel, the x of its two columns */
extern u8 D_006FFC21[];             /* by character, two bytes: the second is how many storage cells it has, plus 1 */
void set_active_font_palette_index(s32 clut);
void draw_local_extra_storage_icon(DrawObjFull *o);

/* Draws a player's panel on the item screen, in panel slot `slot`: the player's name and its pockets, two to a row (a
   cell flagged 0x80 takes a whole row), marking the cursor's cells when the panel is the one shown. The local player
   in storage mode gets the room's storage instead (nine cells to a step for character 7).
   File 1 only. */
void draw_player_item_grid(s32 player, s32 slot) {
    s32 rows2;
    s32 col;
    DrawObjFull *o;
    CursorMark *mark2;
    s32 row;
    s32 rows;
    s32 i;
    InvCell *c;
    CursorMark *mark;
    s32 name;
    s32 on;
    u8 n;

    o = &gPlayers[player];
    c = D_0023BFBC->items[player];
    mark = &D_00723EC8;
    mark2 = &D_00723ED4;

    set_font_square_size(15);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    name = player * 10;
    if (strlen(D_0023BFBC->unk310E + name) != 0) {
        set_active_font_cursor_xy(D_0023B220[slot], 0x3A);
        draw_text_at_cursor(D_0023BFBC->unk310E + name);
    }
    if (D_00720B81[0] != 1 || player != gGamePlayerNo[0]) {
        n = D_0023BFBC->unk3109[player];
        rows = n / 2;
        if (n % 2 != 0) {
            rows++;
        }
        flSetRenderState(4, D_00723EB4[0]);
        set_font_square_size(0x12);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80508080);
        if (player == D_0023BFBC->sel) {
            mark->on = 0;
            mark2->on = 0;
        }
        for (row = 0, i = 0; row < rows; row++) {
            for (col = 0;; col++, c++) {
                on = 0;
                if (player == D_0023BFBC->sel) {
                    if (player == D_0023BFBC->sel && i == D_0023BFBC->cursor) {
                        on = 1;
                        mark->on = on;
                        mark->player = player;
                        mark->cell = c;
                    }
                    if (((UiTail *)D_0023BFBC)->unk3038 == 2 && D_0023BFBC->slot == i) {
                        on = 1;
                        mark2->on = on;
                        mark2->player = player;
                        mark2->cell = c;
                    }
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on,
                                     player == D_0023BFBC->sel);
                i++;
                if ((col == 0 && (c->present & 0x80)) || col == 1) {
                    break;
                }
            }
            c++;
        }
        draw_local_extra_storage_icon(o);
        return;
    }
    rows2 = (D_006FFC21[o->character * 2] - 1) / 2;
    flSetRenderState(4, D_00723EB4[0]);
    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80508080);
    c = D_0023BFBC->storage;
    c++;
    if (o->character != 7) {
        for (row = 0, i = 0; row < rows2; row++) {
            for (col = 0;; col++, c++) {
                on = 0;
                if (i == D_0023BFBC->cursor) {
                    on = 1;
                    mark->on = on;
                    mark->player = player;
                    mark->cell = c;
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on, 1);
                i++;
                if (col == 1) {
                    break;
                }
            }
            c++;
        }
    } else {
        for (row = 0, i = 0; row < rows2; row++) {
            for (col = 0;; col++) {
                on = 0;
                if (i == D_0023BFBC->cursor) {
                    on = 1;
                    mark->on = on;
                    mark->player = player;
                    mark->cell = c;
                }
                draw_item_icon_entry(col, D_006FF150[i % 2 + slot * 2], D_0023B210[i / 2], (u8 *)c, on, 1);
                c += 9;
                i++;
                if (col == 1) {
                    break;
                }
            }
        }
    }
}
/* Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading
   zeros; an all-zero string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y
   per index.
   File 1 only. */
void draw_item_count_digits(s32 idx, s8 *digits) {
    UiSprite s;
    s32 started;

    s.id = 0x65;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDC0[idx * 2];
    s.y = D_006FEDC2[idx * 2];
    started = 0;
    s.w = 10;
    s.h = 16;
    while (*digits != 0) {
        if (started != 0 || *digits != 0x30) {
            started = 1;
            s.id = (s8)(s32)*digits + 0x35;
            draw_ui_sprites(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_ui_sprites(&s, 1, -1);
    }
}

/* Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot),
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead.
   File 1 only. */
void draw_item_counts(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[0x10];

    if (player == gGamePlayerNo[0]) {
        o = &gPlayers[player];
        if (D_00720B81[0] == 0) {
            c = D_0023BFBC->items[player];
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (c->present != 0) {
                    if (item_shows_count(c->flags, c->content) == 1) {
                        sprintf(buf, D_0070DDC8, c->count);
                        draw_item_count_digits(i, (s8 *)buf);
                    }
                    held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                        draw_held_item_marker(i);
                    }
                }
            }
            c = D_0023BFBC->storage;
            if (c->present != 0) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        } else {
            c = D_0023BFBC->storage;
            c++;
            if (o->character == 7) {
                j = 0;
                n = 0;
                do {
                    for (i = 0; i < 9; i++, c++) {
                        if (c->present != 0) {
                            n++;
                        }
                    }
                    if (n != 0) {
                        sprintf(buf, D_0070DDC8, n);
                        draw_item_count_digits(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        }
    }
}

/* Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the
   chosen one.
   File 1 only. */
void draw_item_action_buttons(void) {
    UiSprite row;
    UiSprite highlight;
    s16 x;
    s16 y;
    s32 i;
    u8 *action;
#ifdef VERSION_F1_PAL
    u8 *label;
    s32 len;
#endif
    /* match: the original keeps the addresses of the two sprites' x and y in saved registers. */
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s16 *highlightY;

    if (D_00720BA0[0] == 0) {
        return;
    }
    action = D_006FE520[D_00720BA1[0]];
    if (action == NULL) {
        return;
    }
    if (((UiTail *)D_0023BFBC)->unk3038 < 5) {
        set_font_square_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        row = D_006FED70[0];
        i = 0;
        /* match: declared as bytes, the highlight is copied by halfwords as in the original. */
    highlight = *&D_006FED70[1];
        rowX = &row.x;
        rowY = &row.y;
        highlightX = &highlight.x;
        highlightY = &highlight.y;
        for (; *action != 0xFF; action++, i++) {
            x = D_006FED50[i][0];
            y = D_006FED50[i][1];
            *rowX = x;
            *rowY = y;
            draw_ui_sprites(&row, 1, -1);
            if (D_00720B82[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_ui_sprites(&highlight, 1, -1);
            }
#ifdef VERSION_F1_PAL
            /* SLES_515.89 centres the label in the button, whatever its length. */
            if (D_00720BA1[0] == 9 && *action == 4) {
                label = get_inventory_menu_label(0xB);
            } else {
                label = get_inventory_menu_label(*action - 1);
            }
            len = TEXT_LENGTH(label);
            set_active_font_cursor_xy(x + (0x70 - len * 8) / 2, y + 4);
            draw_text_at_cursor(label);
#else
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (D_00720BA1[0] == 9 && *action == 4) {
                draw_text_at_cursor(get_inventory_menu_label(0xB));
            } else {
                draw_text_at_cursor(get_inventory_menu_label(*action - 1));
            }
#endif
        }
    }
}

/* Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected.
   File 1 only. */
void draw_inventory_screen(void) {
    UiSprite s;
    s32 i;
    UiSprite *p;
    s16 *pw;
    s16 *ph;
    AtlasEntry *e;
    s32 n;
    UiSprite *q;

    if (D_0023BFBC->sel != 0xFF) {
        p = D_006FEA80;
        i = 0;
        pw = &s.w;
        ph = &s.h;
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[gGamePlayerNo[0] + 0x49];
                e = &D_006FE570[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_ui_sprites(&s, 1, 0x80FFFFFF);
            } else {
                draw_ui_sprites(&s, 1, -1);
            }
        }
        draw_ui_sprites(D_006FE9F0, count_sprites(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_sprites(q) - 1;
        draw_ui_sprites(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_ui_sprites(&s, 1, -1);
        draw_ui_sprites(D_006FEDE0, 1, -1);
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                draw_player_item_panel(D_0023BFBC->players[i], i);
            }
        }
        draw_item_action_buttons();
        send_item_icon_packets();
        draw_item_counts(gGamePlayerNo[0]);
        func_006B4C70();
        draw_item_message();
        Inventory_DrawVirusPercent();
        if (D_00723F94[0] != 0) {
            draw_item_screen_item_model();
        }
    }
}

/* Like open_file_by_number, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always
   returns 0 here, so that branch is the one that runs): selects the n-th such entry.
   File 1 only. */
void open_found_file(s32 n) {
    s32 i;
    s32 *p;
    s32 k;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    ((UiTail *)D_0023BFBC)->unk307E = 0;
    ((UiTail *)D_0023BFBC)->unk307F = 0;
    ((UiTail *)D_0023BFBC)->unk3100 = NULL;
#ifdef VERSION_F1_PAL
    *((u8 *)D_0023BFBC + MENU_AT(0x3077)) = 0xFF;    /* SLES_515.89 also keeps the file's number */
#endif
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        p++;
        if (disabled_feature_query_zero(0x5B) == 0) {
            k = 0;
            for (i = 0; i < ((UiTail *)D_0023BFBC)->unk3078; i++) {
                if (FlagBank_Test(i) == 1) {
                    if (k == n) {
#ifdef VERSION_F1_PAL
                        *((u8 *)D_0023BFBC + MENU_AT(0x3077)) = i;
#endif
                        break;
                    }
                    k++;
                }
                p = (s32 *)(base + *p);
            }
        } else {
            for (i = 0; i < n; i++) {
                p = (s32 *)(base + *p);
            }
#ifdef VERSION_F1_PAL
            *((u8 *)D_0023BFBC + MENU_AT(0x3077)) = n;
#endif
        }
        len = p[0];
        flags = p[1];
        from = p[2];
        ((UiTail *)D_0023BFBC)->unk3100 = (u8 *)(p + 3);
        decode_message_text_range((u8 *)D_0023BFBC + MENU_AT(0x3080), base, from, p[3]);
        ((UiTail *)D_0023BFBC)->unk307E = flags & 0xFFFF;
        ((UiTail *)D_0023BFBC)->unk3108 = (flags & 0xFFFF0000) >> 16;
        ((UiTail *)D_0023BFBC)->unk3104 = base + len;
    }
}

/* Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its
   text range to decode_message_text_range; returns 0 when no bank is loaded.
   File 1 only. */
s32 open_file_by_number(s32 n) {
    s32 *p;
    s32 i;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    ((UiTail *)D_0023BFBC)->unk307E = 0;
    ((UiTail *)D_0023BFBC)->unk307F = 0;
    ((UiTail *)D_0023BFBC)->unk3100 = NULL;
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p == NULL) {
        return 0;
    }
    p++;
    for (i = 0; i < n; i++) {
        p = (s32 *)(base + *p);
    }
    len = p[0];
    flags = p[1];
    from = p[2];
    ((UiTail *)D_0023BFBC)->unk3100 = (u8 *)(p + 3);
    decode_message_text_range((u8 *)D_0023BFBC + MENU_AT(0x3080), base, from, p[3]);
    ((UiTail *)D_0023BFBC)->unk307E = flags & 0xFFFF;
    ((UiTail *)D_0023BFBC)->unk3108 = (flags & 0xFFFF0000) >> 16;
    ((UiTail *)D_0023BFBC)->unk3104 = base + len;
#ifdef VERSION_F1_PAL
    *((u8 *)D_0023BFBC + MENU_AT(0x3077)) = n;    /* SLES_515.89 also keeps the file's number */
#endif
    return 1;
}

UiSprite D_006FED70[2] = {
    { 10, 0, 0, 396, 96, 112, 24 },
    { 9, 0, 0, 396, 96, 112, 24 },
};
