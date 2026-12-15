/* FILE 2 ONLY | engine > controllers and keyboard > tarpad01_f2.c */
/* File 2: the pad layer's shutdown. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"

void PADDeviceDestroy(void);
void ps2PADWorkClear(void);

/* Clears the pad work and shuts the pad device down. */
// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}
