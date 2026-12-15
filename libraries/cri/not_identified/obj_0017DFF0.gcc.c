// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017DFF0.gcc.c */
/* CRI Sofdec buffers (SFBUF): the size of the data in a ring.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#define func_0017E070 SFBUF_RingGetDataSiz
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

/* How many bytes wait in ring buffer index: the sizes of its two pieces together. */
// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070
int func_0017E070(void *sfd, int index) {
    SfdBufStat stat;

    SFX_GetMaxAlpha(sfd, index, &stat);
    return stat.ck0.len + stat.ck1.len;
}
