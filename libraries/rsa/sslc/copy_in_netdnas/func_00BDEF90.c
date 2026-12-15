// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BDEF90.c */
/* netdnas: builds the chain from a certificate to a self-signed root, first from the untrusted certificates and then
   from the store, reports what is missing through the verify callback, and runs the verification. The source path is
   ./crypto/x509/x509_vfy.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEF90.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define func_0070CD50 func_006FC488
#define D_0070DE40 func_006FD578
#define D_00779838 f2_D_0074FB38
#define func_006F0730 func_006DFE68
#define func_007095F0 func_006F8D28
#define func_00709688 func_006F8DC0
#define func_00709828 func_006F8F60
#define func_00709B20 func_006F9258
#define func_0070C770 func_006FBEA8
#define func_0070CD70 func_006FC4A8
#define func_00709C50 func_006F9388
#define func_0070C540 func_006FBC78
#define func_0070C550 func_006FBC88
#define func_0070C570 func_006FBCA8
#define func_0070D950 func_006FD088
#define func_0070E310 func_006FDA48
#define func_00709AB0 func_006F91E8
#endif

#include "ssl/netdnas_sslc.h"

typedef struct x509_store_state_st {
    X509_STORE *ctx;          /* 0x00 */
    unsigned char unk04[4];   /* 0x04 */
    X509 *cert;               /* 0x08 */
    STACK *untrusted;         /* 0x0C */
    int depth;                /* 0x10 */
    unsigned char unk14[4];   /* 0x14 */
    int last_untrusted;       /* 0x18 */
    STACK *chain;             /* 0x1C */
    int error_depth;          /* 0x20 */
    int error;                /* 0x24 */
    X509 *current_cert;       /* 0x28 */
    unsigned char unk2C[8];   /* 0x2C */
} X509_STORE_CTX;             /* 0x34 */

/* SSLeay's names for these calls (same call sites in its x509_vfy.c): likely, not proven */
extern STACK *func_007095F0(STACK *st);                  /* sk_dup */
extern char *func_00709828(STACK *st, char *p);          /* sk_delete_ptr */
extern int func_00709AB0(STACK *st, char *data);         /* sk_push */
extern X509_NAME *func_0070C540(X509 *a);                /* X509_get_issuer_name */
extern X509_NAME *func_0070C550(X509 *a);                /* X509_get_subject_name */
extern int func_0070C570(X509_NAME *a, X509_NAME *b);    /* X509_NAME_cmp */
extern X509 *func_0070C770(STACK *sk, X509_NAME *name);  /* X509_find_by_subject */
extern int func_0070CD70(X509_STORE_CTX *vs, int type, X509_NAME *name,
                         X509_OBJECT *ret);             /* X509_STORE_get_by_subject */
extern int func_0070D950(EVP_PKEY *pkey, STACK *chain);  /* X509_get_pubkey_parameters */
extern int D_0070DE40(int ok, X509_STORE_CTX *e);        /* the default verify callback */
extern int func_0070E310(X509_STORE_CTX *ctx);           /* internal_verify */
extern char D_00779838[];                                /* "./crypto/x509/../../crypto/x509/x509_vfy.c" */

/* Errors are X.509 library 0xB, function 0xEC. The verify error codes set here are SSLeay's: 2 and 0x14 (issuer not
   found), 0x12 (self-signed certificate alone), 0x13 (self-signed certificate in the chain). The error exits jump into
   the "if (0)" block, as SSLeay writes it. */
