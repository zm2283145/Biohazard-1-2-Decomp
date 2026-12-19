/* FILE 1 ONLY | online > lobby > talking to the server > net_patch_f1.c */
/* NETWK.BIN, File 1: the end of a patch download (the same code is in Monster Hunter 2's decomp, mh2-decomp, CC0,
   src/lobby/net_patch.c; the names are Capcom's, from Monster Hunter's symbol table). */
#include "capcom/common_9.h"

s32 __cnet_Send_PatchFinish(void);

/* cnLBS_Answer_PatchFinish: lobby server request, answer patch finish.
   Tells the server (command 0x6125) that the patch download is finished.
   File 1 only. */
// src: MH2 0x0070AFB0
// src: MH1-SYM lobby 0x005ACF50
s32 cnLBS_Answer_PatchFinish(void) {
    __cnet_Send_PatchFinish();
    return 0;
}
