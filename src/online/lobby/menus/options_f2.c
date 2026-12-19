/* FILE 2 ONLY | online > lobby > menus > options_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/engine/starting_up/options.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "object.h"
void Layout_Image(void);
void Layout_InputEnd(void);
int __cnet_Send_PatchFinish(void);
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)

s32 cnLBS_Answer_PatchFinish(s32 unused);
s32 tagAct_103(s32 unused);
s32 tagAct_140(s32 unused);

/* cnLBS_Answer_PatchFinish: lobby server request, answer patch finish.
   The server's end of patch command: answers it.
   File 2 only. */
s32 cnLBS_Answer_PatchFinish(s32 unused) {
    __cnet_Send_PatchFinish();
    return 0;
}

/* tagAct_103: web page, handle HTML tag 103.
   The server's layout tag 103: has the layout draw an image.
   File 2 only. */
s32 tagAct_103(s32 unused) {
    Layout_Image();
    return 0;
}

/* tagAct_140: web page, handle HTML tag 140.
   The server's layout tag 140: tells the layout an input field ends.
   File 2 only. */
s32 tagAct_140(s32 unused) {
    Layout_InputEnd();
    return 0;
}
