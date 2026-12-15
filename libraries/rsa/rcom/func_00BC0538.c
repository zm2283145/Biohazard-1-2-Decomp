// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > rcom > func_00BC0538.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C: R_lockids_free. */

/* the donor headers' and sources' names for these */
#define D_00C3F1BC app_locks
#define func_00BC0748 R_lock_ctrl
#define func_00BC0A88 R_free
#include "http/lock_names.h"

extern char *sk_pop(STACK *stack);

extern void sk_free(STACK *stack);

extern char D_0071D598[];

// src: PES6 src/overlays/https/func_00BC0538.c func_00BC0538
void R_lockids_free(void) {
    func_00BC0748(CRYPTO_LOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 174);
    if (D_00C3F1BC) {
        while (D_00C3F1BC->num) {
            func_00BC0A88(sk_pop(D_00C3F1BC));
        }
        sk_free(D_00C3F1BC);
        D_00C3F1BC = 0;
    }
    func_00BC0748(CRYPTO_UNLOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 188);
}
