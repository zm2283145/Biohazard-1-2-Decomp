/* BOTH GAMES | include > other_keys_and_romaji_decls.h */
#ifndef OTHER_KEYS_AND_ROMAJI_DECLS_H
#define OTHER_KEYS_AND_ROMAJI_DECLS_H

#include "common.h"

void request_bank1_sound_no_owner(f32*, s32);
int strncmp(const char *, const char *, int);
char *strchr(const char *, int);
char *strcpy(char *, const char *);
/* hk_kbd_input_sub's tables (Capcom's names, from Monster Hunter's symbol list; defined in the lobby's table files) */
extern u8 plt_index_tbl[];  /* the palette each board types in, by SoftKeyboard.board */
extern char *kbd_zen_dat[]; /* the full-width characters, by palette + 5 * Shift, then by USB code */
extern u8 *kbd_han_moji[];  /* the one-byte characters, by palette + 3 * Shift, then by USB code */
extern char *num_tbl;
#ifdef VERSION_F2
extern char f2_D_005F8C60[]; /* the full-width percent sign */
extern char f2_D_005F8C68[]; /* the full-width space */
#else
extern char D_005FA0F0[]; /* the full-width space */
#endif
/* A romaji spelling and the kana it stands for in each of the three modes. */
typedef struct {
    char *spell;
    char *kana[3];
} RomaEntry;

extern RomaEntry roma_tbl[];
#ifdef VERSION_F2
void softkbd_key_space(s32); /* File 2's hk_key_space */
void softkbd_switch_width(void); /* File 2's hk_key_han_zen */
void softkbd_key_home(void); /* File 2's hk_key_home */
#endif

/* kbd_disp_input's two strings: "%s" and the cursor */
#ifdef VERSION_F2
extern char f2_D_005F8C70[];
extern char f2_D_005F8C78[];
#else
extern char D_005FA0F8[];
extern char D_005FA100[];
#endif

#endif
