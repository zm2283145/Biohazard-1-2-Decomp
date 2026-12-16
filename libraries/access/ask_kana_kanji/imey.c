/* BOTH GAMES | libraries > access > ask kana kanji > imey.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): a word class table and the dictionary's name.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imey.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

u8 tab_2to3[30] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x0E, 0x13, 0x14, 0x16,
    0x18, 0x28, 0x1B, 0x1C, 0x1A, 0x1D, 0x1E, 0x1F, 0x1F, 0x32, 0x20, 0x21, 0x22, 0x26,
};

u8 dic_name[128] = "ask3.dic";

int strcpy();

/* Looks up word class n (1 to 30) in tab_2to3; -1 for another one. */
// src: MH1 0x00249D20
int syn_2to3(int n) {
    n--;
    if (n < 0 || n >= 0x1E) {
        return -1;
    }
    return tab_2to3[n];
}

/* Request: sets the dictionary's file name. */
// src: MH1 0x00249D60
int apis_dicname(int *a) {
    strcpy(dic_name, a[0]);
    return 0;
}
