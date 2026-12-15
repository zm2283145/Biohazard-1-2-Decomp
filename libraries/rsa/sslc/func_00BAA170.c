// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BAA170.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   BIO_new_socket: a socket BIO around a descriptor, with a close flag.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA170.c. */

#include "http/m2c.h"

s32 BIO_new(s32);

M2C_UNK BIO_int_ctrl(s32, M2C_UNK, s32, s32);

extern s32 *BIO_s_socket(void);

// src: PES6 src/overlays/https/func_00BAA170.c func_00BAA170
s32 BIO_new_socket(s32 socket, s32 closeFlag) {
    s32 bio;

    bio = BIO_new(BIO_s_socket());
    if (bio == 0) {
        return 0;
    }
    BIO_int_ctrl(bio, 0x68, closeFlag, socket);
    return bio;
}
