// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDF848.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_get_index_by_OBJ: the index of the next name entry with this object after lastpos, or -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF848.c. */

#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

extern int OBJ_cmp(ASN1_OBJECT *a, ASN1_OBJECT *b);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    unsigned char reserved_0008[8];
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;

// src: PES6 src/overlays/https/func_00BDF848.c func_00BDF848
int X509_NAME_get_index_by_OBJ(X509_NAME *name, ASN1_OBJECT *obj, int lastpos) {
    int n;
    X509_NAME_ENTRY *ne;
    STACK *sk;
    if (name == ((void *)0)) {
        return -1;
    }
    if (lastpos < 0) {
        lastpos = -1;
    }
    sk = name->entries;
    n = sk->num;
    for (lastpos++; lastpos < n; lastpos++) {
        ne = (X509_NAME_ENTRY *)sk->data[lastpos];
        if (OBJ_cmp(ne->object, obj) == 0) {
            return lastpos;
        }
    }

    return -1;
}
