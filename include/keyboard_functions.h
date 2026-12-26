#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > keyboard_functions.h */
/* NETWK.BIN: the functions of the lobby's keyboard (keyboard/ and japanese_typing/kanji_candidates.c), with the
   constants they use. The keyboard's state is SoftKeyboard (keyboard.h). The names are Capcom's, from Monster
   Hunter's symbol list, where the same functions come in the same order. */
#ifndef KEYBOARD_FUNCTIONS_H
#define KEYBOARD_FUNCTIONS_H
#include "keyboard.h"

/* A kind of text entry, softkey_setup[type] (SoftKeyboard_set's type): SoftKeyboard.kindConf points at one. */
typedef struct SoftKeyboardSetup {
    u32 boxColor;               /* 0x00: the keyboard's frame and the candidate box (kbd_Disp_KouhoGun) */
    u32 keyColor;               /* 0x04: the key boxes (DispSoftkeyboard) */
    u32 lineColor;              /* 0x08: the text line's box (DispSoftkeyboard) */
    u32 glyphColor;             /* 0x0C: a key's glyph */
    u32 barredGlyphColor;       /* 0x10: a barred key's glyph */
    u32 cursorColor;            /* 0x14: the key cursor, the palette's key mark, the text line while typing on it */
    u32 barredCursorColor;      /* 0x18: the key cursor on a barred key */
    u8 unk1C;
    u8 board;                   /* 0x1D: the board it opens on (SoftKeyboard_set) */
    u8 unk1E[2];
    s32 freeSet;                /* 0x20: its free-key boards (free_rw_tbl); 0: it has no free-key palette */
    u8 *freeTexts;              /* 0x24: their texts, the layouts' extra (setup_rw_sub) */
    s32 phraseSet;              /* 0x28: its fixed-phrase boards (reibun_rw_tbl); 0: it has no phrase palette */
    u8 *phraseTexts;            /* 0x2C: their texts */
} SoftKeyboardSetup;

typedef char SoftKeyboardSetup_size_check[(sizeof(SoftKeyboardSetup) == 0x30) ? 1 : -1];

/* A box the keyboard draws: its corners and colour. */
typedef struct SkQuad {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} SkQuad;
void Browser_EmitSolidRect(SkQuad *q, s32 z);

/* A key box's size by its kind (KbdKeyPos.kind): key_size_tbl (key_size_tbl, Monster Hunter's name). */
typedef struct SkKeySize {
    f32 width;
    s16 height;
    s16 pad;
} SkKeySize;
extern SkKeySize key_size_tbl[];

/* The palettes (SoftKeyboard.mode, capcom/kbd.h's KBD_MODE_*) that have no boards of characters of their own. */
#define SK_PALETTE_FREE KBD_MODE_PHRASE1    /* the free keys: texts the entry kind brings (setup_rw_sub) */
#define SK_PALETTE_PHRASES KBD_MODE_PHRASE2 /* the fixed phrases (kbd_reibun_input_sub) */

/* The input modes (sk_init_mode's mode) whose use the code shows. */
#define SK_INPUT_DIGITS 4       /* the digit board; digits only (KBD_ACCEPT_DIGITS) */
#define SK_INPUT_CAPITALS 6     /* the ASCII capitals; digits and capitals (KBD_ACCEPT_DIGITS_UPPER) */
#define SK_INPUT_DIAL 7         /* the digit board; digits, '-', '*' and '#' (KBD_ACCEPT_DIAL) */
#define SK_INPUT_NAME_FIRST 8   /* 8 to 10: names; each character is checked (yn_mask_char_check) */
#define SK_INPUT_NAME_LAST 10
#define SK_INPUT_CHAT 11        /* stays open after Enter, the text cleared for the next line (SoftKeyboard_move) */
#define SK_INPUT_KEEP_OPEN1 12  /* 12 and 13: Backspace on an empty text does not func_001149C8 the keyboard (sk_backspace) */
#define SK_INPUT_KEEP_OPEN2 13

/* The layouts after capcom/kbd.h's KBD_LAYOUT_* (sk_board_ptr_replace). */
#define SK_LAYOUT_NAME_ASCII_UPPER 20   /* names: the ASCII capitals */
#define SK_LAYOUT_NAME_ASCII_LOWER 21   /* names: the ASCII small letters */
#define SK_LAYOUT_NAME_SYMBOLS 22       /* names: the symbols */
#define SK_LAYOUT_CAPITALS 23           /* input mode 6, SK_INPUT_CAPITALS */

