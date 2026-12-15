// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BA0B60.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_TYPE_component_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0B60.c. */

#include "http/ssleay_091b_types.h"

extern void ASN1_OBJECT_free(ASN1_OBJECT *a);

extern void ASN1_STRING_free(ASN1_STRING *a);

// src: PES6 src/overlays/https/func_00BA0B60.c func_00BA0B60
void ASN1_TYPE_component_free(ASN1_TYPE *a) {
    if (a == 0) {
        return;
    }
    if (a->value.ptr != 0) {
        switch (a->type) {
        case 6:
            ASN1_OBJECT_free(a->value.object);
            break;

        case 2:

        case 2 + 0x100:

        case 3:

        case 4:

        case 16:

        case 17:

        case 18:

        case 19:

        case 20:

        case 21:

        case 22:

        case 23:

        case 24:

        case 25:

        case 26:

        case 27:

        case 28:

        case 30:
            ASN1_STRING_free((ASN1_STRING *)a->value.ptr);
            break;

        default:
            break;
        }

        a->type = 0;
        a->value.ptr = (void *)0;
    }
}
