// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > func_00B9F740.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_add_error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F740.c. */

extern int sprintf(char *, const char *, ...);

extern void ERR_add_error_data(int num, ...);



extern char D_0071B308[];

extern char D_0071B318[];

char D_0071B2F8[8] = "%lu";

char D_0071B300[48] =
    "%d\0\0\0\0\0\0"
    "address=\0\0\0\0\0\0\0\0"
    " offset=";

// src: PES6 src/overlays/https/func_00B9F740.c func_00B9F740
void asn1_add_error(unsigned char *address, int offset) {
    char buf1[16];
    char buf2[16];
    sprintf(buf1, D_0071B2F8 /* "%lu" */, (unsigned long)address);
    sprintf(buf2, D_0071B300 /* "%d" */, offset);
    ERR_add_error_data(4, D_0071B308 /* "address=" */, buf1, D_0071B318 /* " offset=" */, buf2);
}
