/* BOTH GAMES | libraries > access > ask kana kanji > ask_kana_kanji_engine_short.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): memory for the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

void *alloc_mem(void);

/* Takes a block from the engine's memory; 0 when none is free. */
void *alloc_base_from_comp_pool(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}

/* The same. */
void *alloc_temp_suffix_path(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}
