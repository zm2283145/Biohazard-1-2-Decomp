/* FILE 2 ONLY | engine > starting up > sys_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/engine/starting_up/sys.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "system.h"

/* Marks the end of the loading phase of the graphics system.
   File 2 only. */
// src: MH1 0x0018D890
void func_001A0970(void) {
    flPs2State.bufState = 2;
}
