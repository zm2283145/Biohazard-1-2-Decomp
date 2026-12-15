// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > libmc2_00188138_f2.c */
/* A write request of kind 2 (its own file: the read-only data of one function per file). */

#include "sdk/libmc2.h"

Mc2Reply *func_001875D8();
s32 scePrintf();
void *memcpy();

/* Sends n blocks from buf to sector sec of the slot's card; the data must fit the request's 0x2000 bytes. Gives n, or 0
   when the connection is down, the data is too long or the reply says no. */
s32 func_00188138(s32 i, char *buf, s32 sec, s32 n) {
    s32 req;
    u32 size;

    if (sceDbcGetConnection(D_0027D048[i].unk4) == 3) {
        return 0;
    }
    size = D_0027D048[i].unk8.w[0] * n;
    if (size > 0x2000) {
        scePrintf("libmc2: Invalid data length (over 8192)\n");
        return 0;
    }
    D_0027D0C0.unk0 = sec;
    D_0027D0C0.unk4 = n;
    D_0027D0C0.unk8 = D_0027D048[i].unk8.w[0];
    D_0027D0C0.unkC = D_0027D048[i].unk8.w[1];
    D_0027D0C0.unk10 = D_0027D048[i].unk8.w[2];
    D_0027D0C0.unk14 = D_0027D048[i].unk20;
    D_0027D0C0.unk18 = D_0027D048[i].unk1C;
    D_0027D0C0.unk1C = 0;
    D_0027D0C0.unk20 = 0;
    D_0027D0C0.unk24 = D_0027D048[i].unk8.w[3];
    memcpy(D_0027D0C0.unk28, buf, size);
    req = 0x2080;
    memset(&D_0027F140, 0, 0x100);
    SyncDCache(&D_0027F140, (char *)&D_0027F140 + 0xFF);
    D_00216324 = 2;
    while (sceDbcSendData3(D_0027D048[i].unk4, D_00216324, &req, &D_0027D0C0, sceMc2SifCallback) != 1) {
    }
    if (func_001875D8()->unk8 == 0) {
        return 0;
    }
    return n;
}
