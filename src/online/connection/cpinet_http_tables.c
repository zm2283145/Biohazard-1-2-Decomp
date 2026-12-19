// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_http_tables.c */
/* CpInet: the HTTP layer's semaphores and tables.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet19.c. */
#include "capcom/types_4.h"
#include "kernel.h"

void *memset();

extern s32 Cancel_id[3];

extern s32 Err_hno[4];

extern s32 Err_no[4];

extern s32 Fd_tbl[3];

extern s32 Inet_http_static_sema[4];

extern s32 Inet_http_thread_sema[4];

/* CpInetHttpInitialize: network layer, HTTP initialize.
   Creates the HTTP layer's two semaphores the first time, and clears its tables and error codes.
   Both games. */
// src: MH1 0x002377F0
void CpInetHttpInitialize(void) {
    struct SemaParam sp;

    if (Inet_http_static_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.initCount = 1;
        sp.maxCount = 1;
        Inet_http_static_sema[0] = CreateSema(&sp);
    }
    if (Inet_http_thread_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.maxCount = 1;
        sp.initCount = 0;
        Inet_http_thread_sema[0] = CreateSema(&sp);
    }
    memset(Fd_tbl, 0xFF, sizeof(Fd_tbl));
    memset(Cancel_id, 0xFF, sizeof(Cancel_id));
    Err_no[0] = 0;
    Err_hno[0] = 0;
}
