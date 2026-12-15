// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BDFA28.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_add_entry: inserts a copy of a name entry, joining or opening a set.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFA28.c. */

#include "nethttp/sslc/err.h"

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern int sk_insert(STACK *sk, char *data, int where);

typedef struct X509_name_entry_st {
    unsigned char reserved_00[12];
    int set;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_00[4];
    STACK *entries;
    int modified;
    unsigned char reserved_0c[12];
} X509_NAME;

extern X509_NAME_ENTRY *X509_NAME_ENTRY_dup(X509_NAME_ENTRY *ne);

extern void X509_NAME_ENTRY_free(X509_NAME_ENTRY *a);

/* @bug: when a new set is opened, the renumbering raises the inserted entry and leaves out the last one. SSLeay does
   the same. */
// src: PES6 src/overlays/https/func_00BDFA28.c func_00BDFA28
int X509_NAME_add_entry(X509_NAME *name, X509_NAME_ENTRY *ne, int loc, int set) {
    X509_NAME_ENTRY *new_name = (void *)0;
    int n;
    int i;
    int inc;
    STACK *sk;
    if (name == ((void *)0)) {
        return 0;
    }
    sk = name->entries;
    n = sk->num;
    if (loc > n) {
        loc = n;
    } else if (loc < 0) {
        loc = n;
    }
    name->modified = 1;
    if (set == (-1)) {
        if (loc == 0) {
            set = 0;
            inc = 1;
        } else {
            set = ((X509_NAME_ENTRY *)sk->data[loc - 1])->set;
            inc = 0;
        }
    } else {
        if (loc >= n) {
            if (loc != 0) {
                set = ((X509_NAME_ENTRY *)sk->data[loc - 1])->set + 1;
            } else {
                set = 0;
            }
        } else {
            set = ((X509_NAME_ENTRY *)sk->data[loc])->set;
        }
        inc = (set == 0) ? (1) : (0);
    }
    if ((new_name = X509_NAME_ENTRY_dup(ne)) == ((void *)0)) {
        goto err;
    }
    new_name->set = set;
    if (!sk_insert(sk, (char *)new_name, loc)) {
        ERR_put_error(11, 227, 1 | 32, (void *)0, 0);
        goto err;
    }
    if (inc) {
        n = sk->num;
        for (i = loc + 1; i < n; i++) {
            ((X509_NAME_ENTRY *)sk->data[i - 1])->set += 1;
        }
    }
    return 1;
err:
    if (new_name != ((void *)0)) {
        X509_NAME_ENTRY_free(new_name);
    }

    return 0;
}
