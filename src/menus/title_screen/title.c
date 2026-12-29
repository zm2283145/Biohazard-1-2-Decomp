// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | menus > title screen > title.c */
#include "common.h"
#include "menu_ver.h"

/* The US and PAL builds of File 2 keep one more saved option, padded to 8 bytes, in the demo screens' work. */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define SCREEN_MORE 8
#else
#define SCREEN_MORE 0
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define START_SOUND 0x20
#else
#define START_SOUND JP_WEST(0, 0x20)
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define MENU_LEAVE_TIME 0x32
#else
#define MENU_LEAVE_TIME 0x14
#endif
#ifdef VERSION_F2
#define TAG_X JP_US(0x1B0, 0x1A0)
#else
#define TAG_X JP_US(0x1B0, 0x204)
#endif
#include "options.h"
#include "task.h"
#include "sce.h"
#include "system.h"
#include "ps2mem.h"
#include "demopages.h"
#include "demoui.h"

/* A label the code reads by its absolute address. */
extern u8 D_00301D83[];

/* DEMO.BIN: the title screen and its menus, attract mode. Its task runs in slot 4. */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s8 state;           /* 0x00 */
    s8 sub;             /* 0x01 */
    s8 step;            /* 0x02 */
    s8 unk3;            /* 0x03 */
    s8 unk4;            /* 0x04 */
    u8 unk5;
    s8 unk6;            /* 0x06 */
    u8 unk7;
    s16 timer;           /* 0x08: timer */
    s16 unkA;           /* 0x0A */
    u8 cursor;            /* 0x0C */
    u8 unkD[3];
    s32 tex[16];        /* 0x10: texture handles (six from demo_com.tex) */
    u16 held;           /* 0x50 */
    u16 pressed;        /* 0x52 */
    u16 repeat;         /* 0x54: pressed or repeating */
    u16 heldStick;      /* 0x56: with the left stick as the d-pad */
    u16 pressedStick;   /* 0x58 */
    u16 any;            /* 0x5A */
    s32 skip;           /* 0x5C: start was pressed */
    s32 pulsePhase;          /* 0x60 */
    s32 chosenEntry;          /* 0x64 */
    s32 savedChoice;          /* 0x68 */
    s32 unk6C;          /* 0x6C */
    s32 unk70;          /* 0x70 */
#ifdef VERSION_F2
    u8 visible[16];     /* 0x74: menu pictures shown */
    s32 itemTex[16];    /* 0x84: their textures */
#else
    u8 visible[13];     /* 0x74: menu pictures shown */
    u8 unk81[3];
    s32 itemTex[13];    /* 0x84: their textures */
    u8 unkB8[0xC];
#endif
    Sprite2D items[10]; /* 0xC4: 0 background, 1 frame, 2 flash, 3 logo, 4.. the menu entries */
    u8 unk18C[0x204 - 0x18C];
    s16 sel;            /* 0x204: entry being highlighted */
    s16 blink;          /* 0x206 */
    u8 unk208[4];
    s32 unk20C;         /* 0x20C */
    s32 demo;           /* 0x210: attract movie to play next */
    u8 unk214[0x224 - 0x214];
#ifdef VERSION_F2
    s8 f2_unk224[4];    /* File 2's is 0x228 bytes (0x225: func_00550AD0's step) */
#endif
} TitleWork;

#define gTitleWork D_0023BE34    /* the title screen's work, in the Options work memory */
extern TitleWork *gTitleWork;
extern u8 *D_003065F4[];    /* (Options) work memory for the title */
extern u8 D_003065A1[];     /* (Options) */
extern u8 D_003065C3[];     /* (Options) */
extern u8 D_003065BB[];     /* (Options) */
extern u8 D_00306659[];     /* (Options) how the title was entered */
#ifdef VERSION_F2
extern u8 gBootInfo[0x36];
#else
extern u8 gBootInfo[0x30];
#endif
extern u8 D_002F88D1[];

void load_netdnas_overlay(void);
void load_online_overlay(s32 second);   /* US File 1: regional/files_and_disc/overlays_f1.c */
void load_start_sound_bank(void);
#ifdef VERSION_F2
void load_overlay_4_or_6(s32 on);     /* File 2's load_netdnas_overlay takes a flag */
void func_001DAC60(void);       /* File 2's load_start_sound_bank */
#endif
void func_001B69B0(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void load_demo_common_textures(void *p);
void load_font_and_start_text_list(u32 mode);
void release_common_ui_keys_1_to_6(void);
void clear_frame_callbacks(void);
void run_title_frame(Task *t);

#ifndef VERSION_F2
extern u8 D_00560158[];
extern u8 D_00560168[];
extern u8 D_00560918[];
#endif

#ifdef VERSION_F2
u8 D_00558070[16] = {
    0, 1, 1, 2, 2, 2, 3, 3, 2, 2, 3, 3, 3, 2, 3, 2,
};
#else
u8 D_00558070[16] = {
    0, 1, 1, 2, 2, 2, 3, 3, 2, 2, 3, 3, 3, 2, 0, 0,
};

u32 D_005582B0[4] = {
    0x07000701U, 0x01070100U, 0x07010001U, 0x00010100U,
};

u32 D_005582C0[4] = {
    0x02030503U, 0x05020503U, 0x02030503U, 0x02030503U,
};

u32 D_005582D0[4] = {
    0x03070203U, 0x07020703U, 0x07030207U, 0x03020702U,
};

u32 D_005582E0[4] = {
    0x04050604U, 0x06040405U, 0x04060506U, 0x06050504U,
};

u32 D_005582F0[4] = {
    0x06040406U, 0x07000600U, 0x00060607U, 0x00040400U,
};

char D_00560160[16] =
    "TYPE-B\0\0"
    "TYPE-C";

u8 *D_00558300[12] = {
    (u8 *)D_005582B0, (u8 *)D_005582C0, (u8 *)D_005582D0, (u8 *)D_005582E0, (u8 *)D_005582F0, NULL, D_00560158,
    (u8 *)D_00560160, D_00560168, NULL, NULL, NULL,
};

char *D_00558330[48] = {
    "\113\145\166\151\156",
    "\120\056\117\106\106\111\103\105\122",
    "\101\147\145\072\040\063\061",
    "\110\145\151\147\150\164\072\061\070\062\143\155\201\100\127\145\151\147\150\164\072\040\070\071\153\147",
    "\110\145\040\150\141\163\040\141\040\150\151\147\150\055\161\165\141\154\151\164\171\012"
    "\150\141\156\144\147\165\156\040\146\162\157\155\040\164\150\145\040\163\164\141\162\164"
    "\056",
    "\115\141\162\153",
    "\123\056\107\125\101\122\104",
    "\101\147\145\072\040\065\062",
    "\110\145\151\147\150\164\072\061\070\065\143\155\201\100\127\145\151\147\150\164\072\061\060\061\153\147",
    "\110\145\040\151\163\040\163\164\162\157\156\147\040\167\151\164\150\012\156\157\156\055"
    "\147\165\156\040\167\145\141\160\157\156\163\056",
    "\112\151\155",
    "\123\125\102\127\101\131\040\123\124\101\106\106",
    "\101\147\145\072\040\062\064",
    "\110\145\151\147\150\164\072\061\067\066\143\155\201\100\127\145\151\147\150\164\072\040\067\060\153\147",
    "\110\145\040\167\151\154\154\040\162\141\162\145\154\171\040\142\145\012\141\164\164\141"
    "\143\153\145\144\040\142\171\040\145\156\145\155\151\145\163\056",
    "\107\145\157\162\147\145",
    "\104\117\103\124\117\122",
    "\101\147\145\072\040\063\071",
    "\110\145\151\147\150\164\072\061\067\071\143\155\201\100\127\145\151\147\150\164\072\040\067\071\153\147",
    "\110\145\040\143\141\156\040\143\162\145\141\164\145\040\155\141\156\171\012\164\171\160"
    "\145\163\040\157\146\040\155\145\144\151\143\151\156\145\163\056",
    "\104\141\166\151\144",
    "\120\114\125\115\102\105\122",
    "\101\147\145\072\165\156\153\156\157\167\156",
    "\110\145\151\147\150\164\072\061\070\065\143\155\201\100\127\145\151\147\150\164\072\040\071\062\153\147",
    "\110\145\040\143\141\156\040\143\162\145\141\164\145\040\156\145\167\012\167\145\141\160"
    "\157\156\163\040\167\151\164\150\040\164\157\157\154\163\056",
    "\101\154\171\163\163\141",
    "\122\105\120\117\122\124\105\122",
    "\101\147\145\072\040\062\070",
    "\110\145\151\147\150\164\072\061\067\066\143\155\201\100\127\145\151\147\150\164\072\040\066\062\153\147",
    "\123\150\145\040\151\163\040\141\040\155\141\163\164\145\162\012\157\146\040\165\156\154"
    "\157\143\153\151\156\147\040\164\150\151\156\147\163\056",
    "\131\157\153\157",
    "\123\124\125\104\105\116\124",
    "\101\147\145\072\040\062\060",
    "\110\145\151\147\150\164\072\061\066\063\143\155\201\100\127\145\151\147\150\164\072\040\065\070\153\147",
    "\123\150\145\040\143\141\156\040\150\157\154\144\040\155\157\162\145\012\151\164\145\155"
    "\163\040\141\164\040\157\156\143\145\056",
    "\103\151\156\144\171",
    "\127\101\111\124\122\105\123\123",
    "\101\147\145\072\040\062\064",
    "\110\145\151\147\150\164\072\061\067\065\143\155\201\100\127\145\151\147\150\164\072\040\066\064\153\147",
    "\123\150\145\040\143\141\156\040\150\145\141\154\040\150\145\162\012\146\162\151\145\156\144\163\056",
    "",
    "\116\120\103",
    "\101\147\145\072\040\077",
    "\110\145\151\147\150\164\072\040\077\040\040\040\201\100\127\145\151\147\150\164\072\040\077\040\040\040",
    "\077\077\077",
    NULL,
    NULL,
    NULL,
};

s16 D_005583F0[5][3] = {
    { 64, 276, 36 },
    { 224, 291, 20 },
    { 64, 313, 20 },
    { 64, 333, 20 },
    { 64, 353, 20 },
};

char D_005604F8[] = "\nR001 J's\203o\201[";    /* J's Bar */

char D_00560510[32] = "\nR035 \213\311\212\246\202\314\214\244\213\206\217\212";

char D_00560530[32] = "\nR028 \214\214\202\360\222\307\202\244\223G";

char D_00560550[24] = "\nR002 \203\206\201[\203X\203C\203\223";

char D_00560568[] = "\nR041 \203\217\203N\203`\203\223";    /* Vaccine */

char *D_00558410[8] = {
    (char *)D_005604F8, (char *)D_00560510, (char *)D_00560530, (char *)D_00560550, (char *)D_00560568, NULL, NULL,
    NULL,
};

/* The frame for an empty save slot. */
UiDef D_00558494 __attribute__((aligned(4))) = { 5, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 };

/* Pictures copied to the select screen starting at element 35. Page 0xFF ends the list. */
UiDef D_005584A8[65] __attribute__((aligned(4))) = {
    { 0, 0, 0, 0, 192, 32, 256, 32, 0, 192, 240, 32 },
    { 5, 1, 0, 0, 72, 192, 40, 40, 80, 464, 40, 40 },
    { 5, 1, 1, 0, 368, 192, 40, 40, 80, 464, 40, 40 },
    { 5, 0, 0, 0, 32, 404, 128, 24, 0, 416, 128, 24 },
    { 5, 0, 0, 0, 200, 404, 72, 24, 0, 488, 72, 24 },
    { 5, 0, 0, 0, 296, 404, 144, 24, 0, 368, 144, 24 },
    { 5, 0, 0, 0, 464, 404, 144, 24, 0, 392, 144, 24 },
    { 5, 0, 0, 0, 58, 264, 32, 32, 64, 192, 32, 32 },
    { 5, 0, 0, 0, 58, 360, 32, 32, 64, 256, 32, 32 },
    { 5, 0, 0, 0, 558, 264, 32, 32, 96, 192, 32, 32 },
    { 5, 0, 0, 0, 558, 360, 32, 32, 96, 256, 32, 32 },
    { 5, 0, 0, 0, 90, 275, 468, 106, 72, 224, 32, 32 },
    { 5, 0, 0, 0, 58, 296, 32, 64, 64, 216, 32, 32 },
    { 5, 0, 1, 0, 558, 296, 32, 64, 64, 216, 32, 32 },
    { 5, 0, 0, 0, 58, 264, 32, 32, 0, 192, 32, 32 },
    { 5, 0, 0, 0, 58, 360, 32, 32, 0, 256, 32, 32 },
    { 5, 0, 0, 0, 558, 264, 32, 32, 32, 192, 32, 32 },
    { 5, 0, 0, 0, 558, 360, 32, 32, 32, 256, 32, 32 },
    { 5, 0, 0, 0, 90, 264, 468, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 1, 90, 360, 468, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 1, 58, 296, 32, 32, 0, 224, 32, 32 },
    { 5, 0, 0, 1, 58, 328, 32, 32, 0, 224, 32, 32 },
    { 5, 0, 0, 1, 558, 296, 32, 32, 32, 224, 32, 32 },
    { 5, 0, 0, 1, 558, 328, 32, 32, 32, 224, 32, 32 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 404, 176, 24, 0, 296, 176, 24 },
    { 5, 0, 0, 0, 320, 404, 112, 24, 0, 320, 112, 24 },
    { 5, 0, 0, 0, 560, 136, 24, 24, 224, 418, 24, 24 },
    { 5, 0, 0, 0, 560, 348, 24, 24, 224, 488, 24, 24 },
    { 5, 0, 0, 0, 560, 160, 24, 188, 224, 442, 24, 46 },
    { 5, 0, 0, 0, 566, 154, 16, 64, 208, 448, 16, 64 },
    { 5, 0, 0, 0, 32, 48, 32, 32, 64, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 368, 32, 32, 64, 246, 32, 32 },
    { 5, 0, 0, 0, 576, 48, 32, 32, 96, 192, 32, 32 },
    { 5, 0, 0, 0, 576, 368, 32, 32, 96, 256, 32, 32 },
    { 5, 0, 0, 0, 40, 80, 560, 292, 74, 224, 16, 32 },
    { 5, 0, 0, 0, 64, 48, 512, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 360, 512, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 32, 48, 32, 32, 0, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 368, 32, 32, 0, 256, 32, 32 },
    { 5, 0, 0, 0, 576, 48, 32, 32, 32, 192, 32, 32 },
    { 5, 0, 0, 0, 576, 368, 32, 32, 32, 256, 32, 32 },
    { 5, 0, 0, 0, 32, 80, 32, 288, 0, 224, 32, 16 },
    { 5, 0, 1, 0, 576, 80, 32, 288, 0, 224, 32, 16 },
    { 5, 0, 0, 0, 64, 48, 512, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 1, 64, 368, 512, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 0, 56, 72, 152, 24, 0, 0, 152, 24 },
    { 5, 0, 0, 0, 56, 72, 256, 24, 0, 24, 256, 24 },
    { 5, 0, 0, 0, 56, 72, 144, 24, 0, 48, 144, 24 },
    { 5, 0, 0, 0, 56, 72, 152, 24, 0, 72, 152, 24 },
    { 5, 0, 0, 0, 56, 72, 248, 24, 0, 96, 248, 24 },
    { 5, 0, 0, 0, 56, 102, 528, 32, 128, 464, 16, 16 },
    { 5, 0, 0, 0, 64, 108, 190, 24, 0, 122, 190, 24 },
    { 5, 0, 0, 0, 372, 66, 56, 16, 0, 144, 56, 16 },
    { 5, 0, 0, 0, 426, 66, 48, 16, 64, 144, 48, 16 },
    { 5, 0, 0, 0, 460, 66, 40, 16, 128, 144, 40, 16 },
    { 5, 0, 0, 0, 506, 66, 64, 16, 192, 144, 64, 16 },
    { 5, 0, 0, 0, 372, 82, 56, 16, 0, 160, 56, 16 },
    { 5, 0, 0, 0, 426, 82, 64, 16, 64, 160, 64, 16 },
    { 5, 0, 0, 0, 480, 82, 48, 16, 128, 160, 48, 16 },
    { 5, 0, 0, 0, 534, 82, 56, 16, 192, 160, 56, 16 },
    { 5, 0, 0, 0, 319, 66, 48, 32, 128, 432, 48, 32 },
    { 0xFF },
};

/* Continuation of the character selection pictures after the 18 entries at D_005589C0. */
UiDef D_00558B28[76] __attribute__((aligned(4))) = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 5, 1, 0, 0, 16, 154, 40, 40, 80, 464, 40, 40 },
    { 5, 1, 1, 0, 594, 154, 40, 40, 80, 464, 40, 40 },
    { 5, 0, 0, 0, 32, 404, 160, 24, 0, 344, 160, 24 },
    { 5, 0, 0, 0, 208, 404, 112, 24, 0, 440, 112, 24 },
    { 5, 0, 0, 0, 328, 404, 72, 24, 0, 488, 72, 24 },
    { 5, 0, 0, 0, 400, 404, 144, 24, 0, 368, 144, 24 },
    { 5, 0, 0, 0, 560, 404, 72, 24, 0, 464, 72, 24 },
    { 5, 0, 0, 0, 32, 264, 32, 32, 64, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 376, 32, 32, 64, 256, 32, 32 },
    { 5, 0, 0, 0, 352, 264, 32, 32, 96, 192, 32, 32 },
    { 5, 0, 0, 0, 352, 376, 32, 32, 96, 256, 32, 32 },
    { 5, 0, 0, 0, 40, 296, 336, 80, 96, 224, 16, 32 },
    { 5, 0, 0, 0, 64, 264, 288, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 376, 288, 32, 88, 256, 16, 32 },
    { 5, 0, 0, 0, 32, 264, 32, 32, 0, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 376, 32, 32, 0, 256, 32, 32 },
    { 5, 0, 0, 0, 352, 264, 32, 32, 32, 192, 32, 32 },
    { 5, 0, 0, 0, 352, 376, 32, 32, 32, 256, 32, 32 },
    { 5, 0, 0, 0, 32, 296, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 312, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 328, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 344, 16, 16, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 32, 360, 16, 17, 0, 224, 16, 16 },
    { 5, 0, 0, 0, 352, 296, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 312, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 328, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 344, 32, 16, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 352, 360, 32, 17, 32, 224, 32, 16 },
    { 5, 0, 0, 0, 64, 264, 288, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 376, 288, 32, 24, 256, 16, 32 },
    { 5, 0, 0, 0, 56, 312, 304, 2, 80, 504, 40, 2 },
    { 5, 0, 0, 0, 204, 230, 16, 16, 176, 480, 16, 16 },
    { 5, 0, 0, 0, 204, 254, 16, 16, 176, 496, 16, 16 },
    { 5, 0, 0, 0, 128, 404, 176, 24, 0, 296, 176, 24 },
    { 5, 0, 0, 0, 320, 404, 112, 24, 0, 320, 112, 24 },
    { 5, 0, 0, 0, 560, 136, 24, 24, 224, 418, 24, 24 },
    { 5, 0, 0, 0, 560, 348, 24, 24, 224, 488, 24, 24 },
    { 5, 0, 0, 0, 560, 160, 24, 188, 224, 442, 24, 46 },
    { 5, 0, 0, 0, 566, 154, 16, 64, 208, 448, 16, 64 },
    { 5, 0, 0, 0, 32, 48, 32, 32, 64, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 368, 32, 32, 64, 246, 32, 32 },
    { 5, 0, 0, 0, 576, 48, 32, 32, 96, 192, 32, 32 },
    { 5, 0, 0, 0, 576, 368, 32, 32, 96, 256, 32, 32 },
    { 5, 0, 0, 0, 40, 80, 560, 292, 74, 224, 16, 32 },
    { 5, 0, 0, 0, 64, 48, 512, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 64, 360, 512, 32, 88, 192, 16, 32 },
    { 5, 0, 0, 0, 32, 48, 32, 32, 0, 192, 32, 32 },
    { 5, 0, 0, 0, 32, 368, 32, 32, 0, 256, 32, 32 },
    { 5, 0, 0, 0, 576, 48, 32, 32, 32, 192, 32, 32 },
    { 5, 0, 0, 0, 576, 368, 32, 32, 32, 256, 32, 32 },
    { 5, 0, 0, 0, 32, 80, 32, 288, 0, 224, 32, 16 },
    { 5, 0, 1, 0, 576, 80, 32, 288, 0, 224, 32, 16 },
    { 5, 0, 0, 0, 64, 48, 512, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 1, 64, 368, 512, 32, 24, 192, 16, 32 },
    { 5, 0, 0, 0, 56, 72, 152, 24, 0, 0, 152, 24 },
    { 5, 0, 0, 0, 56, 72, 256, 24, 0, 24, 256, 24 },
    { 5, 0, 0, 0, 56, 72, 144, 24, 0, 48, 144, 24 },
    { 5, 0, 0, 0, 56, 72, 152, 24, 0, 72, 152, 24 },
    { 5, 0, 0, 0, 56, 72, 248, 24, 0, 96, 248, 24 },
    { 5, 0, 0, 0, 56, 102, 528, 32, 128, 464, 16, 16 },
    { 5, 0, 0, 0, 64, 108, 190, 24, 0, 122, 190, 24 },
    { 5, 0, 0, 0, 372, 66, 56, 16, 0, 144, 56, 16 },
    { 5, 0, 0, 0, 426, 66, 48, 16, 64, 144, 48, 16 },
    { 5, 0, 0, 0, 460, 66, 40, 16, 128, 144, 40, 16 },
    { 5, 0, 0, 0, 506, 66, 64, 16, 192, 144, 64, 16 },
    { 5, 0, 0, 0, 372, 82, 56, 16, 0, 160, 56, 16 },
    { 5, 0, 0, 0, 426, 82, 64, 16, 64, 160, 64, 16 },
    { 5, 0, 0, 0, 480, 82, 48, 16, 128, 160, 48, 16 },
    { 5, 0, 0, 0, 534, 82, 56, 16, 192, 160, 56, 16 },
    { 5, 0, 0, 0, 319, 66, 48, 32, 128, 432, 48, 32 },
    { 0xFF },
};

