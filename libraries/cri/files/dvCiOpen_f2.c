// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvCiOpen_f2.c */
/* CRI DVCI disc files: opening a file.
   From a matched decomp.me scratch (decomp.me/scratch/5kHhM). */
#define NULL 0

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef char s8;
typedef int s32;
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
    /* 0x00 */ s8 used;
    /* 0x01 */ s8 unk1;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ SRD srd;
    /* 0x20 */ sceCdlFILE unk20;
    /* 0x44 */ char pad44[4];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

extern Sint32 dvg_ci_dbg_out_lv;
extern s8 dvg_ci_fname[297];
const char D_0021E790[] = "E0092908:fname is null.(dvCiOpen)";
const char D_0021E7B8[] = "E0092909:rw is illigal.(dvCiOpen)";
const char D_0021E7E0[] = "E0092910:not enough handle resource.(dvCiOpen)";
const char D_0021E810[] = "DVCI: File cache was not hit. \"%s\"\n";
const char D_0021E838[] = "E0092911:sceCdSearchFile fail.(dvCiOpen)";

void SRD_SetHistory(Sint32 arg0);
int sceCdSync(int mode);
void scePrintf(const char *fmt, ...);
void dvci_call_errfn(void* arg0, Char8* arg1);
Sint32 dvCiCdSearchFile(sceCdlFILE *fp, const Char8 *fname);
DVG_CI dvci_alloc();
void dvci_free(DVG_CI dvg_ci);
void dvci_conv_fname(const Char8* fname, Char8* path);
Sint32 dvci_get_fstate(s8*, sceCdlFILE*);

/* Opens a disc file for reading: its position comes from the cache, or from a search of the disc when the cache does
   not have it. NULL, after an error report, when that fails. */
// src: DECOMPME 5kHhM.c dvCiOpen
DVG_CI dvCiOpen(Char8* fname, void* arg1, Sint32 rw) {
    DVG_CI dvg_ci;
    Sint32 fstate;

    if (fname == NULL) {
        dvci_call_errfn(fname, D_0021E790 /* "E0092908:fname is null.(dvCiOpen)" */);
        return NULL;
    }

    if (rw != 0) {
        dvci_call_errfn(NULL, D_0021E7B8 /* "E0092909:rw is illigal.(dvCiOpen)" */);
        return NULL;
    }

    dvg_ci = dvci_alloc();

    if (dvg_ci == NULL) {
        dvci_call_errfn(NULL, D_0021E7E0 /* "E0092910:not enough handle resource.(dvCiOpen)" */);
        return NULL;
    }

    fstate = dvci_get_fstate(fname, &dvg_ci->unk20);

    if (dvg_ci->unk20.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021E810 /* "DVCI: File cache was not hit. \"%s\"\n" */, dvg_ci_fname);
        }

        SRD_SetHistory(0x8300);
        sceCdSync(0);
        SRD_SetHistory(0x8301);

        if (dvCiCdSearchFile(&dvg_ci->unk20, dvg_ci_fname) == 0) {
            dvci_call_errfn(NULL, D_0021E838 /* "E0092911:sceCdSearchFile fail.(dvCiOpen)" */);
            dvci_free(dvg_ci);
            return NULL;
        }

        dvg_ci->unk1 = 0;
    } else {
        dvg_ci->unk1 = 1;
    }

    dvg_ci->unk8 = (dvg_ci->unk20.size + 2048 - 1) / 2048;
    dvg_ci->used = 1;
    dvg_ci->unk4 = dvg_ci->unk20.size;
    dvg_ci->unkC = 0;
    dvg_ci->unk18 = 0;
    dvg_ci->unk10 = 0;
    dvg_ci->unk14 = 0;
    dvg_ci->unk2 = 0;
    dvg_ci->srd = NULL;

    if (fstate == 1) {
        dvg_ci->unk8 = 0x7FFFFFFF;
    }

    return dvg_ci;
}
