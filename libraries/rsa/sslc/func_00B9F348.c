// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F348.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_object_size.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F348.c. */

// src: PES6 src/overlays/https/func_00B9F348.c func_00B9F348
int ASN1_object_size(int constructed, int length, int tag) {
    int ret;
    ret = length;
    ret++;
    if (tag >= 31) {
        while (tag > 0) {
            tag >>= 7;
            ret++;
        }
    }
    if ((length == 0) && (constructed == 2)) {
        ret += 2;
    }
    ret++;
    if (length > 127) {
        while (length > 0) {
            length >>= 8;
            ret++;
        }
    }
    return ret;
}
