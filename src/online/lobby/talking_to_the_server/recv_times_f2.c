/* FILE 2 ONLY | online > lobby > talking to the server > recv_times_f2.c */
/* NETWK.BIN, File 2: two time limits received from the lobby server. */
#include "common.h"
#include "capcom/types_4.h"

extern u8 D_0064C4E8[];
extern s8 D_0064C69C[];
/* how many frames the send window may stall before the session ends (File 1 has 900 fixed) */
extern s32 D_0024955C;
extern f32 D_00249558;              /* the second limit, in seconds */
extern u8 recv_work[];

u8 *GetRecvData32(u32 *, u8 *);

/* _cnet_RecvFromLbs_AnswerTimeLimits: message from the lobby server, answer time limits.
   When two lobby flags allow it (meaning not known yet), reads two times in sixtieths of a second from the reply: how
   long the send window may stall before the session ends, and a second limit in seconds. Zero leaves a limit as it
      was.
   File 2 only. */
void _cnet_RecvFromLbs_AnswerTimeLimits(void) {
    u32 first = 0;
    u32 second = 0;

    if (D_0064C4E8[0] != 0 && D_0064C69C[0] == 0) {
        GetRecvData32(&second, GetRecvData32(&first, recv_work));
        if (first != 0) {
            D_0024955C = first / 60 * 30;
        }
        if (second != 0) {
            D_00249558 = second / 60;
        }
    }
}
