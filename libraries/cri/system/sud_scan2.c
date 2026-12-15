// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > sud_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define utytmr_unit D_00211F00
#ifdef VERSION_F2   /* File 2's names for these */
#define D_00211F00 utytmr_unit
#endif
#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

extern long long utytmr_unit;

int sud_GetSudDatSize(char *header);

// src: DW4 src/cri/sud.c sud_GetSudDatSize
int sud_GetSudDatSize(char *header)  {
    return header ? 0x15 : 0; /* Outbreak's SUD data size */
}

// src: DW4 src/cri/sud.c UTY_TmrToSec
long long UTY_TmrToSec(long long ticks)  {
    return ticks / utytmr_unit;
}
