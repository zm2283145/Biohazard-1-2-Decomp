// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BDD788.c */
/* netdnas: adds a certificate to a certificate store. Returns 0, with an error reported, when memory runs out or the
   store already holds it. The source path is ./crypto/x509/x509_st.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD788.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define func_0070CD30 func_006FC468
#define func_0070CD50 func_006FC488
#define D_00779728 f2_D_0074FA28
#define func_006E61C0 func_006D58F8
#define func_006E62B0 func_006D59E8
#define func_006F0700 func_006DFE38
#define func_006F0A40 func_006E0178
#define func_006F09F0 func_006E0128
#endif

#include "ssl/netdnas_sslc.h"

extern void func_0070CD30(X509_OBJECT *object); /* likely X509_OBJECT_up_ref_count */
extern char D_00779728[];                       /* "./crypto/x509/../../crypto/x509/x509_st.c" */

/* The errors are X.509 library 0xB, function 0xE8: reason 0x21 (no memory) and 0x9B (already in the store). */
/* likely: X509_STORE_add_cert (high; lock lines 0x48 and 0x57 and both error codes as in ref/sslc-2.1.0) */
// src: PES6 src/overlays/https/func_00BDD788.c func_00BDD788
int func_0070CE98(X509_STORE *ctx, X509 *x) {
    X509_OBJECT *obj;
    X509_OBJECT *r;
    int ret = 1;
    if (x == 0) {
        return 0;
    }
    obj = (X509_OBJECT *)func_006F09F0(sizeof(X509_OBJECT));
    if (obj == 0) {
        func_006E3848(11, 232, 1 | 32, 0, 0);
        return 0;
    }
    obj->type = 1;
    obj->data.x509 = x;
    func_006F0700(1 | 8, 11, D_00779728, 72);
    func_0070CD30(obj);
    r = (X509_OBJECT *)func_006E61C0(ctx->certs, (char *)obj);
    if (r != 0) {
        func_006E62B0(ctx->certs, (char *)obj);
        func_0070CD50(obj);
        func_006F0A40(obj);
        func_006E61C0(ctx->certs, (char *)r);
        func_006E3848(11, 232, 155, 0, 0);
        ret = 0;
    }
    func_006F0700(2 | 8, 11, D_00779728, 87);
    return ret;
}
