/* FILE 1 ONLY | online > lobby > rooms and floors > connection_lost_steps_f1.c */
/* NETWK.BIN, File 1: two small front end helpers of the connection ended steps. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

/* Sets the front end's second byte to 3 and clears its four step bytes (File 1 only).
   File 1 only. */
void FrontEnd_SetMode3(u8 *o) {
    o[1] = 3;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Returns the result byte of the last member request (File 1 only).
   File 1 only. */
s8 MemberRequest_GetResult(void) {
    return gMemberRequestResult[0];
}
