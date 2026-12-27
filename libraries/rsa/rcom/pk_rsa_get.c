// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > pk_rsa_get.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_get.c).
   pk_rsa_get: the RSA method's properties: the exponentiation method's name and the modulus length. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

char D_0071D408[] = "-";

/* The getInfoFn of the RSA method. 258: the method name of the modular exponentiation context `which`
 * (0 the modulus, N the CRT context of factor N, limited to primeCount), "-" when there is none;
 * 259: the length of the modulus in bytes; otherwise 2. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_get.c pk_rsa_get
int pk_rsa_get(PK_CTX *ctxArg, int type, int which, void *out) {
    RsaImpl *rsa;
    void *ptr;
    void *outPtr;

    rsa = ctxArg->impl;

    if (type == 258) {
        if (which == 0) {
            ptr = rsa->modExpCtx;
        } else {
            if (which > rsa->primeCount) {
                which = rsa->primeCount;
            }
            if (rsa->primeCtxs == 0) {
                ptr = 0;
            } else {
                ptr = rsa->primeCtxs[which - 1];
            }
        }

        if (ptr == 0 || ((BN_ME_CTX *)ptr)->meth == 0) {
            *(void **)out = D_0071D408 /* "-" */;
        } else {
            *(void **)out = ((BN_ME_CTX *)ptr)->meth->name;
        }
        return 0;
    } else {
        if (type == 259) {
            outPtr = out;
            *(int *)outPtr = (BN_num_bits(&rsa->n) + 7) / 8;
            return 0;
        }
    }
    return 2;
}
