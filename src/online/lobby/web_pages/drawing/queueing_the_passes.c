/* BOTH GAMES | online > lobby > web pages > drawing > queueing_the_passes.c */
/* NETWK.BIN: queues the browser's draw passes for this frame. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"


void BsSetRenderState(s32, s32);
void BsWorkMove(s32);
void TransSet(void (*)(void));
void BsBgImgTrans(void), BsCursorTrans(void), BsDialogTrans(void), BsHScrlBarTrans(void), BsPageObjTrans(void);
void BsSoftKbdTrans(void), BsTitleBarTrans(void), BsToolMenuTrans(void), BsVScrlBarTrans(void);

#ifdef NON_MATCHING /* one instruction short, 96 of 128 words differ; the first branch's delay slots differ */
void MoveAndTransSet(void) {
    u8 *state = D_0023C090;
    s8 busy = *(s8 *)(state + 0x36);

    if (busy != 0 && state[0x2E] != 10 && *(s8 *)(state + 0x3A) >= 0) {
        BsSetRenderState(0x14, 0xFF000000);
        BsWorkMove(6);
        TransSet(&BsDialogTrans);
        return;
    }
    if (busy == 0) {
        BsSetRenderState(0x14, *(s32 *)(state + 0x14));
    } else if (D_0023C08C->unk68E85 == 1 && *(s8 *)(state + 0x3A) == 0) {
        BsSetRenderState(0x14, *(s32 *)(state + 0x14));
    } else {
        BsSetRenderState(0x14, 0xFF000000);
    }
    if ((s8)D_0023C08C->unk60DCA > 0) {
        BsWorkMove(6);
        TransSet(&BsDialogTrans);
        BsWorkMove(8);
        TransSet(&BsCursorTrans);
        return;
    }
    if (D_0023C08C->unk60DCB[0] != 0) {
        BsWorkMove(6);
        TransSet(&BsDialogTrans);
        return;
    }
    BsWorkMove(0);
    TransSet(&BsBgImgTrans);
    BsWorkMove(1);
    TransSet(&BsPageObjTrans);
    BsWorkMove(2);
    TransSet(&BsHScrlBarTrans);
    TransSet(&BsVScrlBarTrans);
    TransSet(&BsTitleBarTrans);
    BsWorkMove(3);
    TransSet(&BsToolMenuTrans);
    BsWorkMove(4);
    TransSet(&BsSoftKbdTrans);
    if (D_0023C08C->unk68E84 != 1) {
        BsWorkMove(6);
        TransSet(&BsDialogTrans);
        BsWorkMove(8);
        TransSet(&BsCursorTrans);
    }
}
#endif
