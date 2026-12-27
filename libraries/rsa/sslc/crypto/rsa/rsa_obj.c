// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > crypto > rsa > rsa_obj.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj.c).
   RSA_new, RSA_set_default_meth, RSA_get and RSA_size: SSL-C's RSA object, whose values live in an R_EITEMS list. */

/* the donor headers' and sources' names for these */
#define rsa_default_meth_hook D_00718718
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

extern PK_METH *(*rsa_default_meth_hook)(void);

PK_METH *(*D_00718718)(void) = (PK_METH *(*)(void))PK_METH_rsa_pkcs1_SSLv23;

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_new
RSA *RSA_new(void) {
    return RSA_new_meth((*rsa_default_meth_hook)());
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_set_default_meth
void RSA_set_default_meth(PK_METH *(*fn)(void)) {
    rsa_default_meth_hook = fn;
}

/* ---- accessor eitems ---- */
/* @bug: it returns 0, success, also when the value is missing. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_get
int RSA_get(RSA *r, int component, unsigned char **data, int *len) {
    int result = 0;
    R_EITEM *item;

    result = R_EITEMS_find_item(r->eitems, 16, component, 0, &item, 0);
    if (item != 0) {
        if (data != 0) {
            *data = item->data;
        }
        if (len != 0) {
            *len = item->length;
        }
        return 0;
    } else {
        if (data != 0) {
            *data = 0;
        }
        if (len != 0) {
            *len = 0;
        }
        return 0;
    }
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_size
int RSA_size(RSA *r) {
    int result = 0;
    R_EITEM *item = 0;
    int index = 0;

    R_EITEMS_find_item(r->eitems, 16, 16, &index, &item, 0);
    if (item != 0) {
        result = item->length;
        if (item->data[0] == 0) {
            result -= 1;
        }
    }
    return result;
}
