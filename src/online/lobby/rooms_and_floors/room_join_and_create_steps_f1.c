/* FILE 1 ONLY | online > lobby > rooms and floors > room_join_and_create_steps_f1.c */
/* NETWK.BIN, File 1: restarts the front end's room screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* Restarts the front end's second screen: resets the member list, clears the steps, the chosen area and floor and the
   lobby selection (File 1 only).
   File 1 only. */
void FrontEnd_RestartSecondScreen(void) {
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyList, 0, F1_US(0x1B30, 0x87F0));     /* the list is bigger on US File 1 */
    memset(gLobbySelection, 0, 0x20);
}
