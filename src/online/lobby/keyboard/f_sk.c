/* BOTH GAMES | online > lobby > keyboard > f_sk.c */
/* The on-screen keyboard: opening it, running it each frame, and typing with it.
   SoftKeyboard_set opens the keyboard for a kind of entry (softkey_setup) and an input mode (sk_init_mode says which
   boards that mode allows). Each frame SoftKeyboard_move reads the USB keyboard (HardKeyboard_move) and the pad
   (sk_key_repeat): the direction buttons move the key cursor (sk_cursor_mv), the press button presses the key under
   it, and the other buttons enter, delete, change palette, switch big and small kana or switch width. A character key
   goes to sk_moji_input, which types it, or joins a voicing mark to the kana before it (dakuten_ck). When the player
   enters or cancels, SoftKeyboard_move returns the result. kbd_Disp_KouhoGun draws the kanji candidates.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/sk/f_sk.c. */
#ifdef VERSION_F2
#define kbd_replay_key f2_D_0024B30C
#define kbd_replay_mods f2_D_0024B310
#else
#endif
#define dakuten_1257 D_0023B5A8
#define handakuten_1258 D_0023B5AC
#define disp_plt_tbl_1413 D_005E1100
#ifdef VERSION_F2
#define yn_mask_char_check softkbd_char_refused   /* File 2's own copy (soft_keyboard_steps_f2.c) */
#define lit_628_0036E5C0 D_005F16A0
#else
#define lit_628_0036E5C0 D_005F2DC0
#endif
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "online_lobby_menus_decls.h"
#include "cri/stdio_2.h"
#include "netwk_ranking.h"
#include "scenario_room_tasks.h"
#include "f_sk_externs.h"

void *memset(void *, int, int);
char *strcpy(char *, const char *);

extern s8 kbd_wait_timer;              /* frames the keyboard waits after it opens (MH2's decomp: gKbdDelay) */
extern SoftKeyboardSetup softkey_setup[];  /* the kinds of entry */
extern s32 inp_mask_tbl[];             /* the boards each input mode bars, one bit per board */
extern u8 disp_plt_tbl_1413[];         /* the palette each board belongs to */
extern char *ten_moji;                 /* kana pairs: a kana, then its voiced form (か to が) */
extern char *maru_moji;                /* kana pairs: a kana, then its p-sound form (は to ぱ) */
extern u8 dakuten_1257[2];             /* ゛, the voicing mark (dakuten) */
extern u8 handakuten_1258[2];          /* ゜, the p-sound mark (handakuten) */
extern char lit_628_0036E5C0[];        /* "　", the full-width space */

extern u8 D_005F2B58[];
extern u8 D_005F2B68[];
#ifdef VERSION_F2
extern u8 D_005F14F8[];

extern u8 D_005F1508[];

extern u8 f2_D_005F1418[];

extern u8 f2_D_005F14A8[];

extern u8 f2_D_005F14D8[];

extern u8 f2_D_005F14E8[];

extern u8 f2_D_00606060[];
#endif

#ifdef VERSION_F2
char D_005F1498[] = "EASY";

char D_005F14A0[16] =
    "NORMAL\0\0"
    "HARD";

char D_005F1510[16] = "\202\334\202\301\202\275\202\350\203v\203\214\203C";

