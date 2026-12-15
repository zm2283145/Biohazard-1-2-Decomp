// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_dh.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh.c). pk_dh_sslc_init: the DH implementation
   behind the DH PK_METH. */

#include "nethttp/rcom-1.1.0/pk_dh_impl.h"

// src: OPENBN ref/rcom-1.1.0/pk_dh.c pk_dh_sslc_init
#line 6

int pk_dh_sslc_init(PK_CTX *ctxArg, void *eitems, int unused3, int unused4) {
    R_EITEM *item;
    DhImpl *dh;
    int n;
    int ret;
    BN_CTX *ctx;

    ret = 1;
    ctx = 0;

    if ((ctx = BN_CTX_new()) == 0) {
        return 1;
    }

    dh = ctxArg->impl;
    if (dh != 0) {
        pk_dh_sslc_cleanup(ctxArg);
    }

    dh = (DhImpl *)R_malloc(104);
    if (dh == 0) {
        goto done;
    }

    memset(dh, 0, 104);
    ctxArg->impl = dh;

    BN_init(&dh->p);
    BN_init(&dh->g);
    BN_init(&dh->pubKey);
    BN_init(&dh->privKey);
    dh->flags = 0;

    n = 0;
    R_EITEMS_find_item(eitems, 1, 2, &n, &item, 4);
    dh->rng = (item != 0) ? item->data : 0;

    R_EITEMS_find_item(eitems, 1, 3, &n, &item, 4);
    dh->surrender = (item != 0) ? item->data : 0;

    n = 0;
    R_EITEMS_find_item(eitems, 18, 1, &n, &item, 4);
    if (item == 0) {
        goto done;
    }

    BN_bin2bn(item->data, item->length, &dh->p);

    if (!((&dh->p)->top > 0 && ((&dh->p)->d[0] & 1))) {
        goto done;
    }

    R_EITEMS_find_item(eitems, 18, 2, &n, &item, 4);
    if (item == 0) {
        goto done;
    }

    BN_bin2bn(item->data, item->length, &dh->g);

    dh->flags = dh->flags | 1;

    BN_ME_CTX_new(0, &dh->modExpCtx);

    if (BN_ME_CTX_set(dh->modExpCtx, &dh->p, 1, 0, ctx) != 0) {
        goto done;
    }

    R_EITEMS_find_item(eitems, 18, 5, &n, &item, 4);

    n = BN_num_bits(&dh->p);
    if (item == 0) {
        dh->privBits = n;
    } else {
        dh->privBits = (n < item->length) ? n : item->length;
    }

    if (R_EITEMS_find_item(eitems, 18, 4, &n, &item, 4) == 0) {
        BN_bin2bn(item->data, item->length, &dh->privKey);
        dh->flags = dh->flags | 4;
    }

    if (R_EITEMS_find_item(eitems, 18, 3, &n, &item, 4) == 0) {
        BN_bin2bn(item->data, item->length, &dh->pubKey);
        dh->flags = dh->flags | 2;
    }

    ret = 0;

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }

    return ret;
}
