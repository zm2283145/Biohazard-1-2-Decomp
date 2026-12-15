// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | libraries > unidentified > func_00CEFEB0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/training_common/func_00CEFEB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_003EB324 gFileSystem
#define func_00CEE8C0 unload_host_file_list
#define func_00CF0CE0 unload_dvd_file_list
#include "http/m2c.h"

M2C_UNK func_00CEE8C0();
M2C_UNK func_00CF0CE0();
extern s32 D_003EB324;


// src: PES6 src/overlays/training_common/func_00CEFEB0.c func_00CEFEB0
void func_001A83F0(void) {
    if (D_003EB324 == 0) {
        func_00CEE8C0();
        return;
    }
    func_00CF0CE0();
}
