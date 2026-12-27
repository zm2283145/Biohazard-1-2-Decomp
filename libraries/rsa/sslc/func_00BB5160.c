// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB5160.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   i2a_ASN1_INTEGER: prints an integer's bytes as hex, with a backslash line break every 35 bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5160.c. */


typedef struct bio_st BIO;

extern int BIO_write(BIO *b, char *data, int len);

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

const char D_0071C1F8[] = "00";

const char D_0071C200[] = "\\\n";

char D_0071C1E0[24] __attribute__((section(".data.D_0071C1E0"))) = "0123456789ABCDEF";

const char *D_00716A00 __attribute__((section(".data.D_00716A00"))) = (const char *)D_0071C1E0;

// src: PES6 src/overlays/https/func_00BB5160.c func_00BB5160
int i2a_ASN1_INTEGER(BIO *bp, ASN1_STRING *a) {
    unsigned int i;
    int n = 0;
    char buf[2];
    if (a == 0) {
        return 0;
    }
    if (a->length == 0) {
        if (BIO_write(bp, D_0071C1F8 /* "00" */, 2) != 2) {
            goto err;
        }
        n = 2;
    } else {
        for (i = 0; i < a->length; i++) {
            if ((i != 0) && ((i % 35) == 0)) {
                if (BIO_write(bp, D_0071C200 /* "\\\n" */, 2) != 2) {
                    goto err;
                }
                n += 2;
            }
            buf[0] = D_00716A00[(((unsigned char)a->data[i]) >> 4) & 0x0f];
            buf[1] = D_00716A00[((unsigned char)a->data[i]) & 0x0f];
            if (BIO_write(bp, buf, 2) != 2) {
                goto err;
            }
            n += 2;
        }
    }
    return n;
err:
    return -1;
}
