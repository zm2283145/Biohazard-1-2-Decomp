// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > r_rand_def.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_rand_def.c).
   R_rand_get_default: the default generator, built from the SHA-1 method on first use. */

/* the donor headers' and sources' names for these */
#define g_rrandDefault D_00718698
#define g_rrandDefaultNeedsInit D_007186AC
#include "rcom/r_rand.h"
#include <string.h>

extern RRandMeth g_rrandDefault;

extern int g_rrandDefaultNeedsInit;

/* The flag means "to initialize": the first call builds the default generator from
 * R_rand_meth_sha1 and clears the flag. */
/*
 * R_rand_get_default and the default generator object.
 */
// src: OPENBN ref/rcom-1.1.0/r_rand_def.c R_rand_get_default
RRandMeth *R_rand_get_default(void) {
    if (g_rrandDefaultNeedsInit != 0) {
        memcpy(&g_rrandDefault, R_rand_meth_sha1(0), 20);
        g_rrandDefaultNeedsInit = 0;
    }
    return &g_rrandDefault;
}

#ifdef VERSION_F2
unsigned int __tbl_D_00718698_f2_0[6] __asm__("D_00718698") __attribute__((section(".data.D_00718698"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000001U,
};
#else
unsigned int __tbl_D_00718698_f1_0[6] __asm__("D_00718698") __attribute__((section(".data.D_00718698"))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000001U,
};
#endif
