/* BOTH GAMES | online > lobby > keyboard > f_hk.c */
/* Editing the text the keyboard holds: the letters typed (SoftKeyboard.kana) wait until Enter or a convert, then
   cmd_kakutei_all makes them full width and puts them into the text at the cursor; cmd_delete is the Delete key;
   kbd_insert puts one string into another within a length; hk_yn_hardkeyboard_check says whether a character typed
   on the USB keyboard may go into a name.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/hk/f_hk.c. */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "access_ask_kana_kanji_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "f_hk_decls.h"

void *memset(void *, int, int);
char *strcpy(char *, const char *);
u32 strlen(const char *);

/* The characters a name may hold, two bytes each (Shift-JIS). One text, not an array of pairs: its closing zero is what
   the gap after it is in both games (File 1 0x5E95E0, up to a table on 16; File 2 0x5E8110, up to one on 8). */
#ifdef VERSION_F2
/* File 2 only. */
char yn_spell_tbl_2236[] =
    "  ! \" # $ % & ' ( ) * + - . / 0 1 2 3 4 5 6 7 8 9 : ; < = > ? @ A B C D E F G H I J K L M N O P Q R S "
    "T U V W X Y Z [ \\ ] ^ _ ` a b c d e f g h i j k l m n o p q r s t u v w x y z { | } ~ \x82\x9F\x82\xA0"
    "\x82\xA1\x82\xA2\x82\xA3\x82\xA4\x82\xA5\x82\xA6\x82\xA7\x82\xA8\x82\xA9\x82\xAA\x82\xAB\x82\xAC\x82\xAD"
    "\x82\xAE\x82\xAF\x82\xB0\x82\xB1\x82\xB2\x82\xB3\x82\xB4\x82\xB5\x82\xB6\x82\xB7\x82\xB8\x82\xB9\x82\xBA"
    "\x82\xBB\x82\xBC\x82\xBD\x82\xBE\x82\xBF\x82\xC0\x82\xC1\x82\xC2\x82\xC3\x82\xC4\x82\xC5\x82\xC6\x82\xC7"
    "\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x82\xCD\x82\xCE\x82\xCF\x82\xD0\x82\xD1\x82\xD2\x82\xD3\x82\xD4"
    "\x82\xD5\x82\xD6\x82\xD7\x82\xD8\x82\xD9\x82\xDA\x82\xDB\x82\xDC\x82\xDD\x82\xDE\x82\xDF\x82\xE0\x82\xE1"
    "\x82\xE2\x82\xE3\x82\xE4\x82\xE5\x82\xE6\x82\xE7\x82\xE8\x82\xE9\x82\xEA\x82\xEB\x82\xEC\x82\xED\x82\xEE"
    "\x82\xEF\x82\xF0\x82\xF1\x83@\x83""A\x83""B\x83""C\x83""D\x83""E\x83""F\x83G\x83H\x83I\x83J\x83K\x83L"
    "\x83M\x83N\x83O\x83P\x83Q\x83R\x83S\x83T\x83U\x83V\x83W\x83X\x83Y\x83Z\x83[\x83\\\x83]\x83^\x83_\x83`"
    "\x83""a\x83""b\x83""c\x83""d\x83""e\x83""f\x83g\x83h\x83i\x83j\x83k\x83l\x83m\x83n\x83o\x83p\x83q\x83r"
    "\x83s\x83t\x83u\x83v\x83w\x83x\x83y\x83z\x83{\x83|\x83}\x83~\x83\x80\x83\x81\x83\x82\x83\x83\x83\x84"
    "\x83\x85\x83\x86\x83\x87\x83\x88\x83\x89\x83\x8A\x83\x8B\x83\x8C\x83\x8D\x83\x8E\x83\x8F\x83\x90\x83\x91"
    "\x83\x92\x83\x93\x83\x94\x83\x95\x83\x96\x81[";
