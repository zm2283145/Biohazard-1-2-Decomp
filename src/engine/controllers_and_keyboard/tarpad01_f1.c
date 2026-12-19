/* FILE 1 ONLY | engine > controllers and keyboard > tarpad01_f1.c */
/* File 1: the pad layer's shutdown: clears the pad work and ends the Sony pad libraries.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"

void PADDeviceDestroy(void);

void ps2PADWorkClear(void);

/* Clears the pad work and shuts the pad device down.
   File 1 only. */
// src: MH1 0x00194DF0
void tarPADDestroy(void) {
    ps2PADWorkClear();
    PADDeviceDestroy();
}
