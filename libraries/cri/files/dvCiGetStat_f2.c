// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > files > dvCiGetStat_f2.c */
/* CRI DVCI disc files: a file's state.
   From a matched decomp.me scratch (decomp.me/scratch/4AwyM). */
#define htCiGetStat dvCiGetStat
#define htci_call_errfn dvci_call_errfn
#define NULL	((void *)0)

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef void *SRD;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 stat;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ Sint32 unk4;
    /* 0x08 */ Sint32 unk8;
    /* 0x0C */ Sint32 unkC;
    /* 0x10 */ Sint32 unk10;
    /* 0x14 */ Sint32 unk14;
    /* 0x18 */ Sint32 unk18;
    /* 0x1C */ SRD srd;
    /* 0x20 */ sceCdlFILE unk20;
    /* 0x44 */ char pad44[4];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

typedef enum {
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

extern char D_0021E868[];

void htci_call_errfn(void *obj, const char *msg);

/* The state of a file's read. Idle, after an error report, when the handle is NULL. */
// src: DECOMPME 4AwyM.c htCiGetStat
CVE_FS_ST htCiGetStat(void *obj) {
    DVG_CI htci;

    htci = obj;

    if (htci == NULL) {
        htci_call_errfn(NULL, D_0021E868 /* "E0092912:handl is null." */);
        return CVE_FS_ST_IDLE;
    }

    return (CVE_FS_ST)htci->stat;
}
