// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 1 ONLY | libraries > cri > files > dvci_get_fstate_f1.c */
/* CRI DVCI disc files: a file's position from the cache.
   From a matched decomp.me scratch (decomp.me/scratch/Z4ZvM). */

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef char s8;
typedef signed int Sint32;
typedef char Char8;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern DVG_FLIST_TBL dvg_flist_tbl;
extern Sint32 dvg_ci_dbg_out_lv;
extern char D_0021E988[];

void scePrintf(Char8*, ...);
void get_fp_from_fname(sceCdlFILE*, s8*, Sint32, Sint32);

char D_0021E980[48] =
    "DVD-ROM\0"
    "DVCI: CD/DVD-ROM Image opened%c\n";

/* Finds a file's position and size in the cache (0 and 0 when it is not there). 1 for the name "DVD-ROM", the whole
   disc. */
// src: DECOMPME Z4ZvM.c dvci_get_fstate
Sint32 dvci_get_fstate(Char8* fname, sceCdlFILE* fp) {
    if (strcmp(D_0021E980 /* "DVD-ROM" */, fname) == 0) {
        fp->lsn = 0;
        fp->size = -1;

        if (dvg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021E988 /* "DVCI: CD/DVD-ROM Image opened%c\n" */, '.');
        }

        return 1;
    }

    fp->lsn = 0;
    fp->size = 0;

    if (dvg_flist_tbl.unk0 != 0) {
        get_fp_from_fname(fp, fname, dvg_flist_tbl.unk0, dvg_flist_tbl.unk4);
    }

    return 0;
}
