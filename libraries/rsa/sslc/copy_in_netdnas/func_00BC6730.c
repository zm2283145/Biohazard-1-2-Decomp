// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BC6730.c */
/* netdnas: drops one reference to an RSA key object and frees it with its owned parts when none is left. The source
   path is ./pubkey/rsa/rsa_pk.c. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC6730.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006EDD20 func_006DD458
#define func_006F0730 func_006DFE68
#define func_006F0A40 func_006E0178
#define D_00777618 f2_D_0074D918
#endif

#include "ssl/netdnas_sslc.h"

extern void func_006EDD20(void *context); /* likely PK_CTX_free */
extern void func_006EFD58(void *items);   /* likely R_EITEMS_free */
extern char D_00777618[]; /* "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c" */

/* likely: RSA_free (high; rsa_pk.c line 0xDB under the RSA lock, as RSA_free in ref/sslc-2.1.0 (open-bn's
   reconstruction), and func_006FD3A0 frees its temporary RSA keys with it) */
// src: PES6 src/overlays/https/func_00BC6730.c func_00BC6730
void func_006F66E8(SslcRsa *rsa) {
    if (rsa != NULL) {
        if (func_006F0730(&rsa->references, -1, 9, D_00777618, 0xDB) <= 0) {
            if (rsa->unk0C != 0) {
                func_006EDD20(rsa->unk0C);
            }
            if (rsa->unk04 != 0) {
                func_006EFD58(rsa->unk04);
            }
            if (rsa->unk18 != NULL) {
                func_006F0A40(rsa->unk18);
            }
            func_006F0A40(rsa);
        }
    }
}