/* What an on-screen key does (KbdKey.ch.b[0]) is capcom/kbd.h's KBD_ACT_*, but Outbreak gives kind 4 to the free
   keys, where Monster Hunter 2 has its gestures (KBD_ACT_GESTURE). */
#define SK_KEY_FREE 4           /* a free key: Softkey_free_1, an empty stub in Outbreak, so it types nothing */

/* freeKeysFailed's bits: Monster Hunter sets them when the free keys cannot be made. Outbreak's Softkey_free_0 is an
   empty stub that returns 0, so they are never set. */
#define SK_FREE_KEYS_FAILED 0xF

/* The pad bits SoftKeyboard_move and sk_cursor_mv take, named for what the keyboard does with them. Most are tested
   on the new presses with key repeat (sk_key_repeat); SK_PAD_SPACE, SK_PAD_ENTER2 and SK_PAD_ENTER on the new
   presses alone; SK_PAD_CLAUSES on the buttons held. */
#define SK_PAD_UP 0x10001
#define SK_PAD_DOWN 0x20002
#define SK_PAD_LEFT 0x40004
#define SK_PAD_RIGHT 0x80008
#define SK_PAD_MOVES 0xF000F
#define SK_PAD_BACKSPACE 0x10
#define SK_PAD_PRESS 0x20       /* presses the key under the cursor */
#define SK_PAD_SMALL_KANA 0x40  /* sk_daisyo_chg */
#define SK_PAD_WIDTH 0x80       /* sk_zen_han_chg */
#define SK_PAD_PALETTE 0x400    /* the next palette */
#define SK_PAD_CLAUSES 0x800    /* held: while converting, left and right move between clauses */
#define SK_PAD_SPACE 0x100      /* hk_key_space */
#define SK_PAD_ENTER2 0x200     /* sk_speaking, with the typing sound */
#define SK_PAD_ENTER 0x8000     /* sk_speaking */

/* usb_keys.c: reading the USB keyboard and what its keys do */
void kbdExecServer(void);
void hk_get_key_state(u8 *state);
void HardKeyboard_move(char *unused);
s32 hk_alt_key_ck(void);
s32 hk_shift_key_ck(void);
s32 hk_ctrl_key_ck(void);
u8 hk_kanainp_ck(void);
void hk_kanainp_chg(void);
void hk_kanainp_clr(void);
void hk_key_esc(void);
void hk_key_space(s32 fromPad);
void hk_key_backspace(void);
void hk_key_dakuten(void);
void hk_key_handakuten(void);
void hk_key_f1(void);
void hk_key_f2(void);
void hk_key_f3(void);
void hk_key_f4(void);
void hk_key_home(void);
void hk_key_delete(void);

/* other_keys_and_romaji.c and f_hk.c: the other keys, romaji to kana */
void hk_kbd_input(char *unused);
void hk_key_eisuu(void);
void hk_key_f6(void);
void hk_key_f7(void);
void delete_all(char *text, s32 pos);
void hk_key_end(void);
void hk_cursor_mv(s16 dir);
s32 hk_cursor_check(void);
void hk_key_r_cursor(void);
void hk_key_l_cursor(void);
void hk_key_u_cursor(void);
void hk_key_d_cursor(void);
void hk_key_kata_hira(void);
void hk_key_henkan(void);
void hk_key_muhenkan(void);
void cmd_delete(void);
void hk_key_han_zen(void);
s32 backspace_all(char *text, s32 pos);
s32 roma_ck_sub(s32 mode, char *src);
s32 hk_roma_ck(s32 mode);
s32 hk_yn_hardkeyboard_check(void *ch);
void cmd_kakutei_all(void);
s32 kbd_insert(char *dst, char *src, s32 pos, s32 max);
s32 sk_yn_check(void);
void sk_set_yn_kigou_f(void);
void sk_yn_kigou_func(void);

