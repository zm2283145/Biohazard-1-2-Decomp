// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > crypto_bridge.c */
/* NETHTTP.BIN: RSA's SSL-C, the layer that runs the RCOM crypto component's digests, ciphers and public keys behind
   one context type. Names from the game's symbol lists. Structs and members are named by what the code does with
   them; no header of this layer exists in any source this decomp may use. */

#include <string.h>
#define ERR_FAILED 0x2711
#define ERR_NO_MEMORY 0x2715
#define ERR_NO_ITEM 0x2718
#define ERR_BAD_ITEM 0x271B
#define ERR_NO_PARAMS 0x2721
#define ERR_NO_CTX 0x2722
#define ERR_BAD_KEY_LENGTH 0x2726

typedef struct {
    unsigned int len;           /* 0x00 */
    unsigned char *data;        /* 0x04 */
} KeyItem;

typedef struct {
    char unk00[0x10];
    int unk10;                  /* 0x10 must be 1 for an RSA key */
} ParamValue;

typedef struct {
    char unk00[0x20];
    void *(*get)(void);         /* 0x20 returns the algorithm (an EVP_MD or an EVP_CIPHER) */
} CryptoMethod;

typedef struct {
    int nid;                    /* 0x00 */
    int block_size;             /* 0x04 */
    int key_len;                /* 0x08 */
    int iv_len;                 /* 0x0C */
} Cipher;

typedef struct {
    Cipher *cipher;             /* 0x00 */
    char unk04[0x7C];
    int key_len;                /* 0x80 */
    char unk84[4];
    char unk88[8];              /* 0x88 */
} CipherCtx;

/* An HMAC context, whose first two words also serve a plain digest. */
typedef struct {
    void *md;                   /* 0x00 */
    void *md_ctx;               /* 0x04 */
} DigestCtx;

typedef struct {
    char unk00[4];
    CryptoMethod *method;       /* 0x04 */
    char unk08[0xC];
    int type;                   /* 0x14 3: HMAC */
    char unk18[4];
    void *data;                 /* 0x1C a DigestCtx, a CipherCtx or a public key context */
} CryptoCtx;

int EVP_DigestInit(void *md_ctx, void *md);

int HMAC_Init(void *ctx, void *key, int len, void *md);

void *HMAC_new(void);

void HMAC_free(void *ctx);

CipherCtx *EVP_CIPHER_CTX_new(void);

void EVP_CIPHER_CTX_free(void *ctx);

int EVP_CIPHER_CTX_init(void *ctx);

void *R_rand_get_default(void);

int R_EITEMS_add(void *items, int a, int b, int c, void *value, int d, int e);

int R_EITEMS_find_item(void *items, int a, int b, void **c, ParamValue **value, int d);

void *PK_METH_rsa_pkcs1(void);

int PK_CTX_set(void *ctx, void *method, void *items, int a, int b);

int PK_phase1(void *ctx, int a);

int PK_phase2(void *ctx, unsigned char *out, unsigned int *out_len, unsigned int max, unsigned char *peer,
              unsigned int peer_len, int a);

int PK_get_info(void *ctx, int what, int a, unsigned int *value);

int PK_get_pubkey(void *ctx, unsigned char *out, unsigned int *out_len, unsigned int max, int a);

int crypto_sslc_digest_init(CryptoCtx *ctx, KeyItem *key) {
    int ret = 0;
    int len;
    void *data;

    if (EVP_DigestInit(((DigestCtx *)ctx->data)->md_ctx, ((DigestCtx *)ctx->data)->md) == 0) {
        ret = ERR_FAILED;
    } else if (ctx->type == 3) {
        data = 0;
        len = 0;
        if (key != 0) {
            len = key->len;
            if (key->len > 0x40) {
                ret = ERR_BAD_KEY_LENGTH;
                goto end;
            }
            data = key->data;
        }
        ret = 0;
        if (HMAC_Init(ctx->data, data, len, ((DigestCtx *)ctx->data)->md) == 0) {
            ret = ERR_FAILED;
        }
    }
end:
    return ret;
}

int crypto_sslc_dh_key_exch_phase_1(CryptoCtx *ctx, unsigned char *out, unsigned int *out_len) {
    unsigned int need;
    int ret;
    int i;
    int j;
    int pad;

    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
    } else {
        ret = PK_phase1(ctx->data, 0);
        if (ret == 0) {
            ret = PK_get_info(ctx->data, 0x103, 0, &need);
            if (ret == 0) {
                ret = PK_get_pubkey(ctx->data, out, out_len, need, 0);
                if (ret == 0) {
                    if (*out_len < need) {
                        /* pad the key with leading zeros up to the full length */
                        pad = need - *out_len;
                        for (i = need - 1, j = *out_len - 1; i >= pad; i--, j--) {
                            out[i] = out[j];
                        }
                        for (; i >= 0; i--) {
                            out[i] = 0;
                        }
                        *out_len = need;
                    } else {
                        ret = need < *out_len ? ERR_FAILED : 0;
                    }
                }
            }
        }
    }
    return ret;
}

int crypto_sslc_dh_key_exch_phase_2(CryptoCtx *ctx, unsigned char *peer, unsigned int len, unsigned char *out,
                                    unsigned int *out_len) {
    unsigned int need;
    int ret;
    int i;
    int j;
    int pad;

    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
    } else {
        ret = PK_get_info(ctx->data, 0x103, 0, &need);
        if (ret == 0) {
            if (need != len) {
                ret = ERR_FAILED;
            } else {
                ret = PK_phase2(ctx->data, out, out_len, len, peer, len, 0);
                if (ret != 0) {
                    ret = ERR_FAILED;
                } else if (*out_len < need) {
                    pad = len - *out_len;
                    for (i = len - 1, j = *out_len - 1; i >= pad; i--, j--) {
                        out[i] = out[j];
                    }
                    for (; i >= 0; i--) {
                        out[i] = 0;
                    }
                    *out_len = len;
                } else {
                    ret = need < *out_len ? ERR_FAILED : 0;
                }
            }
        }
    }
    return ret;
}

