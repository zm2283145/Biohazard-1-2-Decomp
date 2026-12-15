/* NETHTTP.BIN: SSL-C's certificate and revocation list objects, as far as the small functions here reach them. */
#ifndef NETHTTP_SSLC_X509_OBJ_H
#define NETHTTP_SSLC_X509_OBJ_H

#include "http/types_5.h"

typedef struct {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 subject;
    /* 0x18 */ s32 key; /* the X509_PUBKEY */
} SslcCertInfo;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ SslcCertInfo *cert_info;
    /* 0x08 */ s32 sig_alg;
    /* 0x0C */ s32 signature;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ s32 references;
    /* 0x18 */ void *unk_18;
} SslcX509;

typedef struct {
    /* 0x00 */ s32 crl;
    /* 0x04 */ s32 sig_alg;
    /* 0x08 */ s32 signature;
    /* 0x0C */ s32 references;
} SslcX509Crl;

#endif
