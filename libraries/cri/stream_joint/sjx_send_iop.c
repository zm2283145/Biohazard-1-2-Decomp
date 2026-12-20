// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_send_iop.c */
/* CRI joint exchange between the EE and the IOP (SJX): what goes to the other side.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
#define SJX_MAX_OBJ 32
#define SJX_MAX_SEND 128
#include "cri/sj.h"

struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;
    void *sjrmt;
    int line;
    int iopsjx;
};

typedef struct SjxEntry {
    signed char busy;
    signed char line;
    unsigned short cnt;
    void *sjx;
    SfdSjChunk ck;
} SjxEntry;

typedef struct SjxList {
    int nentry;
    int reserved[3];
    SjxEntry entry[SJX_MAX_SEND];
} SjxList;

extern SjxObj sjx_obj[SJX_MAX_OBJ];

/* Fills the list to send with the waiting chunks of all links, up to 128: the same code as sjx_sndcbf. */
// src: DW4 src/cri/sjx.c sjx_sndcbf
void sjx_sndcbf_iop(void *obj, void *buf, int size) {
    SjxList *list = buf;
    SjxObj *sjx;
    SjxEntry *entry;
    SfdSjChunk ck;
    int n;
    int i;

    entry = list->entry;
    n = 0;
    SJCRS_Lock();
    sjx = sjx_obj;
    for (i = 0; i < SJX_MAX_OBJ; i++, sjx++) {
        if (sjx->used != 1) {
            continue;
        }
        for (;;) {
            if (n == SJX_MAX_SEND) {
                goto full;
            }
            sjx->sj->vtbl->getChunk(sjx->sj, sjx->line, 0x7fffffff, &ck);
            if (ck.len == 0) {
                break;
            }
            entry[n].busy = 0;
            /* match: the handle is stored before the line. */
            entry[n].sjx = (void *)sjx->iopsjx;
            entry[n].line = sjx->line;
            entry[n].ck = ck;
            entry[n].cnt = sjx->cnt;
            n++;
        }
    }
full:
    SJCRS_Unlock();
    list->nentry = n;
}
