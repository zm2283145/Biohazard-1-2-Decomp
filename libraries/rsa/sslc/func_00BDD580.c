// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > rsa > sslc > func_00BDD580.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_STORE_add_lookup: the store's lookup for a method, adding one on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD580.c. */

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern int sk_push(STACK *st, char *data);

typedef struct x509_lookup_method_st X509_LOOKUP_METHOD;

typedef struct x509_store_st {
    unsigned char reserved_00[8];
    STACK *get_cert_methods;
    unsigned char reserved_0c[20];
} X509_STORE;

typedef struct x509_lookup_st {
    unsigned char reserved_00[8];
    X509_LOOKUP_METHOD *method;
    unsigned char reserved_0c[4];
    X509_STORE *store_ctx;
} X509_LOOKUP;

extern X509_LOOKUP *X509_LOOKUP_new(X509_LOOKUP_METHOD *method);

extern void X509_LOOKUP_free(X509_LOOKUP *ctx);

// src: PES6 src/overlays/https/func_00BDD580.c func_00BDD580
X509_LOOKUP *X509_STORE_add_lookup(X509_STORE *v, X509_LOOKUP_METHOD *m) {
    int i;
    STACK *sk;
    X509_LOOKUP *lu;
    sk = v->get_cert_methods;
    for (i = 0; i < sk->num; i++) {
        lu = (X509_LOOKUP *)sk->data[i];
        if (m == lu->method) {
            return lu;
        }
    }

    lu = X509_LOOKUP_new(m);
    if (lu == ((void *)0)) {
        return (void *)0;
    } else {
        lu->store_ctx = v;
        if (sk_push(v->get_cert_methods, (char *)lu)) {
            return lu;
        } else {
            X509_LOOKUP_free(lu);
            return (void *)0;
        }
    }
}
