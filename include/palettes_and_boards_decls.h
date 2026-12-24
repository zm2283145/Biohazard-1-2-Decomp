/* BOTH GAMES | include > palettes_and_boards_decls.h */
#ifndef PALETTES_AND_BOARDS_DECLS_H
#define PALETTES_AND_BOARDS_DECLS_H

#include "common.h"
#include "keyboard.h"

extern s8 han_zen_tbl_671[];
extern s8 daisyo_tbl_1423[];
void sk_reibun_input(void);
extern SoftKeyboard softkeyboard; /* the keyboard itself, where lpSKey points (Monster Hunter's name) */
extern u8 palette_set_tbl[];
extern KbdLayout board_tbl[];
#ifdef VERSION_F2
s32 softkbd_char_refused(); /* File 2's yn_mask_char_check */
#endif

#endif