s16 D_005594F0[12][2] = {
    { 40, 106 },
    { 112, 106 },
    { 184, 106 },
    { 256, 106 },
    { 328, 106 },
    { 400, 106 },
    { 472, 106 },
    { 544, 106 },
    { 640, 106 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

/* Costume arrow positions for the two screen layouts. */
s16 D_00559520[2][5] = {
    { 72, 0, 248, 336, 496 },
    { 24, 192, 312, 392, 544 },
};

Sprite2D D_005595B0 = { 96, 0, 416, 384, 0xFFFFFFFFU, 0, 0, 256, 256 };

char D_005605A0[32] = "\222\206\222f\203f\201[\203^\202\252\221\266\215\335\202\265\202\334\202\267\201B";

char D_005605C0[48] = "\222\206\222f\203f\201[\203^\202\251\202\347\203Q\201[\203\200\202\360\215\304"
    "\212J\202\265\202\334\202\267\202\251\201H";

char D_005605F0[48] = "\215\304\212J\202\267\202\351\202\306\222\206\222f\203f\201[\203^\202\315\217"
    "\301\213\216\202\263\202\352\202\334\202\267\201B";

char D_00560620[48] = "(\201u\202\242\202\242\202\246\201v\202\305\202\340\222\206\222f\203f\201[\203^"
    "\202\315\217\301\213\216\202\263\202\352\202\334\202\267)";

char D_00560650[32] = "\220V\202\275\202\311\203V\203i\203\212\203I\202\360\216n\202\337\202\351\202"
    "\275\202\337\202\311";

char D_00560670[48] = "\222\206\222f\203f\201[\203^\202\360\217\301\213\216\202\265\202\334\202\267"
    "\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";

char *D_005595D0[8] = {
    (char *)D_005605A0, (char *)D_005605C0, (char *)D_005605F0, (char *)D_00560620, (char *)D_00560650,
    (char *)D_00560670, NULL, NULL,
};

char D_00560910[16] =
    "EASY\0\0\0\0"
    "HARD";

char D_00560920[16] = "VERY HARD";

char *D_00559620[4] = {
    (char *)D_00560910, (char *)D_00560158, (char *)D_00560918, (char *)D_00560920,
};

char *D_00559630[4] = {
    (char *)D_00560910, (char *)D_00560158, (char *)D_00560918, (char *)D_00560920,
};
#endif

u8 D_0055A400[160] = {
    23, 0, 0, 0, 232, 0, 230, 0, 16, 0, 16, 0,
    23, 0, 0, 1, 136, 1, 230, 0, 16, 0, 16, 0,
    25, 0, 0, 0, 232, 0, 134, 1, 16, 0, 16, 0,
    25, 0, 0, 1, 136, 1, 134, 1, 16, 0, 16, 0,
    24, 0, 0, 0, 248, 0, 230, 0, 144, 0, 16, 0,
    27, 0, 0, 0, 232, 0, 246, 0, 16, 0, 144, 0,
    28, 0, 0, 0, 136, 1, 246, 0, 16, 0, 144, 0,
    26, 0, 0, 0, 248, 0, 134, 1, 144, 0, 16, 0,
    29, 0, 0, 0, 248, 0, 246, 0, 144, 0, 144, 0,
    37, 0, 0, 0, 128, 0, 160, 1, 16, 0, 16, 0,
    57, 0, 0, 0, 96, 1, 160, 1, 22, 0, 20, 0,
    39, 0, 0, 0, 122, 1, 158, 1, 24, 0, 24, 0,
    56, 0, 0, 0, 130, 1, 164, 1, 8, 0, 16, 0,
    0, 0, 0, 0,
};

#ifdef VERSION_F2
/* Title, background, logo and menu choices. */
Sprite2D gTitleSprites[14] = {
    { 50, 96, 540, 256, 0xFFFFFFFF, 0, 0, 512, 256 },
    { 0, 48, 640, 352, 0xFFFFFFFF, 0, 0, 512, 352 },
    { 80, 96, 479, 160, 0xFFFFFFFF, 0, 352, 479, 512 },
    { 156, 400, 336, 16, 0xFFFFFFFF, 0, 384, 336, 400 },
    { 256, 280, 128, 20, 0xFFFFFFFF, 0, 432, 128, 452 },
    { 244, 300, 152, 20, 0xFFFFFFFF, 0, 452, 152, 472 },
    { 252, 320, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 },
    { 236, 340, 168, 20, 0xFFFFFFFF, 256, 384, 424, 404 },
    { 278, 360, 84, 20, 0xFFFFFFFF, 156, 452, 240, 472 },
    { 256, 380, 128, 20, 0xFFFFFFFF, 128, 432, 256, 452 },
    { 264, 280, 112, 20, 0xFFFFFFFF, 256, 476, 368, 496 },
    { 260, 300, 108, 20, 0xFFFFFFFF, 368, 476, 476, 496 },
    { 244, 340, 152, 20, 0xFFFFFFFF, 0, 472, 152, 492 },
    { 212, 320, 220, 20, 0xFFFFFFFF, 0, 492, 220, 511 },
};

/* Alternate picture for title item 4. */
Sprite2D D_00568A88 __attribute__((aligned(4))) = {
    252, 300, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476,
};

/* Alternate picture for title item 5. */
Sprite2D D_00568A9C __attribute__((aligned(4))) = {
    244, 320, 152, 20, 0xFFFFFFFF, 0, 472, 152, 492,
};

u16 D_00568C10[5] = {
    256, 256, 8, 16, 512,
};

char D_0056C070[32] = "demo/file2_010.adx";

char D_0056C0B0[32] = "demo/file2demo01.adx";

char D_0056C0D0[32] = "demo/file2demo02.adx";

char D_0056C110[32] = "demo/opening.adx";
#else
char D_0055FC70[16] = "demo/battle.adx";

char D_0055FC80[16] = "demo/hint.adx";

char D_00560130[16] = "%s%s";

char D_00560140[32] =
    "data\\rom\\tex\\etc\\prize\\\0"
    "NORMAL";

char D_00560580[32] = {
    "\144\141\164\141\134\162\157\155\134\163\143\145\156\145\134\160\151\164\137\164"
    "\145\170\134\163\141\166\145\056\164\155\062"
};

char D_005606A0[16] = {
    -126, -51, -126, -94, 0, 0, 0, 0, 47, -126, -94, -126, -94, -126, -90, 0,
};

char D_005606B0[16] = {
    -126, -51, -126, -94, 47, 0, 0, 0, -126, -94, -126, -94, -126, -90, 0, 0,
};

char D_00560720[32] = {
    "\201\100\040\222\102\220\254\202\265\202\275\215\200\226\332\202\315\202\240\202"
    "\350\202\334\202\271\202\361"
};

char D_00560740[16] = "\045\063\144\201\223";

char D_00560778[] = "NO PARTNER";

char D_00560930[16] = "\223\357\210\325\223x\203Z\203\214\203N\203g";

char D_00560940[16] = "\223\357\210\325\223x\201F";

char D_00560950[32] = "\201\252\201\253\201F\215\200\226\332\221I\221\360\201@\201\251\201\250\201F"
    "\220\224\222l\216w\222\350\n";

char D_00560970[32] = "\201\233\201F\203Q\201[\203\200\202\326\201@\201~\201F\226\337\202\351\n";

char D_00560A70[24] = "demo/s414000a.adx";
#endif

/* Puts the title back on its main menu (state 1): keeps the cursor as the saved choice and clears the launch flag.
   Both games. */
void return_to_main_menu(TitleWork *w) {
    w->unk70 = 0;
    w->savedChoice = w->cursor;
    w->unk6C = 0;
    w->state = 1;
    w->sub = 0;
    w->timer = 0;
    w->unk6 = 1;
}

/* Moves the title screen to state 2, substate 5 and clears its menu data.
   Both games. */
void open_select_screen_directly(TitleWork *w) {
    w->state = 2;
    w->sub = 5;
    w->chosenEntry = 0;
#ifdef VERSION_F2
    w->savedChoice = 0;
#else
    w->savedChoice = D_002F88D1[0];
#endif
    memset(gBootInfo, 0, sizeof(gBootInfo));
    D_002F88D1[0] = w->savedChoice;
}

/* Releases the common UI keys 1 to 6 and clears the effect work when the title's task ends.
   Both games. */
void release_title_keys_and_effects(void) {
    release_common_ui_keys_1_to_6();
    clear_frame_callbacks();
}

#ifdef VERSION_F2_PAL
void reserve_image_buffer(void);
s32 free_image_buffer(void);
void set_text_no_shadow(s32 on);
#endif

/* Starts the title task: loads the overlay, clears the title work in the Options work memory and begins at state 0
   (the intro); a game that returns to the title sets state 1 or 2 afterwards.
   Both games. */
void init_title_task(Task *t) {
#ifdef VERSION_F2
#ifdef VERSION_F2_PAL
    reserve_image_buffer();
#endif
    load_overlay_4_or_6(1);
    func_001DAC60();
#elif defined(VERSION_F1_US)
    /* The US discs load the first of their two online overlays here, and forget how the last game was started. */
    load_online_overlay(1);
    load_start_sound_bank();
    memset(gBootInfo, 0, sizeof(gBootInfo));
#elif defined(VERSION_F1_PAL)
    load_start_sound_bank();
    memset(gBootInfo, 0, sizeof(gBootInfo));
#else
    load_netdnas_overlay();
    load_start_sound_bank();
#endif
    gTitleWork = (TitleWork *)D_003065F4[0];
    memset(gTitleWork, 0, sizeof(TitleWork));
    if (D_003065A1[0] == 0) {
        gTitleWork->unk20C = 5;
    } else {
        gTitleWork->unk20C = 6;
    }
    gTitleWork->unk4 = 0;
    gTitleWork->state = 0;
    gTitleWork->sub = 0;
    func_001B69B0();
    gOptions.inGame = 0;
    if (D_003065C3[0] != 0) {
        D_003065C3[0] = 0;
        gTitleWork->state = 1;
        return_to_main_menu(gTitleWork);
    }
    t->step++;
    set_callback_slot_cleanup(4, release_title_keys_and_effects);
    load_demo_common_textures(gTitleWork->tex);
#ifdef VERSION_F2
    gTitleWork->savedChoice = 0;
#endif
    switch (D_00306659[0]) {
    case 1:
        D_003065BB[0] = 0;
        load_font_and_start_text_list(6);
        return_to_main_menu(gTitleWork);
        D_00306659[0] = 0;
        break;
    case 0:
    case 2:
        D_00306659[0] = 0;
        break;
    case 3:
        open_select_screen_directly(gTitleWork);
        break;
    }
#ifdef VERSION_F2_PAL
    set_text_no_shadow(0);
#endif
}

/* Runs the title task's current step.
   Both games. */
void func_00540080(Task *t) {
    switch (t->step) {
    case 0:
        init_title_task(t);
        break;
    case 1:
        run_title_frame(t);
        break;
    }
}

/* --- the title loop --- */

extern volatile s32 gCtrl[];    /* pads: pressed */
extern volatile s32 D_003064D8[];    /* held */
extern volatile s32 D_003064E8[];    /* repeating */

void run_title_intro(TitleWork *w);
void run_main_menu(TitleWork *w);
void run_chosen_menu_entry(TitleWork *w);
void run_splash_screen(TitleWork *w);
void run_opening_movie_and_title(TitleWork *w);
void run_attract_movies(TitleWork *w);
void AreaFade_Start(s32 id);
void AreaFade_ResetAndClearPause(void);

/* Reads the first pad's buttons into the title screen's work area and runs the handler for its current state.
   Both games. */
void run_title_frame(Task *t) {
    gTitleWork->held = D_003064D8[0];
    gTitleWork->pressed = gCtrl[0];
    gTitleWork->repeat = (u16)D_003064E8[0] | gTitleWork->pressed;
    gTitleWork->heldStick = (u16)((u32)(D_003064D8[0] & 0xF0000) >> 16) | gTitleWork->held;
    gTitleWork->pressedStick = (u16)((u32)(gCtrl[0] & 0xF0000) >> 16) | gTitleWork->pressed;
    gTitleWork->any = gTitleWork->repeat | ((u16)((u32)(D_003064E8[0] & 0xF0000) >> 16) | gTitleWork->pressedStick);
    switch (gTitleWork->state) {
    case 0:
        run_title_intro(gTitleWork);
        break;
    case 1:
        run_main_menu(gTitleWork);
        break;
    case 2:
        run_chosen_menu_entry(gTitleWork);
        break;
    }
}

/* State 0: the logos and the attract mode. */
#ifdef VERSION_F2
void func_0054FE60(TitleWork *w);
#endif

/* Runs the handler for the title screen's current substate.
   Both games. */
void run_title_intro(TitleWork *w) {
    switch (w->sub) {
#ifdef VERSION_F2   /* File 2 has a screen of its own first */
    case 0:
        func_0054FE60(w);
        break;
    case 1:
        run_opening_movie_and_title(w);
        break;
    case 2:
        run_attract_movies(w);
        break;
    case 3:
        run_splash_screen(w);
        break;
#else
    case 0:
        run_splash_screen(w);
        break;
    case 2:
        run_opening_movie_and_title(w);
        break;
    case 1:
        run_attract_movies(w);
        break;
#endif
    }
}

/* Sets the title screen to its first sub-mode and clears its step and counters.
   File 1 only. */
static void restart_intro_at_sub_0(TitleWork *w) {
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

/* Sends the intro back to the part with the opening movie and title (sub 2); File 2 goes back to its first part (sub 0)
   and keeps skip. Clears the step and counters.
   Both games. */
void restart_intro_at_opening_movie(TitleWork *w) {
#ifdef VERSION_F2   /* File 2: back to the first screen, keeping skip */
    w->sub = 0;
#else
    w->sub = 2;
#endif
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
#ifndef VERSION_F2
    w->skip = 0;
#endif
}

/* Returns 1 and sets the skip flag when START (pad 0x8000) was pressed this frame.
   Both games. */
s32 check_and_latch_start_pressed(TitleWork *w) {
    if (w->pressed & 0x8000) {
        w->skip = 1;
        return 1;
    }
    return 0;
}

s32 flReloadTexture(s32 n, s32 *handles);
void begin_render_pass_once(void);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);

/* A picture with texture handle tex.
   Both games. */
void draw_title_picture(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(s);
    }
}

extern u8 D_00558070[];
extern u8 D_00558071;
extern u8 D_00558072;
extern u8 D_00558073[];
#ifdef VERSION_F2
extern Sprite2D gTitleSprites[14];
#else
Sprite2D gTitleSprites[14] = {
    { 50, 96, 540, 256, 0xFFFFFFFF, 0, 0, 512, 256 },
    { 0, 48, 640, 352, 0xFFFFFFFF, 0, 0, 512, 352 },
    { 80, 96, 479, 160, 0xFFFFFFFF, 0, 352, 479, 512 },
    { 156, 400, 336, 16, 0xFFFFFFFF, 0, 384, 336, 400 },
    { 256, 256, 128, 20, 0xFFFFFFFF, 0, 432, 128, 452 },
    { 244, 280, 152, 20, 0xFFFFFFFF, 0, 452, 152, 472 },
    { 252, 304, 136, 20, 0xFFFFFFFF, 256, 456, 392, 476 },
    { 236, 328, 168, 20, 0xFFFFFFFF, 256, 384, 424, 404 },
    { 278, 352, 84, 20, 0xFFFFFFFF, 156, 452, 240, 472 },
    { 256, 376, 128, 20, 0xFFFFFFFF, 128, 432, 256, 452 },
    { 270, 280, 108, 20, 0xFFFFFFFF, 256, 476, 364, 496 },
    { 280, 304, 88, 20, 0xFFFFFFFF, 364, 476, 452, 496 },
    { 292, 304, 56, 20, 0xFFFFFFFF, 452, 476, 508, 496 },
    { 212, 320, 220, 20, 0xFFFFFFFF, 0, 492, 220, 511 },
};
#endif     /* the menu pictures (0: the logo; 13: "PRESS START") */

/* Draws picture tex with sprite src (copied into s) in the given colour. (Copying from a table
   entry that isn't 16-byte aligned makes MW copy word by word, as the original does.)
   Both games. */
static inline void DrawPicAt(s32 tex, Sprite2D *s, Sprite2D *src, u32 color) {
    *s = *src;
    s->color = color;
    draw_title_picture(tex, s);
}

#ifdef VERSION_F1_PAL
/* The same, in the middle of the screen.
   PAL File 1 only. */
static inline void DrawPicCentred(s32 tex, Sprite2D *s, Sprite2D *src, u32 color) {
    *s = *src;
    s->color = color;
    s->x = (0x280 - s->w) / 2;
    draw_title_picture(tex, s);
}
#endif

/* The title pictures: the logo (0), or the three title parts (1).
   Both games. */
void draw_title_logo(TitleWork *w, s32 which) {
    Sprite2D s;

    switch (which) {
    case 0:
        DrawPicAt(w->tex[D_00558070[0]], &s, &gTitleSprites[0], 0xFFFFFFFF);
        break;
    case 1:
        DrawPicAt(w->tex[D_00558070[1]], &s, &gTitleSprites[1], 0xFF555555);
        DrawPicAt(w->tex[D_00558070[2]], &s, &gTitleSprites[2], 0xFFCCCCCC);
        DrawPicAt(w->tex[D_00558070[3]], &s, &gTitleSprites[3], 0xFFFFFFFF);
        break;
    }
}

/* Sub 0: the splash, 160 frames (start skips to the last 20).
   Both games. */
void run_splash_screen(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->timer = 0xA0;
        AreaFade_Start(8);
        w->step++;
        break;
    case 1:
        if (w->timer > 0x15 && check_and_latch_start_pressed(w) != 0) {
            w->timer = 0x14;
        } else if (--w->timer <= 0) {
            w->step++;
        }
        if (w->timer == 0x14) {
            AreaFade_Start(7);
        }
        draw_title_logo(w, 0);
        break;
    case 2:
        AreaFade_ResetAndClearPause();
        restart_intro_at_opening_movie(w);
        break;
    }
}

/* --- sub 2: the opening movie, then the title screen; after a while the attract movie --- */

s32 disabled_feature_query_zero(s32 slot);
void stop_three_stream_channels(void);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
void unregister_render_callback(void (*fn)(void));
void request_bank_twelve_sound_by_event(s32 a);
s32 Movie_GetState(void);    /* SUBMAIN: movie state, 2 finished */
void Movie_PlayTitle(void);   /* SUBMAIN: start the movie */
void Movie_Destroy(void);   /* SUBMAIN: stop it */
f32 flSin(f32 x);   /* sin */

/* Sets the title screen to its second sub-mode and clears its step and counters.
   File 1 only. */
void restart_intro_at_sub_1(TitleWork *w) {
    w->sub = 1;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

/* To the main menu.
   Both games. */
void enter_main_menu_state(TitleWork *w) {
    w->state = 1;
    w->sub = 0;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
    w->skip = 0;
    w->unk6 = 1;
}

extern u8 D_0055807D[];
extern Sprite2D D_00558184;     /* "PRESS START" */
extern f32 D_00239CB0;          /* pi * 2 (gp) */

/* "PRESS START", pulsing.
   Both games. */
void draw_press_start(TitleWork *w) {
    Sprite2D s;
    u32 a;

    w->pulsePhase = (w->pulsePhase + 0x300) & 0x7FFF;
    a = 255.0f * flSin(D_00239CB0 * (f32)(u32)(u16)w->pulsePhase / 65536.0f);
    a = (a << 24) | 0xFFFFFF;
#ifdef VERSION_F1_PAL
    DrawPicCentred(w->tex[D_0055807D[0]], &s, &gTitleSprites[13], a);
#else
    DrawPicAt(w->tex[D_0055807D[0]], &s, &gTitleSprites[13], a);   /* D_00558184 */
#endif
}

/* Stops the movie: wait 10 frames for it, 1 if none is running.
   Both games. */
void stop_movie_and_set_wait(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_Destroy();
        w->timer = 0xA;
    } else {
        w->timer = 1;
    }
}

/* Starts the opening's movie (Movie_PlayTitle, in SUBMAIN; a good guess from where run_opening_movie_and_title calls
   it)
   unless feature 0xE is disabled.
   File 1 only. */
void start_opening_movie_if_enabled(void) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_PlayTitle();
    }
}

/* A render callback that draws nothing.
   File 1 only. */
void empty_render_callback(void) {
}

#ifdef VERSION_F2
void func_0054FAA0(void);       /* File 2's start_opening_movie_if_enabled */
void func_0054F210(TitleWork *w);
void func_00550C10(void);
void stop_stream_channel(s32 stream);
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
void conditionally_release_stream_start_wait(s32 stream);
extern char D_0056C070[];
#define MOVIE_FADE 0
#else
#define MOVIE_FADE 1
#endif

#ifdef VERSION_F2
extern u32 D_00311D34[];
extern u16 D_0056CA80[5];       /* the last five buttons pressed (D_0056CA88 the newest) */
extern u16 D_0056CA88;
extern u16 D_00568C10[5];       /* the code */
void set_new_game_flags(void);
void *memset(void *dst, s32 c, u32 n);

/* File 2: from 0xC3501 on D_00311D34, watches the buttons for the code D_00568C10; 1 when entered.
   File 2 only. */
s32 func_00550AD0(TitleWork *w) {
    s32 i;

    if (D_00311D34[0] < 0xC3501) {
        return 0;
    }
    switch (w->f2_unk224[1]) {
    case 0:
        w->f2_unk224[1]++;
        memset(D_0056CA80, 0, 5);   /* @bug: 5 bytes of the 10 */
    case 1:
        if (w->pressed != 0) {
            for (i = 0; i < 4; i++) {
                D_0056CA80[i] = D_0056CA80[i + 1];
            }
            D_0056CA80[4] = w->pressed;
            for (i = 0; i < 5; i++) {
                if (D_0056CA80[i] != D_00568C10[i]) {
                    return 0;
                }
            }
            w->f2_unk224[1]++;
            request_bank_twelve_sound_by_event(0x1A);
            set_new_game_flags();
            w->f2_unk224[1] = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
#endif

/* Intro part 2: plays the opening movie, then shows the title picture.
   Both games. */
void run_opening_movie_and_title(TitleWork *w) {
    switch (w->step) {
    case 0:
#ifdef VERSION_F2   /* File 2 plays a sound of its own over the movie */
        func_0054FAA0();
        prepare_stream_channel_afs_start(0, 0, (s32)D_0056C070, 0);
        w->timer = 0x96;
#else
        start_opening_movie_if_enabled();
        w->timer = 0x14;
#endif
        w->step++;
        break;
    case 1:
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x14;
                w->step++;
            }
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
#ifdef VERSION_F2
            conditionally_release_stream_start_wait(0);
#endif
            w->timer = 0x14;
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        if (--w->timer == 0) {
            w->timer = 0x3C0;
            w->step++;
        }
        break;
    case 3:
#ifdef VERSION_F2
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        func_00550AD0(w);
#else
        if (func_00550AD0(w) != 0) {
            w->timer = 0xA0;
        }
#endif
#endif
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            request_bank_twelve_sound_by_event(START_SOUND);
            w->step = 5;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            if (--w->timer <= 0) {
                stop_movie_and_set_wait(w);
#ifdef VERSION_F2
                stop_stream_channel(0);
#endif
                w->step++;
            } else if (w->timer == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            }
        }
        draw_press_start(w);
        break;
    case 4:
        if (--w->timer <= 0) {
            AreaFade_ResetAndClearPause();
#ifdef VERSION_F2
            func_0054F210(w);
            unregister_render_callback(func_00550C10);
#else
            restart_intro_at_sub_1(w);
            unregister_render_callback(empty_render_callback);
#endif
        }
        break;
    case 5:
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
            w->timer = 0xA;
            w->step++;
        }
        break;
    case 6:
        if (--w->timer <= 0) {
            AreaFade_ResetAndClearPause();
            enter_main_menu_state(w);
        }
        break;
    }
}

void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);   /* play an ADX file */
void conditionally_release_stream_start_wait(s32 stream);                                     /* stop an ADX stream */
void Movie_PlayDemo(s32 which);  /* SUBMAIN: an attract movie */
extern char D_0055FC70[];       /* "demo/battle.adx" */
extern char D_0055FC80[];       /* "demo/hint.adx" */
#ifdef VERSION_F2
void register_unique_render_callback_up(void (*fn)(void));
/* match: static, as File 1's restart_intro_at_sub_0 is: run_attract_movies only picks the original's registers for
   its skip test when the compiler knows this function is the file's own.
   File 2 only. */
static void func_0054F1C0(TitleWork *w) {
    w->sub = 3;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
}

/* File 2 only. */
void func_0054F1E0(TitleWork *w) {
    w->sub = 1;
    w->step = 0;
    w->unk3 = 0;
    w->timer = 0;
    w->unkA = 0;
    w->pulsePhase = 0;
    w->skip = 0;
}
void func_0054F3D0(void);
extern char D_0056C0B0[];
extern char D_0056C0D0[];
#define ATTRACT_ADX0 D_0056C0B0
#define ATTRACT_ADX1 D_0056C0D0
#else
#define ATTRACT_ADX0 D_0055FC70
#define ATTRACT_ADX1 D_0055FC80
#endif

/* Attract mode: plays the two demo movies in turn, each with its own sound, then goes back to the intro. It is sub 1
   in File 1 and sub 2 in File 2; both games compile this copy.
   Both games. */
#if defined(VERSION_F2_PAL) || defined(VERSION_F1_PAL)
/* A movie's length is in frames at 60 Hz; the 50 Hz picture shows fewer of them. */
#define SHORTEN_AT_50_HZ(w)                     \
    if (gPictureAt50Hz[0] == 1) {               \
        (w)->timer = 0.84f * (w)->timer;        \
    }
extern u8 gPictureAt50Hz[];
#else
#define SHORTEN_AT_50_HZ(w)
#endif

/* match: File 2: 5 instructions differ (the registers after unregister_render_callback in step 3), so File 2 still
   links
   its assembly. */
void run_attract_movies(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            Movie_PlayDemo(w->demo);
            if (w->demo == 0) {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX0, 0);
            } else {
                prepare_stream_channel_afs_start(MOVIE_FADE, 0, (s32)ATTRACT_ADX1, 0);
            }
        }
        w->demo ^= 1;
        AreaFade_Start(8);
        break;
    case 1:
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x3C0;
                w->step++;
            }
#ifdef VERSION_F2
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            if (w->demo == 1) {
                w->timer = 0x349;
            } else {
                w->timer = 0x2B0;
            }
            SHORTEN_AT_50_HZ(w)
            conditionally_release_stream_start_wait(0);
            register_unique_render_callback_up(func_0054F3D0);
#else
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            if (w->demo == 1) {
                w->timer = 0x20A;
            } else {
                w->timer = 0x45F;
            }
            SHORTEN_AT_50_HZ(w)
            conditionally_release_stream_start_wait(1);
#endif
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            w->step = 4;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            if (--w->timer <= 0) {
                stop_movie_and_set_wait(w);
                w->step++;
            } else if (w->timer == 0x14) {
                configure_stream_channel_level_ramp(MOVIE_FADE, 0, 0x14);
                AreaFade_Start(7);
            }
        }
        break;
    case 3:
        if (--w->timer <= 0) {
            AreaFade_ResetAndClearPause();
#ifdef VERSION_F2
            unregister_render_callback(func_0054F3D0);
            if (w->skip == 1) {
                func_0054F1E0(w);
            } else if (w->demo == 0) {
                func_0054F1C0(w);
            } else {
                func_0054F1E0(w);
            }
#else
            if (w->skip == 1) {
                restart_intro_at_opening_movie(w);
            } else if (w->demo == 0) {
                restart_intro_at_sub_0(w);
            } else {
                restart_intro_at_opening_movie(w);
            }
#endif
        }
        break;
    case 4:
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
#ifdef VERSION_F2
            unregister_render_callback(func_0054F3D0);
#endif
            w->timer = 2;
            w->step++;
        }
        break;
    case 5:
        if (--w->timer <= 0) {
            AreaFade_ResetAndClearPause();
#ifdef VERSION_F2
            func_0054F1E0(w);
#else
            restart_intro_at_opening_movie(w);
#endif
        }
        break;
    }
}

#ifdef VERSION_F2
void func_0034E310(void);   /* SUBMAIN: File 2's first movie */
s32 Movie_IsRunning(void);
extern char D_0056C110[];

/* File 2's sub 0: its first movie and sound; start skips it.
   File 2 only. */
void func_0054FE60(TitleWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            func_0034E310();
            prepare_stream_channel_afs_start(0, 0, (s32)D_0056C110, 0);
        }
        AreaFade_Start(8);
        break;
    case 1:
        w->timer--;
        if (disabled_feature_query_zero(0xE) != 0) {
            if (w->timer <= 0) {
                w->timer = 0x3C0;
                w->step++;
            }
        } else if (Movie_GetState() == 2 || w->timer <= 0) {
            conditionally_release_stream_start_wait(0);
            w->timer = 0x1842;
            SHORTEN_AT_50_HZ(w)
            w->step++;
        }
        AreaFade_Start(8);
        break;
    case 2:
        if (w->skip != 0) {
            if (w->timer > 0x14) {
                w->timer = 0x14;
                configure_stream_channel_level_ramp(0, 0, 0x14);
                AreaFade_Start(7);
            } else if (w->timer < 2) {
                w->timer = 1;
            }
            w->step = 4;
            break;
        }
        if (w->timer <= 1 || check_and_latch_start_pressed(w) == 0) {
            w->timer--;
            if (w->timer == 0) {
                stop_movie_and_set_wait(w);
                w->step++;
            }
        }
        break;
    case 3:
        if (Movie_IsRunning() == 0) {
            stop_three_stream_channels();
            AreaFade_ResetAndClearPause();
            func_0054F1E0(w);
        }
        break;
    case 4:
        if (--w->timer <= 0) {
            stop_three_stream_channels();
            stop_movie_and_set_wait(w);
            w->timer = 2;
            w->step++;
        }
        break;
    case 5:
        if (--w->timer <= 0) {
            AreaFade_ResetAndClearPause();
            func_0054F1E0(w);
        }
        break;
    }
}
#endif

/* --- state 1: the main menu --- */

void start_menu_movie_if_enabled(TitleWork *w);
void draw_main_menu_entries(TitleWork *w);
void func_005403E0(TitleWork *w);
void func_00540940(TitleWork *w, s32 a, s32 n);
void start_pad0_vibration(s32 a);
void Frame_RunSystemFrames(s32 frames);

/* File 2's menu has a second entry that returns to the attract loop, and only moves once the highlight has caught up
   with the chosen entry. */
#ifdef VERSION_F2
void func_0054FAD0(TitleWork *w);   /* File 2's start_menu_movie_if_enabled */
s32 is_hdd_option_disabled();
#define IS_ATTRACT_ENTRY(e) ((e) == 0 || (e) == 2)
#define SEL_SETTLED(w) ((w)->sel == (w)->cursor)
#define HIGHLIGHT_ENTRY(w) is_hdd_option_disabled(w)
#else
#define IS_ATTRACT_ENTRY(e) ((e) == 0)
#define SEL_SETTLED(w) 1
#define HIGHLIGHT_ENTRY(w) func_005403E0(w)
#endif

#ifdef VERSION_F1_PAL
/* The PAL disc has no online play: the cursor passes over entry 1. */
#define SKIP_ONLINE_ENTRY(w, step)              \
    if ((w)->cursor == 1) {                     \
        (w)->cursor step;                       \
    }
#else
#define SKIP_ONLINE_ENTRY(w, step)
#endif

/* State 1, the main menu: moves the cursor with up and down and, when an entry is confirmed, keeps it as the
   chosen entry for state 2. Cancel, or 0x708 frames (30 seconds) without a button, send the title back to the intro.
   Both games. */
void run_main_menu(TitleWork *w) {
    u16 nav = w->any;

    switch (w->sub) {
    case 0:
#ifdef VERSION_F2
        func_0054FAD0(w);
#else
        start_menu_movie_if_enabled(w);
#endif
        w->timer = 0x14;
        w->cursor = w->chosenEntry;
        w->step = 0;
        w->sub = 1;
        AreaFade_Start(8);
        break;
    case 1:
        if (--w->timer == 0) {
            w->sub++;
            w->timer = 0x14;
        }
        AreaFade_Start(8);
        break;
    case 2:
        if (--w->timer == 0) {
            w->sub++;
        }
        break;
    case 3:
        if (disabled_feature_query_zero(0x52) != 0) {
            w->sub++;
            break;
        }
        draw_main_menu_entries(w);
        if (w->step == 4) {
            w->sub++;
        }
        break;
    case 4:
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 5:
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            /* back to the title (cancel, or 30 seconds untouched) */
            request_bank_twelve_sound_by_event(1);
            w->sub = 8;
            w->timer = 0x14;
            AreaFade_Start(7);
        } else if (w->pressed & PAD_OK) {
            w->chosenEntry = w->cursor;
            if (IS_ATTRACT_ENTRY(w->cursor)) {
                w->savedChoice = 0;
                w->state = 2;
                w->sub = 0;
                w->step = 0;
                w->timer = 0;
                w->unk6 = 0;
            } else {
                w->timer = MENU_LEAVE_TIME;
                w->sub++;
                AreaFade_Start(7);
            }
            switch (w->chosenEntry) {
            case 0:
                request_bank_twelve_sound_by_event(0x10);
                start_pad0_vibration(3);
                break;
            case 1:
#ifdef VERSION_F2
                request_bank_twelve_sound_by_event(0x10);
#else
                request_bank_twelve_sound_by_event(0x11);
#endif
                start_pad0_vibration(3);
                break;
            default:
                request_bank_twelve_sound_by_event(4);
                break;
            }
            if (IS_ATTRACT_ENTRY(w->cursor)) {
                return;
            }
        } else {
            if (w->held != 0) {
                w->timer = 0;
            }
            if (w->cursor < w->unk20C - 1 && SEL_SETTLED(w) && (nav & 2)) {
                request_bank_twelve_sound_by_event(2);
                HIGHLIGHT_ENTRY(w);
                w->cursor++;
                SKIP_ONLINE_ENTRY(w, ++)
            } else if (w->cursor > 0 && SEL_SETTLED(w) && (nav & 1)) {
                HIGHLIGHT_ENTRY(w);
                w->cursor--;
                SKIP_ONLINE_ENTRY(w, --)
                request_bank_twelve_sound_by_event(2);
            }
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 6:
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 7:
        if (--w->timer == 0) {
            Frame_RunSystemFrames(3);
            AreaFade_ResetAndClearPause();
            w->savedChoice = 0;
            w->state = 2;
            w->sub = 0;
            w->step = 0;
            w->timer = 0;
            w->unk6 = 0;
        }
        break;
    case 8:
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        if (disabled_feature_query_zero(0x52) == 0) {
            draw_main_menu_entries(w);
        }
        break;
    case 9:
        if (--w->timer == 0) {
            Frame_RunSystemFrames(3);
            AreaFade_ResetAndClearPause();
            w->state = 0;
#ifdef VERSION_F2
            w->sub = 1;
#else
            w->sub = 2;
#endif
            w->step = 0;
            w->timer = 0;
            w->unk6 = 0;
        }
        return;
    }
    if (disabled_feature_query_zero(0x52) != 0) {
        draw_title_logo(w, 1);
        func_00540940(w, 0, w->unk20C);
    }
}

