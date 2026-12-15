// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BE2708.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_PUBKEY_get: the key a public key info record holds, decoded on first use and cached.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE2708.c. */

#include "nethttp/sslc/err.h"

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st {
    unsigned int length;
    unsigned char reserved_04[4];
    unsigned char *data;
} ASN1_STRING;

typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;

typedef struct dsa_st {
    unsigned char reserved_00[8];
    int write_params;
    unsigned char reserved_0c[32];
} DSA;

extern DSA *d2i_DSAparams(DSA **a, unsigned char **pp, long long length);

extern int OBJ_obj2nid(ASN1_OBJECT *o);

typedef struct evp_pkey_st {
    int type;
    unsigned char reserved_04[8];
    union {
        char *ptr;
        struct rsa_st *rsa;
        struct dsa_st *dsa;
        struct dh_st *dh;
    } pkey;
    int save_parameters;
    unsigned char reserved_14[4];
} EVP_PKEY;

extern void EVP_PKEY_free(EVP_PKEY *pkey);

extern EVP_PKEY *d2i_PublicKey(int type, EVP_PKEY **a, unsigned char **pp, long long length);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

typedef struct X509_pubkey_st {
    X509_ALGOR *algor;
    ASN1_STRING *public_key;
    struct evp_pkey_st *pkey;
} X509_PUBKEY;

// src: PES6 src/overlays/https/func_00BE2708.c func_00BE2708
EVP_PKEY *X509_PUBKEY_get(X509_PUBKEY *key) {
    EVP_PKEY *ret = (void *)0;
    unsigned long long j;
    int type;
    unsigned char *p;
    X509_ALGOR *a;
    if (key == ((void *)0)) {
        goto err;
    }
    if (key->pkey != ((void *)0)) {
        return key->pkey;
    }
    if (key->public_key == ((void *)0)) {
        goto err;
    }
    type = OBJ_obj2nid(key->algor->algorithm);
    p = key->public_key->data;
    j = key->public_key->length;
    if ((ret = d2i_PublicKey(type, (void *)0, &p, j)) == ((void *)0)) {
        ERR_put_error(11, 209, 152, (void *)0, 0);
        goto err;
    }
    ret->save_parameters = 0;
    a = key->algor;
    if (ret->type == 116) {
        if (a->parameter->type == 16) {
            ret->pkey.dsa->write_params = 0;
            p = a->parameter->value.sequence->data;
            j = a->parameter->value.sequence->length;
            if (!d2i_DSAparams(&ret->pkey.dsa, &p, j)) {
                goto err;
            }
        }
        ret->save_parameters = 1;
    }
    key->pkey = ret;
    return ret;
err:
    if (ret != ((void *)0)) {
        EVP_PKEY_free(ret);
    }

    return (void *)0;
}
