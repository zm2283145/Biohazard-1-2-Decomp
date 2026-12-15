// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > SSL_get_rbio.c */
/* NETHTTP.BIN: SSL-C's getters of a connection's two BIOs.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/convjobs.c. */

typedef struct {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *rbio;
    /* 0x10 */ void *wbio;
} SSL;

// src: DW4 src/cri/convjobs.c ADXPD_GetStat
void *SSL_get_rbio(const SSL *s) {
    return s->rbio;
}

// src: DW4 src/cri/convjobs.c ADXPD_GetNumBlk
void *SSL_get_wbio(const SSL *s) {
    return s->wbio;
}
