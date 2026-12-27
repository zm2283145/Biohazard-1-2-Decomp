// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00B9EC90.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_UTCTIME_check.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EC90.c. */

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;

/* @bug: the tests after each step use > where >= is needed, so a string that ends early is read one byte past its
   end (as SSLeay 0.9.1b does). */
// src: PES6 src/overlays/https/func_00B9EC90.c func_00B9EC90
int ASN1_UTCTIME_check(ASN1_STRING *d) {
    /* min is initialized to {0, 1, 1, 0, 0, 0, 0, 0}. */
    extern int D_00715330[8];
    /* max is initialized to {99, 12, 31, 23, 59, 59, 12, 59}. */
    extern int D_00715350[8];
    char *a;
    int n;
    int i;
    int l;
    int o;
    if (d->type != 23) {
        return 0;
    }
    l = d->length;
    a = (char *)d->data;
    o = 0;
    if (l < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && (((a[o] == 'Z') || (a[o] == '+')) || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = a[o] - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = ((n * 10) + a[o]) - '0';
        if ((++o) > l) {
            goto err;
        }
        if ((n < D_00715330[i]) || (n > D_00715350[i])) {
            goto err;
        }
    }

    if (a[o] == 'Z') {
        o++;
    } else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if ((o + 4) > l) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = ((n * 10) + a[o]) - '0';
            if ((n < D_00715330[i]) || (n > D_00715350[i])) {
                goto err;
            }
            o++;
        }
    }
    return o == l;
err:
    return 0;
}

unsigned int D_00715330[8] = {
    0x00000000U, 0x00000001U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00715350[8] = {
    0x00000063U, 0x0000000CU, 0x0000001FU, 0x00000017U, 0x0000003BU, 0x0000003BU, 0x0000000CU, 0x0000003BU,
};
