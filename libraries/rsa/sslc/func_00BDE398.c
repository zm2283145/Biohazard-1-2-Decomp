// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BDE398.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_oneline: formats a name as /type=value pairs, escaping unprintable bytes, into buf or a new buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE398.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"


typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");


extern void *memcpy(void *, const void *, size_t);

extern size_t strlen_call(const char *);

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern BUF_MEM *BUF_MEM_new(void);

extern void BUF_MEM_free(BUF_MEM *a);

extern int BUF_MEM_grow(BUF_MEM *str, int len);

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern int i2t_ASN1_OBJECT(char *buf, int buf_len, ASN1_OBJECT *a);

extern char *OBJ_nid2sn(int n);

extern int OBJ_obj2nid(ASN1_OBJECT *o);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;

char D_00719AC0[17] = "0123456789ABCDEF";

char D_0071FA30[144] =
    "NO X509_NAME\0\0\0\0"
    "X509 part of SSL-C 2.1.0 06-Mar-2001\0\0\0\0"
    "./crypto/x509/../../crypto/x509/x509_vfy.c\0\0\0\0\0\0"
    "./crypto/asn1/../../crypto/asn1/x_crl.c";

// src: PES6 src/overlays/https/func_00BDE398.c func_00BDE398
char *X509_NAME_oneline(X509_NAME *a, char *buf, int len) {
    X509_NAME_ENTRY *ne;
    unsigned int i;
    int n;
    int lold;
    int l;
    int l1;
    int l2;
    int num;
    int j;
    int type;
    char *s;
    char *p;
    unsigned char *q;
    BUF_MEM *b = (void *)0;

    int gs_doit[4];
    char tmp_buf[80];
    if (a == ((void *)0)) {
        return D_0071FA30;
    }
    if (buf == ((void *)0)) {
        if ((b = BUF_MEM_new()) == ((void *)0)) {
            goto err;
        }
        if (!BUF_MEM_grow(b, 200)) {
            goto err;
        }
        b->data[0] = '\0';
        len = 200;
    }
    len--;
    l = 0;
    for (i = 0; ((int)i) < a->entries->num; i++) {
        ne = (X509_NAME_ENTRY *)a->entries->data[i];
        n = OBJ_obj2nid(ne->object);
        if ((n == 0) || ((s = OBJ_nid2sn(n)) == ((void *)0))) {
            i2t_ASN1_OBJECT(tmp_buf, sizeof(tmp_buf), ne->object);
            s = tmp_buf;
        }
        l1 = strlen_call(s);
        type = ne->value->type;
        num = ne->value->length;
        q = ne->value->data;
        if ((type == 27) && ((num % 4) == 0)) {
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 0)));
            for (j = 0; j < num; j++) {
                if (q[j] != 0) {
                    gs_doit[j & 3] = 1;
                }
            }

            if ((gs_doit[0] | gs_doit[1]) | gs_doit[2]) {
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
            } else {
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = 0));
                gs_doit[3] = 1;
            }
        } else {
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
        }
        for (l2 = (j = 0); j < num; j++) {
            if (!gs_doit[j & 3]) {
                continue;
            }
            l2++;
            if ((q[j] < ' ') || (q[j] > '~')) {
                l2 += 3;
            }
        }

        lold = l;
        l += ((1 + l1) + 1) + l2;
        if (b != ((void *)0)) {
            if (!BUF_MEM_grow(b, l + 1)) {
                goto err;
            }
            p = &b->data[lold];
        } else if (l > len) {
            break;
        } else {
            p = &buf[lold];
        }
        *(p++) = '/';
        memcpy(p, s, (unsigned int)l1);
        p += l1;
        *(p++) = '=';
        q = ne->value->data;
        for (j = 0; j < num; j++) {
            if (!gs_doit[j & 3]) {
                continue;
            }
            n = q[j];
            if ((n < ' ') || (n > '~')) {
                *(p++) = '\\';
                *(p++) = 'x';
                *(p++) = D_00719AC0[(n >> 4) & 0x0f];
                *(p++) = D_00719AC0[n & 0x0f];
            } else {
                *(p++) = n;
            }
        }

        *p = '\0';
    }

    if (b != ((void *)0)) {
        p = b->data;
        R_free((char *)((char *)b));
    } else {
        p = buf;
    }
    return p;
err:
    ERR_put_error(11, 230, 1 | 32, (void *)0, 0);

    if (b != ((void *)0)) {
        BUF_MEM_free(b);
    }
    return (void *)0;
}
