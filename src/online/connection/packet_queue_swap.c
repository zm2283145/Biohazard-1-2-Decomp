/* BOTH GAMES | online > connection > packet_queue_swap.c */
/* Online packet queue: swapping two queue nodes while sorting.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/aqcmd03.c. */
#include "capcom/aqcmd.h"

/* AQSwap: online packet queue, swap.
   Swaps two node pointers.
   Both games. */
// src: MH1 0x0022F790
void AQSwap(AQNODE **a, AQNODE **b) {
    AQNODE *t = *a;

    *a = *b;
    *b = t;
}