/* likely: X509_verify_cert (high; SSLeay's x509_vfy.c function, step for step) */
// src: PES6 src/overlays/https/func_00BDEF90.c func_00BDEF90
int func_0070DE48(X509_STORE_CTX *ctx) {
    X509 *x;
    X509 *xtmp;
    X509 *chain_ss = NULL;
    X509_NAME *xn;
    X509_OBJECT obj;
    int depth;
    int i;
    int ok = 0;
    int num;
    int (*cb)();
    STACK *sktmp = NULL;
    if (ctx->cert == NULL) {
        func_006E3848(11, 236, 159, NULL, 0);
        return -1;
    }
    cb = ctx->ctx->verify_cb;
    if (cb == NULL) {
        cb = D_0070DE40;
    }
    if (ctx->chain == NULL) {
        if (((ctx->chain = func_00709688(NULL)) == NULL) || (!func_00709AB0(ctx->chain, (char *)ctx->cert))) {
            func_006E3848(11, 236, 1 | 32, NULL, 0);
            goto end;
        }
        func_006F0730(&ctx->cert->references, 1, 3, D_00779838, 92);
        ctx->last_untrusted = 1;
    }
    if ((ctx->untrusted != NULL) && ((sktmp = func_007095F0(ctx->untrusted)) == NULL)) {
        func_006E3848(11, 236, 1 | 32, NULL, 0);
        goto end;
    }
    num = ctx->chain->num;
    x = (X509 *)ctx->chain->data[num - 1];
    depth = ctx->depth;
    for (;;) {
        if (depth <= num) {
            break;
        }
        xn = func_0070C540(x);
        if (func_0070C570(func_0070C550(x), xn) == 0) {
            break;
        }
        if (ctx->untrusted != NULL) {
            xtmp = func_0070C770(sktmp, xn);
            if (xtmp != NULL) {
                if (!func_00709AB0(ctx->chain, (char *)xtmp)) {
                    func_006E3848(11, 236, 1 | 32, NULL, 0);
                    goto end;
                }
                func_006F0730(&xtmp->references, 1, 3, D_00779838, 129);
                func_00709828(sktmp, (char *)xtmp);
                ctx->last_untrusted++;
                x = xtmp;
                num++;
                continue;
            }
        }
        break;
    }

    i = ctx->chain->num;
    x = (X509 *)ctx->chain->data[i - 1];
    if (func_0070C570(func_0070C550(x), func_0070C540(x)) == 0) {
        if (ctx->chain->num == 1) {
            ctx->error = 18;
            ctx->current_cert = x;
            ctx->error_depth = i - 1;
            ok = cb(0, ctx);
            if (!ok) {
                goto end;
            }
        } else {
            chain_ss = (X509 *)func_00709B20(ctx->chain);
            ctx->last_untrusted--;
            num--;
            x = (X509 *)ctx->chain->data[num - 1];
        }
    }
    for (;;) {
        if (depth <= num) {
            break;
        }
        xn = func_0070C540(x);
        if (func_0070C570(func_0070C550(x), xn) == 0) {
            break;
        }
        ok = func_0070CD70(ctx, 1, xn, &obj);
        if (ok != 1) {
            if (ok == (-1)) {
                func_0070CD50(&obj);
                func_006E3848(11, 236, 160, NULL, 0);
                return ok;
            } else if (ok != 0) {
                func_0070CD50(&obj);
                return ok;
            }
            break;
        }
        x = obj.data.x509;
        if (!func_00709AB0(ctx->chain, (char *)obj.data.x509)) {
            func_0070CD50(&obj);
            func_006E3848(11, 236, 1 | 32, NULL, 0);
            return 0;
        }
        num++;
    }

    xn = func_0070C540(x);
    if (func_0070C570(func_0070C550(x), xn) != 0) {
        if ((chain_ss == NULL) || (func_0070C570(func_0070C550(chain_ss), xn) != 0)) {
            if (ctx->last_untrusted >= num) {
                ctx->error = 20;
            } else {
                ctx->error = 2;
            }
            ctx->current_cert = x;
        } else {
            func_00709AB0(ctx->chain, (char *)chain_ss);
            num++;
            ctx->last_untrusted = num;
            ctx->current_cert = chain_ss;
            ctx->error = 19;
            chain_ss = NULL;
        }
        ctx->error_depth = num - 1;
        ok = cb(0, ctx);
        if (!ok) {
            goto end;
        }
    }
    func_0070D950(NULL, ctx->chain);
    if (ctx->ctx->verify != NULL) {
        ok = ctx->ctx->verify(ctx);
    } else {
        ok = func_0070E310(ctx);
    }
    if (0) {
    end:
        func_0070D950(NULL, ctx->chain);
    }
    if (sktmp != NULL) {
        func_00709C50(sktmp);
    }
    if (chain_ss != NULL) {
        func_00712138(chain_ss);
    }
    return ok;
}
