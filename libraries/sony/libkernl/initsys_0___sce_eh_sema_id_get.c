// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0___sce_eh_sema_id_get.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

extern int __sce_eh_sema_id;

// src: DW4 src/sony/libkernl/initsys.c __sce_eh_sema_id_get
int __sce_eh_sema_id_get(void)  {
    return __sce_eh_sema_id;
}
