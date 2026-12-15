// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > rsa > sslc > copy in netdnas > func_00BD8E58.c */
/* netdnas: removes a session from the context's cache under the context lock; sessions with no identifier are left
   alone. The source path is ./ssl/ssl_sess.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8E58.c. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_00708B00 func_006F8238
#define func_006F0700 func_006DFE38
#define D_007793C8 f2_D_0074F6C8
#endif

#include "ssl/netdnas_sslc.h"

/* only the member this file reads */
struct ssl_session_st {
    unsigned char unk00[0x44]; /* 0x00 */
    s32 unk44;                 /* 0x44: likely session_id_length, as in SSLeay's SSL_SESSION */
};

extern char D_007793C8[]; /* "./ssl/../ssl/ssl_sess.c" */

/* likely: SSL_CTX_remove_session (high; ref/sslc-2.1.0's ssl_sess.c function: the context lock around the removal
   that func_00708928 calls without it) */
// src: PES6 src/overlays/https/func_00BD8E58.c func_00BD8E58
s32 func_00708A70(struct ssl_ctx_st *ctx, struct ssl_session_st *session) {
    s32 removed;

    if ((session != NULL) && (session->unk44 != 0)) {
        func_006F0700(9, 0xC, D_007793C8, 0x14B);
        removed = func_00708B00(ctx, session);
        func_006F0700(0xA, 0xC, D_007793C8, 0x14D);
    } else {
        removed = 0;
    }
    return removed;
}
