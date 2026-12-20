// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm_scan2.c */
/* CRI Sofdec player: the frame's field type, giving it back, counts, and the colour adjustment switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E301271_mwsffrm_DecideFrmType_Invalid_Pstruct[];
extern char E1122615_mwPlyRelCurFrm_inv_hn[];
extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

/* The frame type: 2 for a frame made of two fields, 0 for a whole one. */
// src: DW4 src/cri/mwsffrm.c mwsffrm_DecideFrmType
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm) {
    int ret = 0;

    switch ((unsigned int)frm->picture_structure) {
    case 1:
    case 2:
        ret = 2;
        break;
    case 3:
        if (frm->progressive_frame == 0) {
            ret = 2;
        }
        break;
    case 0:
    default:
        MWSFSVM_Error(E301271_mwsffrm_DecideFrmType_Invalid_Pstruct);
        break;
    }
    if (MWSFD_GetUsePicUsr() == 1 && MWSFD_IsFrmDivField(ply) == 1) {
        ret = 2;
    }
    return ret;
}

#ifdef NON_MATCHING /* 8 of 17 instructions differ: the same seven loads and stores, scheduled in another order (the game's
                       copy keeps chromaPosV and repeatFirstField in a2 and a3 until the end); probably the later tool
                       chain of sfxzmv_GetZfrmInf */
/* Keeps the picture attributes of the frame handed out (its structure, chroma format, field order and chroma
   positions) for SFX. */
// src: DW4 src/cri/mwsffrm.c mwply_SetPicInf, the same copy from DW4's own frame layout
void mwsffrm_SaveFrmDetail(MwsfdPly *ply, SfdFrameInfo *frm) {
    MwsfdPicInf *pic = &ply->pic;
    int progressive = frm->progressive_frame;
    int chromaPosH = frm->rsv[0];
    int tff, chromaPosV, pstruct, rff, cformat;

    pic->progressiveFrame = progressive;
    pic->chromaPosH = chromaPosH;
    tff = frm->top_field_first;
    chromaPosV = frm->rsv[1];
    pic->topFieldFirst = tff;
    pstruct = frm->picture_structure;
    rff = frm->repeat_first_field;
    cformat = frm->chroma_format;
    pic->pictureStructure = pstruct;
    pic->chromaFormat = cformat;
    pic->repeatFirstField = rff;
    pic->chromaPosV = chromaPosV;
    pic->rsv = 0;
}
#endif

/* Gives the user data of the current frame. */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetPicUsrDat
void MWSFD_GetPicUsrDat(MwsfdPly *ply, char **ud, int *udsize) {
    char *data = ply->ud;
    int size = ply->udsize;

    *udsize = size;
    *ud = data;
}

/* 1 when the current frame has user data. */
// src: DW4 src/cri/mwsffrm.c MWSFD_IsEnablePicUsr
int MWSFD_IsEnablePicUsr(MwsfdPly *ply) {
    return ply->ud != 0;
}

/* Gives the current frame back, if it has not been given back yet. */
// src: DW4 src/cri/mwsffrm.c mwPlyRelCurFrm
void mwPlyRelCurFrm(MwsfdPly *ply) {
    int limit;
    int count;
    void *frm;
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122615_mwPlyRelCurFrm_inv_hn);
        return;
    }
    limit = ply->limit;
    count = ply->count;
    frm = ply->curFrm;
    sfd = mwPlyGetSfdHn(ply);
    if (count < limit) {
        SFD_RelFrm(sfd, frm);
        ply->limit = ply->count = ply->count + 1;
    }
}

/* The number of the last frame handed out: one more than the frames given back while one is out, otherwise their
   number; 0 when the counts do not fit. */
// src: DW4 src/cri/mwsffrm.c MWSFD_GetLastFrmCnt
int MWSFD_GetLastFrmCnt(MwsfdPly *ply) {
    int limit = ply->limit;
    int count = ply->count;
    int next;

    if (count < limit) {
        next = count + 1;
    } else if (limit == count) {
        next = count;
    } else {
        next = 0;
    }
    return next;
}

/* How many decoded frames were dropped instead of shown; 0 for a bad handle. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}

/* Switches the colour adjustment off and has the movie's header read for it again. */
void MWSFFRM_ClearColAdj(MwsfdPly *ply) {
    MwsfdColAdj *ca = &ply->colAdj;

    ca->checked = 0;
    ca->on = 0;
    MWSFSFX_SetColAdj(ply, 0);
}

/* 1 when the movie's header has been read and asks for the colour adjustment. */
int MWSFD_IsUseColAdj(MwsfdPly *ply) {
    MwsfdColAdj *ca = &ply->colAdj;
    int checked = ca->checked;
    int on = ca->on;
    int use = 0;

    if (checked == 1) {
        use = on == checked;
    }
    return use;
}
