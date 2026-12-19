/* BOTH GAMES | online > game session > aq02.c */
/* NETAQ.BIN: setting up the AQ session's queues of received commands.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/aq/aq02.c. */
#include "capcom/types_4.h"

/* One sender's received commands (main's AQUNIT, packet_queue_commands.c): two command lists with the same layout. */
typedef struct AQU {
    s32 x00;            /* 0x00 */
    s16 pl;             /* 0x04 */
    s16 x06;            /* 0x06 */
    s32 x08;            /* 0x08 the first list: head and tail */
    s32 x0C;            /* 0x0C */
    s8 x10;             /* 0x10 commands queued */
    u8 x11;             /* 0x11 the most it holds */
    u8 x12;             /* 0x12 a node's size less 8 */
    s32 x14;            /* 0x14 its nodes */
    s32 x18;            /* 0x18 the second list, the same */
    s32 x1C;            /* 0x1C */
    s8 x20;             /* 0x20 */
    u8 x21;             /* 0x21 */
    u8 x22;             /* 0x22 */
    s32 x24;            /* 0x24 */
} AQU;                  /* 0x28 */

extern AQU aqwork[10];
s32 aq_max_size[11] = {
    0, 0xC0, 0xC0, 0xC0, 0xC0, 0x40, 0x20, 0x40, 0x60, 0xC0, 0,
};
#ifdef VERSION_F2
s32 recv_buf_adrs[11] = {
    0, 0x8511D0, 0x83B8D0, 0x825FD0, 0x8106D0, 0x8093D0, 0x805A50, 0x7FE750, 0x7F3AD0, 0x7DE1D0, 0,
};
#else
s32 recv_buf_adrs[11] = {
    0, 0x89EF50, 0x889650, 0x873D50, 0x85E450, 0x857150, 0x8537D0, 0x84C4D0, 0x841850, 0x82BF50, 0,
};
#endif
s32 recv_buf_one[11] = {
    0, 0xAC80, 0xAC80, 0xAC80, 0xAC80, 0x3980, 0x1CC0, 0x3980, 0x5640, 0xAC80, 0,
};

/* init_AQWork: set up online packet queue work.
   Empties the two command lists of sender n (1 and up) and gives them their nodes.
   Both games. */
// src: MH1 0x0022CD60
void init_AQWork(int n) {
    AQU *p;

    if (n != 0) {
        p = &aqwork[n - 1];
        p->x00 = 0;
        p->pl = n;
        p->x06 = 0;
        p->x08 = 0;
        p->x0C = 0;
        p->x10 = 0;
        p->x11 = 0xE6;
        p->x12 = aq_max_size[n];
        p->x14 = recv_buf_adrs[n];
        p->x18 = 0;
        p->x1C = 0;
        p->x20 = 0;
        p->x21 = 0xE6;
        p->x22 = aq_max_size[n];
        p->x24 = p->x14 + recv_buf_one[n];
    }
}
