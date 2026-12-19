/* BOTH GAMES | engine > controllers and keyboard > flpad01.c */
/* The fl pad layer's shutdown (flPADDestroy).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/flpad01.c. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"

void tarPADDestroy(void);

/* flPADDestroy: Capcom's low-level library, controller destroy.
   Shuts the pad system down.
   Both games. */
// src: MH1 0x0018E5E0
void flPADDestroy(void) {
    tarPADDestroy();
}
