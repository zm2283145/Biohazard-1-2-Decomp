// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfx_2_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SUD_AnalyExtFlag SUD_AnalyTypeInterlace
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sud.h"

/* Reads the interlace type from the handle's Sofdec user data. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetTypeInterlace(SfxHn *hn)  {
    /* match: the pair pointer is kept, so retail addresses both words from obj+96 */
    int *sud = hn->sud;
    return SUD_AnalyExtFlag((char *)sud[0], sud[1]);
}