/* f_sk.c, palettes_and_boards.c, f_sk_d.c, f_sk_p.c and kbd.c: the on-screen keyboard */
void SoftKeyboard_set(s32 type, u8 mode, u16 maxLen, char *text);
void sk_init_mode(u8 mode);
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed);
void sk_cursor_mv(s32 keys, s32 held);
void sk_zen_han_chg(void);
void sk_backspace(s32 unused);
void sk_speaking(void);
void sk_pltchange(s32 back);
void setup_rw_sub(s32 board);
void setup_rw_moji(void);
s32 dakuten_ck(char *pairs);
void Han2zen(char *src, char *dst);
void disp_keybase(s16 y, s32 color, f32 x);
void disp_keybase2(s16 y, s32 color, f32 x);
s32 dakuten_ck_sub(u8 *key);
s32 dakuten_ck_ten(void);
s32 dakuten_ck_han(void);
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_exit(void);
void SoftKeyboard_pos_set(f32 x, s16 y);
void sk_skb_exec(void);
void sk_kbd_act_exec(void);
s32 palette_ng_sub();             /* K&R: (u8 palette, u8 *mode, u8 *board) */
void sk_disp_palette_set(void);
s8 sk_daisyo_check(u8 board);
void sk_daisyo_chg(void);
void sk_palette_cursor_set(void);
void sk_board_ptr_replace(void);
void kbd_free_set(void);
void kbdExecServer_flag_clear(void);
s32 yn_mask_char_check(u8 *key);
s8 sk_get_key_code(void);
s32 sk_letlenB(u8 *text, s32 pos);
s32 sk_letlenU(char *text, s32 pos);
void cmd_dakuten(void);
void cmd_handakuten(void);
void kbd_Disp_KouhoGun(f32 x, f32 y);

/* The candidate lists (japanese_typing). The window shows one page of CANDS_PER_PAGE candidate lines (kouhogun, one
   CAND_LINE_SIZE-byte text each). kouho_work holds the candidates of the page as entries of CAND_ENTRY_SIZE bytes: the
   engine's value for the candidate, then its text. */
#define CANDS_PER_PAGE 3
#define CAND_LINE_SIZE 0x100
#define CAND_LINES_SIZE (CANDS_PER_PAGE * CAND_LINE_SIZE)
#define CAND_ENTRY_SIZE (CAND_LINE_SIZE + 1)
#define CAND_WORK_SIZE (256 * CAND_ENTRY_SIZE)
#define CAND_SHOWN_BYTES 10         /* a candidate longer than this is cut and ends in "..." in its line */
#define CAND_STEP_LIMIT 256         /* the most candidates stepped through when counting or aligning them */
#define SYMBOLS_NAME_FIRST_INPUT 35 /* the symbols to pick from when the input mode is SK_INPUT_NAME_FIRST */
#define SYMBOLS_OTHER_INPUT 31      /* and in every other input mode */
extern s8 kouho_work[];
extern u8 kouhogun[];
void request_bank12_sound_by_event(s32 event);

/* japanese_typing/kanji_candidates.c: the kanji candidates */
void kouhogun_table_set(s32 line);
void yn_kouho_work_set(s32 line, s32 first);
void yn_kigou_inbuf_set(void);
void load_page_of_choices(s32 start, s32 backwards);
void load_first_page_of_choices(void);
void cmd_prev_kouho(void);
void cmd_next_kouho(void);
void cmd_prev_bun(void);
void cmd_next_bun(void);
s32 sk_zenkaku_ck(void);

/* japanese_typing/kana_conversion.c: starting and stepping a conversion */
void sk_conv_init(char *unused);
void kata_kouho_set(void);
s32 get_kouho_suu(void);
void cmd_henkan(void);
void cmd_muhenkan(void);
void kbd_yn_kigou_kakutei(void);
/* ん (the kana N) in each kana form (KBD_KANA_*): hk_roma_ck and cmd_henkan read it */
extern char *nn_tbl[];
/* match: these have no parameter list. Capcom's callers pass them values that they never read (hk_kbd_input passes
   the key and D_0023C050, the on-screen keyboard's step three values, hk_key_space none), and the calls only match when
   those values are loaded. */
void handle_convert_key();
void kbd_plt1_move();
void kbd_reibun_input_sub();
void sk_skb_kill();
void sk_set_etc_data();
void sk_kbd_act_kill();
void sk_cmd_input();    /* menus/online_front_end_small.c: presses an on-screen key */
s32 Softkey_free_0();    /* menus/online_front_end_small.c */
s32 Softkey_free_1();    /* menus/online_front_end_small.c; File 2's own copy is in soft_keyboard_steps_f2.c */

/* menus/online_front_end_small.c: the pad's key repeat */
u32 sk_key_repeat(u32 held, u32 trig);

