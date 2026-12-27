/* BOTH GAMES | engine > files and disc > file_systems.c */
/* Where files come from: the development PC (host) or the DVD, and each one's file list (0flist.dir, and numbered ones,
   rNNN.dir).
   Start with set_up_file_systems; set_up_files_and_sound runs it at boot. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"

typedef struct {
    const char *name;
    s32 nameLen;
    void *buf;
    s32 bufSize;
} FsListParam;

void ADXPS2_SetupThrd(void *tprm);
void ADXPS2_SetupHstFs(void *prm);
void ADXPS2_SetupDvdFs(void *prm);
void ADXPS2_LoadFileListHst(FsListParam *prm);
s32 ADXPS2_LoadFileListDvd(FsListParam *prm);
void ADXM_SetCbErr(void (*cb)(void), void *obj);   /* ADX user v-sync callback */
void set_both_htci_and_dvci_diagnostic_verbosity_words(s32 mode);
s32 get_file_length(const char *name);
void init_movie_player(void);

extern s32 gDiscLockOn;           /* the file system is up */
extern s32 gFileSystem;           /* 0: host file system, 1: DVD */
extern char gFileRoot[0x100];   /* root of the game's files */
extern char gSoundPrefix[0x10];    /* device prefix for the sound/movie archives */
extern char gRoomPrefix[0x10];    /* device prefix for the room archive */
extern void *gHostFsParams[4];      /* host file system parameters */
extern void *gDiscFsParams[5];      /* DVD file system parameters */
extern char gLoadedFileList[2][0x10]; /* file list currently loaded, per file system */
extern FsListParam gHostListParams;   /* file list parameters: host */
extern FsListParam gDiscListParams;   /* file list parameters: DVD */
extern char gFsRoots[2][0x100];/* root, per file system */
extern void *gFileListBufs[2];      /* file list buffers */
extern s32 gFileListBufSizes[2];        /* file list buffer sizes */

extern char gSetupHostMsg[];   /* "Setup HOST file system.\n" */
extern char gHostPrefix[];   /* "HST:" */
extern char gSetupDvdMsg[];   /* "Setup DVD file system.\n" */
extern const char gEmptyText[];   /* "" */
extern char gHddFileListPath[];   /* "pfs1:\\0flist.dir" */
extern char gFileListName[];   /* "0flist.dir" */
extern char gRoomFileListPathFmt[];   /* "%s\\r%03d.dir" */
extern char gRoomFileListNameFmt[];   /* "r%03d.dir" */
extern char gBackslash[];   /* "\\" */

extern unsigned char D_00293590[];
extern unsigned char D_002937B0[];

char gHddFileListPath[24] = "\160\146\163\061\072\134\060\146\154\151\163\164\056\144\151\162";

char gFileListName[] = "0flist.dir";

char gRoomFileListPathFmt[] = "%s\\r%03d.dir";

char gRoomFileListNameFmt[] = "r%03d.dir";

