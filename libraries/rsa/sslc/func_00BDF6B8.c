// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDF6B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_get_text_by_NID: copies the text of a name entry by numeric identifier; -1 when absent.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF6B8.c. */

#include "http/ssl_records.h"

extern ASN1_OBJECT *OBJ_nid2obj(int n);

extern int X509_NAME_get_text_by_OBJ(X509_NAME *name, ASN1_OBJECT *obj, char *buf, int len);

// src: PES6 src/overlays/https/func_00BDF6B8.c func_00BDF6B8
int X509_NAME_get_text_by_NID(X509_NAME *name, int nid, char *buf, int len) {
    ASN1_OBJECT *obj;
    obj = OBJ_nid2obj(nid);
    if (obj == 0) {
        return -1;
    }
    return X509_NAME_get_text_by_OBJ(name, obj, buf, len);
}