#endif

#else
/* BOTH GAMES | include > keyboard_functions.h */
/* NETWK.BIN: the functions of the lobby's keyboard (keyboard/ and japanese_typing/kanji_candidates.c), with the
   constants they use. The keyboard's state is SoftKeyboard (keyboard.h). The names are Capcom's, from Monster
   Hunter's symbol list, where the same functions come in the same order. */
#ifndef KEYBOARD_FUNCTIONS_H
#define KEYBOARD_FUNCTIONS_H
#include "keyboard.h"

/* A kind of text entry, softkey_setup[type] (SoftKeyboard_set's type): SoftKeyboard.kindConf points at one. */
typedef struct SoftKeyboardSetup {
    u32 boxColor;               /* 0x00: the keyboard's frame and the candidate box (kbd_Disp_KouhoGun) */
    u32 keyColor;               /* 0x04: the key boxes (DispSoftkeyboard) */
    u32 lineColor;              /* 0x08: the text line's box (DispSoftkeyboard) */
    u32 glyphColor;             /* 0x0C: a key's glyph */
    u32 barredGlyphColor;       /* 0x10: a barred key's glyph */
    u32 cursorColor;            /* 0x14: the key cursor, the palette's key mark, the text line while typing on it */
    u32 barredCursorColor;      /* 0x18: the key cursor on a barred key */
    u8 unk1C;
    u8 board;                   /* 0x1D: the board it opens on (SoftKeyboard_set) */
    u8 unk1E[2];
    s32 freeSet;                /* 0x20: its free-key boards (free_rw_tbl); 0: it has no free-key palette */
    u8 *freeTexts;              /* 0x24: their texts, the layouts' extra (setup_rw_sub) */
    s32 phraseSet;              /* 0x28: its fixed-phrase boards (reibun_rw_tbl); 0: it has no phrase palette */
    u8 *phraseTexts;            /* 0x2C: their texts */
} SoftKeyboardSetup;

typedef char SoftKeyboardSetup_size_check[(sizeof(SoftKeyboardSetup) == 0x30) ? 1 : -1];

/* A box the keyboard draws: its corners and colour. */
typedef struct SkQuad {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} SkQuad;
void Browser_EmitSolidRect(SkQuad *q, s32 z);

/* A key box's size by its kind (KbdKeyPos.kind): key_size_tbl (key_size_tbl, Monster Hunter's name). */
typedef struct SkKeySize {
    f32 width;
    s16 height;
    s16 pad;
} SkKeySize;
extern SkKeySize key_size_tbl[];

/* The palettes (SoftKeyboard.mode, capcom/kbd.h's KBD_MODE_*) that have no boards of characters of their own. */
#define SK_PALETTE_FREE KBD_MODE_PHRASE1    /* the free keys: texts the entry kind brings (setup_rw_sub) */
#define SK_PALETTE_PHRASES KBD_MODE_PHRASE2 /* the fixed phrases (kbd_reibun_input_sub) */

/* The input modes (sk_init_mode's mode) whose meaning the code shows. */
#define SK_INPUT_DIGITS 4       /* the digit board; digits only (KBD_ACCEPT_DIGITS) */
#define SK_INPUT_CAPITALS 6     /* the ASCII capitals; digits and capitals (KBD_ACCEPT_DIGITS_UPPER) */
#define SK_INPUT_DIAL 7         /* the digit board; digits, '-', '*' and '#' (KBD_ACCEPT_DIAL) */
#define SK_INPUT_NAME_FIRST 8   /* 8 to 10: names; each character is checked (yn_mask_char_check) */
#define SK_INPUT_NAME_LAST 10
#define SK_INPUT_CHAT 11        /* stays open after Enter, the text cleared for the next line (SoftKeyboard_move) */
#define SK_INPUT_KEEP_OPEN1 12  /* 12 and 13: Backspace on an empty text does not close the keyboard (sk_backspace) */
#define SK_INPUT_KEEP_OPEN2 13

/* The layouts after capcom/kbd.h's KBD_LAYOUT_* (sk_board_ptr_replace). */
#define SK_LAYOUT_NAME_ASCII_UPPER 20   /* names: the ASCII capitals */
#define SK_LAYOUT_NAME_ASCII_LOWER 21   /* names: the ASCII small letters */
#define SK_LAYOUT_NAME_SYMBOLS 22       /* names: the symbols */
#define SK_LAYOUT_CAPITALS 23           /* input mode 6, SK_INPUT_CAPITALS */

