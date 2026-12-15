// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB05D0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   des_encrypt3: three-key triple DES encryption of one block (encrypt, decrypt, encrypt) inside one pair of
   permutations.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB05D0.c. */

#include "http/ssleay_091b_types.h"

extern void des_encrypt2(unsigned long *data, des_key_schedule ks, int enc);

// src: PES6 src/overlays/https/func_00BB05D0.c func_00BB05D0
void des_encrypt3(unsigned long *data, des_key_schedule ks1, des_key_schedule ks2, des_key_schedule ks3) {
    register unsigned long l;
    register unsigned long r;
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
    };
    data[0] = l;
    data[1] = r;
    des_encrypt2((unsigned long *)data, ks1, 1);
    des_encrypt2((unsigned long *)data, ks2, 0);
    des_encrypt2((unsigned long *)data, ks3, 1);
    l = data[0];
    r = data[1];
    {
        register unsigned long tt;
        tt = ((r >> 1) ^ l) & 0x55555555L, l ^= tt, r ^= tt << 1;
        tt = ((l >> 8) ^ r) & 0x00ff00ffL, r ^= tt, l ^= tt << 8;
        tt = ((r >> 2) ^ l) & 0x33333333L, l ^= tt, r ^= tt << 2;
        tt = ((l >> 16) ^ r) & 0x0000ffffL, r ^= tt, l ^= tt << 16;
        tt = ((r >> 4) ^ l) & 0x0f0f0f0fL, l ^= tt, r ^= tt << 4;
    };
    data[0] = l;
    data[1] = r;
}
