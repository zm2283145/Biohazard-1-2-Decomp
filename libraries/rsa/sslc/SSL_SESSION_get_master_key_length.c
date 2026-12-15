// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > SSL_SESSION_get_master_key_length.c */
/* NETHTTP.BIN: small getters of SSL-C's digests and sessions.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c. */

typedef struct {
    /* 0x00 */ int type;
    /* 0x04 */ int pkey_type;
    /* 0x08 */ int md_size;
    /* 0x0C */ char unk_0C[0x28];
    /* 0x34 */ int block_size;
} EVP_MD;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ int master_key_length;
    /* 0x14 */ char unk_14[0x80];
    /* 0x94 */ void *peer;
} SSL_SESSION;

// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int SSL_SESSION_get_master_key_length(const SSL_SESSION *s) {
    return s->master_key_length;
}

// src: DW4 src/cri/adxb.c ADXB_GetLpEndOfst
int EVP_MD_block_size(const EVP_MD *md) {
    return md->block_size;
}

// src: DW4 src/cri/adxb.c ADXB_GetStat
int EVP_MD_pkey_type(const EVP_MD *md) {
    return md->pkey_type;
}

// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
void *SSL_SESSION_get_peer_certificate(const SSL_SESSION *s) {
    return s->peer;
}

// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
int EVP_MD_size(const EVP_MD *md) {
    return md->md_size;
}