/* What an on-screen key does (KbdKey.ch.b[0]) is capcom/kbd.h's KBD_ACT_*, but Outbreak gives kind 4 to the free
   keys, where Monster Hunter 2 has its gestures (KBD_ACT_GESTURE). */
#define SK_KEY_FREE 4           /* a free key: Softkey_free_1, an empty stub in Outbreak, so it types nothing */

/* freeKeysFailed's bits: Monster Hunter sets them when the free keys cannot be made. Outbreak's Softkey_free_0 is an
   empty stub that returns 0, so they are never set. */
#define SK_FREE_KEYS_FAILED 0xF

/* The pad bits SoftKeyboard_move and sk_cursor_mv take, named for what the keyboard does with them. Most are tested
   on the new presses with key repeat (sk_key_repeat); SK_PAD_SPACE, SK_PAD_ENTER2 and SK_PAD_ENTER on the new
   presses alone; SK_PAD_CLAUSES on the buttons held. */
#define SK_PAD_UP 0x10001
#define SK_PAD_DOWN 0x20002
#define SK_PAD_LEFT 0x40004
#define SK_PAD_RIGHT 0x80008
#define SK_PAD_MOVES 0xF000F
#define SK_PAD_BACKSPACE 0x10
#define SK_PAD_PRESS 0x20       /* presses the key under the cursor */
#define SK_PAD_SMALL_KANA 0x40  /* sk_daisyo_chg */
#define SK_PAD_WIDTH 0x80       /* sk_zen_han_chg */
#define SK_PAD_PALETTE 0x400    /* the next palette */
#define SK_PAD_CLAUSES 0x800    /* held: while converting, left and right move between clauses */
#define SK_PAD_SPACE 0x100      /* hk_key_space */
#define SK_PAD_ENTER2 0x200     /* sk_speaking, with the typing sound */
#define SK_PAD_ENTER 0x8000     /* sk_speaking */

/* usb_keys.c: reading the USB keyboard and what its keys do */
void kbdExecServer(void);
void hk_get_key_state(u8 *state);
void HardKeyboard_move(char *unused);
s32 hk_alt_key_ck(void);
s32 hk_shift_key_ck(void);
s32 hk_ctrl_key_ck(void);
u8 hk_kanainp_ck(void);
void hk_kanainp_chg(void);
void hk_kanainp_clr(void);
void hk_key_esc(void);
void hk_key_space(s32 fromPad);
void hk_key_backspace(void);
void hk_key_dakuten(void);
void hk_key_handakuten(void);
void hk_key_f1(void);
void hk_key_f2(void);
void hk_key_f3(void);
void hk_key_f4(void);
void hk_key_home(void);
void hk_key_delete(void);

/* other_keys_and_romaji.c and f_hk.c: the other keys, romaji to kana */
void hk_kbd_input(char *unused);
void hk_key_eisuu(void);
void hk_key_f6(void);
void hk_key_f7(void);
void delete_all(char *text, s32 pos);
void hk_key_end(void);
void hk_cursor_mv(s16 dir);
s32 hk_cursor_check(void);
void hk_key_r_cursor(void);
void hk_key_l_cursor(void);
void hk_key_u_cursor(void);
void hk_key_d_cursor(void);
void hk_key_kata_hira(void);
void hk_key_henkan(void);
void hk_key_muhenkan(void);
void cmd_delete(void);
void hk_key_han_zen(void);
s32 backspace_all(char *text, s32 pos);
s32 roma_ck_sub(s32 mode, char *src);
s32 hk_roma_ck(s32 mode);
s32 hk_yn_hardkeyboard_check(void *ch);
void cmd_kakutei_all(void);
s32 kbd_insert(char *dst, char *src, s32 pos, s32 max);
s32 sk_yn_check(void);
void sk_set_yn_kigou_f(void);
void sk_yn_kigou_func(void);