u32 D_005F1520[80] = {
    0x7683898FU, 0x43838C83U, 0x00000000U, 0x00000000U, 0xAA82A982U, 0xAC82AB82U, 0xAE82AD82U, 0xB082AF82U,
    0xB282B182U, 0xB482B382U, 0xB682B582U, 0xB882B782U, 0xBA82B982U, 0xBC82BB82U, 0xBE82BD82U, 0xC082BF82U,
    0xC382C282U, 0xC582C482U, 0xC782C682U, 0xCE82CD82U, 0xD182D082U, 0xD482D382U, 0xD782D682U, 0xDA82D982U,
    0xCE82CF82U, 0xD182D282U, 0xD482D582U, 0xD782D882U, 0xDA82DB82U, 0x4B834A83U, 0x4D834C83U, 0x4F834E83U,
    0x51835083U, 0x53835283U, 0x55835483U, 0x57835683U, 0x59835883U, 0x5B835A83U, 0x5D835C83U, 0x5F835E83U,
    0x61836083U, 0x64836383U, 0x66836583U, 0x68836783U, 0x6F836E83U, 0x72837183U, 0x75837483U, 0x78837783U,
    0x7B837A83U, 0x6F837083U, 0x72837383U, 0x75837683U, 0x78837983U, 0x7B837C83U, 0x94834583U, 0x00000000U,
    0xCF82CD82U, 0xD282D082U, 0xD582D382U, 0xD882D682U, 0xDB82D982U, 0x70836E83U, 0x73837183U, 0x76837483U,
    0x79837783U, 0x7C837A83U, 0xCF82CE82U, 0xD282D182U, 0xD582D482U, 0xD882D782U, 0xDB82DA82U, 0x70836F83U,
    0x73837283U, 0x76837583U, 0x79837883U, 0x7C837B83U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 f2_D_005F14B0[24] = {
    0x2E482E56U, 0x00000000U, 0xC5824E92U, 0x518EE082U, 0x6E82C189U, 0x00006A82U, 0xAC91C58DU, 0x8A834E83U,
    0x00004183U, 0x00000000U, 0x5390898FU, 0xE595D28EU, 0x0000578FU, 0x00000000U, 0x898B8692U, 0xE595D28EU,
    0x0000578FU, 0x00000000U, 0x898BE38FU, 0xE595D28EU, 0x0000578FU, 0x00000000U, 0x54925053U, 0x0000B582U,
};

u32 D_005DE280[48] = {
    0x59534145U, 0x20202020U, 0x00002020U, (u32)D_005F1498, 0x4D524F4EU, 0x20204C41U, 0x00002020U,
    (u32)D_005F14A0, 0x44524148U, 0x20202020U, 0x00002020U, (u32)f2_D_005F14A8, 0x2E482E56U, 0x20202020U,
    0x00002020U, (u32)f2_D_005F14B0, 0xC5824E92U, 0x6381E082U, 0x00006381U, (u32)D_005F2B58, 0xAC91C58DU,
    0x8A834E83U, 0x00004183U, (u32)D_005F2B68, 0x5390898FU, 0xE595D28EU, 0x0000578FU, (u32)f2_D_005F14D8,
    0x898B8692U, 0xE595D28EU, 0x0000578FU, (u32)f2_D_005F14E8, 0x898BE38FU, 0xE595D28EU, 0x0000578FU,
    (u32)D_005F14F8, 0x54925053U, 0x2020B582U, 0x00002020U, (u32)D_005F1508, 0xC182DC82U, 0xE882BD82U,
    0x00006381U, (u32)D_005F1510, 0x7683898FU, 0x43838C83U, 0x00002020U, (u32)D_005F1520,
};

char D_005F13B0[16] = "\202\261\202\361\202\311\202\277\202\315";

char D_005F13D0[16] = "\202\240\202\350\202\252\202\306\202\244";

char D_005F13E0[16] = "\217\211\202\337\202\334\202\265\202\304";

char D_005F13F0[32] = "\222N\202\251\203V\203i\203\212\203I\215s\202\253\202\334\202\271\202\361\202"
    "\251\201H";

u32 D_005F1410[8] = {
    0xF089B997U, 0x00000000U, 0xDF82B282U, 0xC882F182U, 0xA282B382U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_005F1450[24] = "\202\250\224\346\202\352\227l\202\305\202\265\202\275\201`";

char D_005F1478[] = "\216Q\211\301\202\265\202\334\201`\202\267";

char D_005F1488[] = "\225\224\211\256\215\354\202\350\202\334\201`\202\267";

char f2_D_005F13C0[16] = "\202\346\202\353\202\265\202\255\201`";

char f2_D_005F1430[32] = "\202\273\202\353\202\273\202\353\227\216\202\277\202\334\202\267";

char f2_D_005F1468[] = "\203p\203X\203\217\201[\203h\202\315";

u32 f2_D_005DE1C0[48] = {
    0xF182B182U, 0xBF82C982U, 0x00006381U, (u32)D_005F13B0, 0xEB82E682U, 0xAD82B582U, 0x00006081U,
    (u32)f2_D_005F13C0, 0xE882A082U, 0xC682AA82U, 0x0000A482U, (u32)D_005F13D0, 0xDF82898FU, 0xB582DC82U,
    0x0000C482U, (u32)D_005F13E0, 0xA9824E92U, 0x69835683U, 0x00006381U, (u32)D_005F13F0, 0xF089B997U,
    0x20202020U, 0x00002020U, (u32)D_005F1410, 0xDF82B282U, 0x6381F182U, 0x00006381U, (u32)f2_D_005F1418,
    0xEB82BB82U, 0xEB82BB82U, 0x00006381U, (u32)f2_D_005F1430, 0xE694A882U, 0x6C97EA82U, 0x00006381U,
    (u32)D_005F1450, 0x58837083U, 0x5B818F83U, 0x00006381U, (u32)f2_D_005F1468, 0xC189518EU, 0xDC82B582U,
    0x0000B782U, (u32)D_005F1478, 0xAE899495U, 0xE882EC8DU, 0x00006381U, (u32)D_005F1488,
};

SoftKeyboardSetup softkey_setup[4] = {
    {
        0xFF3F4471,
        0xFF050E20,
        0xFF202020,
        0xFFFFFFFF,
        0xFF707070,
        0xA9182,
        (u32)f2_D_00606060,
        0x2C,
        0,
        { 0, 0 },
        0,
        NULL,
        1,
        (u8 *)f2_D_005DE1C0,
    },
    {
        0xFF3F4471,
        0xFF050E20,
        0xFF202020,
        0xFFFFFFFF,
        0xFF707070,
        0xA9182,
        (u32)f2_D_00606060,
        0x10,
        0,
        { 0, 0 },
        0,
        NULL,
        0,
        NULL,
    },
    {
        0xFF3F4471,
        0xFF050E20,
        0xFF202020,
        0xFFFFFFFF,
        0xFF707070,
        0xA9182,
        (u32)f2_D_00606060,
        0x2C,
        0,
        { 0, 0 },
        0,
        NULL,
        1,
        (u8 *)D_005DE280,
    },
    {
        0xFF3F4471,
        0xFF202020,
        0xFF202020,
        0xFFFFFFFF,
        0xFF707070,
        0xA9182,
        (u32)f2_D_00606060,
        0,
        7,
        { 0, 0 },
        0,
        NULL,
        0,
        NULL,
    },
};

s32 inp_mask_tbl[16] = {
    0x7FC0C0, 0x7F3030, 0x7F7F7F, 0x7FF8F8, 0x7EFFFF, 0x7F7F7F, 0x7FFF7F, 0x7EFFFF, 0x3747C, 0x3777F, 0x3777F,
    0x7F3800, 0x7FC0C0, 0x7F3030, 0x7F0000, 0x7F7F7F,
};

u8 D_005E1100[16] = {
    0, 1, 2, 3, 4, 5, 1, 2, 0, 1, 2, 3, 4, 5, 1, 2,
};
#else
char D_005F2B80[24] = "\202\346\202\353\202\265\202\255\202\250\212\350\202\242\202\265\202\334\202"
    "\267\201I";

char D_005F2B98[] = "\202\240\202\350\202\252\202\306\202\244";

char D_005F2BA8[] = "\225\224\211\256\215\354\202\350\202\334\202\267";

char D_005F2BB8[] = "\203p\203X\203\217\201[\203h\202\315";

char D_005F2BD0[24] = "\212\346\222\243\202\350\202\334\202\265\202\345\202\244\201I";

char D_005F2BE8[] = "\212J\216n\202\265\202\334\202\267\202\346";

char D_005F2BF8[] = "\202\250\224\346\202\352\227l\202\305\202\265\202\275";

char D_005F2C10[32] = "\202\334\202\275\201A\210\352\217\217\202\311\202\342\202\350\202\334\202\265"
    "\202\345\202\244\201I";

char D_005F2C30[16] = "\202\250\202\342\202\267\202\335\202\310\202\263\202\242";

u32 D_005F2C40[80] = {
    0xE682B382U, 0xC882A482U, 0x0000E782U, 0x00000000U, 0xAA82A982U, 0xAC82AB82U, 0xAE82AD82U, 0xB082AF82U,
    0xB282B182U, 0xB482B382U, 0xB682B582U, 0xB882B782U, 0xBA82B982U, 0xBC82BB82U, 0xBE82BD82U, 0xC082BF82U,
    0xC382C282U, 0xC582C482U, 0xC782C682U, 0xCE82CD82U, 0xD182D082U, 0xD482D382U, 0xD782D682U, 0xDA82D982U,
    0xCE82CF82U, 0xD182D282U, 0xD482D582U, 0xD782D882U, 0xDA82DB82U, 0x4B834A83U, 0x4D834C83U, 0x4F834E83U,
    0x51835083U, 0x53835283U, 0x55835483U, 0x57835683U, 0x59835883U, 0x5B835A83U, 0x5D835C83U, 0x5F835E83U,
    0x61836083U, 0x64836383U, 0x66836583U, 0x68836783U, 0x6F836E83U, 0x72837183U, 0x75837483U, 0x78837783U,
    0x7B837A83U, 0x6F837083U, 0x72837383U, 0x75837683U, 0x78837983U, 0x7B837C83U, 0x94834583U, 0x00000000U,
    0xCF82CD82U, 0xD282D082U, 0xD582D382U, 0xD882D682U, 0xDB82D982U, 0x70836E83U, 0x73837183U, 0x76837483U,
    0x79837783U, 0x7C837A83U, 0xCF82CE82U, 0xD282D182U, 0xD582D482U, 0xD882D782U, 0xDB82DA82U, 0x70836F83U,
    0x73837283U, 0x76837583U, 0x79837883U, 0x7C837B83U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_005DF2D0[48] = {
    0xF182B182U, 0xBF82C982U, 0x00006381U, (u32)D_005F2B58, 0xDF82898FU, 0xB582DC82U, 0x0000C482U,
    (u32)D_005F2B68, 0xEB82E682U, 0xAD82B582U, 0x00006381U, (u32)D_005F2B80, 0xE882A082U, 0xC682AA82U,
    0x0000A482U, (u32)D_005F2B98, 0xAE899495U, 0xE882EC8DU, 0x00006381U, (u32)D_005F2BA8, 0x58837083U,
    0x5B818F83U, 0x00006381U, (u32)D_005F2BB8, 0xA392E68AU, 0xDC82E882U, 0x00006381U, (u32)D_005F2BD0,
    0x6E8E4A8AU, 0xDC82B582U, 0x00006381U, (u32)D_005F2BE8, 0xE694A882U, 0x6C97EA82U, 0x00006381U,
    (u32)D_005F2BF8, 0xBD82DC82U, 0x8F8FEA88U, 0x00006381U, (u32)D_005F2C10, 0xE282A882U, 0xDD82B782U,
    0x00006381U, (u32)D_005F2C30, 0xE682B382U, 0xC882A482U, 0x0000E782U, (u32)D_005F2C40,
};

u32 D_005DF390[48] = {
    0xF1828D83U, 0xBF82C982U, 0x00006381U, (u32)D_005F2B58, 0xDF828D83U, 0xB582DC82U, 0x0000C482U,
    (u32)D_005F2B68, 0xEB828D83U, 0xAD82B582U, 0x00006381U, (u32)D_005F2B80, 0xE8828D83U, 0xC682AA82U,
    0x0000A482U, (u32)D_005F2B98, 0xAE898D83U, 0xE882EC8DU, 0x00006381U, (u32)D_005F2BA8, 0x58838D83U,
    0x5B818F83U, 0x00006381U, (u32)D_005F2BB8, 0xA3928D83U, 0xDC82E882U, 0x00006381U, (u32)D_005F2BD0,
    0x6E8E8D83U, 0xDC82B582U, 0x00006381U, (u32)D_005F2BE8, 0xE6948D83U, 0x6C97EA82U, 0x00006381U,
    (u32)D_005F2BF8, 0xBD828D83U, 0x8F8FEA88U, 0x00006381U, (u32)D_005F2C10, 0xE2828D83U, 0xDD82B782U,
    0x00006381U, (u32)D_005F2C30, 0xE6828D83U, 0xC882A482U, 0x0000E782U, (u32)D_005F2C40,
};

SoftKeyboardSetup softkey_setup[4] = {
    { 0xff3f4471, 0xff050e20, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 44, 0, 0, 0, 0, 0, 1, (u8 *)D_005DF2D0 },
    { 0xff3f4471, 0xff050e20, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 16, 0, 0, 0, 0, 0, 0, 0 },
    { 0xff3f4471, 0xff202020, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 0, 7, 0, 0, 0, 0, 1, (u8 *)D_005DF390 },
    { 0xff3f4471, 0xff202020, 0xff202020, 0xffffffff, 0xff707070, 0xa9182, 0x606060, 0, 7, 0, 0, 0, 0, 0, 0 },
};

s32 inp_mask_tbl[16] = {
    0x7FC0C0, 0x7F3030, 0x7F7F7F, 0x7FF8F8, 0x7EFFFF, 0x7F7F7F, 0x7FFF7F, 0x7EFFFF, 0x3747C, 0x3777F, 0x3777F,
    0x7F3800, 0x7FC0C0, 0x7F3030, 0x7F0000, 0,
};

u8 D_005E1100[32] = {
    0, 1, 2, 3, 4, 5, 1, 2, 0, 1, 2, 3, 4, 5, 1, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_005F2DC0[16] = "\201@";
#endif

char fmt_text[32] =
    "%s\0\0\0\0\0\0"
    "%3d/%3d\0"
    "LOCKROCK";

SkKeySize key_size_tbl[4] = {
    { 20.0f, 16, 0 },
    { 51.0f, 16, 0 },
    { 105.0f, 16, 0 },
    { 0.0f, 0, 0 },
};

#ifdef VERSION_F2
char D_005F16A0[16] = "\201\100";
#endif

#ifndef VERSION_F2
u8 D_005F2B68[8] = {
    0x8F, 0x89, 0x82, 0xDF, 0x82, 0xDC, 0x82, 0xB5,
};
#endif

#ifndef VERSION_F2
u32 D_005F2B50[6] = {
    0x00203220U, 0x00000000U, 0xF182B182U, 0xBF82C982U, 0x0000CD82U, 0x00000000U,
};

u32 D_005F2B70[4] = {
    0x0000C482U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

/* sk_init_mode: soft keyboard, set up mode.
   Sets the input mode (SK_INPUT_*; modes 0 to 3, 5 and 14 are known only by the board they start on): the boards it
   bars, the board it starts on and what the text accepts (modeFlags, KBD_ACCEPT_*), then shows the palette.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_init_mode(u8 mode) {
    lpSKey->inputMode = mode;
    lpSKey->barredBoards = inp_mask_tbl[mode];
    switch (mode) {
    case 0:
    case SK_INPUT_KEEP_OPEN1:
    case SK_INPUT_KEEP_OPEN2:
    case 14:
        if (sk_zenkaku_ck() == 0) {
            lpSKey->board = KBD_SET_HIRA;
        }
        lpSKey->modeFlags = 0;
        break;
#ifndef VERSION_F2
    case 1:
        lpSKey->board = KBD_SET_ASCII_LOWER;
        lpSKey->modeFlags = 0;
        break;
#endif
    case 3:
        if (lpSKey->barredBoards & KBD_SET_BIT(lpSKey->board)) {
            lpSKey->board = KBD_SET_HIRA;
        }
        lpSKey->modeFlags = 0;
        break;
#ifdef VERSION_F2
    case 1:
#endif
    case 2:
    case 5:
        lpSKey->board = KBD_SET_ASCII_LOWER;
        lpSKey->modeFlags = BY_GAME(0, KBD_ACCEPT_NO_PERCENT);
        break;
    case SK_INPUT_NAME_FIRST + 1:
    case SK_INPUT_NAME_LAST:
        lpSKey->board = KBD_SET_ASCII_UPPER;
        lpSKey->modeFlags = 0;
        break;
    case SK_INPUT_DIGITS:
        lpSKey->board = KBD_SET_DIGIT;
        lpSKey->modeFlags = KBD_ACCEPT_DIGITS;
        break;
    case SK_INPUT_CAPITALS:
        lpSKey->board = KBD_SET_ASCII_UPPER;
        lpSKey->modeFlags = KBD_ACCEPT_DIGITS_UPPER | 0xC;    /* 0xC: two bits not yet understood */
        break;
    case SK_INPUT_DIAL:
        lpSKey->board = KBD_SET_DIGIT;
        lpSKey->modeFlags = KBD_ACCEPT_DIAL | 0x8 | KBD_ACCEPT_FIXED_CASE;    /* 0x8: not yet understood */
        break;
    case SK_INPUT_NAME_FIRST:
        lpSKey->board = KBD_SET_HIRA;
        /* fallthrough */
    default:
        lpSKey->modeFlags = 0;
        break;
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_yn_kigou_f();
}

#define SK_KANA ((u32)((SoftKeyboard *)0)->kana)    /* the offset of SoftKeyboard.kana */

/* dakuten_ck: check voicing mark.
   Adds a voicing mark to the kana before the cursor: finds it in a table of pairs (the kana, then the marked kana)
   and swaps it. Returns 1 when it did.
   File 1 JP/US + File 2 only.
   Both games. */
s32 dakuten_ck(char *pairs) {
    s8 *table = (s8 *)pairs;
    s8 *c;
    u16 code;
    s32 i;
    s32 n;

    if (lpSKey->kanaPos < 2) {
        return 0;
    }
    {
        u8 *q = (u8 *)lpSKey + (lpSKey->kanaPos - 2);

        /* match: the kana is reached from the keyboard's start plus the member's offset, not through the member */
        c = (s8 *)q + SK_KANA;
        code = (((s8 *)q)[SK_KANA] << 8) | q[SK_KANA + 1];
    }
    n = (u32)strlen((char *)table) >> 2;
    i = 0;
    for (; i < n; i++, table += 4) {
        u16 e = (u16)(table[0] << 8) | (u8)table[1];

        if (e == code) {
            c[0] = table[2];
            c[1] = table[3];
            lpSKey->blink = 0;
            return 1;
        }
    }
    return 0;
}


/* disp_keybase: draw key base.
   Draws the box of the key under the cursor, scaled by the keyboard's scale, its size by the key's kind.
   File 1 JP/US + File 2 only.
   Both games. */
void disp_keybase(s16 y, s32 color, f32 x) {
    SkQuad q;
    SoftKeyboard *w = lpSKey;
    KbdKeyPos *k;
    s32 top = y;

    q.color = color;
    k = w->keyPos;
    q.x0 = (s32)(x + k->x * w->keyScale);
    q.x1 = (s32)(x + w->keyScale * (k->x + key_size_tbl[k->kind].width));
    q.y0 = top + k->y;
    q.y1 = top + k->y + key_size_tbl[k->kind].height;
    Browser_EmitSolidRect(&q, -0x1C);
}

/* sk_set_etc_data: soft keyboard, set etc data.
   Picks the layout for the board, then the key under the cursor.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_set_etc_data() {
    sk_board_ptr_replace();
    sk_get_key_code();
}

/* Whether a key types a voicing mark: KBD_MARK_DAKUTEN for ゛, KBD_MARK_HANDAKUTEN for ゜, 0 for any other.
   File 1 JP/US + File 2 only.
   Both games. */
s32 dakuten_ck_sub(u8 *key) {
    u8 c = ((KbdKey *)key)->ch.b[1];

    if (c == dakuten_1257[1] && ((KbdKey *)key)->ch.b[0] == dakuten_1257[0]) {
        return KBD_MARK_DAKUTEN;
    }
    if (c == handakuten_1258[1] && ((KbdKey *)key)->ch.b[0] == handakuten_1258[0]) {
        return KBD_MARK_HANDAKUTEN;
    }
    return 0;
}

/* dakuten_ck_ten: voicing mark check ten.
   Adds the dakuten (゛) to the kana before the cursor; 1 when it did.
   File 1 JP/US + File 2 only.
   Both games. */
s32 dakuten_ck_ten(void) {
    return dakuten_ck(ten_moji);
}

/* dakuten_ck_han: voicing mark check half-width.
   Adds the handakuten (゜) to the kana before the cursor; 1 when it did.
   File 1 JP/US + File 2 only.
   Both games. */
s32 dakuten_ck_han(void) {
    return dakuten_ck(maru_moji);
}

/* True while the keyboard is open.
   File 1 JP/US + File 2 only.
   Both games. */
s8 SoftKeyboard_alive_check(void) {
    return lpSKey->open;
}

/* Closes the keyboard, cancelling the entry, and keeps the lobby's system menu from taking the same button press
   (Lb_eat_to_eat).
   File 1 JP/US + File 2 only.
   Both games. */
void SoftKeyboard_exit(void) {
    if (SoftKeyboard_alive_check() != 0) {
        sk_kbd_act_kill();
        sk_skb_kill();
        lpSKey->result = KBD_RESULT_CANCEL;
        Lb_eat_to_eat();
        set_second_font_clut(0);
    }
}

/* Places the keyboard on the screen.
   File 1 JP/US + File 2 only.
   Both games. */
void SoftKeyboard_pos_set(f32 x, s16 y) {
    lpSKey->x = x;
    lpSKey->y = y;
}

/* sk_skb_exec: run soft keyboard.
   Gives the keyboard to the pad (Capcom's name; the on-screen keyboard takes the input again): SoftKeyboard_move calls
   it on the first pad press after the USB keyboard was used, and the key cursor comes back onto the grid.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_skb_exec(void) {
    lpSKey->skbActive = 1;
    lpSKey->offGrid = 0;
}

/* sk_skb_kill: remove soft keyboard.
   Gives the keyboard to the USB keyboard (Capcom's name; the on-screen keyboard stops taking the input): hk_kbd_input
   calls it on a USB key press, and the key cursor leaves the grid. While it is so, sk_cmd_input types the USB key
   instead of the on-screen key.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_skb_kill() {
    lpSKey->skbActive = 0;
    lpSKey->offGrid = 1;
}

/* Marks the keyboard open.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_kbd_act_exec(void) {
    lpSKey->open = 1;
}

/* Marks the keyboard closed.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_kbd_act_kill() {
    lpSKey->open = 0;
}

/* sk_disp_palette_set: soft keyboard, draw palette set.
   Sets the palette to the one the board belongs to.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_disp_palette_set(void) {
    lpSKey->mode = disp_plt_tbl_1413[lpSKey->board];
}

/* sk_palette_cursor_set: soft keyboard, set palette cursor.
   On the free-key and fixed-phrase palettes, puts the key cursor where the palette starts.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_palette_cursor_set(void) {
    u8 palette = lpSKey->mode;

    /* match: Capcom's shared tail for the two palettes; an if with || compiles the tests in another order */
    if (palette != SK_PALETTE_FREE) {
        if (palette == SK_PALETTE_PHRASES) {
            goto set;
        }
    } else {
set:
        lpSKey->col = palette_set_tbl[(u8)palette * 2];
        lpSKey->row = palette_set_tbl[lpSKey->mode * 2 + 1];
    }
}

/* sk_daisyo_chg: soft keyboard, change big and small.
   Switches the board to its twin (daisyo: big and small): small and big kana, or small letters and capitals
   (sk_daisyo_check, KBD_SET_SHIFTED), keeping the key cursor where it is; the refusal sound when it has none.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_daisyo_chg(void) {
    int se = 5;
    s8 twin = sk_daisyo_check(lpSKey->board);
    u8 col;
    u8 row;

    if (twin >= 0) {
        col = lpSKey->col;
        row = lpSKey->row;
        lpSKey->board = twin;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        se = 1;
        lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
        lpSKey->col = col;
        lpSKey->row = row;
        sk_get_key_code();
    }
    request_bank12_sound_by_event(se);
}

#ifdef VERSION_F2
/* File 2 also keeps, as Monster Hunter 2's Kbd_Open does, the USB key held when the keyboard opens (unless it is
   Enter, Escape or Backspace) and its modifier keys, and types it once the keyboard runs. */
extern u8 kbd_replay_key;              /* MH2's decomp: gKbdReplayKey */
extern u8 kbd_replay_mods;

/* Opens the keyboard for a kind of entry and an input mode, with the longest text allowed and the text to start
   with; resets everything else.
   File 2 only. */
void SoftKeyboard_set(int type, u8 mode, u16 maxLen, char *text) {
    /* match: the entry's offset stays in a register, which sk_kbd_act_kill is handed and never reads */
    int o = type * sizeof(SoftKeyboardSetup);
    u8 key;

    lpSKey->kindConf = (SoftKeyboardSetup *)((u8 *)softkey_setup + o);
    sk_kbd_act_kill(o);
    sk_skb_kill();
    if (maxLen > 0x100) {
        maxLen = 0x100;
    }
    lpSKey->maxLen = maxLen;
    kbd_wait_timer = 1;
    key = lpSKey->usbKey;
    switch (key) {
    case USB_KEY_ENTER:
    case USB_KEY_ESCAPE:
    case USB_KEY_BACKSPACE:
        kbd_replay_key = 0;
        kbd_replay_mods = 0;
        break;
    default:
        kbd_replay_key = key;
        kbd_replay_mods = lpSKey->usbMods;
        break;
    }
    lpSKey->board = lpSKey->kindConf->board;
    lpSKey->layoutBoxes = 0;
    lpSKey->freeKeysFailed = 0;
    lpSKey->symbolMode = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    lpSKey->col = 1;
    lpSKey->row = 0;
    sk_get_key_code();
    lpSKey->converting = 0;
    lpSKey->result = 0;
    lpSKey->symbolMode = 0;
    lpSKey->offGrid = 0;
    lpSKey->cursorShown = 1;
    lpSKey->blink = 0;
    lpSKey->kanaPos = 0;
    lpSKey->firstShown = 0;
    if (text == 0) {
        lpSKey->textPos = 0;
        lpSKey->text[0] = 0;
        lpSKey->boxCount = -1;
    } else {
        strcpy(lpSKey->text, text);
        lpSKey->textPos = strlen(text);
    }
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(text);
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    comkan_init();     /* the US and PAL discs of File 2 have no kana conversion to set up */
#endif
    memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
    sceUsbKbSetRepeat(0, 20, 4);
}
#else
/* Opens the keyboard for a kind of entry and an input mode, with the longest text allowed and the text to start
   with; resets everything else.
   File 1 JP/US only.
   File 1 only. */
void SoftKeyboard_set(int type, u8 mode, u16 maxLen, char *text) {
    /* match: the entry's offset stays in a register, which sk_kbd_act_kill is handed and never reads */
    int o = type * sizeof(SoftKeyboardSetup);

    lpSKey->kindConf = (SoftKeyboardSetup *)((u8 *)softkey_setup + o);
    sk_kbd_act_kill(o);
    sk_skb_kill();
    lpSKey->maxLen = maxLen;
    kbd_wait_timer = 8;
    lpSKey->board = lpSKey->kindConf->board;
    lpSKey->layoutBoxes = 0;
    lpSKey->freeKeysFailed = 0;
    lpSKey->symbolMode = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    lpSKey->col = 1;
    lpSKey->row = 0;
    sk_get_key_code();
    lpSKey->converting = 0;
    lpSKey->result = 0;
    lpSKey->symbolMode = 0;
    lpSKey->offGrid = 0;
    lpSKey->cursorShown = 1;
    lpSKey->blink = 0;
    lpSKey->kanaPos = 0;
    lpSKey->firstShown = 0;
    if (text == 0) {
        lpSKey->textPos = 0;
        lpSKey->text[0] = 0;
        lpSKey->boxCount = -1;
    } else {
        strcpy(lpSKey->text, text);
        lpSKey->textPos = strlen(text);
    }
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(text);
    memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
}
#endif

/* match: an old-style definition; see the note on its declaration in keyboard_functions.h */
/* A palette key was pressed: switches to the palette it names (palette_ng_sub2 makes that switch, or refuses it when
   the input mode bars it), or does the switch it stands for: width (KBD_SWITCH_TO_HALF, _TO_FULL) or big and small
   (KBD_SWITCH_SHIFT, _UNSHIFT). The phrase palette first enters the letters typed.
   File 1 JP/US + File 2 only. */
void kbd_plt1_move(key) KbdKey *key; {
    if (palette_ng_sub2(key->ch.b[1], &lpSKey->mode, &lpSKey->board) != 0) {
        request_bank12_sound_by_event(5);
        return;
    }
    lpSKey->freeKeysFailed = 0;
    sk_set_yn_kigou_f();
    switch (key->ch.b[1]) {
    case SK_PALETTE_FREE:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        kbd_free_set();
        sk_set_etc_data();
        break;
    case KBD_MODE_SYMBOL:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        if (lpSKey->symbolMode != 0) {
            sk_yn_kigou_func();
            sk_key_repeat(0, 0);
        }
        sk_set_etc_data();
        break;
    case SK_PALETTE_PHRASES:
        cmd_kakutei_all();
        /* fallthrough */
    case KBD_MODE_HIRAGANA:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    /* match: the same steps again; with one shared case the compiler builds a smaller switch (8 instructions fewer) */
    case KBD_MODE_KATAKANA:
    case KBD_MODE_ALNUM:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        sk_zen_han_chg();
        break;
    case KBD_SWITCH_SHIFT:
    case KBD_SWITCH_UNSHIFT:
        sk_daisyo_chg();
        break;
    }
    request_bank12_sound_by_event(1);
}

#ifndef VERSION_F2
/* The pad's direction buttons (keys, with key repeat): on the key grid, move the key cursor (off the grid past the
   top or bottom row); while converting, Up and Down step through the candidates and Left and Right make the clause
   shorter or longer (hk_key_l_cursor, hk_key_r_cursor), or with the clause button held (in held) move between the
   clauses; off the grid, Up and Down come back onto it, Left and Right move along the text.
   File 1 JP/US only.
   File 1 only. */
void sk_cursor_mv(s32 keys, s32 held) {
    s8 cur = lpSKey->keyIdx;

    if (lpSKey->offGrid == 0) {
        while (1) {
            if (keys & SK_PAD_LEFT) {
                if (lpSKey->col <= 0) {
                    lpSKey->col = 20;
                } else {
                    lpSKey->col--;
                }
            } else if (keys & SK_PAD_RIGHT) {
                lpSKey->col++;
                if (lpSKey->col > 20) {
                    lpSKey->col = 0;
                }
            }
            if (keys & SK_PAD_UP) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 0) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        return;
                    }
                    *p = *p - 1;
                }
            } else if (keys & SK_PAD_DOWN) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 3) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        return;
                    }
                    *p = *p + 1;
                }
            }
            sk_get_key_code();
            if (cur != lpSKey->keyIdx) {
                return;
            }
        }
    } else if (lpSKey->converting != 0) {
        if (held & SK_PAD_CLAUSES) {
            if (keys & SK_PAD_LEFT) {
                cmd_prev_bun();
            } else if (keys & SK_PAD_RIGHT) {
                cmd_next_bun();
            }
        } else {
            if (keys & SK_PAD_RIGHT) {
                hk_key_r_cursor();
            } else if (keys & SK_PAD_LEFT) {
                hk_key_l_cursor();
            } else if (keys & SK_PAD_UP) {
                cmd_prev_kouho();
            } else if (keys & SK_PAD_DOWN) {
                cmd_next_kouho();
            }
        }
    } else {
        if (keys & SK_PAD_UP) {
            lpSKey->row = 3;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_DOWN) {
            lpSKey->row = 0;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_LEFT) {
            hk_key_l_cursor();
        } else if (keys & SK_PAD_RIGHT) {
            hk_key_r_cursor();
        }
    }
}
#else
/* File 2's direction buttons: the same moves as File 1's; while converting, the candidates and clauses move whether
   or not the cursor is on the grid.
   match: the goto into the converting branch and the breaks out of the grid loop are the original's jumps; written
   as one condition with returns, the compiler lays the code out differently.
   File 2 only. */
