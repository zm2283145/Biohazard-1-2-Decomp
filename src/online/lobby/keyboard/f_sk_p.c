// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > lobby > keyboard > f_sk_p.c */
/* The on-screen keyboard's free-key and fixed-phrase boards: when the keyboard opens, they get the keys and texts of
   the kind of entry (its set-up entry, SoftKeyboardSetup). Keys 4 and 5 of every board's key table open them.
   Names: Capcom's, from Monster Hunter's symbol list. The code was first written from Monster Hunter's decomp
   (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/sk/f_sk.c. */
#define lpSKey D_0023C050
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"

/* match: these tables are declared as Capcom's code reads them, as words: a layout (KbdLayout) is five words, of which
   1 is its cursors, 2 its grid and 3 its extra; a free-key or phrase set is three words: the cursors, the grid, and
   the key (a KbdKey) that opens its palette on every other board. Declared with structs, the loads come in another
   order. */
extern u8 board_tbl[][sizeof(KbdLayout)];
extern s32 free_rw_tbl[][3];
extern s32 reibun_rw_tbl[][3];
#define LAYOUT_CURSORS 1
#define LAYOUT_GRID 2
#define LAYOUT_EXTRA 3
#define SET_CURSORS 0
#define SET_GRID 1
#define SET_KEY 2

/* A KbdKey seen as two halves, the way Capcom's code copies keys. */
typedef struct KeyHalves { s16 a; s16 b; } KeyHalves;
#define KEY(board, n) (*(KeyHalves *)((board) + (n) * sizeof(KbdKey)))
#define FREE_KEY 4      /* the key of every board that opens the free-key palette */
#define PHRASE_KEY 5    /* and the one that opens the fixed phrases */
extern u8 moji_tbl_abn[], moji_tbl_abn_h[], moji_tbl_abn_s[], moji_tbl_abn_sh[], moji_tbl_free[];
extern u8 moji_tbl_hira[], moji_tbl_hira_s[], moji_tbl_illust[], moji_tbl_kata[], moji_tbl_kata_h[];
extern u8 moji_tbl_kata_s[], moji_tbl_kata_sh[], moji_tbl_mark[];

/* Gives the free-key and fixed-phrase boards of a group (board_tbl[n + 4] and [n + 5]) the cursor positions, grid and
   texts of the kind of entry the keyboard is open for. */
void setup_rw_sub(int n) {
    s32 *a = (s32 *)board_tbl[n + 4];

    a[LAYOUT_CURSORS] = free_rw_tbl[SK_SETUP->freeSet][SET_CURSORS];
    a[LAYOUT_GRID] = free_rw_tbl[SK_SETUP->freeSet][SET_GRID];
    a[LAYOUT_EXTRA] = (s32)SK_SETUP->freeTexts;
    /* match: board_tbl[n + 5] is spelled out for each store instead of kept in a pointer */
    ((s32 *)board_tbl[n + 5])[LAYOUT_CURSORS] = reibun_rw_tbl[SK_SETUP->phraseSet][SET_CURSORS];
    ((s32 *)board_tbl[n + 5])[LAYOUT_GRID] = reibun_rw_tbl[SK_SETUP->phraseSet][SET_GRID];
    ((s32 *)board_tbl[n + 5])[LAYOUT_EXTRA] = (s32)SK_SETUP->phraseTexts;
}

/* Gives the palette keys of every board (key 4 opens the free keys, key 5 the fixed phrases) the label and action of
   the kind of entry's sets. */
void setup_rw_moji(void) {
    /* match: a char pointer to the keyboard keeps the original's registers */
    char *k = (char *)lpSKey;
    KeyHalves *f = (KeyHalves *)((u8 *)&free_rw_tbl[0][SET_KEY]
                                 + ((SoftKeyboardSetup *)((SoftKeyboard *)k)->kindConf)->freeSet
                                       * sizeof(free_rw_tbl[0]));
    KeyHalves *r;

    KEY(moji_tbl_hira, FREE_KEY) = KEY(moji_tbl_hira_s, FREE_KEY) = KEY(moji_tbl_kata, FREE_KEY)
        = KEY(moji_tbl_kata_s, FREE_KEY) = KEY(moji_tbl_kata_h, FREE_KEY) = KEY(moji_tbl_kata_sh, FREE_KEY)
        = KEY(moji_tbl_abn, FREE_KEY) = KEY(moji_tbl_abn_s, FREE_KEY) = KEY(moji_tbl_abn_h, FREE_KEY)
        = KEY(moji_tbl_abn_sh, FREE_KEY) = KEY(moji_tbl_mark, FREE_KEY) = KEY(moji_tbl_illust, FREE_KEY) = *f;
    r = (KeyHalves *)((u8 *)&reibun_rw_tbl[0][SET_KEY]
                      + ((SoftKeyboardSetup *)((SoftKeyboard *)k)->kindConf)->phraseSet * sizeof(reibun_rw_tbl[0]));
    KEY(moji_tbl_hira, PHRASE_KEY) = KEY(moji_tbl_hira_s, PHRASE_KEY) = KEY(moji_tbl_kata, PHRASE_KEY)
        = KEY(moji_tbl_kata_h, PHRASE_KEY) = KEY(moji_tbl_kata_s, PHRASE_KEY) = KEY(moji_tbl_kata_sh, PHRASE_KEY)
        = KEY(moji_tbl_abn, PHRASE_KEY) = KEY(moji_tbl_abn_s, PHRASE_KEY) = KEY(moji_tbl_abn_h, PHRASE_KEY)
        = KEY(moji_tbl_abn_sh, PHRASE_KEY) = KEY(moji_tbl_mark, PHRASE_KEY) = KEY(moji_tbl_free, PHRASE_KEY) = *r;
}
