/* NETHTTP.BIN: SSL-C's connection object and its protocol state, as far as the small functions here reach them. */
#ifndef NETHTTP_SSLC_SSL_OBJ_H
#define NETHTTP_SSLC_SSL_OBJ_H

#include "http/types_5.h"

/* a protocol's method table */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ void (*ssl_accept)();
    /* 0x14 */ void (*ssl_connect)();
    /* 0x18 */ char unk_18[0xC];
    /* 0x24 */ s32 (*ssl_shutdown)();
} SslcMethod;

/* the SSL 3 state */
typedef struct {
    /* 0x00 */ char unk_00[0x94];
    /* 0x94 */ s32 *unk_94;
    /* 0x98 */ char unk_98[0x14];
    /* 0xAC */ s32 *unk_AC;
    /* 0xB0 */ char unk_B0[0x18];
    /* 0xC8 */ s32 *unk_C8;
    /* 0xCC */ char unk_CC[0x2C];
    /* 0xF8 */ s32 finish_dgst1;
    /* 0xFC */ s32 finish_dgst2;
} SslcSsl3State;

/* the SSL 2 state */
typedef struct {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s32 *unk_30;
    /* 0x34 */ s32 *unk_34;
} SslcSsl2State;

/* a context's digests for the SSL 3 handshake hashes */
typedef struct {
    /* 0x000 */ char unk_000[0x10];
    /* 0x010 */ s32 cipher_list;
    /* 0x014 */ char unk_014[0xF0];
    /* 0x104 */ s32 md5;
    /* 0x108 */ s32 sha1;
} SslcSslCtx;

typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ SslcMethod *method;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ s32 wbio;
    /* 0x14 */ s32 bbio; /* the buffering BIO pushed on wbio during a handshake */
    /* 0x18 */ s32 rwstate;
    /* 0x1C */ char unk_1C[0x24];
    /* 0x40 */ s32 init_num;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ SslcSsl2State *s2;
    /* 0x54 */ SslcSsl3State *s3;
    /* 0x58 */ char unk_58[0x8];
    /* 0x60 */ s32 cipher_list;
    /* 0x64 */ char unk_64[0x78];
    /* 0xDC */ SslcSslCtx *ctx;
    /* 0xE0 */ char unk_E0[0x20];
    /* 0x100 */ s64 options;
} SslcConn;

#endif
