// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_sjx_rcvcbf.c */
/* CRI joint exchange between the EE and the IOP (SJX): what comes from the other side.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c. */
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

/* Puts the chunks of a list that has come from the IOP back into the joints they belong to. */
// src: DW4 src/cri/sjx.c sjx_rcvcbf
void sjx_rcvcbf(void *obj, void *buf, int size) {
    SjxList *list = buf;
    SjxEntry *entry;
    SfdSj *sj;
    int n;
    int i;

    if (list == 0) {
        for (;;) {
        }
    }
    n = list->nentry;
    SJCRS_Lock();
    for (i = 0; i < n; i++) {
        entry = &list->entry[i];
        if (entry->busy == 0) {
            sj = ((SjxObj *)entry->sjx)->sj;
            sj->vtbl->putChunk(sj, entry->line, &entry->ck);
        }
    }
    SJCRS_Unlock();
}

/* The same, with every chunk put into line 1. */
void sjx_rcvcbf_iop(void *obj, void *buf, int size) {
    SjxList *list = buf;
    SjxEntry *entry;
    SfdSj *sj;
    int n;
    int i;

    if (list == 0) {
        for (;;) {
        }
    }
    n = list->nentry;
    SJCRS_Lock();
    for (i = 0; i < n; i++) {
        entry = &list->entry[i];
        if (entry->busy == 0) {
            sj = ((SjxObj *)entry->sjx)->sj;
            sj->vtbl->putChunk(sj, 1, &entry->ck);
        }
    }
    SJCRS_Unlock();
}
