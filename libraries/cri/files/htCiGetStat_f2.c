// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > htCiGetStat_f2.c */
/* CRI HTCI host files: a file's state.
   From a matched decomp.me scratch (decomp.me/scratch/4AwyM). */
#define NULL	((void *)0)

typedef signed char Sint8;
typedef unsigned int Uint32;
typedef signed int Sint32;

typedef struct {
	Sint8 used;
	Sint8 cache;
	Sint8 stat;
	Sint8 rsv;
	Uint32 fsize;
	Sint32 end_fg;
	Sint32 fd;
	Sint32 fnsct;
	Sint32 skpos;
	Sint32 req_nsct;
	Sint8 *buf;
	Sint32 tr_nsct;
} HTS_CI_OBJ;

typedef HTS_CI_OBJ *HTCI;

typedef enum {
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

extern char D_0021ED30[];

void htci_call_errfn(void *obj, const char *msg);

/* The state of a file's read. Idle, after an error report, when the handle is NULL. */
// src: DECOMPME 4AwyM.c htCiGetStat
CVE_FS_ST htCiGetStat(void *obj) {
    HTCI htci;

    htci = obj;

    if (htci == NULL) {
        htci_call_errfn(NULL, D_0021ED30 /* "E0092712:handl is null." */);
        return CVE_FS_ST_IDLE;
    }

    return (CVE_FS_ST)htci->stat;
}
