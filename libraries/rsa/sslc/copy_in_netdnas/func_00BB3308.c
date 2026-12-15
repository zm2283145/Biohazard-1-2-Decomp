// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BB3308.c */
/* netdnas: frees the error library's string table, under the error lock. RCOM 1.1.0, the crypto library under the
   overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3308.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define D_00776038 f2_D_0074C338
#define func_006E6138 func_006D5870
#define func_006F0700 func_006DFE38
#define func_006DD668 func_006CCDA0
#endif

#include "ssl/netdnas_sslc.h"

typedef struct {
    unsigned char unk00[4]; /* 0x00 */
    LHASH *unk04;           /* 0x04: the table this frees */
} ErrorState;

extern ErrorState *func_006DD668(void); /* returns the address of the error library's state */
extern char D_00776038[];               /* "./err/../err/err.c" */

/* likely: ERR_free_strings (medium; err.c, the same lock, free and clear as ref/sslc-2.1.0's, though its line numbers
   differ, and the table here is reached through the library's state structure) */
// src: PES6 src/overlays/https/func_00BB3308.c func_00BB3308
void func_006E37D0(void) {
    ErrorState *state;

    state = func_006DD668();
    func_006F0700(9, 1, D_00776038, 0x13E);
    if (state->unk04 != 0) {
        func_006E6138(state->unk04);
        state->unk04 = 0;
    }
    func_006F0700(0xA, 1, D_00776038, 0x14D);
}
