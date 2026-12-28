/* FILE 1 ONLY | online > game session > lb_by89_f1.c */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_by89.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define XM_lbShop lbShop
#include "capcom/lobby_s.h"
#include "capcom/lbsys_g.h"


/* Lb_shop_init: lobby code from Monster Hunter, shop set up.
   File 1 only. */
// src: MH1 0x00536710
void Lb_shop_init(void) {
#ifdef VERSION_F1_US
    memset(&lbShop, 0, 0xB0);           /* four slots with 16-byte user ids */
#else
    memset(&lbShop, 0, LBSHOP_SIZE);
#endif
}