void sk_cursor_mv(s32 keys, s32 held) {
    s8 cur = lpSKey->keyIdx;

    if (lpSKey->offGrid == 0) {
        if (lpSKey->converting != 0) {
            goto conv;
        }
        while (1) {
            if (keys & SK_PAD_LEFT) {
                if (lpSKey->col <= 0) {
                    lpSKey->col = 20;
                } else {
                    lpSKey->col--;
                }
            } else if (keys & SK_PAD_RIGHT) {
                lpSKey->col++;
                if (lpSKey->col > 20) {
                    lpSKey->col = 0;
                }
            }
            if (keys & SK_PAD_UP) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 0) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        break;
                    }
                    *p = *p - 1;
                }
            } else if (keys & SK_PAD_DOWN) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 3) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        break;
                    }
                    *p = *p + 1;
                }
            }
            sk_get_key_code();
            if (cur != lpSKey->keyIdx) {
                break;
            }
        }
    } else if (lpSKey->converting != 0) {
    conv:
        if (held & SK_PAD_CLAUSES) {
            if (keys & SK_PAD_LEFT) {
                cmd_prev_bun();
            } else if (keys & SK_PAD_RIGHT) {
                cmd_next_bun();
            }
        } else {
            if (keys & SK_PAD_RIGHT) {
                hk_key_r_cursor();
            } else if (keys & SK_PAD_LEFT) {
                hk_key_l_cursor();
            } else if (keys & SK_PAD_UP) {
                cmd_prev_kouho();
            } else if (keys & SK_PAD_DOWN) {
                cmd_next_kouho();
            }
        }
    } else {
        if (keys & SK_PAD_UP) {
            lpSKey->row = 3;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_DOWN) {
            lpSKey->row = 0;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_LEFT) {
            hk_key_l_cursor();
        } else if (keys & SK_PAD_RIGHT) {
            hk_key_r_cursor();
        }
    }
}
#endif

