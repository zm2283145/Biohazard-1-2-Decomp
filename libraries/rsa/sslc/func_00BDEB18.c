// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BDEB18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_create_by_OBJ: builds or fills an extension from its object, critical flag and data.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEB18.c. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;

extern X509_EXTENSION *X509_EXTENSION_new(void);

extern void X509_EXTENSION_free(X509_EXTENSION *a);

extern int X509_EXTENSION_set_object(X509_EXTENSION *ex, ASN1_OBJECT *obj);

extern int X509_EXTENSION_set_critical(X509_EXTENSION *ex, int crit);

extern int X509_EXTENSION_set_data(X509_EXTENSION *ex, ASN1_STRING *data);

// src: PES6 src/overlays/https/func_00BDEB18.c func_00BDEB18
X509_EXTENSION *X509_EXTENSION_create_by_OBJ(X509_EXTENSION **ex, ASN1_OBJECT *obj, int crit, ASN1_STRING *data) {
    X509_EXTENSION *ret;
    if ((ex == ((void *)0)) || ((*ex) == ((void *)0))) {
        if ((ret = X509_EXTENSION_new()) == ((void *)0)) {
            ERR_put_error(11, 222, 1 | 32, (void *)0, 0);
            return (void *)0;
        }
    } else {
        ret = *ex;
    }
    if (!X509_EXTENSION_set_object(ret, obj)) {
        goto err;
    }
    if (!X509_EXTENSION_set_critical(ret, crit)) {
        goto err;
    }
    if (!X509_EXTENSION_set_data(ret, data)) {
        goto err;
    }
    if ((ex != ((void *)0)) && ((*ex) == ((void *)0))) {
        *ex = ret;
    }
    return ret;
err:
    if ((ex == ((void *)0)) || (ret != (*ex))) {
        X509_EXTENSION_free(ret);
    }

    return (void *)0;
}
