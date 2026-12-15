// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BBA6E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   EVP_PKEY_type: the base type (RSA, DSA or DH) of a key type identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBA6E0.c. */

// src: PES6 src/overlays/https/func_00BBA6E0.c func_00BBA6E0
int EVP_PKEY_type(int type) {
    switch (type) {
    case 6:

    case 19:
        return 6;

    case 116:

    case 67:

    case 66:

    case 113:

    case 70:
        return 116;

    case 28:
        return 28;

    default:
        return 0;
    }
}
