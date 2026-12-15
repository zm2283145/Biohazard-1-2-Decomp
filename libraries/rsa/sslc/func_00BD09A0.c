// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BD09A0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl_mt_error: the library reason code for an SSL 2 protocol error number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD09A0.c. */

// src: PES6 src/overlays/https/func_00BD09A0.c func_00BD09A0
int ssl_mt_error(int n) {
    int ret;
    switch (n) {
    case 0x0001:
        ret = 203;
        break;

    case 0x0002:
        ret = 202;
        break;

    case 0x0004:
        ret = 201;
        break;

    case 0x0006:
        ret = 204;
        break;

    default:
        ret = 253;
        break;
    }

    return ret;
}
