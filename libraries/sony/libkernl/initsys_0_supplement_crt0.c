// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_supplement_crt0.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

extern int __sce_eh_sema_id;

// src: DW4 src/sony/libkernl/initsys.c supplement_crt0
void supplement_crt0(void)  {
    struct SemaParam sema;
    struct SemaParam eh_sema;
    sema.maxCount = 1;
    sema.initCount = 1;
    eh_sema.maxCount = 1;
    eh_sema.initCount = 1;
    __sce_sema_id = CreateSema(&sema);
    __sce_eh_sema_id = CreateSema(&eh_sema);
}
