// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BCD178.c */
/* netdnas: initialises the SSL library: its features, algorithms, certificate setup, big numbers and default random
   generator. */

#include "http/types_5.h"

extern s32 func_006FF258(void);               /* SSL_feature_reset */
extern void func_006FD180(void);              /* SSL_library_evp_setup */
extern s32 func_006DBC10(void);               /* SSLCERT_normal_setup */
extern s32 func_006D9940(void);               /* BN_default_init */
extern void *func_006F5F20(s32 argument);
extern s32 func_006F0D80(const void *source); /* R_rand_set_default */
extern s32 func_0070B020(void);               /* SSL_enable_time */

/* likely: SSL_library_init (high; same instructions as nethttp's SSL_library_init; name held: already a symbol of
   the game) */
// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 func_006FD130(void) {
    func_006FF258();
    func_006FD180();
    func_006DBC10();
    func_006D9940();
    func_006F0D80(func_006F5F20(0));
    func_0070B020();
    return 1;
}
