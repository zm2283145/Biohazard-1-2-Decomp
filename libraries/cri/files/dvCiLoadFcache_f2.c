// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > dvCiLoadFcache_f2.c */
/* CRI DVCI disc files: the cache of file positions.
   From a matched decomp.me scratch (decomp.me/scratch/OapUZ). */
#define D_006BE100 dvg_rbuf
#define analysis_flist_003DC6A0 dvci_analysis_flist
#define NULL 0

typedef char s8;
typedef char Sint8;
typedef unsigned int Uint32;
typedef signed int Sint32;
typedef char Char8;

typedef struct {
    Sint32 unk0;
    Sint32 unk4;
    Sint32 unk8;
    Sint32 unkC;
} DVG_FLIST_TBL;

extern s8 D_006BE100[0x1000];
extern Sint32 dvg_ci_dbg_out_lv;
extern DVG_FLIST_TBL dvg_flist_tbl;
const char D_0021E9B0[] = "DVCI: Invalidate filelist buffer pointer.\r\n";
const char D_0021E9E0[] = "DVCI: Invalidate filelist buffer size.\r\n";
const char D_0021EA10[] = "DVCI: Can't read filelist file.(%s)\n";
const char D_0021EA38[] = "E0111501:can't read filelist.(dvCiLoadDirInfo)";

void dvci_call_errfn(void* arg0, Char8* arg1);
void scePrintf(const char *fmt, ...);
void dvci_init_flist();
Sint32 analysis_flist_003DC6A0(Sint8*, Sint8*, Sint32, Sint32, Sint32);
Sint32 load_flist(s8*, s8*);
Sint32 search_fstate(Sint8*, Sint32);

/* Loads the list of file names flist and fills fcbuf with each file's position and size, for names up to maxflen
   long. Returns the bytes used, 0 when an argument or the list is missing. */
// src: DECOMPME OapUZ.c dvCiLoadFcache
Sint32 dvCiLoadFcache(Char8* flist, Sint8* fcbuf, Sint32 fcsize, Sint32 maxflen) {
    Sint32 maxFiles;
    Sint32 nfiles;

    memset(D_006BE100, 0, sizeof(D_006BE100));

    if (dvg_flist_tbl.unk0 != 0) {
        dvci_init_flist();
    }

    if ((flist == NULL) || (fcbuf == NULL) || (fcsize == 0)) {
        dvci_init_flist();
    }

    if (flist == NULL) {
        return 0;
    }

    if (fcbuf == NULL) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021E9B0 /* "DVCI: Invalidate filelist buffer pointer.\r\n" */, fcbuf);
        }

        return 0;
    }

    if (fcsize == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021E9E0 /* "DVCI: Invalidate filelist buffer size.\r\n" */, fcsize);
        }

        return 0;
    }

    memset(fcbuf, 0, fcsize);

    if (load_flist(flist, D_006BE100) == 0) {
        if (dvg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EA10 /* "DVCI: Can't read filelist file.(%s)\n" */, flist);
        }

        dvci_call_errfn(NULL, D_0021EA38 /* "E0111501:can't read filelist.(dvCiLoadDirInfo)" */);
        return 0;
    }

    maxFiles = (Uint32) fcsize / (maxflen + 9);
    nfiles = analysis_flist_003DC6A0(fcbuf, D_006BE100, 0x1000, maxFiles, maxflen);
    return (((Uint32) fcsize / (maxflen + 9)) * 8) + search_fstate(fcbuf, nfiles) * (maxflen + 1);
}
