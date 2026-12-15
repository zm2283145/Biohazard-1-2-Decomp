// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > 0032f938.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0032f938.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/criStm.h"
#include "sdk/sync.h"
#include "cri/globals_2.h"

// src: GODHAND src/cod/0032f938.c QueryIntrContext
unsigned int QueryIntrContext(void)  {
    unsigned int status;
    GH_MFC0_STATUS(status);
    return !(status & 1);
}