void Movie_StartMenuLoop(void);   /* SUBMAIN: the menu's background movie */

/* Starts the main menu's background movie (Movie_StartMenuLoop, in SUBMAIN) unless feature 0xE is disabled.
   match: it takes the title work and does not use it, because the caller keeps it in a0 across its switch.
   File 1 only. */
void start_menu_movie_if_enabled(TitleWork *w) {
    if (disabled_feature_query_zero(0xE) == 0) {
        Movie_StartMenuLoop();
    }
}

/* Highlight the chosen entry (blinks it).
   File 1 only. */
void func_005403E0(TitleWork *w) {
    if (disabled_feature_query_zero(0x52) == 0 && w->step != 5) {
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 5;
        w->items[w->sel + 4].color = -1;
    }
}


#ifdef VERSION_F1_PAL
void draw_menu_caption(void);   /* regional/menus/title_caption_f1.c */
#endif

#pragma push
#pragma optimization_level 4
/* The menu pictures: the frame opens, flashes, the entries appear; then the highlight.
   Both games. */
void draw_main_menu_entries(TitleWork *w) {
    s32 i;
    s32 j;

    switch (w->step) {
    case 0:
        for (i = 0; i < 10; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        for (j = 3, i = 3; i < 10; i++, j++) {
            w->itemTex[i] = w->tex[D_00558070[j]];
            w->items[i] = gTitleSprites[j];
            if (i == 3) {
                w->items[i].color = -1;
                w->visible[i] = JP_PAL_F1(1, 0);
            } else {
                w->items[i].color = 0xFF555555;
            }
        }
        w->sel = w->cursor;
        w->blink = 0;
        for (i = 4; i < 10; i++) {
#ifdef VERSION_F1_PAL
            if (i == 5) {
                w->items[i].color = 0;
                w->visible[i] = 0;
            } else {
                w->items[i].color = 0xFF555555;
                w->visible[i] = 1;
            }
            w->items[i].x = (s16)(0x280 - w->items[i].w) / 2;
#else
            w->items[i].color = 0xFF555555;
            w->visible[i] = 1;
#endif
        }
        w->step = 3;
        break;
    case 1:
        w->items[1].y -= 10;
        w->items[1].h += 20;
        if (w->items[1].h >= 0xA0) {
            w->items[1].h = 0xA0;
        }
        if (w->items[1].y < 0x61) {
            w->items[1].y = 0x60;
            w->items[1].h = 0xA0;
            w->visible[2] = 1;
            w->step++;
        }
        break;
    case 2: {
        s32 a = (w->items[2].color >> 24) & 0xFF;

        a -= 0x10;

        if (a <= 0) {
            w->visible[2] = 0;
            a = 0;
            w->step++;
        }
        w->items[2].color = (a << 24) | 0xFFFFFF;
        w->items[2].x -= 16;
        w->items[2].w += 32;
        if (w->items[2].h != 0) {
            w->items[2].y += 10;
            w->items[2].h -= 20;
            if (w->items[2].h <= 0) {
                w->items[2].h = 0;
            }
        }
        break;
    }
    case 3: {
        s32 c = (u8)w->items[0].color - 0x22;

        if (c < 0x56) {
            c = 0x55;
        }
        w->items[0].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        c = (u8)w->items[1].color - 10;
        if (c < 0xCE) {
            c = 0xCD;
        }
        w->items[1].color = 0xFF000000 | (c << 16) | (c << 8) | c;
        if (w->items[0].color == 0xFF555555 || w->items[1].color == 0xFFCDCDCD) {
            w->items[0].color = 0xFF555555;
            w->items[1].color = 0xFFCCCCCC;
            w->step++;
            w->sel = w->cursor;
            w->blink = 0;
            for (i = 4; i < 10; i++) {
#ifdef VERSION_F1_PAL
                if (i == 5) {
                    w->items[i].color = 0;
                    w->visible[i] = 0;
                } else {
                    w->items[i].color = 0xFF555555;
                    w->visible[i] = 1;
                }
#else
                w->items[i].color = 0xFF555555;
                w->visible[i] = 1;
#endif
            }
        }
        break;
    }
    case 4:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 5:
        if (w->sel != w->cursor) {
            for (i = 4; i < 10; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            if (i - 4 >= w->unk20C) {
#ifdef VERSION_F1_PAL
                break;
#else
                return;
#endif
            }
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
#ifdef VERSION_F1_PAL
    draw_menu_caption();
#endif
}
#pragma pop

void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(u8 *s);
char *get_mode_and_difficulty_label(s32 n);     /* menu text n */
char *strcpy(char *dst, const char *src);
s32 strlen(const char *s);

/* The menu's labels, centred, the chosen one in another colour.
   Both games. */
void func_00540940(TitleWork *w, s32 first, s32 n) {
    u8 buf[0x80];
    s32 i;
    s32 x;
    s32 y;
    s32 len;

    set_active_font_draw_order(-2);
    set_font_square_size(0x1C);
    set_active_font_palette_index(0);
    for (y = 0x11E, i = first; i < first + n; y += 0x18, i++) {
        strcpy((char *)buf, get_mode_and_difficulty_label(i));
        len = strlen((char *)buf);
        x = (0x280 - len * 14) / 2;
        if (i == w->cursor + first) {
            set_active_font_packed_rgba(0x80008080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(buf);
    }
}


/* --- state 2: the chosen menu entry --- */

void run_single_player_entry(TitleWork *w);
void request_launch_of_entry_one(TitleWork *w);
void run_menu_entry_2(TitleWork *w);
void run_menu_entry_3(TitleWork *w);
void run_menu_entry_4(TitleWork *w);
void func_0054CBB0(TitleWork *w);
void start_chosen_game(TitleWork *w);

/* Runs the screen of the main-menu entry that was picked (chosenEntry), then starts the chosen game once that screen
   has set the launch flag.
   Both games. */
void run_chosen_menu_entry(TitleWork *w) {
    switch (w->chosenEntry) {
    case 0:
        run_single_player_entry(w);
        break;
    case 1:
        request_launch_of_entry_one(w);
        break;
    case 2:
        run_menu_entry_2(w);
        break;
    case 3:
        run_menu_entry_3(w);
        break;
    case 4:
        run_menu_entry_4(w);
        break;
    case 5:
        func_0054CBB0(w);
        break;
    }
    if (w->unk70 != 0) {
        start_chosen_game(w);
    }
}

/* --- menu entry 0: the first sub-menu (two choices; the second needs D_00301D7F bit 0) --- */

extern u8 D_00301D7F[];
void load_then_run_select_screen(TitleWork *w);
void draw_start_submenu(TitleWork *w);

#ifdef VERSION_F2   /* File 2 draws this screen from a render callback */
void func_00550C20(TitleWork *w);
void func_00550C90(TitleWork *w);
void func_00550D00(void);
#endif

/* Main menu entry 0: the first sub-menu (two choices), then the select screen.
   Both games. */
void run_single_player_entry(TitleWork *w) {
    switch (w->sub) {
    case 0:
        memset(gBootInfo, 0, sizeof(gBootInfo));
        w->unk6 = 1;
        w->cursor = w->savedChoice;
        w->timer = 0;
#ifdef VERSION_F2
        register_unique_render_callback_up(func_00550D00);
#endif
        w->sub++;
    case 1:
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 2:
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->timer = 0x14;
            AreaFade_Start(7);
            break;
        }
        if (w->held != 0) {
            w->timer = 0;
        }
        if (w->pressed & PAD_OK) {
            gBootInfo[1] = 0;
#ifdef VERSION_F2
            w->savedChoice = w->cursor;
            w->sub++;
            w->timer = 0x14;
            w->step = 0;
            w->unk3 = 0;
            request_bank_twelve_sound_by_event(4);
            AreaFade_Start(7);
#else
            if (w->cursor == 1) {
                if (!(D_00301D7F[0] & 1)) {
                    break;
                }
                w->savedChoice = w->cursor;
                gBootInfo[1] |= 1;
                w->sub++;
                w->timer = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                AreaFade_Start(7);
            } else {
                w->savedChoice = w->cursor;
                w->sub++;
                w->timer = 0x14;
                w->step = 0;
                w->unk3 = 0;
                request_bank_twelve_sound_by_event(4);
                AreaFade_Start(7);
            }
#endif
        } else if (w->cursor <= 0 && (w->any & 2)) {
            w->cursor++;
            request_bank_twelve_sound_by_event(2);
        } else if (w->cursor > 0 && (w->any & 1)) {
            w->cursor--;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        if (--w->timer != 0) {
            break;
        }
        stop_movie_and_set_wait(w);
        w->timer = 5;
        w->sub++;
    case 4:
        if (--w->timer != 0) {
            break;
        }
        w->sub++;
    case 5:
        switch (w->savedChoice) {
#ifdef VERSION_F2
        case 0:
            func_00550C20(w);
            break;
        case 1:
            func_00550C90(w);
            break;
#else
        case 0:
            load_then_run_select_screen(w);
            break;
        case 1:
            load_then_run_select_screen(w);
            break;
#endif
        case 2:
            break;
        }
        break;
    case 6:
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        break;
    case 7:
        if (--w->timer != 0) {
            return;
        }
        Frame_RunSystemFrames(3);
        AreaFade_ResetAndClearPause();
        return_to_main_menu(w);
#ifdef VERSION_F2
        unregister_render_callback(func_00550D00);
#endif
        return;
    }
#ifndef VERSION_F2
    if (w->sub != 0 && w->sub < 3) {
        draw_start_submenu(w);
        return;
    }
#endif
}

void load_select_screen(TitleWork *w);
void run_select_state_machine(TitleWork *w);

/* On its first step loads the selection screen, afterwards runs it.
   File 1 only. */
void load_then_run_select_screen(TitleWork *w) {
    switch (w->step) {
    case 0:
        clear_frame_callbacks();
        load_select_screen(w);
        w->step++;
        break;
    case 1:
        run_select_state_machine(w);
        break;
    }
}

/* The sub-menu's pictures: its frame and two entries (the second one depends on D_00301D7F).
   File 1 only. */
void draw_start_submenu(TitleWork *w) {
    s32 i;
    s32 k;

    switch (w->step) {
    case 0:
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->visible[3] = JP_PAL_F1(1, 0);
        w->itemTex[4] = w->tex[(&D_00558070[0])[10]];
        w->items[4] = gTitleSprites[10];
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
#ifdef VERSION_F1_PAL
        w->items[4].x = (s16)(0x280 - w->items[4].w) / 2;
#endif
        k = (D_00301D7F[0] & 1) ? 11 : 12;
        w->itemTex[5] = w->tex[(&D_00558070[0])[k]];
        w->items[5] = gTitleSprites[k];
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
#ifdef VERSION_F1_PAL
        w->items[5].x = (s16)(0x280 - w->items[5].w) / 2;
#endif
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
#ifdef VERSION_F1_PAL
    draw_menu_caption();
#endif
}

#ifdef VERSION_F2
extern u8 D_0056896E[];
extern u8 D_0056896F[];
extern Sprite2D D_00568A88;
extern Sprite2D D_00568A9C;

/* File 2's menu like draw_start_submenu's with 16 pictures, its two entries from their own sprites.
   File 2 only. */
void func_00551070(TitleWork *w) {
    s32 i;
    switch (w->step) {
    case 0:
        for (i = 0; i < 16; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[D_0056896E[0]];
        w->items[4] = D_00568A88;
        w->items[4].color = 0xFF555555;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[D_0056896F[0]];
        w->items[5] = D_00568A9C;
        w->items[5].color = 0xFF555555;
        w->visible[5] = 1;
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif


#ifdef VERSION_F2
extern u8 D_0056896A[];
extern u8 D_0056896B[];
extern Sprite2D D_00568A38;
extern Sprite2D D_00568A4C;

/* File 2's two-entry menu, the entries centred.
   File 2 only. */
void func_005507B0(TitleWork *w) {
    s32 i;

    switch (w->step) {
    case 0:
        for (i = 0; i < 13; i++) {
            w->itemTex[i] = 0;
            w->visible[i] = 0;
        }
        w->itemTex[3] = w->tex[D_00558073[0]];
        w->items[3] = gTitleSprites[3];
        w->items[3].color = -1;
        w->items[3].x = (0x280 - w->items[3].w) / 2;
        w->visible[3] = 1;
        w->itemTex[4] = w->tex[D_0056896A[0]];
        w->items[4] = D_00568A38;
        w->items[4].color = 0xFF555555;
        w->items[4].x = (0x280 - w->items[4].w) / 2;
        w->visible[4] = 1;
        w->itemTex[5] = w->tex[D_0056896B[0]];
        w->items[5] = D_00568A4C;
        w->items[5].color = 0xFF555555;
        w->items[5].x = (0x280 - w->items[5].w) / 2;
        w->visible[5] = 1;
        w->sel = w->cursor;
        w->blink = 0;
        w->step = 1;
        break;
    case 1:
        w->blink++;
        if (w->blink & 1) {
            w->items[w->sel + 4].color = -1;
        } else {
            w->items[w->sel + 4].color = 0xFF555555;
        }
        if (w->blink == 5) {
            w->items[w->sel + 4].color = -1;
            w->step++;
        }
        break;
    case 2:
        if (w->sel != w->cursor) {
            for (i = 4; i < 6; i++) {
                w->items[i].color = 0xFF555555;
            }
            w->sel = w->cursor;
            w->blink = 0;
            w->step--;
        }
        break;
    }
    for (i = 0; i < 6; i++) {
        if (w->visible[i] && w->itemTex[i] != 0) {
            draw_title_picture(w->itemTex[i], &w->items[i]);
        }
    }
}
#endif

#ifdef VERSION_F2
void CardMessageBox_Draw();
void func_005507B0(TitleWork *w);
void func_00551070(TitleWork *w);

/* File 2: draws its two-entry menus while the state's sub is 1 or 2.
   File 2 only. */
void func_00551330(void) {
    if (gTitleWork->sub != 0 && gTitleWork->sub < 3) {
        func_00551070(gTitleWork);
    }
}

/* Draws the title screen's parts while it is in sub-modes 1 and 2.
   File 2 only. */
void func_00550D00(void) {
    TitleWork *w = gTitleWork;

    if (w->sub != 0 && w->sub < 3) {
        func_005507B0(w);
        CardMessageBox_Draw(w);
    }
}
#endif



/* The PAL disc of File 1 draws the select screen's steps from render callbacks, which take no arguments; on the other
   discs each step draws itself. Its back button there is 0x20. */
#ifdef VERSION_F1_PAL
/* The screens' text in the language set. */
char **get_scenario_text_lines(s32 file);
char **get_costume_names(void);
char **get_character_text(void);
char **get_suspended_game_question(void);
char **get_difficulty_names(void);
char **get_partner_choice_text(void);
char **get_no_items_text(void);
char *get_plain_yes_no_label_unchecked(s32 no);
s32 measure_text_width(const char *s);
void func_1B5090(const char *s);
extern u16 gOptionsScenario[];         /* the scenario */
extern u8 gSuspendedScenario[];        /* the scenario of the game the card holds (0: none) */
s32 func_0034B080(u8 c);
s32 McActResult(void);
void draw_scenario_step(void);
void draw_character_step(void);
void draw_partner_step(void);
void draw_difficulty_step(void);
#define DRAW_STEP(call)
#define LAST_BREAK return   /* match: the last case returns by itself */
#define SELECT_BACK 0x20
#define DRAW_TEXT(s) func_1B5090(s)
#define CHARACTER_TEXT text
#define COSTUME_NAMES get_costume_names()
#else
#define DRAW_STEP(call) call
#define LAST_BREAK break
#define SELECT_BACK PAD_BACK
#define DRAW_TEXT(s) draw_text_at_cursor((u8 *)(s))
#define CHARACTER_TEXT D_00558330
#define COSTUME_NAMES D_00558318
#endif

/* --- the player select screen (select.tex) --- */


#define UI_SET(e, def)              \
    do {                            \
        (e)->used = 1;              \
        (e)->page = (def)->page;    \
        (e)->b = (def)->b;          \
        (e)->c = (def)->c;          \
        (e)->d = (def)->d;          \
        (e)->x = (def)->x;          \
        (e)->y = (def)->y;          \
        (e)->w = (def)->w;          \
        (e)->h = (def)->h;          \
        (e)->u0 = (def)->u0;        \
        (e)->v0 = (def)->v0;        \
        (e)->u1 = (def)->u1;        \
        (e)->v1 = (def)->v1;        \
        (e)->bx = (e)->x;           \
        (e)->by = (e)->y;           \
        (e)->bw = (e)->w;           \
        (e)->bh = (e)->h;           \
    } while (0)

typedef struct {
    u8 unk0[4];
    s8 state;           /* 0x04 */
    s8 sel;             /* 0x05: yes/no */
    s8 sub;             /* 0x06 */
    s8 unk7;            /* 0x07 */
    u16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    u16 nav;            /* 0x0C: pressed or repeating */
    u8 unkE[2];
    s32 timer;          /* 0x10 */
    u8 unk14[0xC];
    s32 timer2;         /* 0x20 */
    s32 unk24;
    s32 shown[35];      /* 0x28 */
    s32 unkB4;
    s32 file[35];       /* 0xB8: the save files listed (-1: none) */
    s32 score[35];      /* 0x144: capped at 9999 */
    s32 unk1D0[35];     /* 0x1D0 */
    s32 files;          /* 0x25C */
    s32 cur;            /* 0x260 */
#ifdef VERSION_F2
    u8 f2_unk264[4];    /* File 2: from fx on its fields sit 4 higher */
#endif
    f32 fx[35];         /* 0x264: the wheel's turn */
    f32 tx[35];         /* 0x2F0 */
    s32 angle[35];      /* 0x37C */
    s32 speed[35];      /* 0x408 */
    f32 dx[35];         /* 0x494 */
    f32 dh[35];         /* 0x520 */
    f32 dw[35];         /* 0x5AC */
    f32 dy[35];         /* 0x638 */
    u8 unk6C4[0x750 - 0x6C4];
    s32 order[35];      /* 0x750: the files' places on the wheel */
    s32 order2[35];     /* 0x7DC: during a turn */
    u8 unk868[0x8F4 - 0x868];
    s32 tex[0x1B];      /* 0x8F4: select.tex pictures */
    u8 unk960[0x974 - 0x960];
#ifdef VERSION_F2
    u8 f2_unk974[0x20]; /* File 2: from elems on its fields sit 0x24 higher */
#endif
    UiElem elems[283];  /* 0x974 */
    u8 unk590C[0x7574 - 0x590C];
    s32 extraCount;     /* 0x7574: extra characters unlocked */
    s32 extras[0x80];   /* 0x7578 */
    u8 unk7778[0x77A0 - 0x7778];
    s32 wheel[9];       /* 0x77A0: the characters' places */
    f32 cfx[9];         /* 0x77C4: the wheel's turn */
    f32 ctx[9];         /* 0x77E8 */
    s32 cangle[9];      /* 0x780C */
    s32 cspeed[9];      /* 0x7830 */
    f32 cdx[9];         /* 0x7854 */
    s32 frames;         /* 0x7878 */
    s32 costume[8][3];  /* 0x787C: costumes available, per character */
    s32 costumes[8];    /* 0x78DC */
    s32 anim[8];        /* 0x78FC: the difficulty/scenario screens' pictures: 1 coming in, 2 going out */
    f32 open[8];        /* 0x791C: how far each is in, 0..1 */
    s32 blink2;         /* 0x793C */
    s32 back;           /* 0x7940: came back from the next step */
    s8 items[35][64];   /* 0x7944 */
    u8 unk8204[0x8290 - 0x8204];
    s32 itemCount[35];  /* 0x8290 */
    s16 unk831C[35];    /* 0x831C */
    s16 unk8362[35];    /* 0x8362 */
    s32 scroll;         /* 0x83A8: item list scroll */
    s32 unk83AC[5];     /* 0x83AC */
    u8 unk83C0[0x8438 - 0x83C0];
    u8 unk8438[5][8];   /* 0x8438 */
    u8 unk8460[0x8550 - 0x8460];
    s32 unk8550;        /* 0x8550: from D_002F88D1 */
    s32 unk8554;        /* 0x8554: from D_002F88B1 */
    s32 movieTimer;     /* 0x8558 */
    s32 movieStep;      /* 0x855C */
    s32 idle;           /* 0x8560 */
    s32 moviePlaying;   /* 0x8564: background movie (2: stopped for the restart) */
    s16 blink;          /* 0x8568 */
    u8 unk856A[2];
    s32 saveTex;        /* 0x856C: save.tm2 */
#ifdef VERSION_F1_PAL
    s32 pal_unk8570;
#endif
} SelectWork;           /* 0x8570 */

extern SelectWork *D_003065FC[];    /* (Options) */
#ifdef VERSION_F1_PAL
static void go_to_character_step(SelectWork *s);
static void go_to_difficulty_step(SelectWork *s);
#endif
extern u32 gOptionsWorkMemory[];            /* (Options) work buffer */
#ifdef VERSION_F2
extern s32 D_00559540[27];
#else
s32 D_00559540[27] = {
    0x0, 0x10500, 0x20A00, 0x30F00, 0x41400, 0x51900, 0x71E00,
    0x92300, 0xA2800, 0xB2D00, 0xC3200, 0xD3700, 0xE3C00, 0xF4100,
    0x104600, 0x114B00, 0x125000, 0x125900, 0x12DA80, 0x135C00, 0x13DD80,
    0x145F00, 0x14E080, 0x156200, 0x15E380, 0x166500, 0x166880,
};
#endif        /* offsets of the pictures in select.tex */
extern char D_00560580[];           /* "data\rom\scene\pit_tex\save.tm2" */
void set_background_colour(s32 i);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void set_current_asset_registry_key(s32 base);
s32 rescache_lookup_current(s32 id);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
void *rescache_alloc_load_variantA(s32 id, u32 addr);

#ifdef VERSION_F2
extern char *D_005581A0[68];
#else
char *D_005581A0[68] = {
    "prize01.tm2", "prize02.tm2", "gallery01.tm2", "gallery02.tm2",
    "gallery03.tm2", "gallery04.tm2", "gallery05.tm2", "gallery06.tm2",
    "gallery07.tm2", "gallery08.tm2", "gallery09.tm2", "gallery10.tm2",
    "gallery11.tm2", "gallery12.tm2", "gallery13.tm2", "gallery14.tm2",
    "gallery15.tm2", "gallery16.tm2", "gallery17.tm2", "gallery18.tm2",
    "gallery19.tm2", "gallery20.tm2", "gallery21.tm2", "gallery22.tm2",
    "gallery23.tm2", "gallery24.tm2", "scr54_55.tm2", "scr56_57.tm2",
    "scr58_59.tm2", "scr60_61.tm2", "scr62_63.tm2", "scr64_65.tm2",
    "scr66_67.tm2", "scr68_69.tm2", "scr70_71.tm2", "scr72_73.tm2",
    "prize03.tm2", "costume01.tm2", "costume02.tm2", "costume03.tm2",
    "costume04.tm2", "costume05.tm2", "costume06.tm2", "costume07.tm2",
    "costume08.tm2", "costume09.tm2", "costume10.tm2", "costume11.tm2",
    "costume12.tm2", "costume13.tm2", "costume14.tm2", "costume15.tm2",
    "costume16.tm2", "costume17.tm2", "costume18.tm2", "costume19.tm2",
    "costume20.tm2", "costume21.tm2", "costume22.tm2", "costume23.tm2",
    "costume24.tm2", "costume25.tm2", "costume26.tm2", "costume27.tm2",
    "costume28.tm2", "costume29.tm2", "costume30.tm2", "costume31.tm2",
};
#endif      /* the prize pictures' names */
extern char D_00560130[];           /* "%s%s" */
#ifdef VERSION_F1_PAL
extern char D_00556B90[];           /* the picture's path, from its file */
char **get_prize_picture_files(void);
#endif
extern char D_00560140[];           /* "data\rom\tex\etc\prize\" */
s32 sprintf(char *s, const char *fmt, ...);
void release_assets_by_key_range(s32 base, s32 n);
void flCompact(void);
void Loading_DrawPictureThrice(void);
void load_shop_sound_bank(void);
void clear_collection_menu_context(void);
void run_collection_menu_task(TitleWork *w);

void request_launch_of_entry_one(TitleWork *w);

#if defined(VERSION_F1_US)
extern u16 gOptionsScenario[];        /* the scenario */
#endif

/* Loads the 0x44 prize pictures (resource ids 0x2600 on).
   File 1 only. */
void load_prize_pictures(void) {
#ifdef VERSION_F1_PAL
    char **files;
#endif
    char name[0x100];
    u32 buf;
    s32 i;
    char *p;

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gOptionsScenario[0] = 0xFFFF;   /* the US and PAL discs first say that no scenario is chosen */
#endif
#ifdef VERSION_F1_PAL
    buf = gOptionsWorkMemory[0];
    files = get_prize_picture_files();
    i = 0;
#else
    i = 0;
    buf = gOptionsWorkMemory[0];
#endif
    p = name;
    do {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00556B90, *files);
#else
        sprintf(name, D_00560130, D_00560140, D_005581A0[i]);
#endif
        if (gfx_decode_image_dispatch(p, (void *)buf, 0x10001, 0) != 0) {
            rescache_alloc_load_variantA(i + 0x2600, buf);
        }
        i++;
#ifdef VERSION_F1_PAL
        files++;
#endif
    } while (i < 0x44);
}

/* Frees them. */
void release_prize_pictures(void);

#ifdef VERSION_F2   /* File 2 has a two-way screen at this address, drawn from a render callback */
void func_00551330(void);
void Collection_RunTask(TitleWork *w);
void CollectionChoice_RunTask();

/* Main menu entry 2 in File 2: a two-choice screen drawn from a render callback; it returns to the title when cancelled or
   after 0x708 frames without input.
   File 2 only. */
void run_menu_entry_2(TitleWork *w) {
    switch (w->sub) {
    case 0:
        memset(gBootInfo, 0, sizeof(gBootInfo));
        w->unk6 = 1;
        w->cursor = w->savedChoice;
        w->timer = 0;
        register_unique_render_callback_up(func_00551330);
        w->sub++;
    case 1:
        if (++w->timer >= 10) {
            w->sub++;
            w->timer = 0;
        }
        break;
    case 2:
        if (++w->timer >= 0x708 || (w->pressed & PAD_BACK)) {
            request_bank_twelve_sound_by_event(1);
            w->sub = 6;
            w->timer = 0x14;
            AreaFade_Start(7);
            break;
        }
        if (w->held != 0) {
            w->timer = 0;
        }
        if (w->pressed & PAD_OK) {
            w->sub++;
            w->timer = 0x14;
            w->step = 0;
            w->unk3 = 0;
            w->savedChoice = w->cursor;
            request_bank_twelve_sound_by_event(4);
            AreaFade_Start(7);
        } else if ((w->any & 2) && w->cursor == 0) {
            w->cursor = 1;
            request_bank_twelve_sound_by_event(2);
        } else if ((w->any & 1) && w->cursor == 1) {
            w->cursor = 0;
            request_bank_twelve_sound_by_event(2);
        }
        break;
    case 3:
        if (--w->timer != 0) {
            break;
        }
        stop_movie_and_set_wait(w);
        unregister_render_callback(func_00551330);
        w->timer = 5;
        w->sub++;
    case 4:
        if (--w->timer != 0) {
            break;
        }
        w->sub++;
    case 5:
        switch (w->cursor) {
        case 0:
            Collection_RunTask(w);
            break;
        case 1:
            CollectionChoice_RunTask(w);
            break;
        }
        break;
    case 6:
        if (--w->timer == 0) {
            Movie_Destroy();
            w->sub++;
            w->timer = 10;
        }
        break;
    case 7:
        if (--w->timer != 0) {
            return;
        }
        Frame_RunSystemFrames(3);
        AreaFade_ResetAndClearPause();
        return_to_main_menu(w);
        unregister_render_callback(func_00551330);
        return;
    }
}
#else
/* The prize screen: loads, runs its menu (run_collection_menu_task) and returns to the title.
   File 1 only. */
void run_menu_entry_2(TitleWork *w) {
    switch (w->sub) {
    case 0:
        Loading_DrawPictureThrice();
        w->sub++;
    case 1:
        load_prize_pictures();
        load_shop_sound_bank();
        clear_collection_menu_context();
        w->sub++;
        break;
    case 2:
        run_collection_menu_task(w);
        break;
    case 3:
        release_prize_pictures();
        return_to_main_menu(w);
        break;
    }
}
#endif

/* Clears the selection screen's work area and loads its textures, including the save picture.
   File 1 only. */
void load_select_screen(TitleWork *w) {
    SelectWork *s;
    u32 buf;

    set_background_colour(0);
    s = D_003065FC[0];
    memset(s, 0, sizeof(SelectWork));
    load_selection_textures_key_4200(D_00559540, s->tex, 0x1B);
    s->unk8550 = D_002F88D1[0];
    s->unk8554 = gBootInfo[1];
    set_current_asset_registry_key(0x4200);
    if (rescache_lookup_current(0x421B) == 0) {
        buf = gOptionsWorkMemory[0];
        if (gfx_decode_image_dispatch(D_00560580, (void *)buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x421B, buf);
            s->saveTex = rescache_lookup_current(0x421B);
        }
    }
}

extern s32 D_003063E8[];          /* menu controls: held */
extern s32 gMenuPad[];          /* pressed */
extern u16 D_003063F8[];          /* repeating */
extern u8 gHasSuspendedGame[];         /* (Options) */
extern char *D_005595D0[];     /* the question's lines */
extern char D_005606A0[], D_005606A8[], D_005606B0[], D_005606B8[];   /* yes / no, highlighted or not */
void configure_stream_channel_level_ramp(s32 n, s32 limit, s32 frames);
void play_bank_sound_default(s32 id, s32 bank);
void request_stream_or_prior_transition(s32 a, s32 b, s32 c);
s32 McActResult(void);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
s32 load_item_message_event_list(u32 addr);
void Movie_StartSelectLoop(void);       /* SUBMAIN: the select screen's movie */
void build_select_lists(TitleWork *w);
void func_00542F70(TitleWork *w);
void draw_save_picture(SelectWork *s);
void run_scenario_step(TitleWork *w, SelectWork *s);
void run_character_step(TitleWork *w, SelectWork *s);
void run_partner_step(TitleWork *w, SelectWork *s);
void run_difficulty_step(TitleWork *w, SelectWork *s);

/* The background movie restarts every 0x1A5E0 frames. */
#define SELECT_MOVIE(s)                                 \
    do {                                                \
        (s)->movieTimer++;                              \
        if ((s)->movieTimer >= 0x1A5E0) {               \
            Movie_Destroy();                            \
            (s)->moviePlaying = 2;                      \
        }                                               \
        if ((s)->movieTimer >= 0x1A5EA) {               \
            Movie_StartSelectLoop();                            \
            (s)->moviePlaying = 1;                      \
            (s)->movieTimer = 0;                        \
        }                                               \
    } while (0)

#ifdef VERSION_F1_US
/* What the US select screen also calls. */
void PatchLoadinDNAS_Init(void);
s32 func_001D99C0(void);
s32 McActConChk(s32 a);
void McActMain(void);
void McActCheckSet(void);
s32 func_0034B080(u8 c);
#endif

#ifndef VERSION_F2
/* The select screen: first the save data question, then the screens of the select itself.
   File 1 only. */
void run_select_state_machine(TitleWork *w) {
#ifdef VERSION_F1_PAL
    char buf[16];
    s32 y;
    s32 i;
    char **text;
    SelectWork *s;

    s = D_003065FC[0];
#else
    SelectWork *s = D_003065FC[0];
#endif
#ifdef VERSION_F1_US
    s32 i;
    s32 y;
#endif

    s->held = D_003063E8[0];
    s->pressed = gMenuPad[0];
    s->nav = D_003063F8[0] | s->pressed;
    if (s->state >= 8 && s->state < 12) {
        s->idle++;
        if (s->held != 0) {
            s->idle = 0;
        }
        if (s->idle >= 9000) {
            request_bank_twelve_sound_by_event(1);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            s->state = 12;
            s->sel = 0;
            s->sub = 0;
        }
    }
    switch (s->state) {
    case 0:
        Frame_RunSystemFrames(3);
        AreaFade_ResetAndClearPause();
        if (D_00306659[0] == 3) {
            D_00306659[0] = 0;
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)
            if (!(gBootInfo[1] & 1)) {
                gHasSuspendedGame[0] = 0;
                gBootInfo[0x20] = 0;
            }
#endif
            s->state = 6;
        } else if (gBootInfo[1] & 1) {
            s->state = 6;
        } else {
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL)
            gHasSuspendedGame[0] = 0;
#endif
            AreaFade_Start(10);
            s->timer = 10;
            s->state++;
        }
        break;
    case 1:
        if (--s->timer == 0) {
#ifdef VERSION_F1_PAL
            s->pal_unk8570 = gOptions.language;
            gHasSuspendedGame[0] = 0;
#endif
            func_001C0940(3, 2);
            s->state++;
        }
        break;
    case 2:
#ifdef VERSION_F1_US
        /* The US discs load the DNAS data first (step 20), and only then look at what the card held. */
        if (func_001C0C20() == 0) {
            s->state = 20;
            PatchLoadinDNAS_Init();
        }
#elif defined(VERSION_F1_PAL)
        /* The PAL disc asks what the card held only once the save screen is done. */
        if (func_001C0C20() == 0) {
            if (McActResult() == 0) {
                gOptionsScenario[0] = 0;
                if (gSuspendedScenario[0] != 0) {
                    gOptionsScenario[0] = gSuspendedScenario[0];
                    gHasSuspendedGame[0] = 1;
                    gBootInfo[0x22] = 1;
                    s->state++;
                    s->sel = 0;
                } else {
                    s->state = 5;
                    s->sel = 0;
                    AreaFade_Start(9);
                    s->timer = 10;
                }
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
#else
        if (func_001C0C20() == 0) {
            if (gBootInfo[0x22] != 0) {
                s->state++;
                s->sel = 0;
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
#endif
        break;
    case 3:
#ifdef VERSION_F1_US
        /* The US discs keep watching the card while the question is up, and drop the question when the card goes. */
        if (McActConChk(0) == 0) {
            play_bank_sound_default(1, 0);
            gHasSuspendedGame[0] = 0;
            gBootInfo[0x20] = 0;
            gBootInfo[0x22] = 0;
            s->state = 5;
            AreaFade_Start(9);
            s->timer = 10;
            s->sel = 1;
        } else {
            McActMain();
            if ((s->nav & 8) && s->sel == 0) {
                play_bank_sound_default(2, 0);
                s->sel = 1;
            } else if ((s->nav & 4) && s->sel == 1) {
                play_bank_sound_default(2, 0);
                s->sel = 0;
            } else if (s->pressed & PAD_OK) {
                play_bank_sound_default(0, 0);
                func_001C0940(3, 4);
                s->state = 4;
                break;
            }
        }
        y = 0x90;
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, y);
        for (i = 0; i < 5; i++) {
            draw_text_at_cursor((u8 *)D_005595D0[i]);
            y += 0x14;
            set_active_font_cursor_xy(0x64, y);
        }
        set_active_font_cursor_xy(0x118, y + 0x14);
#else
        if ((s->nav & 8) && s->sel == 0) {
            play_bank_sound_default(2, 0);
            s->sel = 1;
        } else if ((s->nav & 4) && s->sel == 1) {
            play_bank_sound_default(2, 0);
            s->sel = 0;
        } else if (s->pressed & PAD_OK) {
            play_bank_sound_default(0, 0);
#ifdef VERSION_F1_PAL
            if (gBootInfo[0x22] == 1) {
                if (s->sel == 1) {
                    gBootInfo[0x20] = 0;
                    gBootInfo[0x22] = 0;
                } else {
                    gBootInfo[0x20] = 1;
                }
            } else {
                gBootInfo[0x20] = 0;
                gBootInfo[0x22] = 0;
            }
            s->state = 5;
            s->sel = 0;
            AreaFade_Start(9);
            s->timer = 10;
#else
            func_001C0940(3, 4);
            s->state = 4;
#endif
            break;
        }
#ifdef VERSION_F1_PAL
        y = 0x90;
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, y);
        text = get_suspended_game_question();
        for (i = 0; i < 5; i++) {
            func_1B5090(text[i]);
            y += 0x14;
            set_active_font_cursor_xy(0x64, y);
        }
        set_active_font_cursor_xy(0x8C, y - 0x14);
        if (s->sel == 0) {
            set_active_font_packed_rgba(0x80000080);
            strcpy(buf, get_plain_yes_no_label_unchecked(0));
            func_1B5090(buf);
            set_active_font_packed_rgba(0x80808080);
            sprintf(buf, D_005606A8, get_plain_yes_no_label_unchecked(1));
            func_1B5090(buf);
        } else {
            set_active_font_packed_rgba(0x80808080);
            sprintf(buf, D_005606B0, get_plain_yes_no_label_unchecked(0));
            func_1B5090(buf);
            set_active_font_packed_rgba(0x80000080);
            strcpy(buf, get_plain_yes_no_label_unchecked(1));
            func_1B5090(buf);
        }
        break;
#else
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x64, 0x90);
        draw_text_at_cursor((u8 *)D_005595D0[0]);
        set_active_font_cursor_xy(0x64, 0xA4);
        draw_text_at_cursor((u8 *)D_005595D0[1]);
        set_active_font_cursor_xy(0x64, 0xB8);
        draw_text_at_cursor((u8 *)D_005595D0[2]);
        set_active_font_cursor_xy(0x64, 0xCC);
        draw_text_at_cursor((u8 *)D_005595D0[3]);
        set_active_font_cursor_xy(0x118, 0xE0);
#endif
#endif
#ifndef VERSION_F1_PAL
        if (s->sel == 0) {
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)D_005606A0);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_005606A8);
        } else {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_005606B0);
            set_active_font_packed_rgba(0x80000080);
            draw_text_at_cursor((u8 *)D_005606B8);
        }
        break;
#endif
    case 4:
        if (func_001C0C20() == 0) {
            if (McActResult() == 0) {
                if (gBootInfo[0x22] == 1) {
                    if (s->sel == 1) {
                        gBootInfo[0x20] = 0;
                        gBootInfo[0x22] = 0;
                    } else {
                        gBootInfo[0x20] = 1;
                    }
                } else {
                    gBootInfo[0x20] = 0;
                    gBootInfo[0x22] = 0;
                }
            } else {
                gBootInfo[0x20] = 0;
                gBootInfo[0x22] = 0;
            }
            s->state = 5;
            s->sel = 0;
            AreaFade_Start(9);
            s->timer = 10;
        }
        break;
    case 5:
        if (--s->timer == 0) {
            if (gBootInfo[0x20] != 0) {
                Frame_RunSystemFrames(3);
                AreaFade_ResetAndClearPause();
                func_00542F70(w);
                gBootInfo[0x22] = 0;
                gBootInfo[0x20] = 1;
                w->unk70 = 1;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
                gBootInfo[3] = gOptionsScenario[0];
                gBootInfo[6] = func_0034B080(gBootInfo[3]);
#endif
                return;
            }
            s->state = 6;
        }
        break;
    case 6:
        build_select_lists(w);
        D_002F88D1[0] = s->unk8550;
        gBootInfo[1] = s->unk8554;
        load_item_message_event_list(gOptionsWorkMemory[0] + 0x33F000);
        s->state++;
        s->sel = 0;
        if (disabled_feature_query_zero(0xE) != 0) {
            s->timer = 1;
        } else {
            s->timer = 0x96;
            Movie_StartSelectLoop();
            s->moviePlaying = 1;
        }
        break;
    case 7:
        s->timer--;
        if (Movie_GetState() == 2 || s->timer <= 0) {
            s->timer = 0;
            s->state++;
            request_stream_or_prior_transition(0, 0x45, 0);
        }
        AreaFade_Start(8);
        break;
    case 8:
        run_scenario_step(w, s);
        if (s->state == 8 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 9:
        run_character_step(w, s);
        if (s->state == 9 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 10:
        run_partner_step(w, s);
        if (s->state == 10 && s->moviePlaying != 0) {
            SELECT_MOVIE(s);
        }
        break;
    case 11:
        run_difficulty_step(w, s);
        break;
    case 12:
        s->state++;
        s->timer2 = 0x14;
        AreaFade_Start(7);
        break;
    case 13:
        Movie_Destroy();
        s->timer2 = 10;
        s->state++;
        break;
    case 14:
        if (--s->timer2 == 0) {
            func_00542F70(w);
            AreaFade_ResetAndClearPause();
            return_to_main_menu(w);
            return;
        }
        return;
#ifdef VERSION_F1_US
    case 20:
        if (func_001D99C0() != 0) {
            if (McActResult() == 0 && gHasSuspendedGame[0] != 0) {
                if (gOptionsScenario[0] != 0) {
                    gBootInfo[0x22] = 1;
                    s->state = 3;
                    s->sel = 0;
                    McActCheckSet();
                    McActMain();
                } else {
                    s->state = 5;
                    s->sel = 0;
                    AreaFade_Start(9);
                    s->timer = 10;
                }
            } else {
                s->state = 5;
                s->sel = 0;
                AreaFade_Start(9);
                s->timer = 10;
            }
        }
        break;
#endif
    }
    if (s->state >= 8 && s->state < 12 && s->moviePlaying != 0) {
        s->movieTimer++;
        switch (s->movieStep) {
        case 0:
            if (s->movieTimer >= 0x1A5E0) {
                Movie_Destroy();
                s->moviePlaying = 2;
                s->movieStep = 1;
            }
            break;
        case 1:
            if (s->movieTimer >= 0x1A5EA) {
                Movie_StartSelectLoop();
                s->moviePlaying = 1;
                s->movieTimer = 0;
                s->movieStep = 0;
            }
            break;
        }
    }
#ifdef VERSION_F1_US
    if ((s->state > 0 && s->state < 6) || s->state == 20) {
        draw_save_picture(s);
    }
#else
    if (s->state > 0 && s->state < 6) {
        draw_save_picture(s);
    }
#endif
}
#endif


void stop_three_stream_channels(void);
void release_selection_textures(s32 n);

/* Leaving the select screen: stop the music, free select.tex.
   Both games. */
void func_00542F70(TitleWork *w) {
    stop_three_stream_channels();
#ifdef VERSION_F2
    release_selection_textures(0x24);
#else
#ifdef VERSION_F1_PAL
    clear_frame_callbacks();
#endif
    release_selection_textures(0x1C);
#endif
}

extern Sprite2D D_005595B0;     /* the save data picture */

/* Draws the save picture sprite of the selection screen, when it is loaded.
   File 1 only. */
void draw_save_picture(SelectWork *s) {
    if (s->saveTex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &s->saveTex);
        flSetRenderState(4, s->saveTex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_005595B0);
    }
}

extern UiDef D_005584A8[];      /* the select screen's pictures */
#ifdef VERSION_F2
extern UiDef D_005589C0[18];
#else
UiDef D_005589C0[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00559120[5];
#else
UiDef D_00559120[5] = {
    { 26, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 25, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00559190[27];
#else
UiDef D_00559190[27] = {
    { 7, 0, 0, 0, 288, 112, 352, 320, 0, 0, 256, 256 },
    { 5, 0, 0, 0, 56, 32, 72, 32, 128, 192, 72, 32 },
    { 5, 0, 0, 0, 128, 32, 384, 32, 200, 192, 16, 32 },
    { 5, 0, 1, 0, 512, 32, 72, 32, 128, 192, 72, 32 },
    { 0, 0, 0, 0, 192, 34, 256, 32, 0, 224, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 0, 192, 32 },
    { 15, 0, 0, 0, 88, 112, 192, 32, 0, 32, 192, 32 },
    { 16, 0, 0, 0, 63, 180, 242, 24, 0, 0, 32, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 224, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 2, 0, 0, 0, 56, 112, 256, 32, 0, 192, 256, 32 },
    { 15, 0, 0, 0, 104, 112, 160, 32, 0, 64, 160, 32 },
    { 15, 0, 0, 0, 104, 108, 160, 32, 0, 92, 160, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 176, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 180, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 224, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 228, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 272, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 280, 256, 32, 0, 0, 256, 32 },
    { 1, 0, 0, 0, 56, 320, 256, 32, 0, 192, 256, 32 },
    { 1, 0, 0, 0, 56, 328, 256, 32, 0, 0, 256, 32 },
};
#endif
#ifdef VERSION_F2
extern UiDef D_00558430[5];
#else
UiDef D_00558430[5] = {
    { 2, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 4, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 0, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 3, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
    { 1, 0, 0, 0, 0, 0, 256, 192, 0, 0, 256, 192 },
};
#endif     /* a save file's frame, per kind */
extern UiDef D_00558494;        /* an empty file */
extern u8 gSystemSave[];         /* the system save */
extern u8 D_0030665B[];         /* (Options) */
s32 func_0034B080(u8 c);
s32 func_0034B0C0(s32 i);
s32 func_0034D610(s32 i);

/* The parts of the save data the select screen reads: the files that exist, each file's items, score and costume slots. */
typedef struct {
    u8 pad0[0x16];
    u16 score;              /* 0x16 */
    u8 pad18[0x58 - 0x18];
    u16 slot[8][4];         /* 0x58 */
} SaveFileRec;
typedef struct {
#ifdef VERSION_F1_PAL       /* the PAL disc's save is shorter */
    u8 pad0[0x4C8];
    s32 itemBits[5][2];     /* 0x4C8: per file, a bit per item */
    u8 pad4F0[0x66C - 0x4F0];
    SaveFileRec file[5];    /* 0x66C */
    u8 pad964[0x2340 - 0x964];
    s32 fileBits[1];        /* 0x2340: a bit per file that exists */
#else
    u8 pad0[0x51C];
    s32 itemBits[5][2];     /* 0x51C: per file, a bit per item */
    u8 pad544[0x23A4 - 0x544];
    SaveFileRec file[5];    /* 0x23A4 */
    u8 pad269C[0x4078 - 0x269C];
    s32 fileBits[1];        /* 0x4078: a bit per file that exists */
#endif
} SelectSave;
#define SELECT_SAVE ((SelectSave *)gSystemSave)

/* The per-file lists of the select screen sit at fixed distances from each other; one pointer into the first reaches the entry of file place n in all of them. */
typedef struct {
    u8 pad0[0x28];
    s32 shown;              /* 0x28: the file's place on the screen is filled */
    u8 pad2C[0xB8 - 0x2C];
    s32 file;               /* 0xB8: save file number */
    u8 padBC[0x144 - 0xBC];
    s32 score;              /* 0x144 */
    u8 pad148[0x1D0 - 0x148];
    s32 unk1D0;             /* 0x1D0 */
} SelectColumn;
/* The item count sits too far into the struct for a 16-bit offset: the original adds the whole offset to the column pointer. */
#define SELECT_ITEM_COUNT(col) (*(s32 *)((u8 *)(col) + 0x8290)) /* match: member access splits the offset into hi and lo */

/* Sets the select screen up: its pictures, and the save files with their items.
   File 1 only. */
void build_select_lists(TitleWork *w) {
    SelectWork *s;
    u8 *opt;
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    SelectColumn *row;
    s32 m;
    s32 c;
    s32 v;
    f32 f;
    s32 cnt;
    SelectColumn *col;

    gBootInfo[3] = 0;
    opt = gBootInfo;
    s = D_003065FC[0];
    for (i = 0; i < 4; i++) {
        opt[8 + i] = 0;
        ((s16 *)opt)[8 + i] = 0;
        opt[0xC + i] = 0;
    }
    opt[4] = 1;
    opt[5] = 0;
    e = &s->elems[35];
    d = D_005584A8;
    for (i = 6; i < 128; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[128];
    d = D_005589C0;
    for (i = 0; i < 93; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    d = D_00559120;
    for (i = 0; i < 4; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    e = &s->elems[256];
    d = D_00559190;
    for (i = 0; i < 27; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        UI_SET(e, d);
        e->color = -1;
    }
    for (i = 0; i < 35; i++) {
        s->file[i] = -1;
        s->score[i] = 0;
        s->unk1D0[i] = -1;
    }
    n = 0;
    for (i = 0; i <= 4; i++) {
        s32 word = SELECT_SAVE->fileBits[i >> 5];
        if (word & (1 << (i % 32))) {
            col = (SelectColumn *)((u8 *)&s->file[n] - 0xB8);
            col->file = i;
            col->unk1D0 = func_0034B0C0(i);
            v = SELECT_SAVE->file[i].score;
            if (v > 9999) {
                v = 9999;
            }
            col->score = v;
            SELECT_ITEM_COUNT(col) = 0;
            k = 0;
            for (j = 0; j < 64; j++) {
                if (SELECT_SAVE->itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    s->items[n][k] = j;
                    k++;
                    SELECT_ITEM_COUNT(col)++;
                }
            }
            cnt = SELECT_ITEM_COUNT(col);
            if (cnt < 13) {
                f = 0.0f;
            } else {
                f = 12.0f / (f32)cnt;
            }
            if (cnt - 12 <= 0) {
                s->unk8362[n] = 0;
                s->unk831C[n] = 0;
            } else {
                s->unk831C[n] = 200.0f * f;
                s->unk8362[n] = (200 - s->unk831C[n]) / (s16)(SELECT_ITEM_COUNT(col) - 12);
                s->unk831C[n] += (s16)(200 - (s->unk831C[n] + s->unk8362[n] * (SELECT_ITEM_COUNT(col) - 12)));
            }
            n++;
        }
        s->unk83AC[i] = func_0034D610(i & 0xFF) & 0xFF;
        for (j = 0; j < 8; j++) {
            if (SELECT_SAVE->file[i].slot[j][0] != 0 || SELECT_SAVE->file[i].slot[j][1] != 0 || SELECT_SAVE->file[i].slot[j][2] != 0 || SELECT_SAVE->file[i].slot[j][3] != 0) {
                s->unk8438[i][j] = 1;
            } else {
                s->unk8438[i][j] = 0;
            }
        }
    }
    s->files = n;
    if (!(gBootInfo[1] & 1)) {
        if (s->file[n - 1] == 4) {
            if (s->score[n - 1] == 0) {
                s->cur = n - 1;
            } else {
                c = D_0030665B[0];
                for (k = 0; k < n; k++) {
                    if (s->unk1D0[k] == c) {
                        break;
                    }
                }
                if (k >= n) {
                    s->cur = 0;
                } else {
#ifdef VERSION_F1_PAL
                    s->cur = k;
#else
                    s->cur = func_0034B080(c);
#endif
                }
            }
        } else {
            s->cur = n - 1;
        }
    } else {
        s->cur = 0;
    }
    m = 0;
    for (i = 0; i < 35; i++) {
        row = (SelectColumn *)((s32 *)s + i);
        c = row->file;
        if (c != -1) {
            if (c < 5) {
                d = &D_00558430[c];
            } else {
                d = &D_00558494;
            }
            e = &s->elems[m];
            UI_SET(e, d);
            if (i == 0) {
                e->color = -1;
            } else {
                e->color = 0xFF808080;
            }
            row->shown = 1;
            m++;
        }
    }
    d = &D_00558494;
    for (e = &s->elems[m]; m < 35; m++, e++) {
        UI_SET(e, d);
        e->color = 0xFF808080;
        s->shown[m] = -1;
    }
}

void Vram_DeleteAllTextures(void);
void step_scenario_wheel_turn(SelectWork *s, s32 dir);
void fade_scenario_wheel_arrow(UiElem *e, s32 n);
#ifndef VERSION_F1_PAL
void go_to_character_step(SelectWork *s);
#endif
void hide_scenario_wheel_arrows(SelectWork *s);
void show_scenario_wheel(SelectWork *s);
void show_scenario_item_list(SelectWork *s);
#ifndef VERSION_F1_PAL
void draw_scenario_step(SelectWork *s);
#endif

extern s16 D_005593B0[35], D_00559400[35], D_00559450[35], D_005594A0[35];   /* wheel places */

/* Puts the files (scenarios) on the wheel, the current one in front.
   File 1 only. */
static void place_scenarios_on_wheel(SelectWork *s) {
    UiElem *e;
    s32 k;
    s32 t = s->cur;
    s16 *px = D_005593B0;
    s16 *py = D_00559400;
    s16 *pw = D_00559450;
    s16 *ph = D_005594A0;

    for (k = 0; k < 35; k++) {
        e = &s->elems[t];
        e->visible = 1;
        e->bx = *px++;
        e->by = *py++;
        e->bw = *pw++;
        e->bh = *ph++;
        if (e->bx < 0) {
            if (e->bx + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (e->bx >= 0x280) {
            e->visible = 0;
        }
        if (t == s->cur) {
            e->color = -1;
        } else {
            e->color = 0xFF808080;
        }
        if (++t == 35) {
            t = 0;
        }
    }
}

#pragma push
#pragma optimization_level 4
/* Starts a turn of the wheel (dir 1: backwards).
   Both games. */
static void start_scenario_wheel_turn(SelectWork *s, s32 dir) {
    s32 i;
    s32 v;

    if (dir == 1) {
        for (i = 0; i < 35; i++) {
            v = s->order[i] + 1;
            if (v == 35) {
                v = 0;
            }
            s->order2[i] = v;
        }
    } else {
        for (i = 0; i < 35; i++) {
            v = s->order[i] - 1;
            if (v < 0) {
                v += 35;
            }
            s->order2[i] = v;
        }
    }
    for (i = 0; i < 35; i++) {
        s->fx[i] = (s16)D_005593B0[s->order[i]];
        s->tx[i] = (s16)D_005593B0[s->order2[i]];
        s->angle[i] = 0;
        if (dir == 1) {
            s->dx[i] = (s->tx[i] - s->fx[i]) / 8.0f;
        } else {
            s->dx[i] = -1.0f * ((s->fx[i] - s->tx[i]) / 8.0f);
        }
        s->speed[i] = 0x1000;
        s->dy[i] = (f32)((s16)D_00559400[s->order2[i]] - (s16)D_00559400[s->order[i]]) / 8.0f;
        s->dh[i] = (f32)((s16)D_005594A0[s->order2[i]] - (s16)D_005594A0[s->order[i]]) / 4.0f;
        s->dw[i] = (f32)((s16)D_00559450[s->order2[i]] - (s16)D_00559450[s->order[i]]) / 4.0f;
        s->elems[i].color = (s->elems[i].color & 0xFF000000) | 0x808080;
    }
}
#pragma pop

/* Select step 8: choose a scenario. The game's word for a scenario here is "file": the wheel lists the files, each with
   its story text and its saved items, and the pick sets gBootInfo[6] (the file) and gBootInfo[3] (that file's scenario
   number, which game setup stores as the scenario). The items list shows on request.
   File 1 only. */
void run_scenario_step(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 k;
    s32 v;
    UiElem *e;
    s32 *p;

    switch (s->sel) {
    case 0:
        for (i = 0; i < 35; i++) {
            s->order[i] = i;
            s->order2[i] = i;
        }
        for (i = 0; i < s->cur; i++) {
            for (k = 0; k < 35; k++) {
                p = &s->order[k];
                v = *p - 1;
                if (v < 0) {
                    v += 35;
                }
                *p = v;
                s->order2[k] = v;
            }
        }
        place_scenarios_on_wheel(s);
        for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
            e->visible = 1;
        }
        for (e = &s->elems[62], i = 62; i < 83; i++, e++) {
            e->visible = 0;
        }
        s->elems[36].visible = 0;
        s->elems[37].visible = 0;
        s->unk24 = 0;
        s->sel++;
        s->timer2 = 0x14;
        AreaFade_Start(8);
        Vram_DeleteAllTextures();
#ifdef VERSION_F1_PAL
        register_unique_render_callback_up(draw_scenario_step);
#endif
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & 0x200) {
            s->sel = 3;
            show_scenario_item_list(s);
            request_bank_twelve_sound_by_event(2);
            break;
        } else if (s->pressed & SELECT_BACK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            configure_stream_channel_level_ramp(0, 0, 0x14);
            break;
        } else if (s->pressed & PAD_OK) {
            hide_scenario_wheel_arrows(s);
            request_bank_twelve_sound_by_event(7);
            s->sel = 4;
            s->timer2 = 0x14;
            AreaFade_Start(7);
            break;
        } else if ((s->nav & 8) && s->cur != s->files - 1) {
            s->sub = 0;
            goto turn;
        } else if ((s->nav & 4) && s->cur != 0) {
            s->sub = 1;
            goto turn;
        }
        fade_scenario_wheel_arrow(&s->elems[36], 0x24);
        fade_scenario_wheel_arrow(&s->elems[37], 0x25);
        s->elems[36].visible = 1;
        s->elems[37].visible = 1;
        if (s->cur == 0) {
            s->elems[36].visible = 0;
        }
        if (s->cur == s->files - 1) {
            s->elems[37].visible = 0;
        }
        break;
    case 2:
        step_scenario_wheel_turn(s, s->sub);
        if (--s->timer2 == 0) {
            if (s->sub == 0) {
                s->cur++;
            } else {
                s->cur--;
            }
            for (i = 0; i < 35; i++) {
                s->order[i] = s->order2[i];
            }
            place_scenarios_on_wheel(s);
            s->sel--;
        }
        break;
    case 3:
        if (s->pressed & 0x200) {
            s->sel = 1;
            show_scenario_wheel(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->file[s->cur]]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            v = 1;
            if (s->unk24 == v) {
                if (disabled_feature_query_zero(0xE) != 0) {
                    s->timer2 = 1;
                } else {
                    Movie_Destroy();
                    s->timer2 = 10;
                }
            } else {
                s->timer2 = v;
            }
            s->sel++;
            return;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
#ifdef VERSION_F1_PAL
            unregister_render_callback(draw_scenario_step);
#endif
            if (s->unk24 == 1) {
                func_00542F70(w);
                AreaFade_ResetAndClearPause();
                return_to_main_menu(w);
            } else {
                gBootInfo[6] = s->file[s->cur];
                gBootInfo[3] = func_0034B0C0(gBootInfo[6]);
                go_to_character_step(s);
            }
        }
        return;
    }
    DRAW_STEP(draw_scenario_step(s));
    return;
turn:
    hide_scenario_wheel_arrows(s);
    request_bank_twelve_sound_by_event(6);
    s->timer2 = 8;
    start_scenario_wheel_turn(s, s->sub);
    DRAW_STEP(draw_scenario_step(s));
    s->sel = 2;
}


/* Puts the title menu in state 9 with no selection.
   File 1 only. */
#ifdef VERSION_F1_PAL
static
#endif
void go_to_character_step(SelectWork *s) {
    s->state = 9;
    s->sel = 0;
    s->sub = 0;
}

/* Hides the wheel's arrows.
   Both games. */
void hide_scenario_wheel_arrows(SelectWork *s) {
    s->elems[36].anim = 0;
    s->elems[37].anim = 0;
    s->elems[36].visible = 0;
    s->elems[37].visible = 0;
}


/* Back from the item list to the wheel.
   File 1 only. */
void show_scenario_wheel(SelectWork *s) {
    s32 i;
    UiElem *e;

    place_scenarios_on_wheel(s);
    for (e = &s->elems[36], i = 0; i < 59; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 1;
    }
    s->elems[36].visible = 0;
    s->elems[37].visible = 0;
}

/* The current file's item list.
   File 1 only. */
void show_scenario_item_list(SelectWork *s) {
    s32 i;
    UiElem *e;

    for (e = &s->elems[35], i = 35; i < 62; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[0], i = 0; i < 6; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[36], i = 36; i < 59; i++, e++) {
        e->visible = 0;
    }
    for (e = &s->elems[62], i = 62; i < 99; i++, e++) {
        e->visible = 1;
    }
    for (e = &s->elems[83], i = 83; i < 88; i++, e++) {
        if (i - 0x53 == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
    }
    s->elems[67].bh = s->unk831C[s->file[s->cur]];
    s->scroll = 0;
}

/* Built at optimization level 4 (the wheel's turn). */
#pragma push
#pragma optimization_level 4

/* One frame of the wheel's turn.
   Both games. */
void step_scenario_wheel_turn(SelectWork *s, s32 dir) {
    s32 i;
    UiElem *e = s->elems;
    s16 t;

#ifdef VERSION_F2
    for (i = 0; i < 35; i++) {
        if (e->used == 0) {
            continue;   /* @bug: e stays on this element, so no later one moves either */
        }
#else
    for (i = 0; i < 35; i++, e++) {
#endif
        e->visible = 1;
        if (s->fx[i] < 800.0f && !(s->fx[i] <= -300.0f)) {
            if (!(s->tx[i] < 800.0f)) {
                e->visible = 0;
            }
            s->angle[i] = (s->angle[i] + s->speed[i]) & 0x7FFF;
            s->fx[i] += s->dx[i];
            if (!(s->dx[i] < 0.0f)) {
                if (!(s->fx[i] < s->tx[i])) {
                    s->fx[i] = s->tx[i];
                    s->dx[i] = 0.0f;
                    s->speed[i] = 0;
                    if (s->fx[i] == (f32)(s16)D_005593B0[0]) {
                        s->elems[i].color = -1;
                    }
                }
            } else if (s->fx[i] <= s->tx[i]) {
                s->fx[i] = s->tx[i];
                s->dx[i] = 0.0f;
                s->speed[i] = 0;
                if (s->fx[i] == (f32)(s16)D_005593B0[0]) {
                    s->elems[i].color = -1;
                }
            }
            e->bx = s->fx[i];
            e->bw = (f32)e->bw + s->dw[i];
            if (!(s->dw[i] < 0.0f)) {
                if (e->bw >= (s16)D_00559450[s->order2[i]]) {
                    s->dw[i] = 0.0f;
                    e->bw = D_00559450[s->order2[i]];
                }
            } else if (e->bw <= (s16)D_00559450[s->order2[i]]) {
                s->dw[i] = 0.0f;
                e->bw = D_00559450[s->order2[i]];
            }
            e->bh = (f32)e->bh + s->dh[i];
            if (!(s->dh[i] < 0.0f)) {
                if (e->bh >= (s16)D_005594A0[s->order2[i]]) {
                    s->dh[i] = 0.0f;
                    e->bh = D_005594A0[s->order2[i]];
                }
            } else if (e->bh <= (s16)D_005594A0[s->order2[i]]) {
                s->dh[i] = 0.0f;
                e->bh = D_005594A0[s->order2[i]];
            }
            e->by = 0x110 - e->bh;
        }
        t = e->bx;
        if (t < 0) {
            if (t + e->bw <= 0) {
                e->visible = 0;
            }
        } else if (t >= 0x280) {
            e->visible = 0;
        }
#ifdef VERSION_F2
        e++;
#endif
    }
}
#pragma pop

extern f32 D_00239CB8;          /* 2 pi */

/* The wheel's arrows (pictures 0x24, 0x25): fade in, hold, fade out.
   File 1 only. */
void fade_scenario_wheel_arrow(UiElem *e, s32 n) {
    if (n == 0x24 || n == 0x25) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}

void draw_select_pictures(SelectWork *s, UiElem *e, s32 n);   /* draws n pictures */
char **get_scenario_description_lines(s32 file);                        /* a file's description lines */
char *decode_event_list_text(s32 file, s32 item);               /* an item's name */
s32 sprintf(char *dst, const char *fmt, ...);
extern char D_00560720[];       /* no items */
extern char D_00560740[];       /* "%3d%%" (found) */
extern char *D_00558410[];      /* debug: file names */

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
void set_active_font_no_shadow(s32 a);
#endif

/* Draws the scenario wheel (the files), or the item list.
   File 1 only. */
#ifdef VERSION_F1_PAL
void draw_scenario_step(void) {
    /* match: this order of the locals */
    s32 t;
    UiElem tmp;
    char buf[0x10];
    UiElem *e;
    char **lines;
    s32 file;
    SelectWork *s;
    s32 i;
    s32 y;

    s = D_003065FC[0];
#else
void draw_scenario_step(SelectWork *s) {
    UiElem tmp;
    char buf[0x10];
    UiElem *e;
    char **lines;
    s32 file;
    s32 t;
    s32 i;
    s32 y;
#endif

    if (s->sel == 3) {
        s->elems[67].visible = 1;
        s->elems[67].bh = s->unk831C[s->file[s->cur]];
        e = &s->elems[67];
        if (s->elems[67].bh != 0) {
            e->by = s->unk8362[s->file[s->cur]] * s->scroll + 0x9A;
            draw_select_pictures(s, e, 1);
        }
        s->elems[67].visible = 0;
        for (e = &s->elems[90], i = 0; i < 8; i++, e++) {
            if (s->unk8438[s->file[s->cur]][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
        }
    }
    t = s->cur - 2;
    if (t < 0) {
        t += 35;
    }
    for (i = 0; i < 6; i++) {
        e = &s->elems[t];
        if (s->sel == 3) {
            e->visible = 0;
        } else {
            if (e->page == 5) {
                e->frame = (e->frame + 1) & 7;
                tmp = *e;
                tmp.page = e->frame + 0x11;
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
            if (++t == 35) {
                t = 0;
            }
        }
    }
    draw_select_pictures(s, &s->elems[35], 0x40);
    if (s->cur < 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        /* The US discs keep the item lists by wheel place, not by file, and write them without the text's shadow
           and further left. */
        if (s->sel == 3) {
            if (s->itemCount[s->cur] == 0) {
                set_font_square_size(0x14);
                set_active_font_no_shadow(1);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor((u8 *)D_00560720);
                set_active_font_no_shadow(0);
            } else {
                set_font_square_size(0x14);
                set_active_font_no_shadow(1);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x38, y);
                    draw_text_at_cursor((u8 *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
                draw_text_at_cursor((u8 *)buf);
                set_active_font_no_shadow(0);
            }
            return;
        }
#elif defined(VERSION_F1_PAL)
        if (s->sel == 3) {
            if (s->itemCount[s->cur] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                func_1B5090(get_no_items_text()[0]);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x38, y);
                    func_1B5090((char *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
                func_1B5090((char *)buf);
            }
            return;
        }
#else
        if (s->sel == 3) {
            file = s->file[s->cur];
            if (s->itemCount[file] == 0) {
                set_font_square_size(0x14);
                set_active_font_cursor_xy(0x90, 0xEA);
                draw_text_at_cursor((u8 *)D_00560720);
            } else {
                set_font_square_size(0x14);
                for (i = s->scroll, y = 0x90; i < s->itemCount[s->file[s->cur]]; y += 0x14, i++) {
                    if (i - s->scroll > 11) {
                        break;
                    }
                    set_active_font_cursor_xy(0x90, y);
                    file = s->file[s->cur];
                    draw_text_at_cursor((u8 *)decode_event_list_text(file, (u8)s->items[file][i]));
                }
                set_active_font_cursor_xy(0x1F4, 0x6E);
                sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
                draw_text_at_cursor((u8 *)buf);
            }
            return;
        }
#endif
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x54, 0x12A);
#ifdef VERSION_F1_PAL
        for (lines = get_scenario_text_lines(s->file[s->cur]); *lines != NULL;) {
            func_1B5090(*lines++);
#else
        for (lines = get_scenario_description_lines(s->file[s->cur]); *lines != NULL;) {
            draw_text_at_cursor((u8 *)*lines++);
#endif
        }
        if (disabled_feature_query_zero(0) != 0) {
#ifdef VERSION_F1_PAL
            func_1B5090(D_00558410[s->file[s->cur]]);
#else
            draw_text_at_cursor((u8 *)D_00558410[s->file[s->cur]]);
#endif
        }
    }
}


typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} Rect2D;

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
u32 D_00559640[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};    /* textured sprite packet */

/* A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), as main's
   Sprite2D_DrawTexRectScreen with its depth passed in.
   Both games. */
void func_00548EB0(Sprite2D *s, s32 z) {
#ifdef VERSION_F2_PAL
    u64 *p;     /* match: PAL steps through the packet's words */
#endif
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        /* match: the statements in this order give the original registers */
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        flPS2_Mem_move16_16A((u128 *)D_00559640, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000018);
        p[0] = 0x535310;
        p++;
        p++;
        c = convert_color_to_half_intensity(s->color, 0);
        p[0] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        p[1] = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        p[1] = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#else
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#endif
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
s32 Sprite2D_DrawRectScreen(Rect2D *r);
s32 Sprite2D_DrawTexTriScreen(Tri2D *t);

s32 Sprite2D_DrawRectGame(Rect2D *r);
u32 D_0055B210[56] = {
    0xFF5A5A5A, 0xFF5A5A00, 0xFF005A5A, 0xFF005A00, 0xFF5A005A, 0xFF5A0000, 0xFF00005A,
    0xFF3C3C3C, 0xFF3C3C00, 0xFF003C3C, 0xFF003C00, 0xFF3C003C, 0xFF3C0000, 0xFF00003C,
    0xFF1E1E1E, 0xFF1E1E00, 0xFF001E1E, 0xFF001E00, 0xFF1E001E, 0xFF1E0000, 0xFF00001E,
    0xFF0F0F0F, 0xFF141408, 0xFF081414, 0xFF081408, 0xFF140814, 0xFF140808, 0xFF080814,
    0xFF0A0A0A, 0xFF0F0F05, 0xFF050F0F, 0xFF050F05, 0xFF0F050F, 0xFF0F0505, 0xFF05050F,
    0xFF070707, 0xFF070700, 0xFF000707, 0xFF000700, 0xFF070007, 0xFF070000, 0xFF000007,
    0xFF040404, 0xFF040400, 0xFF000404, 0xFF000400, 0xFF040004, 0xFF040000, 0xFF000004,
    0xFF010101, 0xFF010100, 0xFF000101, 0xFF000100, 0xFF010001, 0xFF010000, 0xFF000001,
};        /* 8 rows of 7 colours */

/* Draws a 7 by 8 grid of the colours D_0055B210 and a red line across it at y 0xC0-0xC1.
   Both games. */
void func_0054C240(void) {
    s16 x;
    s16 y;
    Rect2D r;
    Rect2D line;
    u32 *c;
    s32 row;
    s32 col;

    y = 0x60;
    c = D_0055B210;
    for (row = 0; row < 8; row++) {
        x = 0;
        for (col = 0; col < 7; col++) {
            r.x0 = x;
            r.y0 = y;
            r.x1 = r.x0 + 0x5C;
            r.y1 = r.y0 + 0x10;
            r.color = *c++;
            Sprite2D_DrawRectScreen(&r);
            x += 0x5C;
        }
        y += 0x10;
    }
    line.x0 = 0;
    line.color = 0xFFFF0000;
    line.y0 = 0xC0;
    line.x1 = 0x280;
    line.y1 = 0xC0;
    Sprite2D_DrawRectGame(&line);
    line.y0 = 0xC1;
    line.y1 = 0xC1;
    Sprite2D_DrawRectGame(&line);
}

/* Draws n of the select screen's pictures: blend mode by kind, mirrored (c) or flipped (d).
   Both games. */
#ifdef VERSION_F2_PAL    /* match: the same with the sprite's fields through pointers */
void draw_select_pictures(SelectWork *s, UiElem *e, s32 n) {
    s32 i;
    Sprite2D sp;
    s16 *v0p;
    Rect2D r;
    Tri2D tri;
    s32 tex;
    s16 *yp;
    u32 *cp;
    s16 *wp;
    s16 *u1p;
    s16 *hp;
    s16 *u0p;
    s16 *v1p;

    begin_render_pass_once();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        switch (e->b) {
        case 0:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x5E, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            cp = &sp.color;
            yp = &sp.y;
            wp = &sp.w;
            hp = &sp.h;
            *cp = e->color;
            sp.x = e->bx;
            *yp = e->by;
            *wp = e->bw;
            *hp = e->bh;
            if (sp.x < 0x280 && sp.x + *wp > 0 && *yp < 0x1E0 && *yp + *hp > 0) {
                if (e->c == 1) {
                    u1p = &sp.u1;
                    u0p = &sp.u0;
                    v0p = &sp.v0;
                    v1p = &sp.v1;
                    *u1p = e->u0;
                    *u0p = *u1p + e->u1 - 1;
                    *v0p = e->v0;
                    *v1p = *v0p + e->v1 - 1;
                } else {
                    u1p = &sp.u1;
                    u0p = &sp.u0;
                    v0p = &sp.v0;
                    v1p = &sp.v1;
                    *u0p = e->u0;
                    *v0p = e->v0;
                    *u1p = *u0p + e->u1 - 1;
                    *v1p = *v0p + e->v1 - 1;
                }
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        func_00548EB0(&sp, -0x18);
                        break;
                    case 3:
                        func_00548EB0(&sp, -0x20);
                        break;
                    case 4:
                        func_00548EB0(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    s16 y;
                    s16 u;
                    s16 v;

                    tri.color = *cp;
                    tri.x0 = sp.x;
                    tri.y0 = y = *yp;
                    tri.u0 = u = *u0p;
                    tri.v0 = v = *v1p;
                    tri.x1 = sp.x + *wp;
                    tri.y1 = y;
                    tri.u1 = *u1p;
                    tri.v1 = v;
                    tri.x2 = sp.x;
                    tri.y2 = y + *hp;
                    tri.u2 = u;
                    tri.v2 = *v0p;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + *wp;
                    tri.y0 = *yp + *hp;
                    tri.u0 = *u1p;
                    tri.v0 = *v0p;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
#else
void draw_select_pictures(SelectWork *s, UiElem *e, s32 n) {
    Sprite2D sp;
    Tri2D tri;
    Rect2D r;
    s32 tex;
    s32 i;

    begin_render_pass_once();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        switch (e->b) {
        case 0:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x5E, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp.color = e->color;
            sp.x = e->bx;
            sp.y = e->by;
            sp.w = e->bw;
            sp.h = e->bh;
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1E0 && sp.y + sp.h > 0) {
                if (e->c == 1) {
                    sp.u1 = e->u0;
                    sp.u0 = sp.u1 + e->u1 - 1;
                    sp.v0 = e->v0;
                    sp.v1 = sp.v0 + e->v1 - 1;
                } else {
                    sp.u0 = e->u0;
                    sp.v0 = e->v0;
                    sp.u1 = sp.u0 + e->u1 - 1;
                    sp.v1 = sp.v0 + e->v1 - 1;
                }
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        func_00548EB0(&sp, -0x18);
                        break;
                    case 3:
                        func_00548EB0(&sp, -0x20);
                        break;
                    case 4:
                        func_00548EB0(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    tri.color = sp.color;
                    tri.x0 = sp.x;
                    tri.y0 = sp.y;
                    tri.u0 = sp.u0;
                    tri.v0 = sp.v1;
                    tri.x1 = sp.x + sp.w;
                    tri.y1 = sp.y;
                    tri.u1 = sp.u1;
                    tri.v1 = sp.v1;
                    tri.x2 = sp.x;
                    tri.y2 = sp.y + sp.h;
                    tri.u2 = sp.u0;
                    tri.v2 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + sp.w;
                    tri.y0 = sp.y + sp.h;
                    tri.u0 = sp.u1;
                    tri.v0 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
#endif

/* --- select step 9: the character (and costume) --- */

extern u8 *D_00558300[];        /* per save file: the character/costume pairs */
extern u8 D_00358F00[];         /* SUBMAIN: the extra characters, 12 bytes each */
static void go_to_scenario_step(SelectWork *s);
static void go_to_partner_step(SelectWork *s);
void hide_character_item_list(SelectWork *s);
void show_character_item_list(SelectWork *s);
static void func_00544FA0(UiElem *e, s32 n);
static void place_character_portraits(TitleWork *w, SelectWork *s);
void start_character_wheel_turn(TitleWork *w, SelectWork *s);
void step_character_wheel_turn(TitleWork *w, SelectWork *s);
void reset_character_wheel(TitleWork *w, SelectWork *s);
void fade_character_arrow(UiElem *e, s32 n);
#ifndef VERSION_F1_PAL
void draw_character_step(TitleWork *w, SelectWork *s);
#endif

/* Hides the arrows and the characters' highlights.
   Both games. */
void func_00545A70(SelectWork *s) {
    s32 i;

#ifdef VERSION_F2   /* File 2 has one more element before these */
    s->elems[152].anim = 0;
    s->elems[153].anim = 0;
    s->elems[152].visible = 0;
    s->elems[153].visible = 0;
#else
    s->elems[151].anim = 0;
    s->elems[152].anim = 0;
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
#endif
    for (i = 0; i < 8; i++) {
        s->elems[128 + i].anim = 0;
        s->elems[128 + i].visible = 0;
    }
}


/* Puts the title menu in state 8 with no selection.
   File 1 only. */
static void go_to_scenario_step(SelectWork *s) {
    s->state = 8;
    s->sel = 0;
    s->sub = 0;
}

/* Puts the title menu in state 10 with no selection.
   File 1 only. */
static void go_to_partner_step(SelectWork *s) {
    s->state = 10;
    s->sel = 0;
    s->sub = 0;
}

/* The character's item list off, and on.
   File 1 only. */
void hide_character_item_list(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 0;
        e++;
    }
}

/* Shows the selection screen's elements and highlights the entry of the current file.
   File 1 only. */
void show_character_item_list(SelectWork *s) {
    s32 i;
    UiElem *e = &s->elems[56 + 128];

    for (i = 56; i < 93; i++) {
        e->visible = 1;
        e++;
    }
    e = &s->elems[77 + 128];
    for (i = 77; i < 82; i++) {
        if (i - 0x4D == s->file[s->cur]) {
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        e++;
    }
    s->elems[189].bh = s->unk831C[s->file[s->cur]];
    s->scroll = 0;
}

extern s16 D_005594F0[][2];     /* the character wheel's places */

extern s16 D_005594F2[][2];   /* D_005594F0[][1] through its own symbol */
/* The character screen's pictures: which are shown at first, and where.
   File 1 only. */
static void func_00544FA0(UiElem *e, s32 n) {
    switch (n) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        e->visible = 0;
        e->bx = D_005594F0[2][0];
        e->by = D_005594F0[2][1];
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        n -= 9;
        e->visible = 1;
        e->bx = D_005594F0[n][0];
        e->by = D_005594F2[n][0];
        break;
    case 0x12:
        e->visible = 1;
        break;
    case 0x17:
    case 0x18:
        e->bw = 0x1E;
        e->bh = 0x1E;
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x36:
    case 0x37:
    case 0x60:
        e->visible = 1;
        break;
    default:
        e->visible = 0;
        break;
    }
}

extern UiDef D_00558B28[];

/* Puts the characters' portraits on the wheel, the chosen one in the middle.
   File 1 only. */
static void place_character_portraits(TitleWork *w, SelectWork *s) {
    UiElem *e;
    UiDef *d;
    s32 i;
    s32 t;
    s32 end = 0x11;
    s32 n;
    s32 k;

    if (s->extraCount != 0) {
        end = 0x12;
        n = 9;
    } else {
        n = 8;
    }
    t = w->cursor - 2;
    if (t < 0) {
        t += n;
    }
    e = &s->elems[137];
    for (i = 9; i < end; i++) {
        d = &D_005589C0[t + 9];
        if (d->page == 0xFF) {
            break;
        }
        t++;
        e->u0 = d->u0;
        e->v0 = d->v0;
        e++;
        if (t >= n) {
            t = 0;
        }
        k = i - 9;
        s->wheel[k] = k;
    }
    s->elems[146].page = D_005589C0[18].page;
}


/* The character wheel's arrows (pictures 0x17, 0x18): fade in, hold, fade out.
   File 1 only. */
void fade_character_arrow(UiElem *e, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (e->anim) {
        case 0:
            e->visible = 1;
            e->alpha = 0;
            e->phase = 0;
            e->anim++;
            break;
        case 1:
            e->alpha = 255.0f * flSin(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
                e->timer = 0x10;
                e->phase = 0x4000;
                e->anim++;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--e->timer == 0) {
                e->anim++;
            }
            break;
        case 3:
            e->alpha = 255.0f * flSin(D_00239CB8 * (f32)(u16)e->phase / 65536.0f);
            if (e->alpha <= 0) {
                e->alpha = 0;
                e->phase = 0;
                e->anim = 1;
            } else {
                e->phase = (e->phase + 0x400) & 0xFFFF;
            }
            break;
        }
        e->color = (e->alpha << 24) | 0xFFFFFF;
    }
}


/* Built at optimization level 4. */
#pragma push
#pragma optimization_level 4
/* One frame of the character wheel's turn.
   File 1 only. */
void step_character_wheel_turn(TitleWork *w, SelectWork *s) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    s32 i;
    s32 last;
    UiElem *e;
    s32 n;
#else
    s32 i;
    s32 last;
    UiElem *e;
    s32 n;
#endif

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        last = 7;
        n = 8;
    }
    for (i = 0; i < n; i++) {
        e = &(&s->elems[128])[i + 9];
        s->cangle[i] = (s->cangle[i] + s->cspeed[i]) & 0x7FFF;
        s->cfx[i] += s->cdx[i] * flSin(D_00239CB8 * (f32)(u16)s->cangle[i] / 65536.0f);
        if (s->sub == 0) {
            if (s->wheel[i] == last && (f32)0x28A <= s->cfx[i]) {
                s->cfx[i] = -1.0f * (f32)e->w;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && !(s->cfx[i] < s->ctx[i])) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        } else {
            if (s->wheel[i] == 0 && !(-1.0f * (f32)e->w < s->cfx[i])) {
                s->cfx[i] = 0x28A;
                s->unk7 = 0;
            }
            if (s->unk7 == 0 && s->cfx[i] <= s->ctx[i]) {
                s->cfx[i] = s->ctx[i];
                s->cdx[i] = 0.0f;
                s->cspeed[i] = 0;
            }
        }
        e->bx = s->cfx[i];
    }
}
#pragma pop

/* The character select screen's tick: its cases are the steps (choose, turn the wheel, confirm, leave, item list). */
typedef struct {
    u8 unk0[4];
    u8 costumeBits[8];  /* 0x04: per character, a bit per extra costume */
    s32 extra[4];       /* 0x0C: a bit per extra character unlocked */
} SaveView;

/* The select screen's character step (state 9): turns the character wheel, goes on to the partner step on
   confirm and back to the scenario step on cancel.
   File 1 only. */
void run_character_step(TitleWork *w, SelectWork *s) {
    s32 n;
    s32 j;
    s32 k;
    s32 v;
    s32 c;
    u8 *pair;
    UiElem *e;
    s32 bits;
    s32 *wp;
    s32 *wq;
    s32 i;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->frames++;
    switch (s->sel) {
    case 0:
        gBootInfo[4] = 1;
        s->unk24 = 0;
        if (s->back != 0) {
            func_00545A70(s);
            for (e = &s->elems[128 + 9], v = 9; v < 56; v++, e++) {
                e->visible = 1;
            }
            *(s16 *)(gBootInfo + 0x10) = 0;
            gBootInfo[5] = 0;
            s->back = 0;
            s->timer2 = 1;
            s->sel++;
            s->frames = 0;
        } else {
            s->extraCount = 0;
            for (v = 0; v < 128; v++) {
                if (((SaveView *)gSystemSave)->extra[v >> 5] & (1 << (v % 32))) {
                    s->extras[s->extraCount] = v;
                    s->extraCount++;
                }
            }
            for (n = 0; n < 8; n++) {
                s->costumes[n] = 0;
                s->costume[n][0] = 1;
                bits = ((SaveView *)gSystemSave)->costumeBits[n];
                for (j = 0; j < 2; j++) {
                    if (bits & (1 << j)) {
                        s->costume[n][j + 1] = 1;
                    } else {
                        s->costume[n][j + 1] = 0;
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (s->costume[n][j] != 0) {
                        s->costumes[n]++;
                    }
                }
            }
            for (e = &s->elems[128], k = 0; k < 56; k++, e++) {
                func_00544FA0(e, k);
            }
            w->cursor = 0;
            w->unkD[0] = 0;
            place_character_portraits(w, s);
            reset_character_wheel(w, s);
            s->timer2 = 0x14;
            AreaFade_Start(8);
            s->sel++;
            s->frames = 0;
            Vram_DeleteAllTextures();
        }
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_difficulty_step);
        unregister_render_callback(draw_partner_step);
        register_unique_render_callback_up(draw_character_step);
#endif
        break;
    case 1:
        if (s->timer2 != 0) {
            s->timer2--;
        } else if (s->pressed & 0x200) {
            s->sel = 6;
            show_character_item_list(s);
            request_bank_twelve_sound_by_event(2);
        } else {
            n = (s->extraCount != 0) ? 9 : 8;
            c = w->cursor;
            if (s->nav & 4) {
                c++;
                if (n - 1 < c) {
                    c = 0;
                }
                s->sub = 0;
            } else if (s->nav & 8) {
                c--;
                if (c < 0) {
                    c = n - 1;
                }
                s->sub = 1;
            }
            if (c != w->cursor) {
                func_00545A70(s);
                request_bank_twelve_sound_by_event(5);
                s->unk7 = 0;
                start_character_wheel_turn(w, s);
                s->timer = 8;
                s->sel++;
                s->frames = 0;
            } else {
                if (w->cursor == 8) {
                    v = s->extraCount;
                } else {
                    v = s->costumes[w->cursor];
                }
                if (w->cursor == 8 || v != 1) {
                    if (s->nav & 1) {
                        if (w->unkD[0] != 0) {
                            w->unkD[0]--;
                        } else {
                            w->unkD[0] = v - 1;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                    if (s->nav & 2) {
                        if (w->unkD[0] != v - 1) {
                            w->unkD[0]++;
                        } else {
                            w->unkD[0] = 0;
                        }
                        request_bank_twelve_sound_by_event(2);
                    }
                }
                if (s->pressed & SELECT_BACK) {
                    func_00545A70(s);
                    request_bank_twelve_sound_by_event(1);
                    s->unk24 = 1;
                    s->sel = 4;
                    s->timer2 = 0x14;
                    AreaFade_Start(7);
                } else if (s->pressed & PAD_OK) {
                    func_00545A70(s);
                    request_bank_twelve_sound_by_event(w->cursor + 8);
                    s->sel = 3;
                    AreaFade_Start(4);
                    s->timer2 = 8;
                } else if (s->sel == 1) {
                    fade_character_arrow(&s->elems[151], 0x17);
                    fade_character_arrow(&s->elems[152], 0x18);
                    s->elems[151].visible = 1;
                    s->elems[152].visible = 1;
                    for (n = 0; n < 8; n++) {
                        fade_character_arrow(&(&s->elems[128])[n], n);
                        (&s->elems[128])[n].visible = 1;
                    }
                }
            }
        }
        break;
    case 2:
#ifdef VERSION_F1_PAL
        n = (s->extraCount != 0) ? 9 : 8;
#else
        if (s->extraCount != 0) {
            n = 9;
        } else {
            n = 8;
        }
#endif
        if (--s->timer == 0) {
            if (s->sub == 0) {
                v = w->cursor - 1;
                if (v < 0) {
                    v += n;
                }
                w->cursor = v;
                for (i = 0; i < n; i++) {
                    wp = &s->wheel[i];
                    s->wheel[i]++;
                    if (n - 1 < s->wheel[i]) {
                        *wp = 0;
                    }
                }
            } else {
                v = w->cursor + 1;
                if (v >= n) {
                    v = 0;
                }
                w->cursor = v;
                /* match: wp is the row pointer here and wq the store pointer; the two names and this order make the compiler colour them as the original did */
                for (i = 0; i < n; i++) {
                    wp = (s32 *)s + i;
                    wq = &s->wheel[i];
                    ((SelectWork *)wp)->wheel[0]--;
                    if (((SelectWork *)wp)->wheel[0] < 0) {
                        *wq += n;
                    }
                }
            }
            w->unkD[0] = 0;
            s->sel--;
        } else {
            step_character_wheel_turn(w, s);
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
            } else {
                s->timer2 = 1;
                s->sel = 5;
            }
#ifdef VERSION_F1_PAL
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#else
        } else if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#endif
        break;
    case 4:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
                s->timer2 = 1;
            } else if (disabled_feature_query_zero(0xE) != 0) {
                s->timer2 = 1;
            } else {
                Movie_Destroy();
                s->timer2 = 10;
            }
#ifdef VERSION_F1_PAL
            s->sel++;
        }
        if (s->unk24 != 1) {
            for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                switch (i) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                    e->visible = 1;
                    break;
                default:
                    e->visible = 0;
                    break;
                }
            }
        }
#else
            s->sel++;
            return;
        }
#endif
        break;
    case 5:
        if (--s->timer2 == 0) {
            if (s->unk24 == 1) {
#ifdef VERSION_F1_PAL
                unregister_render_callback(draw_character_step);
#endif
                go_to_scenario_step(s);
            } else {
                if (w->cursor == 8) {
                    gBootInfo[8] = D_00358F00[s->extras[w->unkD[0]] * 12 + 2];
                    gBootInfo[0xC] = 0;
                    *(s16 *)(gBootInfo + 0x10) = *(u16 *)(D_00358F00 + s->extras[w->unkD[0]] * 12) + 1;
                } else {
                    k = 0;
                    gBootInfo[8] = w->cursor;
                    for (j = 0; j < 3; j++) {
                        if (s->costume[w->cursor][j] != 0) {
                            if (k == w->unkD[0]) {
                                break;
                            }
                            k++;
                        }
                    }
                    gBootInfo[0xC] = j;
                }
                gBootInfo[5] = 0;
                for (i = 0; i < 4; i++) {
                    gBootInfo[0x18 + i] = 0;
                    gBootInfo[0x1A + i] = 0;
                    ((s16 *)gBootInfo)[0xE + i] = 0;
                }
                gBootInfo[5] = 2;
                pair = D_00558300[gBootInfo[6]];
                pair += gBootInfo[8] * 2;
                gBootInfo[0x18] = pair[0];
                gBootInfo[0x19] = pair[1];
                DRAW_STEP(draw_character_step(w, s));
#ifdef VERSION_F1_PAL
                go_to_partner_step(s);
            }
            if (s->unk24 != 1) {
                for (e = &s->elems[128], i = 0; i < 128; i++, e++) {
                    switch (i) {
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                    case 22:
                        e->visible = 1;
                        break;
                    default:
                        e->visible = 0;
                        break;
                    }
                }
            }
        }
        break;
#else
                go_to_partner_step(s);
                return;
            }
        }
        return;
#endif
    case 6:
        if (s->pressed & 0x200) {
            s->sel = 1;
            hide_character_item_list(s);
            request_bank_twelve_sound_by_event(2);
        } else if (s->nav & 1) {
            if (s->scroll > 0) {
                s->scroll--;
                request_bank_twelve_sound_by_event(2);
            }
        } else if (s->nav & 2) {
            if (s->scroll + 12 < s->itemCount[s->cur]) {
                s->scroll++;
                request_bank_twelve_sound_by_event(2);
            }
        }
        LAST_BREAK;
    }
    DRAW_STEP(draw_character_step(w, s));
}

/* The character wheel at rest, the first character in front. Built at optimization level 4.
   File 1 only. */
/* match: the store pointer is a declared local and `front` is an s32, in this declaration order: that fixes the order the compiler colours them in */
#pragma push
#pragma optimization_level 4
void reset_character_wheel(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 front;
    s32 *wp;
    s32 last = 7;
    s32 n;
    s32 t;
    s32 place;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    w->cursor = 0;
    w->unkD[0] = 0;
    front = w->cursor;
    for (i = 0; i < n; i++) {
        wp = &s->wheel[i];
        s->wheel[i] = i - front;
        if (s->wheel[i] < 0) {
            *wp += n;
        }
    }
    t = w->cursor;
    for (i = 0; i < n; i++) {
        place = t + 9;
        s->elems[128 + place].bx = D_005594F0[i][0];
        t++;
        if (last < t) {
            t = 0;
        }
    }
}
#pragma pop

/* match: level 4, as File 2's func_0055B3B0 and NETWK's init_char_carousel (the same code). */
#pragma push
#pragma optimization_level 4
/* Starts a turn of the character wheel (sub 0: to the right).
   File 1 only. */
void start_character_wheel_turn(TitleWork *w, SelectWork *s) {
    s32 i;
    s32 last = 7;
    s32 n;
    s32 to;
    UiElem *e;
    f32 d;

    if (s->extraCount != 0) {
        last = 8;
        n = 9;
    } else {
        n = 8;
    }
    for (i = 0; i < n; i++) {
        if (s->sub == 0) {
            to = s->wheel[i] + 1;
            if (last < to) {
                to = 0;
            }
        } else {
            to = s->wheel[i] - 1;
            if (to < 0) {
                to = last;
            }
        }
        s->cfx[i] = D_005594F0[s->wheel[i]][0];
        s->ctx[i] = D_005594F0[to][0];
        s->cangle[i] = 0;
        /* match: the wheel's pictures are counted from elems[128], entry i at 9: `i + 9` stays a sum of its own
           (elems[128 + (i + 9)] folds to i + 137: two words differ) */
        e = &s->elems[128] + (i + 9);
        if (s->sub == 0) {
            if (s->wheel[i] == last) {
                d = (650.0f + e->w - s->cfx[i]) + (s->ctx[i] + e->w);
                s->unk7 = 1;
            } else {
                d = s->ctx[i] - s->cfx[i];
            }
            s->cdx[i] = 2.0f * (d / 8.0f);
        } else {
            if (s->wheel[i] == 0) {
                d = s->cfx[i] + ((650.0f - s->ctx[i]) + e->w);
                s->unk7 = 1;
            } else {
                d = s->cfx[i] - s->ctx[i];
            }
            s->cdx[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        s->cspeed[i] = 0x1000;
    }
    s->elems[151].visible = 0;
    s->elems[152].visible = 0;
}
#pragma pop


extern s16 D_00559520[2][5];    /* the costume arrows' places */
extern s16 D_005583F0[5][3];    /* the profile lines: x, y, font size */
extern char *D_00558330[];      /* profile text, five lines per character */
extern char *D_00558318[];      /* costume names */
extern s16 D_0023A438[2];       /* where the costume name goes */
char *get_alternate_character_name(s32 n);     /* an extra character's name */
s32 strlen(const char *s);

/* Draws the character screen (or the item list, sel 6).
   File 1 only. */
#ifdef VERSION_F1_PAL
void draw_character_step(void) {
    /* match: this order of the locals */
    s32 j;
    s32 x;
    char buf[16];
    UiElem *e;
    s32 size;
    s32 many;
    s32 n;
    s32 i;
    SelectWork *s;
    s32 k;
    TitleWork *w;
    s32 y;
    s16 *pos;
    char **text;

    s = D_003065FC[0];
    w = gTitleWork;
#else
void draw_character_step(TitleWork *w, SelectWork *s) {
    char buf[16];
    UiElem *e;
    s16 *pos;
    s32 many;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    s32 size;
#endif

    if (s->sel == 6) {
        s->elems[189].visible = 1;
        s->elems[189].bh = s->unk831C[s->file[s->cur]];
        e = &s->elems[189];
        if (s->elems[189].bh != 0) {
            e->by = s->unk8362[s->file[s->cur]] * s->scroll + 0x9A;
            draw_select_pictures(s, e, 1);
        }
        s->elems[189].visible = 0;
        e = &s->elems[184];
        for (i = 56; i < 93; i++, e++) {
            if (i < 84 || i > 91) {
                draw_select_pictures(s, e, 1);
            }
        }
        for (e = &s->elems[212], i = 0; i < 8; i++, e++) {
            if (s->unk8438[s->cur][i] != 0) {
                e->color = -1;
            } else {
                e->color = 0xFF404040;
            }
            draw_select_pictures(s, e, 1);
        }
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
#ifdef VERSION_F1_US
        /* The US discs name the file of this wheel place, and write the list without the text's shadow and further
           left. */
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_no_shadow(1);
            set_active_font_cursor_xy(0x90, 0xEA);
            draw_text_at_cursor((u8 *)D_00560720);
            set_active_font_no_shadow(0);
        } else {
            set_font_square_size(0x14);
            set_active_font_no_shadow(1);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x38, y);
                draw_text_at_cursor((u8 *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
            draw_text_at_cursor((u8 *)buf);
            set_active_font_no_shadow(1);
        }
#elif defined(VERSION_F1_PAL)
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x90, 0xEA);
            func_1B5090(get_no_items_text()[0]);
        } else {
            set_font_square_size(0x14);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x38, y);
                func_1B5090((char *)decode_event_list_text(s->file[s->cur], (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, D_00560740, s->unk83AC[s->file[s->cur]]);
            func_1B5090((char *)buf);
        }
#else
        if (s->itemCount[s->cur] == 0) {
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x90, 0xEA);
            draw_text_at_cursor((u8 *)D_00560720);
        } else {
            set_font_square_size(0x14);
            for (i = s->scroll, y = 0x90; i < s->itemCount[s->cur]; y += 0x14, i++) {
                if (i - s->scroll > 11) {
                    break;
                }
                set_active_font_cursor_xy(0x90, y);
                draw_text_at_cursor((u8 *)decode_event_list_text(s->cur, (u8)s->items[s->cur][i]));
            }
            set_active_font_cursor_xy(0x1F4, 0x6E);
            sprintf(buf, D_00560740, s->unk83AC[s->cur]);
            draw_text_at_cursor((u8 *)buf);
        }
#endif
        return;
    }
#ifdef VERSION_F1_PAL
    for (i = 0, many = 0; i < 8; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
    if (s->extraCount > 1) {
        many = 1;
    }
#else
    for (i = 0, many = 0; i < 9; i++) {
        if (s->costumes[i] > 1) {
            many = 1;
            break;
        }
    }
#endif
    e = &s->elems[153];
    pos = many == 0 ? D_00559520[0] : D_00559520[1];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
#ifdef VERSION_F1_PAL
    if ((s->unk24 != 1 && s->sel >= 3) || s->state != 9) {
#else
    if (s->unk24 != 1 && s->sel >= 3) {
#endif
        e = &s->elems[146];
        if (w->cursor != 8) {
            e->page = D_00558B28[0].page;
            e->page += w->cursor;
            e->visible = 1;
        } else {
            e->visible = 0;
        }
        draw_select_pictures(s, e, 1);
        draw_select_pictures(s, &s->elems[147], 1);
        draw_select_pictures(s, &s->elems[148], 1);
        draw_select_pictures(s, &s->elems[149], 1);
        draw_select_pictures(s, &s->elems[150], 1);
        return;
    }
    if (s->extraCount != 0) {
        n = 9;
    } else {
        n = 8;
    }
    e = &s->elems[146];
    if (w->cursor != 8) {
        e->page = D_00558B28[0].page;
        e->page += w->cursor;
        e->visible = 1;
    } else {
        e->visible = 0;
    }
    for (e = &s->elems[128], i = 0; i < n; i++, e++) {
        e->visible = 0;
    }
    e = &s->elems[137];
    for (i = 0; i < n; i++, e++) {
        if (s->sel == 2) {
            e->color = 0xFF808080;
        } else {
            k = i - 2;
            if (k < 0) {
                k += n;
            }
            if (k == w->cursor) {
                e->color = -1;
                s->elems[128 + w->cursor].visible = 1;
            } else {
                e->color = 0xFF808080;
            }
        }
    }
    draw_select_pictures(s, &s->elems[128], 0x36);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    for (i = 0, pos = D_005583F0[0]; i < 5; i++) {
        x = pos[0];
        y = pos[1];
        size = pos[2];
        pos += 3;
        set_font_square_size(size);
#ifdef VERSION_F1_PAL
        text = get_character_text();
#endif
        if (w->cursor == 8) {
            if (i != 0) {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
            } else {
                set_active_font_packed_rgba(0x80000000);
                set_active_font_cursor_xy(x + 2, y + 2);
                DRAW_TEXT(get_alternate_character_name(s->extras[w->unkD[0]]));
                set_active_font_packed_rgba(0x80808080);
                set_active_font_cursor_xy(x, y);
                DRAW_TEXT(get_alternate_character_name(s->extras[w->unkD[0]]));
            }
        } else {
            set_active_font_packed_rgba(0x80000000);
            set_active_font_cursor_xy(x + 2, y + 2);
            DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
            set_active_font_packed_rgba(0x80808080);
            set_active_font_cursor_xy(x, y);
            DRAW_TEXT(CHARACTER_TEXT[i + w->cursor * 5]);
        }
    }
    s->elems[221].visible = 1;
    s->elems[224].visible = 1;
    draw_select_pictures(s, &s->elems[221], 1);
    e = &s->elems[224];
    e->v0 = s->blink;
    draw_select_pictures(s, e, 1);
    s->elems[222].visible = 1;
    draw_select_pictures(s, &s->elems[222], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2) {
        if (w->cursor == 8) {
            if (s->extraCount != 0) {
                if (s->extraCount > 1) {
                    draw_select_pictures(s, &s->elems[182], 2);
                }
                y = D_0023A438[1];
                strcpy(buf, get_alternate_character_name(s->extras[w->unkD[0]]));
                x = strlen(buf);
                x = (0x48 - x * 9) / 2;
                set_active_font_cursor_xy(x + 0xB0, y);
                set_font_square_size(0x12);
                DRAW_TEXT(buf);
            }
        } else if (s->costumes[w->cursor] > 1) {
            draw_select_pictures(s, &s->elems[182], 2);
            set_active_font_cursor_xy(D_0023A438[0], D_0023A438[1]);
            set_font_square_size(0x12);
            k = 0;
            for (j = 0; j < 3; j++) {
                if (s->costume[w->cursor][j] != 0) {
                    if (k == w->unkD[0]) {
                        break;
                    }
                    k++;
                }
            }
            DRAW_TEXT(COSTUME_NAMES[j]);
        }
    }
}


/* --- select step 10: the partners (gBootInfo[5]: 0 or 2 non-player partners, which game setup reads as its count) ---
   */

extern char *D_005595F0[];      /* debug menu texts */
extern char D_00560810[], D_00560828[], D_00560830[], D_00560848[], D_00560850[], D_00560860[],
    D_00560868[], D_00560870[], D_00560880[], D_00560890[], D_00560898[], D_005608A0[], D_005608D0[],
    D_005608E0[];
#ifdef VERSION_F1_PAL
/* Puts the title menu in state 11 with no selection.
   File 1 only. */
static void go_to_difficulty_step(SelectWork *s) {
    s->state = 11;
    s->sel = 0;
    s->sub = 0;
}
#else
void go_to_difficulty_step(SelectWork *s);
#endif
#ifndef VERSION_F1_PAL
void draw_partner_step(TitleWork *w, SelectWork *s);
#endif
void change_debug_number(TitleWork *w);

typedef struct {
    u8 unk0[5];
    u8 partnerCount;            /* 0x05 */
    u8 unk6[0x18 - 6];
    u8 partnerCharacter[2];     /* 0x18 */
    u8 partnerCostume[2];       /* 0x1A */
    s16 partnerModel[2];        /* 0x1C */
} PartnerBootView;

/* The select screen's partner step (state 10): chooses whether the player gets partners (((PartnerBootView *)gBootInfo)->partnerCount is 0 or
   2), goes on to the difficulty step on confirm and back to the character step on cancel.
   File 1 only. */
void run_partner_step(TitleWork *w, SelectWork *s) {
    s32 i;
    char buf[32];
    s32 y;
    s32 n;
    s16 v;
    PartnerBootView *opt = (PartnerBootView *)gBootInfo;
    s32 x;
    UiElem *e;

    if (disabled_feature_query_zero(0x52) != 0) {
        /* debug: set the players up by hand */
        x = y = 0x20;
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor((u8 *)D_00560810);
        switch (s->sel) {
        case 0:
            opt->partnerCount = 0;
            w->cursor = 0;
            w->unkD[0] = 0;
            s->sel++;
            break;
        case 1:
            set_active_font_cursor_xy(x + 0x20, 0x60);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)D_00560828);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560830);
            set_active_font_cursor_xy(x + 0x20, 0x74);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)D_00560848);
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560850);
            if (s->pressed & 0x200) {
                opt->partnerCount = 2;
                s->sel++;
                break;
            }
            if (s->pressed & SELECT_BACK) {
                s->sel = 3;
                break;
            }
            break;
        case 2:
            if (s->pressed & SELECT_BACK) {
                go_to_character_step(s);
                break;
            }
            if (w->pressed & 0xC) {
                w->unkD[0] ^= 1;
            }
            if (w->pressed & 0x400) {
                w->cursor = (w->cursor + 1) & 3;
            }
            if (w->pressed & 0x800) {
                w->cursor = (w->cursor - 1) & 3;
            }
            switch (w->cursor) {
            case 0:
                if (s->nav & 1) {
                    opt->partnerCharacter[w->unkD[0]] = (opt->partnerCharacter[w->unkD[0]] + 1) & 7;
                }
                if (s->nav & 2) {
                    opt->partnerCharacter[w->unkD[0]] = (opt->partnerCharacter[w->unkD[0]] - 1) & 7;
                }
                break;
            case 1:
                n = (opt->partnerCharacter[w->unkD[0]] < 5) ? 2 : 3;
                if (s->nav & 2) {
                    if (opt->partnerCostume[w->unkD[0]] != 0) {
                        opt->partnerCostume[w->unkD[0]]--;
                    } else {
                        opt->partnerCostume[w->unkD[0]] = n - 1;
                    }
                }
                if (s->nav & 1) {
                    opt->partnerCostume[w->unkD[0]]++;
                    if (opt->partnerCostume[w->unkD[0]] == n) {
                        opt->partnerCostume[w->unkD[0]] = 0;
                    }
                }
                break;
            case 2:
                change_debug_number(w);
                break;
            case 3:
                if (s->pressed & PAD_OK) {
                    s->sel++;
                    return;
                }
                break;
            }
            i = 0;
            goto next;      /* match: the loop is entered at its test, as in the original */
        again:
            {
                y = 0x40;
                x = i * 0x78 + 0x40;
                set_active_font_packed_rgba(0x80008080);
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor((u8 *)D_005595F0[i]);
                set_active_font_cursor_xy(x, 0x54);
                if (w->cursor == 0 && w->unkD[0] == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                draw_text_at_cursor((u8 *)D_005595F0[opt->partnerCharacter[i] + 2]);
                set_active_font_cursor_xy(x, 0x68);
                if (w->cursor == 1 && w->unkD[0] == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                sprintf(buf, D_00560860, opt->partnerCostume[i]);
                draw_text_at_cursor((u8 *)buf);
                y += 0x3C;
                set_active_font_cursor_xy(x, y);
                if (w->cursor == 2 && w->unkD[0] == i) {
                    set_active_font_packed_rgba(0x80000080);
                } else {
                    set_active_font_packed_rgba(0x80808080);
                }
                v = opt->partnerModel[i];
                if (v == 0) {
                    strcpy(buf, D_00560868);
                } else {
                    sprintf(buf, D_00560860, v - 1);
                }
                draw_text_at_cursor((u8 *)buf);
                if (i == 0) {
                    y += 0x14;
                    set_active_font_cursor_xy(x, y);
                    if (w->cursor == 3) {
                        set_active_font_packed_rgba(0x80000080);
                    } else {
                        set_active_font_packed_rgba(0x80808080);
                    }
                    draw_text_at_cursor((u8 *)D_00560870);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)D_00560880);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor((u8 *)D_00560890);
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor((u8 *)D_00560898);
                }
            }
            i++;
        next:
            if (i < 2) {
                goto again;
            }
            set_font_square_size(0x10);
            set_active_font_cursor_xy(0x40, y + 0x50);
            set_active_font_packed_rgba(0x80808000);
            draw_text_at_cursor((u8 *)D_005608A0);
            draw_text_at_cursor((u8 *)D_005608D0);
            set_font_square_size(0x14);
            set_active_font_cursor_xy(0x28, w->cursor * 0x14 + 0x54);
            set_active_font_packed_rgba(0x80008000);
            draw_text_at_cursor((u8 *)D_005608E0);
            break;
        case 3:
            go_to_difficulty_step(s);
            break;
        }
    } else {
    switch (s->sel) {
    case 0:
        s->unk24 = 0;
        for (e = &s->elems[256], i = 0; i < 8; i++, e++) {
            e->visible = 1;
        }
        for (i = 0; i < 5; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        if (s->back != 0) {
            if (!(D_00301D7F[0] & 4)) {
                s->back = 1;
                go_to_character_step(s);
                DRAW_STEP(draw_partner_step(w, s));
                return;
            }
            s->back = 0;
            if (((PartnerBootView *)gBootInfo)->partnerCount != 0) {
                w->unkD[1] = 0;
            } else {
                w->unkD[1] = 1;
            }
        } else {
            w->unkD[1] = 0;
        }
        if (!(D_00301D7F[0] & 4)) {
            ((PartnerBootView *)gBootInfo)->partnerCount = 2;
            go_to_difficulty_step(s);
        } else {
            s->anim[0] = 1;
            s->timer2 = 3;
            s->sel++;
        }
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_character_step);
        unregister_render_callback(draw_difficulty_step);
        register_unique_render_callback_up(draw_partner_step);
#endif
        break;
    case 1:
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        if (--s->timer2 == 0) {
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->anim[4] = 1;
            s->sel++;
        }
        break;
    case 3:
        if ((s->nav & 1) && w->unkD[1] != 0) {
            w->unkD[1]--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & 2) && w->unkD[1] == 0) {
            w->unkD[1]++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        } else if (s->pressed & SELECT_BACK) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            s->anim[4] = 2;
            s->anim[1] = 2;
            s->anim[2] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 5:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 6:
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                go_to_character_step(s);
            } else {
                if (w->unkD[1] == 0) {
                    ((PartnerBootView *)gBootInfo)->partnerCount = 2;
                } else {
                    ((PartnerBootView *)gBootInfo)->partnerCount = 0;
                }
                go_to_difficulty_step(s);
            }
        }
        break;
    }
    DRAW_STEP(draw_partner_step(w, s));
    }
}




#ifndef VERSION_F1_PAL
/* Puts the title menu in state 11 with no selection.
   File 1 only. */
void go_to_difficulty_step(SelectWork *s) {
    s->state = 11;
    s->sel = 0;
    s->sub = 0;
}
#endif

/* --- select step 11: the difficulty (gBootInfo[2]) --- */

extern char *D_00559630[];      /* debug: names for gBootInfo[2], the difficulty */
extern char D_00560930[], D_00560940[], D_00560950[], D_00560970[];
#ifndef VERSION_F1_PAL
void draw_difficulty_step(TitleWork *w, SelectWork *s);
#endif

/* Leaves the select screen with the choices made. */
#define SELECT_ANIM_OUT(s, w, a, next)  \
    do {                                \
        (s)->anim[a] = 2;               \
        (s)->anim[2] = 2;               \
        (s)->anim[1] = 2;               \
        (s)->timer2 = 3;                \
        (s)->sel = (next);              \
    } while (0)

/* The select screen's difficulty step (state 11): chooses gBootInfo[2], from a list that grows with unlock bits 4 and 8
   of byte 0x301D83 (a four-way debug screen when feature 0x52 is on); goes back to the partner step on cancel and leaves
   the select screen when confirmed.
   File 1 only. */
/* match: optimization level 4; go_to_partner_step and go_to_scenario_step are static so the compiler knows which
   registers they clobber */
#pragma optimization_level 4
void run_difficulty_step(TitleWork *w, SelectWork *s) {
    u8 *opt = gBootInfo;
    UiElem *e;
    s32 i;

    if (disabled_feature_query_zero(0x52) != 0) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80808080);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x20, 0x20);
        draw_text_at_cursor((u8 *)D_00560930);
        switch (s->sel) {
        case 0:
            w->cursor = opt[2];
            s->sel++;
            break;
        case 1:
            if (!(w->pressed & 2)) {
                if (w->pressed & 8) {
                    w->cursor = (w->cursor + 1) & 3;
                }
                if (w->pressed & 4) {
                    w->cursor = (w->cursor - 1) & 3;
                }
            }
            if (w->pressed & SELECT_BACK) {
                go_to_partner_step(s);
                return;
            }
            if (w->pressed & PAD_OK) {
                s->sel = 3;
            }
            break;
        case 2:
            break;
        case 3:
            opt[2] = w->cursor;
            Frame_RunSystemFrames(3);
            func_00542F70(w);
            w->unk70 = 1;
            return;
        }
        set_active_font_cursor_xy(0x48, 0x5C);
        if (s->sel == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        draw_text_at_cursor((u8 *)D_00560940);
        set_active_font_packed_rgba(0x80008080);
        draw_text_at_cursor((u8 *)D_00559630[w->cursor]);
        set_font_square_size(0x10);
        set_active_font_cursor_xy(0x40, 0xAC);
        set_active_font_packed_rgba(0x80808000);
        draw_text_at_cursor((u8 *)D_00560950);
        draw_text_at_cursor((u8 *)D_00560970);
        return;
    }
    switch (s->sel) {
    case 0:
        s->unk24 = 0;
        w->unkD[1] = 1;
        w->unkD[2] = 2;
        if ((*(u8 *)D_00301D83) & 4) {
            w->unkD[2]++;
        }
        if ((*(u8 *)D_00301D83) & 8) {
            w->unkD[2]++;
        }
        for (e = &s->elems[256], i = 0; i < 8; i++, e++) {
            e->visible = 1;
        }
        for (i = 0; i < 8; i++) {
            s->anim[i] = 0;
            s->open[i] = 0;
        }
        s->anim[0] = 1;
        s->timer2 = 3;
        s->sel++;
#ifdef VERSION_F1_PAL
        unregister_render_callback(draw_partner_step);
        register_unique_render_callback_up(draw_difficulty_step);
#endif
        break;
    case 1:
        if (--s->timer2 == 0) {
            s->anim[3] = 1;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 2:
        if (--s->timer2 == 0) {
            s->anim[4] = 1;
            s->anim[1] = 1;
            s->anim[2] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->unkD[2] < 3) {
                s->sel = 5;
            }
        }
        break;
    case 3:
        if (--s->timer2 == 0) {
            s->anim[5] = 1;
            s->timer2 = 3;
            s->sel++;
            if (w->unkD[2] < 4) {
                s->sel = 5;
            }
        }
        break;
    case 4:
        if (--s->timer2 == 0) {
            s->anim[6] = 1;
            s->sel++;
        }
        break;
    case 5:
        if ((s->nav & 1) && w->unkD[1] != 0) {
            w->unkD[1]--;
            request_bank_twelve_sound_by_event(2);
        } else if ((s->nav & 2) && w->unkD[1] != w->unkD[2] - 1) {
            w->unkD[1]++;
            request_bank_twelve_sound_by_event(2);
        } else if (s->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(4);
            configure_stream_channel_level_ramp(0, 0, 0x1C);
            switch (w->unkD[2]) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        } else if (s->pressed & SELECT_BACK) {
            request_bank_twelve_sound_by_event(1);
            s->unk24 = 1;
            switch (w->unkD[2]) {
            case 2:
                SELECT_ANIM_OUT(s, w, 4, 8);
                break;
            case 3:
                SELECT_ANIM_OUT(s, w, 5, 7);
                break;
            default:
                SELECT_ANIM_OUT(s, w, 6, s->sel + 1);
                break;
            }
        }
        break;
    case 6:
        if (--s->timer2 == 0) {
            s->anim[5] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 7:
        if (--s->timer2 == 0) {
            s->anim[4] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 8:
        if (--s->timer2 == 0) {
            s->anim[3] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 9:
        if (--s->timer2 == 0) {
            s->anim[0] = 2;
            s->timer2 = 3;
            s->sel++;
        }
        break;
    case 10:
        if (--s->timer2 == 0) {
            if (s->unk24 != 0) {
                s->back = 1;
                go_to_partner_step(s);
            } else {
#ifdef VERSION_F1_PAL
                unregister_render_callback(draw_difficulty_step);
#endif
                gBootInfo[2] = w->unkD[1];
#ifdef VERSION_F1_PAL
                /* with VERY HARD but not HARD to choose, the third row is VERY HARD */
                if (w->unkD[1] == 2 && w->unkD[2] == 3 && (*(u8 *)D_00301D83 & 8)) {
                    gBootInfo[2]++;
                }
#endif
                s->timer2 = 0x14;
                AreaFade_Start(7);
                s->sel++;
            }
        }
        break;
    case 11:
        if (--s->timer2 == 0) {
            Movie_Destroy();
            s->timer2 = 5;
            s->sel++;
        }
        break;
    case 12:
        if (--s->timer2 == 0) {
            Frame_RunSystemFrames(3);
            AreaFade_ResetAndClearPause();
            func_00542F70(w);
            w->unk70 = 1;
            return;
        }
        break;
    }
    DRAW_STEP(draw_difficulty_step(w, s));
}
#pragma optimization_level reset

extern f32 D_00239CBC;          /* 0.2: how fast the pictures come in */
extern char *D_0023A440[2];     /* the partner choices' names */
extern char *D_00559620[];      /* the difficulty names */

/* Moves n of the pictures in or out.
   Both games. */
static inline void SelectOpen(SelectWork *s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (s->anim[i] == 1 && s->open[i] < 1.0f) {
            s->open[i] += D_00239CBC;
            if (!(s->open[i] < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (s->anim[i] == 2) {
            f32 *o = &s->open[i];
            f32 v = *o;
            if (!(v <= 0.0f)) {
                *o = v - D_00239CBC;
                if (*o <= 0.0f) {
                    *o = 0.0f;
                }
            }
        }
    }
}

#ifndef VERSION_F2
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Draws the partner screen.
   File 1 only. */
#ifdef VERSION_F1_PAL
void draw_partner_step(void) {
    /* match: this order of the locals */
    s32 x;
    s32 i;
    s32 *an;
    UiElem *e;
    char **text;
    SelectWork *s;
    TitleWork *w;
    s32 len;
    s32 *page;
    UiElem tmp;
    u32 *color;
    s16 *bw;

    s = D_003065FC[0];
    w = gTitleWork;
#else
void draw_partner_step(TitleWork *w, SelectWork *s) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    UiElem *e;
    u32 *color;
    s16 *bw;
    s32 len;
    s32 *page;
    UiElem tmp;
    s32 i;
    s32 x;
    s32 *an;
#else
    UiElem *e;
    s32 x;
    s16 *bw;
    s32 len;
    s32 *page;
    UiElem tmp;
    s32 i;
    u32 *color;
    s32 *an;
#endif
#endif

    for (i = 0; i < 5; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += D_00239CBC) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= D_00239CBC) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((*(s16 *)(gBootInfo + 0x10) == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo[8];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    color = &tmp.color;
    bw = &tmp.bw;
    for (; i < 8; i++, e++) {
        if (e->visible != 0) {
            tmp = *e;
            if (i - 5 == 1 || i - 5 == 2) {
                *color = ((u32)(255.0f * s->open[i - 5]) << 24) | 0xFFFFFF;
            } else {
                *bw = (f32)*bw * s->open[i - 5];
            }
            draw_select_pictures(s, &tmp, 1);
        }
    }
    if (s->sel == 3) {
        tmp = s->elems[264];
        tmp.visible = 1;
        if (w->unkD[1] == 0) {
            tmp.by = s->elems[266].by + 4;
        } else {
            tmp.by = s->elems[268].by + 4;
        }
        tmp.color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    tmp = s->elems[266];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[268];
    tmp.visible = 1;
    tmp.bw = (f32)tmp.bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 3) {
        tmp = s->elems[265];
        tmp.visible = 1;
        if (w->unkD[1] == 0) {
            tmp.by = s->elems[266].by;
        } else {
            tmp.by = s->elems[268].by;
        }
        draw_select_pictures(s, &tmp, 1);
    }
#ifdef VERSION_F1_PAL
    text = get_partner_choice_text();
    if (s->sel == 3) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        len = measure_text_width(text[0]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xB6);
        func_1B5090(text[0]);
        len = measure_text_width(text[1]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xE6);
        func_1B5090(text[1]);
    }
#else
    if (s->sel == 3) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        len = strlen(D_0023A440[0]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xB6);
        draw_text_at_cursor((u8 *)D_0023A440[0]);
        len = strlen(D_0023A440[1]);
        x = (0x100 - len * 12) / 2;
        set_active_font_cursor_xy(x + 0x38, 0xE6);
        draw_text_at_cursor((u8 *)D_0023A440[1]);
    }
#endif
}
#pragma pop

/* match: as draw_partner_step: the copied element's members are written through pointers set up once, and the rows'
   opening loop is written out. */
/* Draws the difficulty screen.
   File 1 only. */
#ifdef VERSION_F1_PAL
void draw_difficulty_step(void) {
    SelectWork *s = D_003065FC[0];
    TitleWork *w = gTitleWork;
#else
void draw_difficulty_step(TitleWork *w, SelectWork *s) {
#endif
    UiElem tmp;
    UiElem *e;
    s32 y;
    s32 i;
    s32 x;
    s32 *page;
    s16 *vis;
    u32 *color;
    s16 *bw;
    s32 len;
    s32 *an;
#ifdef VERSION_F1_PAL
    char **names;
#endif

    for (i = 0; i < 8; i++) {
        an = &s->anim[i];
        if (*an == 1 && s->open[i] < 1.0f) {
            if (!((s->open[i] += D_00239CBC) < 1.0f)) {
                s->open[i] = 1.0f;
            }
        }
        if (*an == 2 && s->open[i] > 0.0f) {
            if ((s->open[i] -= D_00239CBC) <= 0.0f) {
                s->open[i] = 0.0f;
            }
        }
    }
    s->blink2--;
    if (s->blink2 < 0) {
        s->blink2 += 0x20;
    }
    e = &s->elems[256];
    for (i = 0, page = &tmp.page; i < 5; i++, e++) {
        if ((*(s16 *)(gBootInfo + 0x10) == 0 || i != 0) && e->visible != 0) {
            if (i == 0) {
                tmp = *e;
                *page += gBootInfo[8];
                draw_select_pictures(s, &tmp, 1);
            } else {
                draw_select_pictures(s, e, 1);
            }
        }
    }
    e = &s->elems[270];
    for (i = 14, vis = &tmp.visible, color = &tmp.color, bw = &tmp.bw; i < 17; i++, e++) {
        tmp = *e;
        *vis = 1;
        if (i - 14 == 1 || i - 14 == 2) {
            *color = ((u32)(255.0f * s->open[i - 14]) << 24) | 0xFFFFFF;
        } else {
            *bw = (f32)*bw * s->open[i - 14];
        }
        draw_select_pictures(s, &tmp, 1);
    }
    if (s->sel == 5) {
        tmp = s->elems[264];
        *vis = 1;
        tmp.by = s->elems[275 + w->unkD[1] * 2].by + 4;
        *color = 0xFF804000;
        tmp.b = 1;
        tmp.u0 = s->blink2;
        draw_select_pictures(s, &tmp, 1);
    }
    tmp = s->elems[275];
    *vis = 1;
    *bw = (f32)*bw * s->open[3];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[277];
    *vis = 1;
    *bw = (f32)*bw * s->open[4];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[279];
    *vis = 1;
    *bw = (f32)*bw * s->open[5];
    draw_select_pictures(s, &tmp, 1);
    tmp = s->elems[281];
    *vis = 1;
    *bw = (f32)*bw * s->open[6];
    draw_select_pictures(s, &tmp, 1);
    if (s->sel == 5) {
        tmp = s->elems[265];
        *vis = 1;
        tmp.by = s->elems[275 + w->unkD[1] * 2].by;
        draw_select_pictures(s, &tmp, 1);
    }
#ifdef VERSION_F1_PAL
    names = get_difficulty_names();
#endif
    if (s->sel == 5) {
        set_active_font_draw_order(-2);
        set_active_font_palette_index(0);
        set_font_square_size(0x18);
        set_active_font_packed_rgba(0x80808080);
        for (y = 0xB0, i = 0; i < w->unkD[2]; y += 0x30, i++) {
#ifdef VERSION_F1_PAL
            if (i == w->unkD[2] - 1 && w->unkD[2] == 3 && (*(u8 *)D_00301D83 & 8)) {
                i++;
            }
            len = measure_text_width(names[i]);
#else
            len = strlen(D_00559620[i]);
#endif
            x = (0x100 - len * 12) / 2;
            set_active_font_cursor_xy(x + 0x38, y + 6);
#ifdef VERSION_F1_PAL
            func_1B5090(names[i]);
#else
            draw_text_at_cursor((u8 *)D_00559620[i]);
#endif
        }
    }
}
#endif

extern s16 D_0023BB98;
extern u8 D_003065C2[];         /* (Options) */
void go_to_game(void);       /* start the game (single player) */
void go_to_network_screens(void);       /* start the game (network) */

/* The title is done: free its textures and start what was chosen.
   Both games. */
void start_chosen_game(TitleWork *w) {
    switch (w->chosenEntry) {
    case 0:
        D_002F88D1[0] = w->savedChoice;
        release_common_ui_keys_1_to_6();
        clear_frame_callbacks();
#ifdef VERSION_F2_PAL
        free_image_buffer();
#endif
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        D_003065C2[0] = 0;
        D_0023BB98 = 0;
#else
        D_0023BB98 = 0;
        D_003065C2[0] = 0;
#endif
        go_to_game();
        break;
    case 1:
        release_common_ui_keys_1_to_6();
        clear_frame_callbacks();
        D_003065C2[0] = 1;
        D_0023BB98 = 0;
        go_to_network_screens();
        break;
    default:
        return_to_main_menu(w);
        break;
    }
}

/* How far the picture can be moved each way. */
#ifdef VERSION_F1_PAL
#define ADJUST_MAX 16
#else
#define ADJUST_MAX 10
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
#ifdef VERSION_F2
    u8 f2_unkC[8 + SCREEN_MORE];      /* File 2: the saved options are at 0x14 */
#endif
    u8 sound;           /* 0x0C: the options the demo saved (func_00549A50 puts them back) */
    u8 bgmVol;          /* 0x0D */
    u8 seVol;           /* 0x0E */
    u8 unk2C;           /* 0x0F: Options.unk2C */
    u8 vibration;       /* 0x10 */
    u8 brightness;      /* 0x11 */
    s8 adjustX;         /* 0x12 */
    s8 adjustY;         /* 0x13 */
#ifdef VERSION_F1_PAL
    s8 language;        /* 0x14 */
    u8 unk15[3];
#else
    u8 unk14[4];
#endif
    s32 tex2;           /* 0x18: copies of the title's textures 2 and 3 */
    s32 tex3;           /* 0x1C */
    s32 unk20;          /* 0x20: the sliding puzzle's picture */
#ifdef VERSION_F2
    s32 f2_pics[3];     /* File 2: unk20 and these hold the task's textures 5 to 8 */
    u8 unk24[0x58 - 0x30];
#else
    u8 unk24[0x58 - 0x24];
#endif
    s32 state;          /* 0x58: the puzzle's step (run_sliding_puzzle) */
    s32 wait;           /* 0x5C */
    s32 frame;          /* 0x60: the corner's frame shows */
    s32 picture;        /* 0x64: which of the nine */
    s32 five;           /* 0x68: a 5 by 5 grid of 32 pixel tiles (else 4 by 4 of 40) */
    s32 n;              /* 0x6C: tiles a side */
    s32 home[5][5];     /* 0x70: the solved grid */
    s32 grid[5][5];     /* 0xD4: per cell, its tile (-1: the hole) */
    s16 u;              /* 0x138: the picture's corner in the texture */
    s16 v;              /* 0x13A */
#ifdef VERSION_F1_PAL
    u8 unk13C[0x190 - 0x13C];
#else
    u8 unk13C[0x188 - 0x13C];
#endif
#ifdef VERSION_F2
    u8 f2_unk188[0x198 - 0x190];    /* File 2's offsets from here */
    s32 hits0;                      /* 0x198: get_hits_per_100_shots(0), here func_350660 */
    s32 hits1;                      /* 0x19C: the same for 1 */
    s32 perShot0;                   /* 0x1A0: get_count_per_shot(0), here func_350B80 */
    s32 perShot1;                   /* 0x1A4: the same for 1 */
    u8 f2_unk1A8[0x624 - 0x1A8 + SCREEN_MORE * 2];
#endif
} DemoWork;             /* 0x188; File 2: 0x624 */
#define gDemoWork D_0023BE40    /* the demo screen's work */
extern DemoWork *gDemoWork;

void *memcpy(void *dst, const void *src, u32 n);
void apply_saved_options(void);
extern u8 gSavedOptions[];

/* Copies the demo work's 16 bytes at 0xC (File 2: 0x14) to gSavedOptions, then apply_saved_options.
   Both games. */
void func_0054A0C0(void) {
#ifdef VERSION_F2
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0x14, 0x10);
#elif defined(VERSION_F1_PAL)
    /* The PAL disc's options end with the language. */
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0xC, 9);
#elif defined(VERSION_F1_US_200)
    /* US File 1 v2.00 keeps 8 bytes of options. */
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0xC, 8);
#else
    memcpy(gSavedOptions, (u8 *)gDemoWork + 0xC, 0x10);
#endif
    apply_saved_options();
}

void run_entry_three_page(TitleWork *w);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);
void stop_stream_channel(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);
void Movie_PlayOpening(void);
void Movie_PlayEnding(s32 a);
s32 lookup_sound_archive_name(const char *name);
void ADXT_EntryAfs(void *adxt, s32 patid, s32 fid);
void restart_stream_backend(s32 n);
void pause_ADXT_channel(s32 n);
extern s32 gDemoMusicState;          /* the demo's music: 0 none, 1 started here, 2 ... */
extern void *gAdxt[3];     /* ADXT handles */
extern char D_00560A58[];       /* "E3-Bio_Mix.adx" */
extern char D_00560A70[];       /* "demo/s414000a.adx" */

/* Sets a title screen flag.
   Both games. */
void request_launch_of_entry_one(TitleWork *w) {
    w->unk70 = 1;
}

/* Runs the title screen's next step for its work area.
   Both games. */
void run_menu_entry_3(TitleWork *w) {
    run_entry_three_page(w);
}

/* Releases the assets under keys 0x2600 and up (0x44 of them) and compacts memory.
   File 1 only. */
void release_prize_pictures(void) {
    release_assets_by_key_range(0x2600, 0x44);
    flCompact();
}

/* Stops the demo's music (by how it was started) and the movie.
   File 1 only. */
void func_00549640(void) {
    if (gDemoMusicState == 2) {
        stop_stream_channel(1);
    } else if (gDemoMusicState != 0) {
        gDemoMusicState = 0;
        stop_stream_channel_after_backend_noop(1);
    }
    Movie_Destroy();
}

/* Moves a list's cursor by `step` for the pad bits 1 (back) and 2 (on), staying within 0..n-1; plays sound 2
   when it moved. The new cursor.
   File 1 only. */
s32 func_0054A610(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if ((pad & 1) && cur - step >= 0) {
        cur -= step;
    }
    if ((pad & 2) && cur + step < n) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* The same for the pad bits 4 and 8, wrapping around at the ends.
   Both games. */
s32 func_0054A680(u16 pad, s32 cur, s32 n, s32 step) {
    s32 old = cur;

    if (pad & 4) {
        cur -= step;
        if (cur < 0) {
            cur += n;
        }
    }
    if (pad & 8) {
        cur += step;
        if (cur >= n) {
            cur -= n;
        }
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* Starts the music file "E3-Bio_Mix.adx" on the second ADX player; -1 when the file isn't there.
   File 1 only. */
s32 start_e3_mix_music(void) {
    s32 id;

    gOptions.unk3C = 1;
    Movie_PlayOpening();
    id = lookup_sound_archive_name(D_00560A58);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(gAdxt[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    gDemoMusicState = 1;
    return 0;
}

/* The same for "demo/s414000a.adx", after Movie_PlayEnding(1).
   File 1 only. */
s32 start_demo_s414_music(void) {
    s32 id;

    gOptions.unk3C = 1;
    Movie_PlayEnding(1);
    id = lookup_sound_archive_name(D_00560A70);
    if (id == -1) {
        return -1;
    }
    ADXT_EntryAfs(gAdxt[1], 3, id);
    restart_stream_backend(1);
    pause_ADXT_channel(1);
    gDemoMusicState = 1;
    return 0;
}

/* The demo's cut scenes: a room, the movie's two numbers, and the voices and music queued after it
   (three bytes each, -1 ends the list). */
typedef struct {
    u8 unk0[4];
    s32 room;               /* 0x04 */
    s16 movie;              /* 0x08 */
    s16 scene;              /* 0x0A */
    s8 *voices;             /* 0x0C: id, two numbers; id 0x63 is Movie_QueueContinue */
    s8 *tracks;             /* 0x10 */
} DemoCut;                  /* 0x14 */

extern DemoCut D_0055AAC0[];
extern s32 D_0023BE3C;          /* which part of the demo's music is playing */
extern u8 gOptionsMovieKind[];
extern char D_00560A88[];       /* a voice's file name format */
extern char D_00560AA0[];       /* a music file's */
extern char D_00560AB8[];       /* its extension */
typedef struct MwPly MwPly;
extern struct {
    MwPly *ply;
} *gMovie;                  /* the movie player (src/engine/movies/movie.c's Movie) */
void load_scenario_movie_archive(void);
void load_scenario_env_archive(s32 scenario);
s32 func_0034AE10(s32 a, s32 b);
extern u16 gOptionsScenario[];        /* the scenario */
void mwPlyEntryAfs(MwPly *ply, s32 ptid, s32 fid);
void mwPlyStartSeamless(MwPly *ply);
void mwPlyReleaseSeamless(MwPly *ply);
s32 Movie_QueueContinue(void);
s32 Movie_FindMessageMovieId(const char *name);

/* Starts the demo's cut scene n (0 and 0x46: the title's music files): its room, movie, and the voices and
   music queued after it. -1 when there is none or a file is missing.
   File 1 only. */
s32 func_00549210(s32 n) {
    char buf[0x80];
    DemoCut *c;
    s32 count;
    s32 room;
    s8 *s;
    s32 id;
    s32 a;
    s32 b;
    char *p;
    s32 movie;
    s32 scene;

    D_0023BE3C = 0;
    if (n == 0) {
        return start_e3_mix_music();
    }
    if (n == 0x46) {
        return start_demo_s414_music();
    }
    if (n < 0 || n > 0x46) {
        return -1;
    }
    c = D_0055AAC0;
    c += n;
    movie = c->movie;
    scene = c->scene;
    if (movie == 0 || scene == 0) {
        return -1;
    }
    room = c->room;
    gOptionsScenario[0] = room;
    load_scenario_movie_archive();
    load_scenario_env_archive(gOptionsScenario[0]);
    gOptionsMovieKind[0] = 1;
    if (func_0034AE10(movie, scene) == -1) {
        return -1;
    }
    count = 0;
    for (s = c->voices; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        if (id == 0x63) {
            Movie_QueueContinue();
            count++;
        } else {
            sprintf(buf, D_00560A88, id, a, b);
            id = Movie_FindMessageMovieId(buf);
            if (id != -1) {
                mwPlyEntryAfs(gMovie->ply, 2, id);
                count++;
            }
        }
    }
    if (count == 0) {
        Movie_Destroy();
        return -1;
    }
    gDemoMusicState = 0;
    count = 0;
    for (s = c->tracks; (id = s[0]) != -1;) {
        a = s[1];
        b = s[2];
        s += 3;
        sprintf(buf, D_00560AA0, room, id, a);
        p = &buf[strlen(buf)];
        p[0] = b + 'a';
        p[1] = 0;
        strcat(buf, D_00560AB8);
        id = lookup_sound_archive_name(buf);
        if (id >= 0) {
            ADXT_EntryAfs(gAdxt[1], 3, id);
            count++;
        }
    }
    if (count != 0) {
        restart_stream_backend(1);
        pause_ADXT_channel(1);
        gDemoMusicState = 1;
    }
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    return 0;
}


s32 Movie_IsRunning(void);
s32 query_stream_channel_start_ready(s32 a);
void conditionally_release_stream_start_wait(s32 stream);
void restore_channel_level_and_unpause(s32 a);

/* Moves the demo's music on while Movie_IsRunning is 0: 1 once it is done with.
   File 1 only. */
s32 is_demo_cutscene_done(void) {
    switch (gDemoMusicState) {
    case 0:
    case 1:
        if (Movie_IsRunning() == 0) {
            if (gDemoMusicState != 0) {
                gDemoMusicState = 0;
                stop_stream_channel_after_backend_noop(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0023BE3C) {
        case 0:
        case 1:
            break;
        case 2:
            if (Movie_IsRunning() == 0) {
                if (gDemoMusicState != 0) {
                    gDemoMusicState = 0;
                    stop_stream_channel(1);
                }
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}

/* The same as is_demo_cutscene_done once the movie has finished (Movie_GetState is 2); for the second kind, the movie
   first starts when query_stream_channel_start_ready allows it.
   File 1 only. */
s32 is_demo_stream_ready(void) {
    switch (gDemoMusicState) {
    case 0:
    case 1:
        if (Movie_GetState() == 2) {
            if (gDemoMusicState != 0) {
                restore_channel_level_and_unpause(1);
            }
            return 1;
        }
        break;
    case 2:
        switch (D_0023BE3C) {
        case 0:
            if (query_stream_channel_start_ready(1) == 0) {
                break;
            }
            Movie_PlayEnding(1);
            D_0023BE3C++;
        case 1:
            if (Movie_GetState() == 2) {
                conditionally_release_stream_start_wait(1);
                D_0023BE3C++;
            }
            return 1;
        }
        break;
    }
    return 0;
}

extern s16 D_002F88CC[];
void func_00549690(TitleWork *w);

/* Runs func_00549690.
   Both games. */
void run_menu_entry_4(TitleWork *w) {
    func_00549690(w);
}

/* Changes the debug number picked by w->unkD with the repeating buttons: by 1, 10 (0x100) or 100 (0x200),
   wrapping at 1000.
   File 1 only. */
void change_debug_number(TitleWork *w) {
    s32 i = w->unkD[0];
    s32 v = D_002F88CC[i];

    if (w->repeat & 1) {
        if (w->held & 0x100) {
            v += 10;
        } else if (w->held & 0x200) {
            v += 100;
        } else {
            v += 1;
        }
        if (v >= 1000) {
            v -= 1000;
        }
    }
    if (w->repeat & 2) {
        if (w->held & 0x100) {
            v -= 10;
        } else if (w->held & 0x200) {
            v -= 100;
        } else {
            v -= 1;
        }
        if (v < 0) {
            v += 1000;
        }
    }
    D_002F88CC[i] = v;
}

#ifndef VERSION_F2   /* File 2 has its own (lists_f2.c's func_0055C590) */
void func_00549A50(void);

/* Saves the options for the demo's screen, keeping them in range, then puts them back
   (func_00549A50).
   File 1 only. */
void func_005498E0(void) {
    gDemoWork->unk2C = gOptions.buttonType;
    gDemoWork->vibration = gOptions.vibration;
    gDemoWork->sound = gOptions.sound;
    gDemoWork->seVol = gOptions.seVol;
    gDemoWork->bgmVol = gOptions.bgmVol;
    gDemoWork->adjustX = gOptions.adjustX;
    gDemoWork->adjustY = gOptions.adjustY;
    gDemoWork->brightness = gOptions.brightness;
#ifdef VERSION_F1_PAL
    gDemoWork->language = gOptions.language;
#endif
    if (gDemoWork->unk2C > 5) {
        gDemoWork->unk2C = 0;
    }
    gDemoWork->vibration &= 1;
    gDemoWork->sound &= 1;
    if (gDemoWork->bgmVol > 7) {
        gDemoWork->bgmVol = 7;
    }
    if (gDemoWork->seVol > 7) {
        gDemoWork->seVol = 7;
    }
    if (gDemoWork->adjustX < -ADJUST_MAX || gDemoWork->adjustX > ADJUST_MAX) {
        gDemoWork->adjustX = 0;
    }
    if (gDemoWork->adjustY < -ADJUST_MAX || gDemoWork->adjustY > ADJUST_MAX) {
        gDemoWork->adjustY = 0;
    }
    if (gDemoWork->brightness < 0x38 || gDemoWork->brightness > 0xA4) {
        gDemoWork->brightness = 0x80;
    }
    func_00549A50();
}
#endif

/* Puts the options the demo saved back.
   File 1 only. */
void func_00549A50(void) {
    DemoWork *d = gDemoWork;

    gOptions.buttonType = d->unk2C;
    gOptions.vibration = d->vibration;
    gOptions.sound = d->sound;
    gOptions.seVol = d->seVol;
    gOptions.bgmVol = d->bgmVol;
    gOptions.adjustX = d->adjustX;
    gOptions.adjustY = d->adjustY;
    gOptions.brightness = d->brightness;
#ifdef VERSION_F1_PAL
    gOptions.language = d->language;
#endif
}

s32 load_special_item_message_table(u32 addr);
void set_active_font_no_shadow(s32 a);
void func_00551F80(TitleWork *w, u16 pressed, u16 any);

#ifdef VERSION_F2
extern f32 D_0024B098, D_0024B09C;      /* the background's scroll */
extern f32 D_00249198, D_002491EC;      /* its speeds */
s32 load_event_list_to_addr(u32 addr);
s32 load_event_list(u32 addr);
void set_text_no_shadow(s32 on);
s8 func_350660(s32 n);          /* get_hits_per_100_shots */
u8 func_350B80(s32 n);          /* get_count_per_shot */
void func_005627B0(void *w, u16 pressed, u16 any);
#endif

/* The demo screen's task step: sets its work up after the title's, then runs func_00551F80 (File 2: func_005627B0,
   with its background scrolling meanwhile).
   Both games. */
void run_entry_three_page(TitleWork *w) {
    u16 pressed = w->pressedStick;
    u16 any = w->any;
    u32 buf;

#ifdef VERSION_F2
    D_0024B098 += D_00249198;
    if (D_0024B098 >= 512.0f) {
        D_0024B098 -= 512.0f;
    }
    D_0024B09C += D_002491EC;
    if (D_0024B09C >= 512.0f) {
        D_0024B09C -= 512.0f;
    }
#endif
    switch (w->sub) {
    case 0:
        gDemoWork = (DemoWork *)((u8 *)w + sizeof(TitleWork));
        memset(gDemoWork, 0, sizeof(DemoWork));
        buf = ((u32)w + sizeof(TitleWork) + sizeof(DemoWork) + 0x3F) & ~0x3F;
#ifdef VERSION_F2
        buf += load_event_list_to_addr(buf);
        load_event_list((buf + 0x3F) & ~0x3F);
#else
        buf += load_item_message_event_list(buf);
        load_special_item_message_table((buf + 0x3F) & ~0x3F);
#endif
        gDemoWork->tex2 = w->tex[2];
        gDemoWork->tex3 = w->tex[3];
#ifdef VERSION_F2
        gDemoWork->unk20 = w->tex[5];
        gDemoWork->f2_pics[0] = w->tex[6];
        gDemoWork->f2_pics[1] = w->tex[7];
        gDemoWork->f2_pics[2] = w->tex[8];
        w->sub++;
#ifdef VERSION_F2_PAL
        load_font_and_start_text_list(1);
#else
        load_font_and_start_text_list(7);
        set_text_no_shadow(1);
#endif
        gDemoWork->hits1 = func_350660(1);
        gDemoWork->perShot1 = func_350B80(1);
        gDemoWork->hits0 = func_350660(0);
        gDemoWork->perShot0 = func_350B80(0);
#else
        w->sub++;
        set_active_font_no_shadow(1);
#endif
        break;
    case 1:
#ifdef VERSION_F2
        func_005627B0(w, pressed, any);
#else
        func_00551F80(w, pressed, any);
#endif
        break;
    }
}

/* Prints text at (x, y) a word at a time: spaces advance half a line height per character, a new line
   starts lineH lower, and <c0> to <c3> change the colour.
   Both games. */
void draw_text_with_colour_tags(const char *text, s32 x, s32 y, s32 lineH) {
    char buf[0x100];
    char *d = buf;
    const char *str = text;
    s32 i;
    s32 len;
    s32 left;
    s32 half;
    s32 n;

    buf[0] = 0;
    left = x;
    len = strlen(text);
    i = 0;
    half = lineH / 2;
    for (; i < len; i++) {
        if (*str == '\n') {
            *d = 0;
            if (strlen(buf) != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            y += lineH;
            x = left;
            set_active_font_cursor_xy(left, y);
            buf[0] = 0;
            d = buf;
            str++;
        } else if (*str == ' ') {
            *d = 0;
            n = strlen(buf);
            if (n != 0) {
                draw_text_at_cursor((u8 *)buf);
            }
            buf[0] = 0;
            d = buf;
            str++;
            x += (n + 1) * half;
            set_active_font_cursor_xy(x, y);
        } else if (*str == '<') {
            if (str[1] == 'c' && str[3] == '>') {
                *d = 0;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                n = strlen(buf);
                if (n != 0) {
                    draw_text_at_cursor((u8 *)buf);
                    x += (n + 1) * half;
                }
#else
                if (strlen(buf) != 0) {
                    draw_text_at_cursor((u8 *)buf);
                }
#endif
                buf[0] = 0;
                d = buf;
                switch (str[2]) {
                case '0':
                    set_active_font_packed_rgba(0x80808080);
                    break;
                case '1':
                    set_active_font_packed_rgba(0x80008080);
                    break;
                case '2':
                    set_active_font_packed_rgba(0x80808000);
                    break;
                case '3':
                    set_active_font_packed_rgba(0x80604080);
                    break;
                }
                str += 4;
            } else {
                *d = *str;
                str++;
                d++;
            }
        } else {
            *d = *str;
            str++;
            d++;
        }
    }
    *d = 0;
    if (strlen(buf) != 0) {
        draw_text_at_cursor((u8 *)buf);
    }
}

#ifdef VERSION_F2
#define NOTE_Y 0x90
#else
#define NOTE_Y JP_US(0x7C, 0x90)
#endif
extern s32 ps2_v_counter;       /* counts vertical blanks */
extern char D_00560F68[];
extern char D_00560F70[];
extern char D_00560F80[];
s32 get_install_check_result(void);
void init_hdd_install_job();
s32 run_hdd_install_step(f32 *percent);
void abort_hdd_install();
void run_sliding_puzzle(TitleWork *w);
void switch_file_source_hdd_or_disc(s32 install);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
void set_session_byte_3243CD(void);
void request_bank_twelve_sound_by_event(s32 id);
char **get_hdd_install_msg_group(s32 a);
char **get_hdd_status_msg_group(s32 id);
void draw_message_line_list(char **line, s32 x, s32 y);

/* The choice's two answers, the picked one lit, with a mark between them.
   Both games. */
static inline void DrawChoice(DemoPages *p) {
    char **msg = get_hdd_install_msg_group(3);
    s32 i;

    for (i = 0; i < 2; i++) {
        set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
        draw_text_at_cursor((u8 *)msg[i]);
        if (i == 0) {
            set_active_font_packed_rgba(0x80808080);
            draw_text_at_cursor((u8 *)D_00560F68);
        }
    }
}

/* Runs the page shown for a frame: the questions, the hard disk job (main's hdd_install.c) with its
   percentage and the time left, then its result.
   Both games. */
/* match: page 1's answers are written out; pages 2 and 5 share DrawChoice. */
void func_0054C370(DemoPages *p, void *task) {
    char buf[0x100];
    s32 y;
    s32 r;
    s32 left;
    s32 i;
    char **msg;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x70;
    switch (p->page) {
    case 0:
        r = get_install_check_result();
        switch (r) {
        case -1:
        case -2:
            p->page = 99;
            p->result = -r;
            return;
        }
        p->page++;
        p->choice = 1;
    case 1:
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                switch (get_install_check_result()) {
                case 0:
                    p->unk1 = 0;
                    p->page++;
                    p->choice = 1;
                    break;
                case -6:
                    p->unk1 = 1;
                    p->page++;
                    p->choice = 1;
                    break;
                case -4:
                    p->page += 2;
                    break;
                }
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        draw_message_line_list(get_hdd_install_msg_group(0), 0x48, 0x70);
        msg = get_hdd_install_msg_group(3);
        for (i = 0; i < 2; i++) {
            set_active_font_packed_rgba(p->choice == i ? 0x80000080 : 0x80808080);
            draw_text_at_cursor((u8 *)msg[i]);
            if (i == 0) {
                set_active_font_packed_rgba(0x80808080);
                draw_text_at_cursor((u8 *)D_00560F68);
            }
        }
        break;
    case 2:
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page = 100;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                p->page++;
                set_session_byte_3243CD();
                break;
            } else {
                p->page = 100;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        draw_message_line_list(p->unk1 == 0 ? get_hdd_install_msg_group(1) : get_hdd_install_msg_group(8), 0x48, 0x70);
        DrawChoice(p);
        break;
    case 3:
        p->page++;
        switch_file_source_hdd_or_disc(0);
        init_hdd_install_job((u8 *)gOptionsWorkMemory[0] + 0x100);
        p->percent = 0.0f;
        p->wait = 4;
        p->start = p->last = ps2_v_counter;
        p->elapsed = 0;
    draw:
        if (p->percent > 0.0f && (u32)p->elapsed > 60) {
            left = (s32)((f32)(p->elapsed * 100) / p->percent - (f32)p->elapsed);
            set_active_font_cursor_xy(JP_US(0x1B0, 0x1A0), 0xF8);
            sprintf(buf, D_00560F70, left / 3600, (left / 60) % 60);
            draw_text_at_cursor((u8 *)buf);
            set_active_font_cursor_xy(TAG_X, 0xE0);
            sprintf(buf, D_00560F80, (s32)p->percent);
            draw_text_at_cursor((u8 *)buf);
        }
        draw_message_line_list(get_hdd_install_msg_group(4), 0x48, 0x68);
        break;
    case 4:
        if (p->wait > 0) {
            p->wait--;
            goto draw;
        }
        adxm_lock_counted();
        r = run_hdd_install_step(&p->percent);
        adxm_unlock_counted();
        if (p->percent > 0.0f) {
            /* match: the counter read as volatile loads it before p->last. */
            p->elapsed += *(volatile s32 *)&ps2_v_counter - p->last;
        }
        p->last = ps2_v_counter;
        if (p->pressed & PAD_BACK) {
            p->page++;
            p->choice = 1;
            break;
        }
        switch (r) {
        case 1:
            run_sliding_puzzle((TitleWork *)task);
            goto draw;
        case 0:
            request_bank_twelve_sound_by_event(5);
            p->page = 10;
            p->result = 0;
            switch_file_source_hdd_or_disc(1);
            break;
        case -99:
            p->page = 10;
            p->result = 1;
            break;
        case -3:
        case -5:
            p->page = 99;
            p->result = -r;
            break;
        }
        break;
    case 5:
        p->last = ps2_v_counter;
        if (p->pressed & PAD_BACK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 1) {
                p->page--;
                break;
            }
            p->choice = 1;
        } else if (p->pressed & PAD_OK) {
            request_bank_twelve_sound_by_event(3);
            if (p->choice == 0) {
                p->page = 10;
                p->result = 3;
                abort_hdd_install();
                break;
            } else {
                p->page--;
                break;
            }
        } else if (p->pressed & 0xC) {
            p->choice ^= 1;
            request_bank_twelve_sound_by_event(2);
        }
        set_active_font_cursor_xy(0x48, 0x68);
        draw_text_at_cursor((u8 *)get_hdd_install_msg_group(5)[2]);
        DrawChoice(p);
        break;
    case 10:
        if (p->pressed & 0xFFF0) {
            request_bank_twelve_sound_by_event(3);
            p->page = 100;
            break;
        }
        set_active_font_cursor_xy(0x48, 0x68);
        msg = get_hdd_install_msg_group(5);
        draw_text_at_cursor((u8 *)msg[p->result]);
        set_active_font_cursor_xy(0x48, NOTE_Y);
        draw_text_at_cursor((u8 *)msg[4]);
        break;
    case 99:
        if (p->pressed & 0xFFF0) {
            request_bank_twelve_sound_by_event(3);
            p->page = 100;
            break;
        }
        draw_message_line_list(get_hdd_status_msg_group(p->result), 0x48, y);
        y += 0x50;
        if (p->result == 3) {
            y += 0x3C;
        }
        draw_message_line_list(get_hdd_install_msg_group(2), 0x48, y);
        break;
    case 100:
        break;
    }
}

extern u8 D_0055A400[];        /* the puzzle window's frame (func_0054BFF0's items) */
extern s16 D_0023A458[4];       /* the corner frame: x, y, w, h */
void func_0054BFF0(void *items, s32 n, u32 color);

/* The sliding puzzle drawn: n by n tiles from the picture (-1: the hole), 32 or 40 pixels, and while
   frame is set the corner frame.
   Both games. */
void func_0054D050(void) {
#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: the disc's code needs this order of the locals */
    Sprite2D *q;
    s32 id;
    s32 tex;
    s32 i;
    s16 u;
    s32 j;
    s32 x;
    s32 y;
    s32 size;
    s16 v;
    Sprite2D s;
#else
    Sprite2D *q;
    s32 id;
    s16 u;
    s32 i;
    s32 j;
    s32 tex;
    s32 x;
    s32 y;
    s32 size;
    s16 v;
    Sprite2D s;
#endif

    func_0054BFF0(D_0055A400, 0xD, -1);
    tex = gDemoWork->unk20;
    if (tex != 0) {
        set_blend_mode(4, 5);
        flSetRenderState(0x63, 0x10000);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        size = 0x20;
        if (gDemoWork->five == 0) {
            size = 0x28;
        }
        s.color = -1;
        q = &s;
        y = 0xF0;
        i = 0;      /* match: set before the tile size is stored */
        s.w = size;
        s.h = size;
        u = gDemoWork->u;
        v = gDemoWork->v;
        for (; i < gDemoWork->n; i++, y = (s16)(y + size)) {
            for (x = 0xF0, j = 0; j < gDemoWork->n; j++, x = (s16)(x + size)) {
                id = gDemoWork->grid[i][j];
                if (id != -1) {
                    q->x = x;
                    q->y = y;
                    q->u0 = u + (s16)size * (id % gDemoWork->n);
                    q->v0 = v + (s16)size * (id / gDemoWork->n);
                    q->u1 = q->u0 + (s16)size;
                    q->v1 = q->v0 + (s16)size;
                    Sprite2D_DrawTexRectScreen(q);
                }
            }
        }
        if (gDemoWork->frame != 0) {
            q->x = D_0023A458[0];
            q->y = D_0023A458[1];
            q->w = D_0023A458[2];
            q->h = D_0023A458[3];
            q->u0 = u;
            q->v0 = v;
            q->u1 = q->u0 + 0xA0;
            q->v1 = q->v0 + 0xA0;
            Sprite2D_DrawTexRectScreen(q);
        }
    }
}

void request_bank_twelve_sound_by_event(s32 id);

/* Slides the tile next to the hole into it, from the side dir names (0 below, 1 above, 2 right, 3 left),
   with the sound when asked.
   Both games. */
void slide_puzzle_tile(s32 dir, s32 sound) {
    s32 row;
    s32 col;

    for (row = 0; row < gDemoWork->n; row++) {
        for (col = 0; col < gDemoWork->n; col++) {
            if (gDemoWork->grid[row][col] == -1) {
                goto found;
            }
        }
    }
found:
    switch (dir) {
    case 0:
        if (row + 1 < gDemoWork->n) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row + 1][col];
            gDemoWork->grid[row + 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 1:
        if (row - 1 >= 0) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row - 1][col];
            gDemoWork->grid[row - 1][col] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 2:
        if (col + 1 < gDemoWork->n) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row][col + 1];
            gDemoWork->grid[row][col + 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    case 3:
        if (col - 1 >= 0) {
            gDemoWork->grid[row][col] = gDemoWork->grid[row][col - 1];
            gDemoWork->grid[row][col - 1] = -1;
            if (sound) {
                request_bank_twelve_sound_by_event(2);
            }
        }
        break;
    }
}

u16 random_number(s32 which);

/* The sliding puzzle's step: (0) starts at picture 0 on a 4 by 4 grid, (1) sets up the picture's
   corner and size and shuffles it, (2) slides by the pad until every tile is home, then shows the
   whole picture for 10 frames, (3) moves on to the next of the nine.
   Both games. */
void run_sliding_puzzle(TitleWork *w) {
    s32 i;
    s32 j;
    s32 tiles;
    s32 *side;
    DemoWork *d;

    switch (gDemoWork->state) {
    case 0:
        gDemoWork->picture = 0;
        gDemoWork->five = 0;
        gDemoWork->state++;
        break;
    case 1:
        gDemoWork->u = gDemoWork->picture % 3 * 160;
        gDemoWork->v = gDemoWork->picture / 3 * 160;
        if (gDemoWork->five == 0) {
            gDemoWork->n = 4;
        } else {
            gDemoWork->n = 5;
        }
        for (tiles = 0, i = 0; i < gDemoWork->n; i++) {
            for (j = 0; j < gDemoWork->n; j++) {
                gDemoWork->home[i][j] = tiles;
                gDemoWork->grid[i][j] = tiles;
                tiles++;
            }
        }
        gDemoWork->grid[gDemoWork->n - 1][gDemoWork->n - 1] = -1;
        for (i = 0; i < 100; i++) {
            slide_puzzle_tile((s32)(random_number(3) & 0xFFFF) % 4, 0);
        }
        gDemoWork->frame = 1;
        gDemoWork->state++;
        break;
    case 2:
        if (w->pressedStick & 1) {
            slide_puzzle_tile(0, 1);
        } else if (w->pressedStick & 2) {
            slide_puzzle_tile(1, 2);
        } else if (w->pressedStick & 4) {
            slide_puzzle_tile(2, 3);
        } else if (w->pressedStick & 8) {
            slide_puzzle_tile(3, 4);
        }
        /* match: the count reads the demo work and its size through these pointers. */
        d = gDemoWork;
        side = &d->n;
        tiles = 0;
        for (i = 0; i < d->n; i++) {
            for (j = 0; j < *side; j++) {
                if (d->grid[i][j] == j + i * *side) {
                    tiles++;
                }
            }
        }
        if (tiles == *side * *side - 1) {
            request_bank_twelve_sound_by_event(4);
            gDemoWork->state++;
            gDemoWork->grid[gDemoWork->n - 1][gDemoWork->n - 1] = gDemoWork->n * gDemoWork->n - 1;
            gDemoWork->wait = 10;
            gDemoWork->frame = 0;
        }
        break;
    case 3:
        if (--gDemoWork->wait <= 0) {
            gDemoWork->picture++;
            if (gDemoWork->picture >= 9) {
                gDemoWork->picture = 0;
            }
            gDemoWork->state = 1;
        }
        break;
    }
}

#ifdef VERSION_F2
extern s16 D_005593B0[35];
#else
s16 D_005593B0[35] = {
    112, 392, 554, 716, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 800, 800, -220, -66,
};
#endif

#ifdef VERSION_F2
extern s16 D_00559400[35];
#else
s16 D_00559400[35] = {
    80, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
    156, 156, 156, 156, 156, 156, 156, 156, 156, 156, 156,
};
#endif

#ifdef VERSION_F2
extern s16 D_00559450[35];
#else
s16 D_00559450[35] = {
    256, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
    154, 154, 154, 154, 154, 154, 154, 154, 154, 154, 154,
};
#endif

#ifdef VERSION_F2
extern s16 D_005594A0[35];
#else
s16 D_005594A0[35] = {
    192, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
    116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
};
#endif

#ifndef VERSION_F2
extern u8 D_005607B8[];
extern u8 D_005607F8[];
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifndef VERSION_F2
char D_00560788[] = "EXT PL-1";

char D_00560798[] = "EXT PL-2";

char D_005607A8[] = "\203P\203r\203\223";    /* Kevin */

u32 D_005607B0[4] = {
    0x5B817D83U, 0x00004E83U, 0x80835783U, 0x00000000U,
};

char D_005607C0[16] = "\203W\203\207\201[\203W";

char D_005607D0[16] = "\203f\203r\203b\203h";

char D_005607E0[16] = "\203A\203\212\203b\203T";

u32 D_005607F0[8] = {
    0x5B818883U, 0x00005283U, 0x93835683U, 0x42836683U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char *D_005595F0[12] = {
    (char *)D_00560788, (char *)D_00560798, (char *)D_005607A8, (char *)D_005607B0, (char *)D_005607B8,
    (char *)D_005607C0, (char *)D_005607D0, (char *)D_005607E0, (char *)D_005607F0, (char *)D_005607F8, NULL, NULL,
};

u32 D_0055A810[12] = {
    0x01000600U, 0x01010000U, 0x00050000U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00001E00U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A840[12] = {
    0x01000600U, 0x01010000U, 0x00050001U, 0x02000002U, 0x04020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x0000FF01U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0055A870[12] = {
    0x01000600U, 0x01010000U, 0x00050002U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00001E02U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A8A0[12] = {
    0x01000600U, 0x01010000U, 0x00050003U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00011E03U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A8D0[12] = {
    0x01000600U, 0x01010000U, 0x00050004U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00001E04U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A900[12] = {
    0x01000600U, 0x01010000U, 0x00050005U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00011E05U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A930[12] = {
    0x01000600U, 0x01010000U, 0x00050006U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00021E06U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0055A960[88] = {
    0x01000600U, 0x01010000U, 0x00050007U, 0x02000102U, 0x03020002U, 0x00050200U, 0x02000602U, 0x08020007U,
    0x00001E07U, 0x000000FFU, 0x14000114U, 0x00150002U, 0x0000FF00U, 0x00000000U, 0x1A000019U, 0x00FF0001U,
    0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0003U, 0x00000000U, 0x00000000U, 0x05000006U, 0x00FF0003U,
    0x00000000U, 0x00000000U, 0x05010006U, 0x00FF0003U, 0x00000000U, 0x00000000U, 0x05020006U, 0x00FF0003U,
    0x00000000U, 0x00000000U, 0x05030006U, 0x00FF0003U, 0x00000000U, 0x00000000U, 0x05040006U, 0x00FF0003U,
    0x00000000U, 0x00000000U, 0x05050006U, 0x00FF0003U, 0x00000000U, 0x00000000U, 0x05060006U, 0x00FF0003U,
    0x00000000U, 0x00000000U, 0x05070006U, 0x00FF0003U, 0x00000000U, 0x00000000U, 0x1D00001BU, 0x031D0003U,
    0x00006300U, 0x000000FFU, 0x1D00001BU, 0x00FF0103U, 0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0203U,
    0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0303U, 0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0403U,
    0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0503U, 0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0603U,
    0x00000000U, 0x00000000U, 0x1D00001BU, 0x00FF0703U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_00560810[24] = "\203p\201[\203g\203i\201[\203Z\203\214\203N\203g";

char D_00560828[] = "\201\242";    /* Triangle */

char D_00560830[24] = "\201F\203p\201[\203g\203i\201[\221I\221\360\202\326";

char D_00560848[] = "\201~";    /* Cross */

char D_00560850[16] = "\201F\223\357\210\325\223x\221I\221\360";

char D_00560860[16] = {
    37, 100, 0, 0, 0, 0, 0, 0, 45, 45, 45, 0, 0, 0, 0, 0,
};

char D_00560870[16] = "\223\357\210\325\223x\221I\221\360\202\326";

char D_00560880[16] = "\201@(\202\261\202\314\215\200\226\332\202\305";

char D_00560890[16] = {
    -127, -101, 0, 0, 0, 0, 0, 0, -126, -16, -119, -97, -126, -73, 41, 0,
};

char D_005608A0[48] = "LR\201F\215\200\226\332\221I\221\360\201@\201\252\201\253\201F\220\224\222l\216"
    "w\222\350\201@\201\251\201\250\201FPL\220\330\202\350\221\326\202\246\n";

char D_005608D0[16] = "\202w\201F\226\337\202\351";

char D_005608E0[16] = ">>";

char D_00560A88[] = "%02d_%d_%d";

char D_00560AA0[24] = "\144\145\155\157\134\163\045\060\062\144\045\060\062\144\045\060\062\144";

char D_00560AB8[] = ".adx";

char D_00560F68[] = "/";
#endif

char D_00560F70[16] = "\216\143\202\350\201\100\045\144\225\252\045\062\144\225\142";

#ifdef VERSION_F2
char D_00560F80[16] = "\214\273\215\335\201\100\045\063\144\201\223";
#else
char D_00560F80[32] = {
    0x8C, 0xBB, 0x8D, 0xDD, 0x81, 0x40, 0x25, 0x33, 0x64, 0x81, 0x93, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x48, 0x44, 0x44, 0x20, 0x49, 0x4E, 0x53, 0x54,
    0x41, 0x4C, 0x4C, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif

#ifndef VERSION_F2
extern u8 D_0055A988[];
extern u8 D_0055A998[];
extern u8 D_0055A9A8[];
extern u8 D_0055A9B8[];
extern u8 D_0055A9C8[];
extern u8 D_0055A9D8[];
extern u8 D_0055A9E8[];
extern u8 D_0055A9F8[];
extern u8 D_0055AA08[];
extern u8 D_0055AA18[];
extern u8 D_0055AA28[];
extern u8 D_0055AA38[];
extern u8 D_0055AA48[];
extern u8 D_0055AA58[];
extern u8 D_0055AA68[];
extern u8 D_0055AA78[];
extern u8 D_0055AA88[];
extern u8 D_0055AA98[];
extern u8 D_0055AAA8[];
#endif

#ifndef VERSION_F2
DemoCut D_0055AAC0[71] = {
    { { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL },
    { { 1, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A810, (s8 *)0x23a5a8 },
    { { 2, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a460, (s8 *)0x23a5b0 },
    { { 3, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A840, (s8 *)0x23a5b8 },
    { { 4, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a468, (s8 *)0x23a5c0 },
    { { 5, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A870, (s8 *)0x23a5c8 },
    { { 6, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a470, (s8 *)0x23a5d0 },
    { { 7, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A8A0, (s8 *)0x23a5d8 },
    { { 8, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a478, (s8 *)0x23a5e0 },
    { { 9, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A8D0, (s8 *)0x23a5e8 },
    { { 0x0A, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a480, (s8 *)0x23a5f0 },
    { { 0x0B, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A900, (s8 *)0x23a5f8 },
    { { 0x0C, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a488, (s8 *)0x23a600 },
    { { 0x0D, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A930, (s8 *)0x23a608 },
    { { 0x0E, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a490, (s8 *)0x23a610 },
    { { 0x0F, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A960, (s8 *)0x23a618 },
    { { 0x10, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a498, (s8 *)0x23a620 },
    { { 0x11, 0, 0, 0 }, 1, 512, 320, (s8 *)D_0055A988, (s8 *)0x23a628 },
    { { 0x12, 0, 0, 0 }, 1, 512, 320, (s8 *)0x23a4a0, (s8 *)0x23a630 },
    { { 0x13, 0, 0, 0 }, 35, 512, 320, (s8 *)0x23a4a8, (s8 *)0x23a638 },
    { { 0x14, 0, 0, 0 }, 35, 512, 320, (s8 *)0x23a4b0, (s8 *)0x23a640 },
    { { 0x15, 0, 0, 0 }, 35, 512, 320, (s8 *)0x23a4b8, (s8 *)0x23a648 },
    { { 0x16, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A998, (s8 *)0x23a650 },
    { { 0x17, 0, 0, 0 }, 35, 512, 320, (s8 *)0x23a4c0, (s8 *)0x23a658 },
    { { 0x18, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA38 },
    { { 0x19, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA48 },
    { { 0x1A, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA58 },
    { { 0x1B, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA68 },
    { { 0x1C, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA78 },
    { { 0x1D, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA88 },
    { { 0x1E, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AA98 },
    { { 0x1F, 0, 0, 0 }, 35, 512, 320, (s8 *)D_0055A9A8, (s8 *)D_0055AAA8 },
    { { 0x20, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4c8, (s8 *)0x23a660 },
    { { 0x21, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4d0, (s8 *)0x23a668 },
    { { 0x22, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4d8, (s8 *)0x23a670 },
    { { 0x23, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4e0, (s8 *)0x23a678 },
    { { 0x24, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4e8, (s8 *)0x23a680 },
    { { 0x25, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4f0, (s8 *)0x23a688 },
    { { 0x26, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a4f8, (s8 *)0x23a690 },
    { { 0x27, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a500, (s8 *)0x23a698 },
    { { 0x28, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a508, (s8 *)0x23a6a0 },
    { { 0x29, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a510, (s8 *)0x23a6a8 },
    { { 0x2A, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a518, (s8 *)0x23a6b0 },
    { { 0x2B, 0, 0, 0 }, 28, 512, 320, (s8 *)0x23a520, (s8 *)0x23a6b8 },
    { { 0x2C, 0, 0, 0 }, 2, 512, 320, (s8 *)0x23a528, (s8 *)0x23a6c0 },
    { { 0x2D, 0, 0, 0 }, 2, 512, 320, (s8 *)0x23a530, (s8 *)0x23a6c8 },
    { { 0x2E, 0, 0, 0 }, 2, 512, 320, (s8 *)0x23a538, (s8 *)0x23a6d0 },
    { { 0x2F, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055A9B8, (s8 *)0x23a6d8 },
    { { 0x30, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055A9C8, (s8 *)0x23a6e0 },
    { { 0x31, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055A9D8, (s8 *)0x23a6e8 },
    { { 0x32, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055A9E8, (s8 *)0x23a6f0 },
    { { 0x33, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055A9F8, (s8 *)0x23a6f8 },
    { { 0x34, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055AA08, (s8 *)0x23a700 },
    { { 0x35, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055AA18, (s8 *)0x23a708 },
    { { 0x36, 0, 0, 0 }, 2, 512, 320, (s8 *)D_0055AA28, (s8 *)0x23a710 },
    { { 0x37, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a540, (s8 *)0x23a718 },
    { { 0x38, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a548, (s8 *)0x23a720 },
    { { 0x39, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a550, (s8 *)0x23a728 },
    { { 0x3A, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a558, (s8 *)0x23a730 },
    { { 0x3B, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a55c, (s8 *)0x23a734 },
    { { 0x3C, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a560, (s8 *)0x23a738 },
    { { 0x3D, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a564, (s8 *)0x23a73c },
    { { 0x3E, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a568, (s8 *)0x23a740 },
    { { 0x3F, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a570, (s8 *)0x23a748 },
    { { 0x40, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a578, (s8 *)0x23a750 },
    { { 0x41, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a580, (s8 *)0x23a758 },
    { { 0x42, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a588, (s8 *)0x23a760 },
    { { 0x43, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a590, (s8 *)0x23a768 },
    { { 0x44, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a598, (s8 *)0x23a770 },
    { { 0x45, 0, 0, 0 }, 41, 512, 320, (s8 *)0x23a5a0, (s8 *)0x23a778 },
    { { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL },
};
#endif
