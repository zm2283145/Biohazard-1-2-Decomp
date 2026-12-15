/* BOTH GAMES | libraries > access > ask kana kanji > imek_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the changed mark of the temporary dictionary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imek.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define temp_updated D_0023C14C

extern u8 temp_updated;

/* Marks the temporary pages as changed, so flush_temp writes them. */
// src: MH1 0x002440D0
void update_nowtmp(void) {
    temp_updated = 1;
}