/* match: the four initialisers leave through one `end` label while the success path returns directly; without that
   the compiler merges the two exits and the code is two instructions shorter. */
int crypto_sslc_rsa_public_encrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

int crypto_sslc_rsa_public_decrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

int crypto_sslc_rsa_private_encrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

int crypto_sslc_rsa_private_decrypt_init(CryptoCtx *ctx, void *params) {
    void *found = 0;
    ParamValue *value;
    int ret;

    if (params == 0) {
        ret = ERR_NO_PARAMS;
        goto end;
    }
    if (ctx->data == 0) {
        ret = ERR_NO_CTX;
        goto end;
    }
    ret = R_EITEMS_add(params, 1, 2, 0, R_rand_get_default(), 0, 0);
    if (ret != 0) {
        goto end;
    }
    ret = R_EITEMS_find_item(params, 0x10, 0x1001, &found, &value, 0);
    if (ret != 0) {
        goto end;
    }
    if (value == 0) {
        ret = ERR_NO_ITEM;
        goto end;
    }
    if (value->unk10 != 1) {
        ret = ERR_BAD_ITEM;
        goto end;
    }
    return PK_CTX_set(ctx->data, PK_METH_rsa_pkcs1(), params, 0, 0);
end:
    return ret;
}

int crypto_sslc_cipher_ctx_init(CryptoCtx *ctx);

int crypto_sslc_3des_ctx_init(CryptoCtx *ctx) {
    int ret = crypto_sslc_cipher_ctx_init(ctx);

    if (ret == 0) {
        ((CipherCtx *)ctx->data)->cipher->key_len = 0x18;
        ((CipherCtx *)ctx->data)->key_len = 0x18;
        ((CipherCtx *)ctx->data)->cipher->iv_len = 8;
    }
    return ret;
}

int crypto_sslc_cipher_ctx_init(CryptoCtx *ctx) {
    if (ctx->data != 0) {
        EVP_CIPHER_CTX_free(ctx->data);
        ctx->data = 0;
    }
    ctx->data = EVP_CIPHER_CTX_new();
    if (ctx->data == 0) {
        return ERR_NO_MEMORY;
    }
    if ((((CipherCtx *)ctx->data)->cipher = ctx->method->get()) == 0) {
        return ERR_FAILED;
    }
    return EVP_CIPHER_CTX_init(ctx->data) ? 0 : ERR_FAILED;
}

int crypto_sslc_cipher_get_info(CryptoCtx *ctx, int id, void *out) {
    int ret = 0;

    if (id == 1) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->key_len;
    } else if (id == 5) {
        *(int *)out = ((CipherCtx *)ctx->data)->key_len;
    } else if (id == 6) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->iv_len;
    } else if (id == 0xA) {
        *(int *)out = ((CipherCtx *)ctx->data)->cipher->block_size;
    } else if (id == 8) {
        memcpy(out, ((CipherCtx *)ctx->data)->unk88, 8);
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

int crypto_sslc_cipher_set_info(CryptoCtx *ctx, int id, void *in) {
    int ret = 0;

    if (id == 1) {
        ((CipherCtx *)ctx->data)->cipher->key_len = *(int *)in;
    } else if (id == 5) {
        ((CipherCtx *)ctx->data)->key_len = *(int *)in;
    } else if (id == 6) {
        ((CipherCtx *)ctx->data)->cipher->iv_len = *(int *)in;
    } else if (id == 0xA) {
        ((CipherCtx *)ctx->data)->cipher->block_size = *(int *)in;
    } else if (id == 8) {
        memcpy(((CipherCtx *)ctx->data)->unk88, in, 8);
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

int crypto_sslc_des_ctx_init(CryptoCtx *ctx) {
    int ret = crypto_sslc_cipher_ctx_init(ctx);

    if (ret == 0) {
        ((CipherCtx *)ctx->data)->cipher->key_len = 8;
        ((CipherCtx *)ctx->data)->key_len = 8;
        ((CipherCtx *)ctx->data)->cipher->iv_len = 8;
    }
    return ret;
}

int crypto_sslc_digest_ctx_init(CryptoCtx *ctx) {
    int ret;

    if (ctx->data != 0) {
        HMAC_free(ctx->data);
        ctx->data = 0;
    }
    ctx->data = HMAC_new();
    if (ctx->data == 0) {
        ret = ERR_NO_MEMORY;
    } else {
        ret = (((DigestCtx *)ctx->data)->md = ctx->method->get()) ? 0 : ERR_FAILED;
    }
    return ret;
}

int crypto_sslc_null_cipher_get_info(CryptoCtx *ctx, int id, int *out) {
    int ret = 0;

    if (id == 1 || id == 5 || id == 6 || id == 8 || id == 7) {
        *out = 0;
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}

int crypto_sslc_null_cipher_set_info(CryptoCtx *ctx, int id) {
    int ret = 0;

    if (id != 1 && id != 5 && id != 6 && id != 8 && id != 7) {
        ret = ERR_NO_CTX;
    }
    return ret;
}

int crypto_sslc_null_key_exch_get_info(CryptoCtx *ctx, int id, int *out) {
    int ret = 0;

    if (id == 1) {
        *out = 0;
    } else {
        ret = ERR_NO_CTX;
    }
    return ret;
}