/* match: the gotos are Capcom's shared tails (typing into the text, joining a mark, settling); written as plain ifs
   the compiler makes a second copy of each. */
#ifdef VERSION_F2
/* Types a character key: a half-width board types one byte into the text; a full-width board types the character
   into the letters typed, or joins a voicing mark to the kana before it. While converting, a voicing-mark key still
   joins its mark to the kana before the cursor, and enters nothing when it does; any other key only enters the
   conversion (cmd_kakutei_all). The full-width space goes into the text when nothing is typed and enters the
   conversion while converting; otherwise it is ignored. In a name, the keys names may not use are refused
   (yn_mask_char_check); File 2 also refuses the percent-sign key in input modes 1, 2 and 5. */
// sk_moji_input: soft keyboard, input text character.
//! @bug sk_moji_input reads `added` without setting it when a voicing mark is joined or a key enters the conversion.
//! The cursor blink then resets or not by whatever the register held. The same in both games.
// File 2 only.
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;
    s8 marked = 0;
    u8 m;
    u8 *a = key;

    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank12_sound_by_event(5);
            return;
        }
    } else {
        m = lpSKey->inputMode;
        switch (m) {
        case 1:
        case 5:
        case 2:
            if (((KbdKey *)key)->glyph == 0xE3) {    /* the percent sign */
                request_bank12_sound_by_event(5);
                return;
            }
        }
    }
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)((KbdKey *)key)->ch.b, 1);
        buf[1] = 0;
        if ((u8)lpSKey->kana[0] != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
        request_bank12_sound_by_event(6);
        goto done;
    }
    strncpy(buf, (char *)((KbdKey *)key)->ch.b, 2);
    buf[2] = 0;
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if (lpSKey->converting == 0) {
            if ((u8)lpSKey->kana[0] == 0) {
                goto text;
            }
            return;
        }
        goto settle;
    }
    m = lpSKey->board;
    if (m > 1U && m != KBD_SET_HALF_KATA) {
        if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
            goto mark;
        }
    } else {
mark:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case KBD_MARK_DAKUTEN:
            if (dakuten_ck(ten_moji) != 0) {
                marked = 1;
            }
            break;
        case KBD_MARK_HANDAKUTEN:
            if (dakuten_ck(maru_moji) != 0) {
                marked = 1;
            }
            break;
        }
    }
    if (marked == 0) {
        if (lpSKey->converting != 0) {
settle:
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, 0x48);    /* File 2's longer limit */
            lpSKey->kanaPos = lpSKey->kanaPos + added;
        }
    }
    request_bank12_sound_by_event(6);
