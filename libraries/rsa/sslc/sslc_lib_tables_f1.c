// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 ONLY | libraries > rsa > sslc > sslc_lib_tables_f1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, RCOM, and libhttp cipher, vtable, and string tables. */
// src: OPENBN ref/sslc-2.1.0 SSL-C / RCOM / libhttp tables

extern char D_0071DBA0[];

int pk_unimplemented();

unsigned int D_00718550[6] = {
    (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, (unsigned int)pk_unimplemented, 0x00000000U,
};

/* The first text of s3_lib.c. The file has jump tables (ssl3_ctrl), which start on 16 bytes, so its read-only data
   does too. */
char D_0071DBA0[40] __attribute__((aligned(16))) = "SSLv3 part of SSL-C 2.1.0 06-Mar-2001";

unsigned int D_00718C30[2] = {
    (unsigned int)D_0071DBA0, 0x00000000U,
};
