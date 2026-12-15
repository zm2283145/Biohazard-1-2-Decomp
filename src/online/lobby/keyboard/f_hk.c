/* BOTH GAMES | online > lobby > keyboard > f_hk.c */
/* Editing the text the keyboard holds: the letters typed (SoftKeyboard.kana) wait until Enter or a convert, then
   cmd_kakutei_all makes them full width and puts them into the text at the cursor; cmd_delete is the Delete key;
   kbd_insert puts one string into another within a length; hk_yn_hardkeyboard_check says whether a character typed
   on the USB keyboard may go into a name.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/hk/f_hk.c. */
#define lpSKey D_0023C050
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"

void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u32 strlen(const char *);
int strncmp(const char *, const char *, int);
void apiask_24_AllKakutei(int a);

extern char yn_spell_tbl_2236[264][2];  /* the two-byte (Shift JIS) characters a name may use */

/* The Delete key: removes the character at the cursor from the letters typed, or, when none are waiting, from the
   text. Does nothing while converting. */
void cmd_delete(void) {
    char *p;
    char *s;
    int n;
    int pos;

    if (lpSKey->converting == 0) {
        s = lpSKey->kana;
        if ((u8)lpSKey->kana[0] != 0) {
            pos = lpSKey->kanaPos;
            n = 2;
        } else {
            pos = lpSKey->textPos;
            s = lpSKey->text;
            n = sk_letlenU(s, pos);
        }
        if (pos < (int)strlen(s)) {
            if (n != 0) {
                p = s + pos;
                *p = 0;
                strcat(p, p + n);
                lpSKey->blink = 0;
            }
        }
    }
}

/* Whether a character typed on the USB keyboard may go into a name (func_005A5610 asks): a one-byte character (its
   second byte a space) if it is printable ASCII but the comma, or a two-byte one if yn_spell_tbl lists it. */
int hk_yn_hardkeyboard_check(void *ch) {
    u8 *k = ch;
    u32 i;

    if (k[1] == ' ') {
        if (k[0] == ',') {
            return 0;
        }
        if (k[0] >= ' ' && k[0] < 0x7F) {    /* 0x7F: DEL, the first one that is not printable */
            return 1;
        }
        return 0;
    }
    for (i = 0; i < sizeof(yn_spell_tbl_2236) / sizeof(yn_spell_tbl_2236[0]); i++) {
        if (strncmp(yn_spell_tbl_2236[i], (char *)ch, 2) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Enters the letters typed: makes them full width and puts them into the text at the cursor, as far as the text's
   length allows. While converting, it takes the clauses the conversion chose instead and ends the conversion. */
void cmd_kakutei_all(void) {
    char buf[0x100];
    int n;

    if ((u8)lpSKey->kana[0] != 0) {
        Han2zen(lpSKey->kana, lpSKey->kanaWide);
        if (lpSKey->converting != 0) {
            apiask_24_AllKakutei((int)lpSKey->kanaWide);
            lpSKey->converting = 0;
            lpSKey->offGrid = 0;
            memset(buf, 0, sizeof(buf));
            strcpy(buf, lpSKey->clauseBefore);
            strcat(buf, lpSKey->clause);
            strcat(buf, lpSKey->clauseAfter);
            Han2zen(buf, lpSKey->kanaWide);
        }
        n = kbd_insert(lpSKey->text, lpSKey->kanaWide, lpSKey->textPos, lpSKey->maxLen);
        memset(lpSKey->kana, 0, sizeof(lpSKey->kana));
        lpSKey->textPos = lpSKey->textPos + n;
        lpSKey->kanaPos = 0;
        lpSKey->blink = 0;
    }
}

/* Inserts s into d at pos and returns the length inserted. When d would pass max bytes, s itself is cut, in place,
   to the whole two-byte characters that fit. */
s32 kbd_insert(char *d, char *s, s32 pos, s32 max) {
    char tail[0x100];
    int cur = strlen(d);
    int v;

    if (max < cur + (int)strlen(s)) {
        v = (max - cur) / 2;
        s[v * 2] = 0;
    }
    strcpy(tail, d + pos);
    d[pos] = 0;
    strcat(d, s);
    strcat(d, tail);
    return strlen(s);
}
