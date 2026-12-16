// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BCA090.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl2_get_cipher: entry u of the SSL 2 cipher table (8 entries of 0x28 bytes, stored in reverse order), or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA090.c. */

#include "http/m2c.h"

typedef struct {
    int valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} SslCipherEntry;

SslCipherEntry D_00718A20[8] = {
    { 1, "EXP-RC4-MD5", 0x2020080UL, 0x00521021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "RC4-MD5", 0x2010080UL, 0x02621021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC2-CBC-MD5", 0x2040080UL, 0x00522021UL, 0x205UL, 0x0037FFFFUL },
    { 1, "RC2-CBC-MD5", 0x2030080UL, 0x02622021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "IDEA-CBC-MD5", 0x2050080UL, 0x02624021UL, 0x0UL, 0x0037FFFFUL },
    { 1, "DES-CBC-MD5", 0x2060040UL, 0x01620421UL, 0x0UL, 0x0037FFFFUL },
    { 1, "DES-CBC3-MD5", 0x20700C0UL, 0x04620821UL, 0x0UL, 0x0037FFFFUL },
    { 1, "EXP-RC4-64-MD5", 0x2080080UL, 0x01521021UL, 0x408UL, 0x0037FFFFUL },
};

// src: PES6 src/overlays/https/func_00BCA090.c func_00BCA090
void *ssl2_get_cipher(u32 index) {
    if (index < 8U) {
        return ((7 - index) * 0x28) + ((void *)D_00718A20);
    }
    return NULL;
}
