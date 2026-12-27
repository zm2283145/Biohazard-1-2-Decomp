// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > rsa > sslc > obj_001530E0.gcc_17.c */
/* NETHTTP.BIN: SSL-C's X509_get_default_cert_area: returns a fixed string.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c. */

char D_0071F9D0[16] = "/usr/local/ssl";

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
char *X509_get_default_cert_area(void) {
    return D_0071F9D0;
}