#ifdef VERSION_F2
char gBackslash[32] = {
    92, 0, 0, 0, 0, 0, 0, 0, 83, 78, 68, 32, 68, 65, 84, 65, 32, 79, 86, 69, 82, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#else
char gBackslash[32] =
    "\\\0\0\0\0\0\0\0"
    "SND DATA OVER!\0\0"
    "%s.snd";
#endif

void *gFileListBufs[2] = {
    (void *)D_002937B0, (void *)D_00293590,
};

s32 gFileListBufSizes[2] = {
    533, 533,
};

/* Sets the file system up: the host file system under the host prefix, the DVD one under the DVD prefix, then the
   audio library's file thread.
   Both games. */
void set_up_file_systems(const char *host, const char *dvd) {
    gRoomPrefix[0] = 0;
    gSoundPrefix[0] = 0;
    gFileRoot[0] = 0;
    gFsRoots[0][0] = 0;
    gFsRoots[1][0] = 0;
    gLoadedFileList[0][0] = 0;
    gLoadedFileList[1][0] = 0;
    gFileSystem = 0;
    if (host != NULL) {
        printf(gSetupHostMsg);
        memset(gHostFsParams, 0, sizeof(gHostFsParams));
        gHostFsParams[0] = (void *)host;
        ADXPS2_SetupHstFs(gHostFsParams);
        strcpy(gFsRoots[0], host);
        gFileSystem = 0;
        strcpy(gRoomPrefix, gHostPrefix);
        strcpy(gSoundPrefix, gHostPrefix);
        strcpy(gFileRoot, host);
    }
    if (dvd != NULL) {
        printf(gSetupDvdMsg);
        memset(gDiscFsParams, 0, sizeof(gDiscFsParams));
        gDiscFsParams[0] = (void *)dvd;
        ADXPS2_SetupDvdFs(gDiscFsParams);
        strcpy(gFsRoots[1], dvd);
        gFileSystem = 1;
        strcpy(gRoomPrefix, gEmptyText);
        strcpy(gSoundPrefix, gEmptyText);
        strcpy(gFileRoot, dvd);
    }
    ADXPS2_SetupThrd(NULL);
    gDiscLockOn = 1;
    set_both_htci_and_dvci_diagnostic_verbosity_words(2);
}

/* Sets the host file system up again with root host (prefix for the room archive), and the DVD one when it has a
   root; with no host the DVD is the files' source.
   Both games. */
void reset_host_file_system(const char *host, const char *prefix) {
    printf(gSetupHostMsg);
    memset(gHostFsParams, 0, sizeof(gHostFsParams));
    gHostFsParams[0] = (void *)host;
    ADXPS2_SetupHstFs(gHostFsParams);
    if (host != NULL) {
        gFileSystem = 0;
        strcpy(gFsRoots[0], host);
        strcpy(gFileRoot, host);
        strcpy(gRoomPrefix, prefix);
    }
    if (gFsRoots[1][0] != 0) {
        printf(gSetupDvdMsg);
        memset(gDiscFsParams, 0, sizeof(gDiscFsParams));
        gDiscFsParams[0] = gFsRoots[1];
        ADXPS2_SetupDvdFs(gDiscFsParams);
        if (host == NULL) {
            gFileSystem = 1;
            strcpy(gRoomPrefix, gEmptyText);
            strcpy(gSoundPrefix, gEmptyText);
            strcpy(gFileRoot, gFsRoots[1]);
        }
    }
}

/* Unloads the host file system's file list (loads none) and forgets its name, so the next request reads it again.
   Both games. */
void unload_host_file_list(void) {
    if (gLoadedFileList[0][0] != 0) {
        ADXPS2_LoadFileListHst(NULL);
        gLoadedFileList[0][0] = 0;
    }
}

/* Unloads the DVD's file list (loads none) and forgets its name, so the next request reads it again.
   Both games. */
void unload_dvd_file_list(void) {
    if (gLoadedFileList[1][0] != 0) {
        ADXPS2_LoadFileListDvd(NULL);
        gLoadedFileList[1][0] = 0;
    }
}

/* Loads file list rNNN.dir for number n (-1: the default 0flist.dir, -2: the one on the HDD). Returns 1 if
   a new list was loaded, 0 if it was already the current one.
   Both games. */
s32 load_numbered_file_list(s32 n) {
    char name[256];
    FsListParam *prm;

    if (gFileSystem == 0) {
        prm = &gHostListParams;
    } else {
        prm = &gDiscListParams;
    }
/* match: a missing list goes round again as the default one; written as an else it grows (tried) */
again:
    if (n == -2) {
        strcpy(name, gHddFileListPath);
    } else if (n == -1) {
        strcpy(name, gFileListName);
    } else {
        sprintf(name, gRoomFileListPathFmt, gFsRoots[gFileSystem], n);
        if (get_file_length(name) == 0) {
            n = -1;
            goto again;
        }
        sprintf(name, gRoomFileListNameFmt, n);
    }
    if (strcmp(gLoadedFileList[gFileSystem], name) == 0) {
        return 0;
    }
    if (gFileSystem == 0) {
        unload_host_file_list();
    } else {
        unload_dvd_file_list();
    }
    memset(prm, 0, sizeof(*prm));
    prm->name = name;
    prm->nameLen = 0x20;
    prm->bufSize = gFileListBufSizes[gFileSystem];
    prm->buf = gFileListBufs[gFileSystem];
    if (gFileSystem == 0) {
        ADXPS2_LoadFileListHst(prm);
    } else {
        ADXPS2_LoadFileListDvd(prm);
    }
    strcpy(gLoadedFileList[gFileSystem], name);
    return 1;
}

/* Empty function; the ADX error callback is set to this.
   Both games. */
void adx_error_callback(void) {
}

/* At boot: starts the file systems, the movie player and ADX sound, then loads the default file list and the sound
   archives.
   Both games. */
void set_up_files_and_sound(void) {
    set_up_file_systems(NULL, gBackslash);
    init_movie_player();
    ADXT_Init();
    ADXM_SetCbErr(adx_error_callback, NULL);
    gOptions.useArchives = 1;
    load_numbered_file_list(-1);
    load_netbio_partitions();
    empty_adjacent_archive_startup_hook();
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gSetupHostMsg[32] = {
    "\123\145\164\165\160\040\110\117\123\124\040\146\151\154\145\040\163\171\163\164"
    "\145\155\056\012"
};

char gHostPrefix[16] = "HST:";

char gSetupDvdMsg[24] = {
    "\123\145\164\165\160\040\104\126\104\040\146\151\154\145\040\163\171\163\164\145"
    "\155\056\012"
};

const char gEmptyText[8] = "";
