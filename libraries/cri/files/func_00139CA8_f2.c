// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_00139CA8_f2.c */
/* CRI DVCI disc files: how much was read.
   From a matched decomp.me scratch (decomp.me/scratch/YenaW). */
#define NULL 0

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

extern char D_0021E868[];

void dvci_call_errfn(void *obj, const Char8 *msg);

/* The bytes the last read brought in, once it has ended (stat 1), 0 before that. 0 too, after an error report, when the
   handle is NULL. */
// src: DECOMPME YenaW.c dvCiGetNumTr
Sint32 dvCiGetNumTr(DVG_CI handl) {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    if (handl->stat == 1) {
        return handl->unk14 << 11;
    }

    return 0;
}