done:
    if (added != 0) {
        lpSKey->blink = 0;
    }
    lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
}
#else
/* Types a character key: a half-width board types one byte into the text; a full-width board types the character
   into the letters typed, or joins a voicing mark to the kana before it. While converting, a voicing-mark key still
   joins its mark to the kana before the cursor, and enters nothing when it does; any other key only enters the
   conversion (cmd_kakutei_all). The full-width space goes into the text when nothing is typed; otherwise it is
   ignored. In a name, the keys names may not use are refused (yn_mask_char_check). */
// sk_moji_input: soft keyboard, input text character.
//! @bug sk_moji_input reads `added` without setting it when a voicing mark is joined or a key enters the conversion.
//! The cursor blink then resets or not by whatever the register held. The same in both games.
// File 1 JP/US only.
// File 1 only.
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;
    s8 marked = 0;
    u8 m;
    u8 *a = key;

    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank12_sound_by_event(5);
            return;
        }
    }
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)((KbdKey *)key)->ch.b, 1);
        buf[1] = 0;
        if ((u8)lpSKey->kana[0] != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
        request_bank1_sound_no_owner(0, 0x40);
        goto done;
    }
    strncpy(buf, (char *)((KbdKey *)key)->ch.b, 2);
    buf[2] = 0;
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if ((u8)lpSKey->kana[0] == 0) {
            goto text;
        }
        return;
    }
    m = lpSKey->board;
    if (m > 1U && m != KBD_SET_HALF_KATA) {
        if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
            goto mark;
        }
    } else {
mark:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case KBD_MARK_DAKUTEN:
            if (dakuten_ck(ten_moji) != 0) {
                marked = 1;
            }
            break;
        case KBD_MARK_HANDAKUTEN:
            if (dakuten_ck(maru_moji) != 0) {
                marked = 1;
            }
            break;
        }
    }
    if (marked == 0) {
        if (lpSKey->converting != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, KBD_LINE_WIDTH);
            lpSKey->kanaPos = lpSKey->kanaPos + added;
        }
    }
    request_bank1_sound_no_owner(0, 0x40);
