// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0018BA60.gcc.c */
/* CRI Sofdec decoder (SFD): setting the stream joint that supplies the data.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018BA60.gcc.c. */
#define func_0017D080 SFBUF_SetSupplySj
#define func_00180180 sfd_ReportError
#define func_001803A0 SFLIB_CheckHn
#define func_0018BC38 SFD_SetSupplySj
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Gives the decoder its supply; a bad handle is error 0xFF000139. */
// src: DMC3 src/lib/cri/misc/obj_0018BA60.gcc.c func_0018BC38
int func_0018BC38(void *sfd, SfdBufInf *inf) {
    if (func_001803A0(sfd) != 0) {
        return func_00180180(0, 0xff000139);
    }
    return func_0017D080(sfd, inf);
}