#else
/* File 1 JP/US only. */
char yn_spell_tbl_2236[] =
    "\x81@\x81I\x81h\x81\x94\x81\x90\x81\x93\x81\x95\x81""f\x81i\x81j\x81\x96\x81{\x81|\x81""D\x81^\x82O\x82P"
    "\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81""F\x81G\x81\x83\x81\x81\x81\x84\x81H\x81\x97\x82`\x82""a"
    "\x82""b\x82""c\x82""d\x82""e\x82""f\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s"
    "\x82t\x82u\x82v\x82w\x82x\x82y\x81m\x81\x8F\x81n\x81O\x81Q\x81""e\x82\x81\x82\x82\x82\x83\x82\x84"
    "\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F\x82\x90\x82\x91"
    "\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A\x81o\x81""b\x81p\x81`\x82\x9F"
    "\x82\xA0\x82\xA1\x82\xA2\x82\xA3\x82\xA4\x82\xA5\x82\xA6\x82\xA7\x82\xA8\x82\xA9\x82\xAA\x82\xAB\x82\xAC"
    "\x82\xAD\x82\xAE\x82\xAF\x82\xB0\x82\xB1\x82\xB2\x82\xB3\x82\xB4\x82\xB5\x82\xB6\x82\xB7\x82\xB8\x82\xB9"
    "\x82\xBA\x82\xBB\x82\xBC\x82\xBD\x82\xBE\x82\xBF\x82\xC0\x82\xC1\x82\xC2\x82\xC3\x82\xC4\x82\xC5\x82\xC6"
    "\x82\xC7\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x82\xCD\x82\xCE\x82\xCF\x82\xD0\x82\xD1\x82\xD2\x82\xD3"
    "\x82\xD4\x82\xD5\x82\xD6\x82\xD7\x82\xD8\x82\xD9\x82\xDA\x82\xDB\x82\xDC\x82\xDD\x82\xDE\x82\xDF\x82\xE0"
    "\x82\xE1\x82\xE2\x82\xE3\x82\xE4\x82\xE5\x82\xE6\x82\xE7\x82\xE8\x82\xE9\x82\xEA\x82\xEB\x82\xEC\x82\xED"
    "\x82\xEE\x82\xEF\x82\xF0\x82\xF1\x83@\x83""A\x83""B\x83""C\x83""D\x83""E\x83""F\x83G\x83H\x83I\x83J\x83K"
    "\x83L\x83M\x83N\x83O\x83P\x83Q\x83R\x83S\x83T\x83U\x83V\x83W\x83X\x83Y\x83Z\x83[\x83\\\x83]\x83^\x83_"
    "\x83`\x83""a\x83""b\x83""c\x83""d\x83""e\x83""f\x83g\x83h\x83i\x83j\x83k\x83l\x83m\x83n\x83o\x83p\x83q"
    "\x83r\x83s\x83t\x83u\x83v\x83w\x83x\x83y\x83z\x83{\x83|\x83}\x83~\x83\x80\x83\x81\x83\x82\x83\x83"
    "\x83\x84\x83\x85\x83\x86\x83\x87\x83\x88\x83\x89\x83\x8A\x83\x8B\x83\x8C\x83\x8D\x83\x8E\x83\x8F\x83\x90"
    "\x83\x91\x83\x92\x83\x93\x83\x94\x83\x95\x83\x96\x81[";
#endif

/* cmd_delete: Japanese typing command, delete.
   The Delete key: removes the character at the cursor from the letters typed, or, when none are waiting, from the
   text. Does nothing while converting.
   File 1 JP/US + File 2 only.
   Both games. */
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
#ifdef VERSION_F1_US    /* US File 1 types single bytes */
            n = 1;
#else
            n = sk_letlenU(s, pos);
#endif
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

/* Whether a character typed on the USB keyboard may go into a name (hk_kbd_input_sub asks): a one-byte character (its
   second byte a space) if it is printable ASCII but the comma, or a two-byte one if yn_spell_tbl lists it.
   File 1 JP/US + File 2 only.
   Both games. */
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
    for (i = 0; i < sizeof(yn_spell_tbl_2236) / 2; i++) {
        if (strncmp(&yn_spell_tbl_2236[i * 2], (char *)ch, 2) == 0) {
            return 1;
        }
    }
    return 0;
}

/* cmd_kakutei_all: Japanese typing command, enter into the text all.
   Enters the letters typed: makes them full width and puts them into the text at the cursor, as far as the text's
   length allows. While converting, it takes the clauses the conversion chose instead and ends the conversion.
   File 1 JP/US + File 2 only.
   Both games. */
void cmd_kakutei_all(void) {
    char buf[256];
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
   to the whole two-byte characters that fit.
   File 1 JP/US + File 2 only.
   Both games. */
s32 kbd_insert(char *d, char *s, s32 pos, s32 max) {
    char tail[256];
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
