// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > misc_small.c */
/* NETHTTP.BIN: small functions of RSA SSL-C 2.1.0 and RCOM. Only the members used here are declared. */

/* A cipher suite of SSL-C. */
struct SslCipher {
    /* 0x00 */ int valid;
    /* 0x04 */ const char *name;
    /* 0x08 */ unsigned long id;
};

/* A public-key context of RCOM: its method comes first. */
struct PkCtx;

struct PkMeth {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ int (*decrypt)(struct PkCtx *, int op, void *, void *, void *, void *, void *, void *);
    /* 0x10 */ int (*get)(struct PkCtx *, int op, void *, void *, void *, void *);
};

struct PkCtx {
    /* 0x00 */ struct PkMeth *meth;
};

/* A BER item, as far as linking one under another goes. */
struct BerItem {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ unsigned long flags;
    /* 0x18 */ struct BerItem *parent;
    /* 0x1C */ struct BerItem *next;
    /* 0x20 */ struct BerItem *child;
};

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_ciph.c SSL_CIPHER_get_id
long SSL_CIPHER_get_id(struct SslCipher *c) {
    if (c == 0) {
        return -1;
    }
    return c->id & 0xffffff;
}

int PK_priv_dec(struct PkCtx *ctx, void *a, void *b, void *c, void *d, void *e, void *f) {
    return ctx->meth->decrypt(ctx, 2, a, b, c, d, e, f);
}

int PK_get_pubkey(struct PkCtx *ctx, void *a, void *b, void *c, void *d) {
    return ctx->meth->get(ctx, 8, a, b, c, d);
}

/* Links sub under item, which has to be of a kind that holds items. */
// src: OPENBN ref/rcom-1.1.0/ber_under.c BER_ITEMS_under
int BER_ITEMS_under(struct BerItem *item, struct BerItem *sub) {
    if (!(item->flags & 0x2400000000UL)) {
        return 4;
    }
    sub->parent = item;
    sub->next = item->child;
    item->child = sub;
    ((unsigned char *)&item->flags)[6] |= 8; /* match: a byte store into the flags */
    return 0;
}
