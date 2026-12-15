/* BOTH GAMES | offline mode > aq09.c */
/* SINGLE.BIN: another player's data out of a control message, as NETAQ.BIN's aq09.c.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq09.c. */
#include "capcom/types_4.h"

typedef struct OTHBUF {
    s32 a;
    s32 b;
    u8 data[0x28];
} OTHBUF;

void *memcpy(void *, const void *, int);
void sync_host_sub(u8 *d, int idx);

/* Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host
   sync for that player. */
// src: MH1 0x0022D740
void set_other_data(u8 *d, int flag) {
    OTHBUF buf;
    u8 *src = d + 8;
    OTHBUF *b = &buf;
    int pl = *(u16 *)(d + 4);
    int n;

    {
        s32 t = *(s32 *)d;
        b->a = 1;
        b->b = t;
    }
    n = d[9];
    if (n > 0x20) {
        n = 0x20;
    }
    memcpy(b->data, src, n);
    if (flag == 0) {
        sync_host_sub((u8 *)b, pl - 1);
    }
}
