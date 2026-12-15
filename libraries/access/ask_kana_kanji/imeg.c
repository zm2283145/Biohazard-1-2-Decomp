/* BOTH GAMES | libraries > access > ask kana kanji > imeg.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): closing the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeg.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define dic_fd D_0023B798

extern int dic_fd;

int close_dic();
int flush_head();
void flush_temp();
void flush_pages();

/* Writes the changed parts of the dictionary back and closes it: 3 when done, -3 when it is not open, -2 when the file
   cannot be closed. */
// src: MH1 0x00240380
int dic_close(void) {
    if (dic_fd == -1) {
        return -3;
    }
    flush_head();
    flush_temp();
    flush_pages();
    if (close_dic() == -1) {
        return -2;
    }
    return 3;
}
