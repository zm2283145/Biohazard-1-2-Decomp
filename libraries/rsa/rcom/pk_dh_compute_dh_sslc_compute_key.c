// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > pk_dh_compute_dh_sslc_compute_key.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_compute.c). pk_dh_sslc_compute_key,
   pk_dh_sslc_final and pk_dh_sslc_get. */

#include "nethttp/rcom-1.1.0/pk_dh_impl.h"

// src: OPENBN ref/rcom-1.1.0/pk_dh_compute.c pk_dh_sslc_compute_key
int pk_dh_sslc_compute_key(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, unsigned int bufCap,
                           unsigned char *peerBytes, int peerLen) {
    int ret;
    DhImpl *dh;
    int pLen;
    int pubLen;
    int padLen;
    BN_CTX *ctx;
    BIGNUM peerPub;
    BIGNUM secret;

    ret = 1;
    ctx = 0;

    if (op != 6) {
        return 2;
    }

    if ((ctx = BN_CTX_new()) == 0) {
        return 1;
    }

    BN_init(&peerPub);
    BN_init(&secret);

    dh = ctxArg->impl;

    if ((dh->flags & 0x5) != 5) {
        ret = 3;
        goto done;
    }

    pLen = (BN_num_bits(&dh->p) + 7) / 8;
    if (bufCap < pLen) {
        ret = 4;
        goto done;
    }

    BN_bin2bn(peerBytes, peerLen, &peerPub);

    if (peerPub.top == 0 || (peerPub.top == 1 && peerPub.d[0] == 0) || (peerPub.top == 1 && peerPub.d[0] == 1)) {
        ret = 5;
        goto done;
    }

    ret = BN_ME_CTX_mod_exp(dh->modExpCtx, &secret, &peerPub, &dh->privKey, 0, ctx);
    if (ret != 0) {
    } else {
        pubLen = (BN_num_bits(&secret) + 7) / 8;
        padLen = pLen - pubLen;
        if (padLen != 0) {
            memset(outBuf, 0, padLen);
        }
        *outLenPtr = BN_bn2bin(&secret, (char *)outBuf + padLen) + padLen;
        ret = 0;
    }

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }
    BN_free(&peerPub);
    BN_free(&secret);

    return ret;
}

/* Without a modular exponentiation method, info 258 is "-". */
extern char D_0071D3D8[];

// src: OPENBN ref/rcom-1.1.0/pk_dh_compute.c pk_dh_sslc_get
#line 97

int pk_dh_sslc_get(PK_CTX *ctxArg, int type, void *which, void *out) {
    DhImpl *dh;
    unsigned char *buf;
    int pLen;
    R_EITEM *item;
    void *ptr;

    if (ctxArg == 0 || ctxArg->impl == 0) {
        return 2;
    }
    dh = ctxArg->impl;

    if (type == 257) {
        item = (R_EITEM *)out;
        if (item == 0) {
            return 2;
        }

        if (which == (void *)4) {
            ptr = &dh->privKey;
        } else if (which == (void *)3 && (dh->flags & 0x2)) {
            ptr = &dh->pubKey;
        } else if (which == (void *)1) {
            ptr = &dh->p;
        } else if (which == (void *)2) {
            ptr = &dh->g;
        } else {
            return 2;
        }

        if (ptr == 0) {
            return 3;
        }

        pLen = (BN_num_bits(ptr) + 7) / 8;
        if ((buf = (unsigned char *)R_malloc(pLen)) == 0) {
            return 1;
        }

        BN_bn2bin(ptr, buf);
        R_EITEM_set(item, 18, (int)which, buf, pLen, 0);
        item->flags = item->flags | 2;
        item->type = 2;
        return 0;
    } else if (type == 258) {
        {
            BN_ME_CTX *c = (BN_ME_CTX *)dh->modExpCtx;
            if (c == 0 || c->meth == 0) {
                *(void **)out = D_0071D3D8 /* "-" */;
            } else {
                *(void **)out = c->meth->name;
            }
        }
        return 0;
    } else if (type == 259) {
        *(int *)out = (BN_num_bits(&dh->p) + 7) / 8;
    }

    return 0;
}
