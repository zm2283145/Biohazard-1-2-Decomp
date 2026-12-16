// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan.c */
/* CRI Sofdec effects: the movie's additional information, its tag block and the effects tag in it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c. */
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

const char D_00221B00[] = "E201211 mwPlyCreate: can't create AddInfSJ";
const char D_00221B30[] = "CRITAGS";
const char D_00221B38[] = "CRITAGE";
const char D_00221B40[] = "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short.";
const char D_00221B78[] = "SFXINFS";
const char D_00221B80[] = "SFXINFE";

void mwsftag_GetAinfFromSj(MwsfdPly *ply);
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);
int MWSFTAG_ClearUsrSj(MwsfdPly *ply);
int mwsftag_IsPlayM1V(MwsfdPly *ply);

/* Creates the stream joint the movie's additional information goes into, when the player uses it. Destroys the player
   and returns 0 when it cannot be made. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_CreateAinfSj
SfdSj *MWSFTAG_CreateAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSFTAG_IsUseAinfSj(&ply->cre) == 0) {
        return 0;
    }
    sj = SJRBF_Create(ply->addInfBase, ply->addInfSize, 0);
    if (sj == 0) {
        MWSFSVM_Error(D_00221B00 /* "E201211 mwPlyCreate: can't create AddInfSJ" */);
        mwSfdDestroy(ply);
        return 0;
    }
    return sj;
}

/* Frees the additional information's stream joint. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_DestroyAinfSj
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->destroy(sj);
    }
}

/* Connects the additional information's stream joint to the Sofdec handle as user output 2; -1 when Sofdec refuses
   it. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetAinfSj
int MWSFTAG_SetAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    sj = ply->addInfSj;
    if (sj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, (int)sj, 0) != 0) {
        return -1;
    }
    return 0;
}

/* Empties the additional information's stream joint. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ResetAinfSj
void MWSFTAG_ResetAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
}

/* Reads the movie's tag block and its effects tag, once. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetTagInf
void MWSFTAG_SetTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    if (ply->addInfSj != 0 && inf->valid != 1) {
        mwsftag_GetAinfFromSj(ply);
        mwsftag_GetSFXinfFromAinf(ply);
    }
}

/* Reads the movie's tag block and its effects tag again. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_UpdateAddInf
void MWSFTAG_UpdateTagInf(MwsfdPly *ply) {
    if (ply->addInfSj == 0) {
        return;
    }
    mwsftag_GetAinfFromSj(ply);
    mwsftag_GetSFXinfFromAinf(ply);
}

/* Finds the movie's tag block (between CRITAGS and CRITAGE) in the additional information. With a buffer of the
   caller's it copies the block there and empties the stream joint for the next one; without, it points at the block and
   takes the joint off the Sofdec handle. */
// src: DW4 src/cri/mwsfsfx.c mwsfd_GetCriTags
void mwsftag_GetAinfFromSj(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    SfdSjChunk chunk;
    MwsfdAddInf *inf = &ply->addInf;
    SfdSj *sj = ply->addInfSj;
    MwsfdUsrBuf *ub;
    int size;

    size = sj->vtbl->getNumData(sj, 1);
    if (size == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    in.data = ply->addInfBase;
    in.len = size;
    if (SJ_SearchTag(&in, D_00221B30 /* "CRITAGS" */, D_00221B38 /* "CRITAGE" */, &out) == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    ub = &ply->usrBuf;
    if (ub->buf != 0) {
        memcpy(ub->buf, out.data, out.len);
        inf->addr = ub->buf;
        inf->size = out.len;
        inf->valid = 1;
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &chunk);
        sj->vtbl->putChunk(sj, 0, &chunk);
        sj->vtbl->reset(sj);
        return;
    }
    inf->addr = out.data;
    inf->size = out.len;
    inf->valid = 1;
    MWSFTAG_ClearUsrSj(ply);
}

/* Gives the player a buffer of the caller's for the tag block; reports one under 128 KiB, and uses it all the same. */
// src: DW4 src/cri/mwsfsfx.c mwPlyAttachAddInfBuf
void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size) {
    MwsfdUsrBuf *ub = &ply->usrBuf;

    if (size < 0x20000) {
        MWSFSVM_Error(D_00221B40 /* "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short." */);
    }
    ub->buf = buf;
    ub->size = size;
}

/* Hands the effects handle the part of the tag block that is for it (between SFXINFS and SFXINFE), or none. */
// src: DW4 src/cri/mwsfsfx.c mwsftag_GetSFXinfFromAinf
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    MwsfdAddInf *inf = &ply->addInf;
    void *sfx = ply->sfx;

    if (inf->addr == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    in.data = inf->addr;
    in.len = inf->size;
    if (SJ_SearchTag(&in, D_00221B78 /* "SFXINFS" */, D_00221B80 /* "SFXINFE" */, &out) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, out.data, out.len);
}

/* Takes the additional information's stream joint off the Sofdec handle; -1 when Sofdec refuses it. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ClearUsrSj
int MWSFTAG_ClearUsrSj(MwsfdPly *ply) {
    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    if (ply->addInfSj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, 0, 0) != 0) {
        return -1;
    }
    return 0;
}

/* The tag block the effects handle uses. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfFx
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size) {
    SfdSjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

/* Forgets the tag block. */
void MWSFTAG_InitTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    inf->valid = 0;
    inf->addr = 0;
    inf->size = 0;
    ply->usrBuf.concatCnt = -1;
}