done:
    if (added != 0) {
        lpSKey->blink = 0;
    }
    lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
}
#endif

#ifdef VERSION_F2
/* Runs the keyboard for one frame: the USB keyboard, then the pad (held: the buttons held; pressed: those newly
   pressed). Returns 1 when the player enters the text (copied to out), -1 when they cancel, 0 while the keyboard stays
   open. A chat line (SK_INPUT_CHAT) copies the text to out on Enter, clears it and stays open, returning 0; a cancel
   still returns -1.
   File 2 only. */
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed) {
    s32 k;
    s32 f;
    KbdKey *c;

    lpSKey->frame += 1;
    lpSKey->blink++;
    if (lpSKey->submitWait != 0) {
        lpSKey->submitWait -= 1;
    }
    if (*(s8 *)&kbd_wait_timer <= 0) {
        *(s8 *)&kbd_wait_timer = 0;
        if (*(s8 *)&kbd_replay_key != 0) {
            memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
            lpSKey->usbNewKey = lpSKey->usbKey = *(s8 *)&kbd_replay_key;
            lpSKey->usbModsDown = lpSKey->usbMods = *(s8 *)&kbd_replay_mods;
            *(s8 *)&kbd_replay_mods = 0;
            *(s8 *)&kbd_replay_key = 0;
        }
    } else {
        *(s8 *)&kbd_wait_timer -= 1;
        set_second_font_clut(0);
        return 0;
    }
    HardKeyboard_move(out);
    k = sk_key_repeat(held, pressed);
    if (k != 0 && lpSKey->skbActive == 0) {
        sk_skb_exec();
        sk_key_repeat(0, 0);
        request_bank12_sound_by_event(1);
        set_second_font_clut(0);
        return 0;
    }
    if (k & SK_PAD_MOVES) {
        sk_cursor_mv(k, held);
        request_bank12_sound_by_event(0);
    }
    if (k & SK_PAD_PRESS) {
        f = lpSKey->converting;
        c = lpSKey->key;
        if (f == 0) {
            if (lpSKey->skbActive == 1 && lpSKey->offGrid == 1) {
                request_bank12_sound_by_event(5);
            } else if (c->ch.code == 0) {
                request_bank12_sound_by_event(5);
            } else {
                u8 t = c->ch.b[0];
                switch (t) {
                case 0:
                    break;
                case KBD_ACT_SWITCH:
                    kbd_plt1_move(c);
                    break;
                case KBD_ACT_COMMAND:
                    switch (c->ch.b[1]) {
                    case KBD_CMD_BACKSPACE:
                        sk_backspace(1);
                        break;
                    case KBD_CMD_CONVERT:
                        if (f != 0) {
                            sk_cmd_input();
                        } else {
                            handle_convert_key(c, f, c);
                        }
                        break;
                    case KBD_CMD_SUBMIT:
                        sk_speaking();
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    break;
                case KBD_ACT_PHRASE:
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case SK_KEY_FREE:
                    Softkey_free_1(lpSKey->text, &lpSKey->textPos, c->ch.b[1]);
                    break;
                default:    /* a character key */
                    /* match: Capcom's shared tail with the converting branch below */
                    goto cmd;
                }
            }
        } else {
        cmd:
            sk_cmd_input(c);
            lpSKey->blink = 0;
        }
    } else {
        if (pressed & SK_PAD_ENTER) {
            sk_speaking();
            request_bank12_sound_by_event(1);
        } else if (k & SK_PAD_BACKSPACE) {
            sk_backspace(0);
        } else if (pressed & SK_PAD_SPACE) {
            softkbd_key_space(1);
            request_bank12_sound_by_event(0);
        } else if (pressed & SK_PAD_ENTER2) {
            sk_speaking();
            request_bank12_sound_by_event(8);
        } else if (lpSKey->converting == 0) {
            if (k & SK_PAD_PALETTE) {
                sk_pltchange(0);
            } else if (k & SK_PAD_SMALL_KANA) {
                sk_daisyo_chg();
            } else if (k & SK_PAD_WIDTH) {
                sk_zen_han_chg();
            }
        }
    }
    if (lpSKey->result != 0) {
        if (lpSKey->result == KBD_RESULT_SUBMIT) {
            strcpy(out, lpSKey->text);
        }
        if (lpSKey->inputMode == SK_INPUT_CHAT) {
            s8 *p;
            lpSKey->blink = 0;
            lpSKey->kanaPos = 0;
            lpSKey->firstShown = 0;
            lpSKey->textPos = 0;
            lpSKey->text[0] = 0;
            p = &lpSKey->result;
            if (*p != KBD_RESULT_CANCEL) {
                *p = 0;
                lpSKey->result = 0;
                sk_conv_init(out);
            }
        } else {
            sceUsbKbClearRbuf(0);
        }
    }
    set_second_font_clut(0);
    return lpSKey->result;
}
#else
/* Runs the keyboard for one frame: the USB keyboard, then the pad (held: the buttons held; pressed: those newly
   pressed). Returns 1 when the player enters the text (copied to out), -1 when they cancel, 0 while the keyboard stays
   open. A chat line (SK_INPUT_CHAT) copies the text to out on Enter, clears it and stays open; it returns 0 after
   Enter and after a cancel alike.
   File 1 JP/US only.
   File 1 only. */
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed) {
    s32 k;
    u8 f;
    KbdKey *c;

    lpSKey->frame++;
    lpSKey->blink++;
    if (kbd_wait_timer <= 0) {
        kbd_wait_timer = 0;
    } else {
        kbd_wait_timer--;
        return 0;
    }
    HardKeyboard_move(out);
    k = sk_key_repeat(held, pressed);
    if (k != 0 && lpSKey->skbActive == 0) {
        sk_skb_exec();
        sk_key_repeat(0, 0);
        request_bank12_sound_by_event(1);
        return 0;
    }
    if (k & SK_PAD_MOVES) {
        sk_cursor_mv(k, held);
        request_bank12_sound_by_event(0);
    }
    if (k & SK_PAD_PRESS) {
        f = lpSKey->converting;
        c = lpSKey->key;
        if (f == 0) {
            if (c->ch.code == 0) {
                request_bank12_sound_by_event(5);
            } else {
                u8 t = c->ch.b[0];
                switch (t) {
                case 0:
                    break;
                case KBD_ACT_SWITCH:
                    kbd_plt1_move(c, f, c);
                    break;
                case KBD_ACT_COMMAND:
                    switch (c->ch.b[1]) {
                    case KBD_CMD_BACKSPACE:
                        sk_backspace(1);
                        break;
                    case KBD_CMD_CONVERT:
                        if (f != 0) {
                            /* match: no argument written; a0 already holds c from the branch's delay slot */
                            sk_cmd_input();
                        } else {
                            handle_convert_key(c, f, c);
                        }
                        break;
                    case KBD_CMD_SUBMIT:
                        sk_speaking();
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    break;
                case KBD_ACT_PHRASE:
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case SK_KEY_FREE:
                    Softkey_free_1(lpSKey->text, &lpSKey->textPos, c->ch.b[1]);
                    break;
                default:    /* a character key */
                    /* match: Capcom's shared tail with the converting branch below */
                    goto cmd;
                }
            }
        } else {
        cmd:
            sk_cmd_input(c);
            lpSKey->blink = 0;
        }
    } else {
        if (pressed & SK_PAD_ENTER) {
            sk_speaking();
            request_bank12_sound_by_event(1);
        } else if (k & SK_PAD_BACKSPACE) {
            sk_backspace(0);
        } else if (pressed & SK_PAD_SPACE) {
            hk_key_space(1);
            request_bank12_sound_by_event(0);
        } else if (pressed & SK_PAD_ENTER2) {
            sk_speaking();
            request_bank1_sound_no_owner(0, 0x40);
        } else if (lpSKey->converting == 0) {
            if (k & SK_PAD_PALETTE) {
                sk_pltchange(0);
            } else if (k & SK_PAD_SMALL_KANA) {
                sk_daisyo_chg();
            } else if (k & SK_PAD_WIDTH) {
                sk_zen_han_chg();
            }
        }
    }
    if (lpSKey->result != 0) {
        if (lpSKey->result == KBD_RESULT_SUBMIT) {
            strcpy(out, lpSKey->text);
        }
        if (lpSKey->inputMode == SK_INPUT_CHAT) {
            lpSKey->result = 0;
            lpSKey->blink = 0;
            lpSKey->kanaPos = 0;
            lpSKey->firstShown = 0;
            lpSKey->textPos = 0;
            lpSKey->text[0] = 0;
            sk_conv_init(out);
        }
    }
    set_second_font_clut(0);
    return lpSKey->result;
}
#endif

void set_active_font_cursor_xy_second_entry(s16, s32);

/* Draws the kanji candidate box while converting: three candidates, the chosen one in colour, and "n/total".
   File 1 JP/US + File 2 only.
   Both games. */
void kbd_Disp_KouhoGun(f32 x, f32 y) {
    SkQuad rc;
    char buf[128];
    f32 sc;
    s16 i;
    f32 left;
    s32 v;
    f32 ten;
    s16 tx;

    if (lpSKey->converting != 0) {
        sc = lpSKey->keyScale;
        if (sc != 1.0f) {
            ten = 10.0f;
            v = (s16)(ten * (f32)lpSKey->candCol - 28.0f);
        } else {
            ten = 10.0f;
            v = (s16)(ten * (f32)lpSKey->candCol - 7.0f);
        }
        rc.x0 = x + (f32)v * sc;
        rc.x1 = rc.x0 + 0xA2;
        rc.y0 = 20.0f + y;
        rc.y1 = rc.y0 + 0x56;
        rc.color = lpSKey->kindConf->boxColor;
        Browser_EmitSolidRect(&rc, -0x19);
        rc.x0 = (f32)rc.x0 + 5.0f * lpSKey->keyScale;
        rc.x1 = (f32)rc.x1 - 5.0f * lpSKey->keyScale;
        rc.y0 += 5;
        rc.y1 -= 5;
        rc.color = 0xFF303030;
        Browser_EmitSolidRect(&rc, -0x19);
        set_font_glyph_sizes(0x12, 0x12);
        left = x + ten * (f32)lpSKey->candCol;
        set_second_font_clut(0);
        ui_draw_set_color(0);
        tx = (int)(ten + left);
        for (i = 0; i < 3; i++) {
            if (i != lpSKey->candIdx % 3) {
                set_second_font_clut(0);
                ui_draw_set_color(0);
            } else {
                set_second_font_clut(1);
                ui_draw_set_color(3);
            }
            set_active_font_cursor_xy_second_entry(tx, (s16)(26.0f + (20.0f * (f32)i + y)));
            set_active_font_draw_order_second_entry(-0x18);
            draw_formatted_default_font_text(fmt_text, (char *)kouhogun + i * CAND_LINE_SIZE);
        }
        set_second_font_clut(0);
        ui_draw_set_color(0);
        sprintf(buf, fmt_page, lpSKey->candIdx + 1, lpSKey->candCount);
        set_active_font_cursor_xy_second_entry((int)(20.0f + left), (int)(80.0f + (3.0f + y)));
        set_active_font_draw_order_second_entry(-0x18);
        draw_formatted_default_font_text(buf);
    }
}
