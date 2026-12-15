// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEDB8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_pack_type_by_NID: the packing type registered for an extension identifier; 1 when unknown.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEDB8.c. */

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

extern X509_EXTENSION_METHOD *find_by_nid(int nid);

// src: PES6 src/overlays/https/func_00BDEDB8.c func_00BDEDB8
int X509v3_pack_type_by_NID(int nid) {
    X509_EXTENSION_METHOD *x;
    x = find_by_nid(nid);
    if (x == 0) {
        return 1;
    } else {
        return x->pack_type;
    }
}
