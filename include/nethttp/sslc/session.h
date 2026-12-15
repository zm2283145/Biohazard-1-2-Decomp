/* NETHTTP.BIN: SSL-C's saved session, as far as the small functions here reach it. */
#ifndef NETHTTP_SSLC_SESSION_H
#define NETHTTP_SSLC_SESSION_H

#include "http/types_5.h"

typedef struct sslc_session_st {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ s32 session_id_length;
    /* 0x48 */ char session_id[0x20];
    /* 0x68 */ char unk_68[0x28];
    /* 0x90 */ s32 sess_cert;
    /* 0x94 */ s32 peer;       /* the peer's certificate */
    /* 0x98 */ s32 references;
    /* 0x9C */ char unk_9C[0xC];
    /* 0xA8 */ s32 time;       /* an R_time object */
    /* 0xAC */ char unk_AC[0xC];
    /* 0xB8 */ s32 ciphers;    /* a stack */
} SslcSession;

#endif
