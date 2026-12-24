/* BOTH GAMES | online > lobby > menus > message_boxes.c */
/* NETWK.BIN: the lobby's predefined message boxes. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "netwk_widget.h"
#include "netwk_message_boxes.h"

extern s8 gModalCloseId[];
extern u8 D_0062E66E[], D_0062E66F[];
NetWidget *allocate_first_free_overlay_callback(void);
void func_005511B0(NetWidget *);

/* Starts the message widget with message n.
   Both games. */
void create_predefined_modal_text_callback(s32 n) {
    NetWidget *w;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    w = allocate_first_free_overlay_callback();
    if (w != 0) {
        w->inUse = 1;
        w->unk30 = 0;
        w->unk34 = -0x1A;
        w->channel = n;
        w->task = func_005511B0;
#ifdef VERSION_F2
        if ((u8)(s8)n == 0x86 || (u8)(s8)n == 0xAF || (u8)(s8)n == 0x88) {
            w->pic = 0x8E;
        } else {
            w->pic = 0x8D;
        }
#else
        w->pic = 0x84;
#endif
    }
}
