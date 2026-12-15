// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_00187F80_f2.c */
/* The read request of kind 1 (its own file: func_00188118 calls it as a void function, which a definition in the
   same file would contradict). */

#include "sdk/libmc2.h"

Mc2Reply *func_001876A8();
void *memcpy();

/* Reads n blocks from sector sec of the slot's card into dst: sends a request of kind 1 and, when the reply's 8 member
   is set, copies the n blocks from the second reply buffer. Gives n, or 0 when the connection is down or the reply
   says no. */
s32 func_00187F80(s32 i, char *dst, s32 sec, s32 n, s32 a5) {
    s32 req;
    Mc2Reply *r;
    char *src;
    char *q;
    s32 k;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = 0;
    D_0027D0C0.unk18 = 0;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = a5;
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    D_00216324 = 1;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    r = func_001876A8();
    if (r->unk8 == 0) {
        return 0;
    }
    q = dst;
    src = (char *)&D_0027F1C0;
    for (k = 0; k < n; k++) {
        SyncDCache(src, src + D_0027D0C0.unk8);
        memcpy(q, src, D_0027D0C0.unk8);
        src += D_0027D0C0.unk8;
        q += D_0027D0C0.unk8;
    }
    return n;
}
