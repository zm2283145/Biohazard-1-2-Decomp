// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > htci_f2.c */
/* CRI HTCI host files: taking a file handle. */
#include "cri/cri_srd.h"

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    signed char rsv;        /* 0x03 */
    long long size;         /* 0x08 */
    int nsct;               /* 0x10 */
    int end_fg;             /* 0x14 */
    int fd;                 /* 0x18 */
    int pos;                /* 0x1c */
    char *buf;              /* 0x20 */
    int req;                /* 0x24 */
    int done;               /* 0x28 */
    SrdObj *stm;            /* 0x2c */
} HtCiFile;

extern HtCiFile htg_ci_obj[13];

/* A free file handle: the last free one of the 13, or 0 when all are in use. */
// src: DW4 src/cri/htci.c htci_alloc
HtCiFile *htci_alloc(void) {
    HtCiFile *found = 0;
    int i;
    for (i = 0; i < 13; i++) {
        if (htg_ci_obj[i].used == 0) {
            found = &htg_ci_obj[i];
        }
    }
    return found;
}
