/* FILE 1 ONLY | game > partner ai > fighting_steps_f1.c */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/game/em/em07_ai.c.
   The function below compiles to the same bytes as Outbreak's. MH1's names stay in the code; the game's symbol lists
   give the asm the same names. */
#include "capcom/em.h"
#include "capcom/pl.h"

void eft01_set(PLW *, int);

/* eft01_set kind 2: one of the partner's fighting steps (File 2's is func_007E0410). The names are those MH1 gives the
   same code. */
// src: MH1 0x0058F500
void em07_local_init(EMW *em) {
    eft01_set((PLW *)em, 2);
}
