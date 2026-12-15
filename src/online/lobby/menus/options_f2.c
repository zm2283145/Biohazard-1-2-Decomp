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
void __cnet_SendAns_WarningMessage(int answer);
void __cnet_SendSet_LoginFinish(void);
int __cnet_Send_PatchFinish(void);
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)

s32 func_005561F0(s32 answer);
s32 func_00556270(s32 unused);
s32 cnLBS_Answer_PatchFinish(s32 unused);
s32 func_00580810(s32 unused);
s32 func_00580F80(s32 unused);

s32 func_005561F0(s32 answer) {
    __cnet_SendAns_WarningMessage(answer);
    return 0;
}

s32 func_00556270(s32 unused) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

/* The server's end of patch command: answers it. */
s32 cnLBS_Answer_PatchFinish(s32 unused) {
    __cnet_Send_PatchFinish();
    return 0;
}

s32 func_00580810(s32 unused) {
    Layout_Image();
    return 0;
}

s32 func_00580F80(s32 unused) {
    Layout_InputEnd();
    return 0;
}