/* f_sk.c, palettes_and_boards.c, f_sk_d.c, f_sk_p.c and kbd.c: the on-screen keyboard */
void SoftKeyboard_set(s32 type, u8 mode, u16 maxLen, char *text);
void sk_init_mode(u8 mode);
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed);
void sk_cursor_mv(s32 keys, s32 held);
void sk_zen_han_chg(void);
void sk_backspace(s32 unused);
void sk_speaking(void);
void sk_pltchange(s32 back);
void setup_rw_sub(s32 board);
void setup_rw_moji(void);
s32 dakuten_ck(char *pairs);
void Han2zen(char *src, char *dst);
void disp_keybase(s16 y, s32 color, f32 x);
void disp_keybase2(s16 y, s32 color, f32 x);
s32 dakuten_ck_sub(u8 *key);
s32 dakuten_ck_ten(void);
s32 dakuten_ck_han(void);
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_exit(void);
void SoftKeyboard_pos_set(f32 x, s16 y);
void sk_skb_exec(void);
void sk_kbd_act_exec(void);
s32 palette_ng_sub();             /* K&R: (u8 palette, u8 *mode, u8 *board) */
void sk_disp_palette_set(void);
s8 sk_daisyo_check(u8 board);
void sk_daisyo_chg(void);
void sk_palette_cursor_set(void);
void sk_board_ptr_replace(void);
void kbd_free_set(void);
void kbdExecServer_flag_clear(void);
s32 yn_mask_char_check(u8 *key);
s8 sk_get_key_code(void);
s32 sk_letlenB(u8 *text, s32 pos);
s32 sk_letlenU(char *text, s32 pos);
void cmd_dakuten(void);
void cmd_handakuten(void);
void kbd_Disp_KouhoGun(f32 x, f32 y);

/* The candidate lists (japanese_typing). The window shows one page of CANDS_PER_PAGE candidate lines (kouhogun, one
   CAND_LINE_SIZE-byte text each). kouho_work holds the candidates of the page as entries of CAND_ENTRY_SIZE bytes: the
   engine's value for the candidate, then its text. */
#define CANDS_PER_PAGE 3
#define CAND_LINE_SIZE 0x100
#define CAND_LINES_SIZE (CANDS_PER_PAGE * CAND_LINE_SIZE)
#define CAND_ENTRY_SIZE (CAND_LINE_SIZE + 1)
#define CAND_WORK_SIZE (256 * CAND_ENTRY_SIZE)
#define CAND_SHOWN_BYTES 10         /* a candidate longer than this is cut and ends in "..." in its line */
#define CAND_STEP_LIMIT 256         /* the most candidates stepped through when counting or aligning them */
#define SYMBOLS_NAME_FIRST_INPUT 35 /* the symbols to pick from when the input mode is SK_INPUT_NAME_FIRST */
#define SYMBOLS_OTHER_INPUT 31      /* and in every other input mode */
extern s8 kouho_work[];
extern u8 kouhogun[];
void request_bank12_sound_by_event(s32 event);

/* japanese_typing/kanji_candidates.c: the kanji candidates */
void kouhogun_table_set(s32 line);
void yn_kouho_work_set(s32 line, s32 first);
void yn_kigou_inbuf_set(void);
void load_page_of_choices(s32 start, s32 backwards);
void load_first_page_of_choices(void);
void cmd_prev_kouho(void);
void cmd_next_kouho(void);
void cmd_prev_bun(void);
void cmd_next_bun(void);
s32 sk_zenkaku_ck(void);

/* japanese_typing/kana_conversion.c: starting and stepping a conversion */
void sk_conv_init(char *unused);
void kata_kouho_set(void);
s32 get_kouho_suu(void);
void cmd_henkan(void);
void cmd_muhenkan(void);
void kbd_yn_kigou_kakutei(void);
/* ん (the kana N) in each kana form (KBD_KANA_*): hk_roma_ck and cmd_henkan read it */
extern char *nn_tbl[];
/* match: these have no parameter list. Capcom's callers pass them values that they never read (hk_kbd_input passes
   the key and lpSKey, the on-screen keyboard's step three values, hk_key_space none), and the calls only match when
   those values are loaded. */
void handle_convert_key();
void kbd_plt1_move();
void kbd_reibun_input_sub();
void sk_skb_kill();
void sk_set_etc_data();
void sk_kbd_act_kill();
void sk_cmd_input();    /* menus/online_front_end_small.c: presses an on-screen key */
s32 Softkey_free_0();    /* menus/online_front_end_small.c */
s32 Softkey_free_1();    /* menus/online_front_end_small.c; File 2's own copy is in soft_keyboard_steps_f2.c */

/* menus/online_front_end_small.c: the pad's key repeat */
u32 sk_key_repeat(u32 held, u32 trig);

#endif

#endif
