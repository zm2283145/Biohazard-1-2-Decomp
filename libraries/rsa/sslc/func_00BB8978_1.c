// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > func_00BB8978_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_REVOKED_cmp: orders revoked certificates by serial number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/sn_cmp.c. */

typedef struct {
    const char *serialNumber, *revocationDate;
} X509_REVOKED;

extern int ASN1_STRING_cmp(const char *, const char *);

// src: PES6 src/overlays/https/sn_cmp.c sn_cmp
int X509_REVOKED_cmp(X509_REVOKED **ap, X509_REVOKED **bp) {
    return ASN1_STRING_cmp((*ap)->serialNumber, (*bp)->serialNumber);
}
