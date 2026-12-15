// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDF8E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_get_entry: the name entry at an index, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF8E0.c. */

#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef struct X509_name_entry_st {
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;

// src: PES6 src/overlays/https/func_00BDF8E0.c func_00BDF8E0
X509_NAME_ENTRY *X509_NAME_get_entry(X509_NAME *name, int loc) {
    if (((name == ((void *)0)) || (name->entries->num <= loc)) || (loc < 0)) {
        return (void *)0;
    } else {
        return (X509_NAME_ENTRY *)name->entries->data[loc];
    }
}
