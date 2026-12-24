/* BOTH GAMES | libraries > access > ask kana kanji > ask_kana_kanji_engine_small.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary of the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

/* what the engine still has to read of the dictionary */
typedef struct ASKROM {
    s64 rest;       /* 0x0: bytes left */
    u8 *cur;        /* 0x8 */
} ASKROM;

extern s32 D_0023C110;      /* the dictionary's address */
extern s32 D_0023C10C;      /* and its size */
extern ASKROM gAskRom;

/* Returns 0x48. */
s32 kwin_length(void) {
    return 0x48;
}

/* Keeps the loaded dictionary's address and size (both 0 when it did not load) for FAskRom_Open. */
s32 AskRom_SetDictionary(s32 adrs, s32 size) {
    D_0023C110 = adrs;
    D_0023C10C = size;
    return 1;
}

/* Opens the dictionary in memory: hands its address and size to the engine. */
s32 FAskRom_Open(void) {
    gAskRom.rest = D_0023C10C;
    gAskRom.cur = (u8 *)D_0023C110;
    return 1;
}
