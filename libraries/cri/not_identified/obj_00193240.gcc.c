// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193240.gcc.c */
/* CRI SFX: the Z offset and the kind of colour table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c. */
#define func_00193328 SFX_SetOutZoffset
#define func_00193420 SFXSET_SetTblPtn
#define func_00193428 SFXSET_GetTblPtn
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets the offset added to the Z values of the handle's output. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328
void func_00193328(SfxHn *hn, int value) {
    hn->zoffset = value;
}

/* Sets which kind of colour table the handle holds. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193420
void func_00193420(SfxHn *hn, int ptn) {
    hn->tblPtn = ptn;
}

/* Which kind of colour table the handle holds. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193428
int func_00193428(SfxHn *hn) {
    return hn->tblPtn;
}
