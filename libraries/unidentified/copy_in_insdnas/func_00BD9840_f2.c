// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > copy in insdnas > func_00BD9840_f2.c */
/* insdnas: passes a public or private key object on to func_006D1928. */

#include "ssl/netdnas_sslc.h"

extern void func_006D1928(EVP_PKEY *key);

// src: PES6 src/overlays/https/func_00BD9840.c func_00BD9840
void func_006C97D0(EVP_PKEY *key) {
    func_006D1928(key);
}
