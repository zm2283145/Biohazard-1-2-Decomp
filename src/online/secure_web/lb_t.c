/* BOTH GAMES | online > secure web > lb_t.c */
/* NETHTTP.BIN: the size of the CA certificate built into the overlay.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_t.c. */

/* the donor's name for it */
#define CA_size_list D_0023B8F8

extern int CA_size_list[2];

/* Both games. */
// src: MH1 0x005D9530
int get_CA_size(void) {
    /* match: the volatile index keeps the load through the stack that the original makes */
    volatile int i = 0;

    return CA_size_list[i];
}
