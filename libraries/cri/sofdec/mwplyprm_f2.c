// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_f2.c */
/* CRI Sofdec player: channels, counts and speed.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c. */
#define MWSFD_GetMvInf query_movie_decoder_stream_info_unchecked_adapter
#define MWSFD_GetPlyInf query_movie_decoder_stats_unchecked_adapter
#define mwPlyGetAdxtHn func_0015F820
#define mwPlySetAudioCh func_0015F998
#define mwPlySetSpeed func_00160660
#define mwPlySetVideoCh func_0015FA70
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00227C80[];

void *MWSFD_GetAdxtHn(MwsfdPly *ply);
void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);
void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

char D_00227B88[48] = "E1122639: mwPlyGetAdxtHn: handle is invalid.";

char D_00227C50[48] = "E1122616 mwPlySetAudioCh: handle is invalid.";

char D_00227CA8[48] = "E2080801 mwPlyGetNumAudioCh: handle is invalid.";

char D_00227CD8[48] = "E2080601 mwPlySetVideoCh: handle is invalid.";

char D_00227D08[48] = "E2080602 mwPlySetVideoCh: Invalid ch no.";

char D_00227D38[48] = "E2080802 mwPlyGetNumVideoCh: handle is invalid.";

char D_00227EA8[56] = "E1122620: mwPlyGetNumTotalDec: handle is invalid.";

char D_002280C8[48] = "E302251: mwPlySetSpeed: handle is invalid.";

char f2_D_00227C80[40] = "E10911A mwPlySetAudioCh: Invalid ch no.";

char D_00227FF8[56] = "E1122623: mwPlyGetNumSkipEmptyB: handle is invalid.";

/* The ADX player that plays the movie's sound. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00227B88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

/* Picks which audio channel of the movie plays. Reports an error when the player handle or the channel is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227C50 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227C80 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* match: the return makes the call a tail jump */
    }
}

/* How many audio channels the movie has. -1, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumAudioCh
int mwPlyGetNumAudioCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CA8 /* "E2080801 mwPlyGetNumAudioCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.audioBound;
}

/* Picks which video channel of the movie plays. Reports an error when the player handle or the channel is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlySetVideoCh
void mwPlySetVideoCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227CD8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetVideoCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00227D08 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* match: the return makes the call a tail jump */
    }
}

/* How many video channels the movie has. -1, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumVideoCh
int mwPlyGetNumVideoCh(MwsfdPly *ply) {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227D38 /* "E2080802 mwPlyGetNumVideoCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.videoBound;
}

/* How many pictures have been decoded. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumTotalDec
int mwPlyGetNumTotalDec(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227EA8 /* "E1122620: mwPlyGetNumTotalDec: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numTotalDec;
}

/* How many empty B pictures have been skipped. 0, after an error report, when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlyGetNumSkipEmptyB
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply) {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227FF8 /* "E1122623: mwPlyGetNumSkipEmptyB: handle is invalid." */);
        return 0;
    }
    MWSFD_GetPlyInf(ply, &inf);
    return inf.numSkipEmptyB;
}

/* Sets how fast the movie plays. Reports an error when the player handle is not valid. */
// src: DW4 src/cri/mwplyprm.c mwPlySetSpeed
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002280C8 /* "E302251: mwPlySetSpeed: handle is invalid." */);
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}
