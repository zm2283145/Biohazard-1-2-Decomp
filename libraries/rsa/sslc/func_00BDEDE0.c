// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEDE0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   find_by_nid: the registered extension method for an identifier, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEDE0.c. */

#include "http/ssleay_091b_types.h"

extern int sk_find(STACK *st, char *data);

typedef struct x509_extension_method_st {
    int nid;
    int data_type;
    int pack_type;
    void (*ex_clear)();
    int (*ex_get_bool)();
    int (*ex_set_bool)();
    int (*ex_get_str)();
    int (*ex_set_str)();
    char *(*ex_get_struct)();
    int (*ex_set_struct)();
    int (*a2i)();
    int (*i2a)();
} X509_EXTENSION_METHOD;

extern STACK *extensions[];

// src: PES6 src/overlays/https/func_00BDEDE0.c func_00BDEDE0
X509_EXTENSION_METHOD *find_by_nid(int nid) {
    X509_EXTENSION_METHOD x;
    int i;
    x.nid = nid;
    if (extensions[0] == 0) {
        return (void *)0;
    }
    i = sk_find(extensions[0], (char *)(&x));
    if (i < 0) {
        return (void *)0;
    } else {
        return (X509_EXTENSION_METHOD *)extensions[0]->data[i];
    }
}

STACK *extensions[2] = {
    0, 0,
};
