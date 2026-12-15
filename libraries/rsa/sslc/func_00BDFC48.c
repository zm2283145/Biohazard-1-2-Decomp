// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDFC48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_ENTRY_create_by_OBJ: builds or fills a name entry from its object and value.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFC48.c. */

#include "http/ssleay_091b_types.h"

typedef struct X509_name_entry_st {
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;

extern X509_NAME_ENTRY *X509_NAME_ENTRY_new(void);

extern void X509_NAME_ENTRY_free(X509_NAME_ENTRY *a);

extern int X509_NAME_ENTRY_set_object(X509_NAME_ENTRY *ne, ASN1_OBJECT *obj);

extern int X509_NAME_ENTRY_set_data(X509_NAME_ENTRY *ne, int type, unsigned char *bytes, int len);

// src: PES6 src/overlays/https/func_00BDFC48.c func_00BDFC48
X509_NAME_ENTRY *X509_NAME_ENTRY_create_by_OBJ(X509_NAME_ENTRY **ne, ASN1_OBJECT *obj, int type, unsigned char *bytes,
                                               int len) {
    X509_NAME_ENTRY *ret;
    if ((ne == 0) || ((*ne) == 0)) {
        if ((ret = X509_NAME_ENTRY_new()) == 0) {
            return (void *)0;
        }
    } else {
        ret = *ne;
    }
    if (!X509_NAME_ENTRY_set_object(ret, obj)) {
        goto err;
    }
    if (!X509_NAME_ENTRY_set_data(ret, type, bytes, len)) {
        goto err;
    }
    if ((ne != 0) && ((*ne) == 0)) {
        *ne = ret;
    }
    return ret;
err:
    if ((ne == 0) || (ret != (*ne))) {
        X509_NAME_ENTRY_free(ret);
    }

    return (void *)0;
}
