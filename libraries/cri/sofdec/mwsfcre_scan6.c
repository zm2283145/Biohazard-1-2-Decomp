// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_scan6.c */
/* CRI Sofdec player, creation: making its Sofdec handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#define E2053002_not_enough_work D_00220418
#define E20010703C_mwPlyCreateSofdec_create_error D_00220438
#define E20010703D_mwPlyCreateSofdec_set_errcb D_00220468
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

typedef struct MwsfdFrmBufs {
    void *frm;  /* the reference frames: width * height * 9 / 2 + 10304 bytes */
    void *dec;  /* the decoder's fixed work */
} MwsfdFrmBufs;

extern int sjb;
extern int sib;
extern int vib;
extern int aib;
extern int adxibuf;
extern int adxwk;
extern int rfb;
extern int tab;
extern unsigned int mwsfd_sisjadr;
const char E2053002_not_enough_work[] = "E2053002: not enough work";
const char E20010703C_mwPlyCreateSofdec_create_error[] = "E20010703C mwPlyCreateSofdec: create error";
const char E20010703D_mwPlyCreateSofdec_set_errcb[] = "E20010703D mwPlyCreateSofdec: set errcb";
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *inBuf, int *f1, int *xBuf, int *mpv0, int *mpv1, int *mpv2);
void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize);
int mpv_GetFixedWorkSizes(MwsfdCreInf *cprm, int *size_a, int *size_b);
int mwsfcre_GetAlignMargin(void);
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs);
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm);
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);
void mwsfcre_AllFree(MwsfdPly *ply);
void mwsfcre_SetupInnerPicUsrBuf(MwsfdPly *ply, void *buf, int bufsize, int offset);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
int mwsfcre_ConvBufFmtFromMwsfd(int format);

#ifndef VERSION_F2
extern unsigned char D_00222460[];
extern unsigned int D_00222280[];
extern unsigned int D_00222978[];
extern unsigned int D_002229B0[];
#endif
extern unsigned int sfmps_handler[];
extern unsigned int sfmpv_handler[];
#ifdef VERSION_F2
extern unsigned int D_00228E80[];
extern unsigned int D_00229060[];
extern unsigned int D_00229578[];
extern unsigned int f2_D_002295B0[];
#endif

#ifdef VERSION_F2
unsigned int D_002202E8[10] __attribute__((section(".data.D_002202E8"))) = {
    (unsigned int)D_00229060, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler,
    (unsigned int)sfadx_handler, 0x00000000U, 0x00000000U, (unsigned int)f2_D_002295B0,
    (unsigned int)D_00228E80, (unsigned int)D_00229578, 0x00000000U,
};
#else
unsigned int D_002202E8[10] __attribute__((section(".data.D_002202E8"))) = {
    (unsigned int)D_00222460, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler,
    (unsigned int)sfadx_handler, 0x00000000U, 0x00000000U, (unsigned int)D_002229B0,
    (unsigned int)D_00222280, (unsigned int)D_00222978, 0x00000000U,
};
#endif

SfdCrePrm mwsfd_sfdmps_crepara __attribute__((section(".data.mwsfd_sfdmps_crepara"))) = {
    (struct SfdTrnConfig *)D_002202E8,
    0,
    { 65536, 0x50800, 73728, 0, 0, 0, 0, 0 },
    2048,
    3,
    720,
    576,
    2,
    0,
    0,
};

#ifdef VERSION_F2
unsigned int D_00220310[10] __attribute__((section(".data.D_00220310"))) = {
    (unsigned int)D_00229060, 0x00000000U, (unsigned int)sfmpv_handler, 0x00000000U, 0x00000000U,
    0x00000000U, (unsigned int)f2_D_002295B0, 0x00000000U, 0x00000000U, 0x00000000U,
};
#else
unsigned int D_00220310[10] __attribute__((section(".data.D_00220310"))) = {
    (unsigned int)D_00222460, 0x00000000U, (unsigned int)sfmpv_handler, 0x00000000U, 0x00000000U,
    0x00000000U, (unsigned int)D_002229B0, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

SfdCrePrm mwsfd_sfdmpv_crepara __attribute__((section(".data.mwsfd_sfdmpv_crepara"))) = {
    (struct SfdTrnConfig *)D_00220310,
    0,
    { 65536, 0x50800, 73728, 0, 0, 0, 0, 0 },
    2048,
    3,
    720,
    576,
    2,
    0,
    0,
};

#ifdef VERSION_F2
unsigned int D_00220338[10] __attribute__((section(".data.D_00220338"))) = {
    (unsigned int)D_00229060, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler, 0x00000000U,
    0x00000000U, 0x00000000U, (unsigned int)f2_D_002295B0, 0x00000000U, (unsigned int)D_00229578,
    0x00000000U,
};
#else
unsigned int D_00220338[10] __attribute__((section(".data.D_00220338"))) = {
    (unsigned int)D_00222460, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler, 0x00000000U,
    0x00000000U, 0x00000000U, (unsigned int)D_002229B0, 0x00000000U, (unsigned int)D_00222978, 0x00000000U,
};
#endif

SfdCrePrm mwsfd_vonlysfd_crepara __attribute__((section(".data.mwsfd_vonlysfd_crepara"))) = {
    (struct SfdTrnConfig *)D_00220338,
    0,
    { 65536, 0x50800, 73728, 0, 0, 0, 0, 0 },
    2048,
    3,
    720,
    576,
    2,
    0,
    0,
};

SfdMpvCond mwsfd_mpvpara __attribute__((section(".data.mwsfd_mpvpara"))) = {
    192, 240, 352, 480, 0, 352, 480, 4, 0,
};

SfdAdxCfg mwsfd_adxtpara __attribute__((section(".data.mwsfd_adxtpara"))) = { 24012, 288, 0, 2, 48000, 33216, 0 };

int mwsfd_packsize __attribute__((section(".data.mwsfd_packsize"))) = 2048;

/* Gets the buffers a movie player needs (stream, frame, work and file name) and creates its Sofdec handle with the
   decoder's parameters for the movie's kind (1 audio and video, 2 video only on MPEG, 3 video only). The same code as
   DW4's mwsfcre_CreateSfd, which also allocates the audio buffers only when the output format asks for them. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CreateSfd
void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm) {
    void *cwk1;
    void *picusr_p;
    int mode = cprm->type;
    void *adxibuf_p;
    void *adxwk_p;
    int nfrm = cprm->nfrmPoolWk;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    SfdCrePrm crepara;
    MwsfdFrmBufs rfbbuf;
    void *frmtbl[16];
    int hnwksiz;
    int buf700siz;
    int rfbWidth;
    int rfbHeight;
    int cwidth;
    int cheight;
    void *cwk2;
    int rfbret;
    int frmret;
    void *hnwork_p;
    void *buf700_p;
    int fnamesiz;
    void *fname_p;
    int fmt;
    void *sfd;

    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    mwsfcre_CalcWorkFrmBuf(cprm, &rfb, &tab);
    mpv_GetFixedWorkSizes(cprm, &hnwksiz, &buf700siz);
    fnamesiz = mwsfcre_GetAlignMargin();
    /* match: the sum grouped as DW4's, which orders the address registers of the size globals the original's way */
    cwk1 = MWSFD_Malloc(ply, sib + (vib + aib + 64));
    cwk2 = MWSFD_Malloc(ply, sjb + 64);
    rfbret = mwsfcre_MallocRfb(ply, cprm, &rfbbuf);
    frmret = mwsfcre_MallocTab(ply, cprm, frmtbl);
    adxibuf_p = MWSFD_Malloc(ply, adxibuf);
    adxwk_p = MWSFD_Malloc(ply, adxwk);
    picusr_p = MWSFD_Malloc(ply, 2048);
    hnwork_p = MWSFD_Malloc(ply, hnwksiz);
    buf700_p = MWSFD_Malloc(ply, buf700siz);
    fname_p = MWSFD_Malloc(ply, fnamesiz);
    if (cwk1 == 0 || cwk2 == 0 || rfbret != 0 || frmret != 0 || adxibuf_p == 0 || adxwk_p == 0 || picusr_p == 0 ||
        hnwork_p == 0 || fname_p == 0 || buf700_p == 0) {
        MWSFSVM_Error(E2053002_not_enough_work);
        mwsfcre_AllFree(ply);
        return 0;
    }
    mwsfd_sisjadr = ((unsigned int)cwk2 + 63) & ~63;
    mwsfcre_CalcFrmRes(cprm, &rfbWidth, &rfbHeight, &cwidth, &cheight);
    mwsfd_mpvpara.rfb_width = cwidth;
    mwsfd_mpvpara.rfb_height = cheight;
    mwsfd_mpvpara.max_width = rfbWidth;
    mwsfd_mpvpara.max_height = rfbHeight;
    mwsfd_mpvpara.rfb_adr = 0;
    mwsfd_mpvpara.frm_width = rfbWidth;
    mwsfd_mpvpara.frm_height = rfbHeight;
    mwsfd_mpvpara.count = nfrm;
    mwsfd_mpvpara.ta_adr = 0;
    mwsfd_adxtpara.buf = (char *)adxibuf_p;
    mwsfd_adxtpara.work = (char *)adxwk_p;
    switch (mode) {
    case 1:
        crepara = mwsfd_sfdmps_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    case 2:
        crepara = mwsfd_sfdmpv_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    case 3:
        crepara = mwsfd_vonlysfd_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - 2048;
        ply->inputXSize = 2048;
        break;
    default:
        break;
    }
    crepara.unit = mwsfd_packsize;
    if (sib != 0) {
        sib = sib - sib % mwsfd_packsize;
    }
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    crepara.bufWork = (char *)cwk1;
    crepara.bufSize[0] = sib;
    crepara.bufSize[1] = vib;
    crepara.bufSize[2] = aib;
    crepara.nfrm = nfrm;
    crepara.width = width;
    crepara.height = height;
    crepara.bufFmt = (SfdBufFmt)fmt;
    crepara.work = (char *)hnwork_p;
    crepara.workSize = hnwksiz;
    SFD_SetMpvParaTbl(&mwsfd_mpvpara, (int *)&rfbbuf, (int *)frmtbl);
    if (mode == 1) {
        SFD_SetAdxtPara(&mwsfd_adxtpara);
    }
    SFD_SetSceMpeg(1);
    sfd = SFD_Create(&crepara, 0);
    if (sfd == 0) {
        MWSFLIB_SetErrCode(-305);
        MWSFSVM_Error(E20010703C_mwPlyCreateSofdec_create_error);
        return 0;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(-303);
        MWSFSVM_Error(E20010703D_mwPlyCreateSofdec_set_errcb);
        return 0;
    }
    ply->fname = fname_p;
    ply->fnameMax = fnamesiz;
    mwsfcre_SetupInnerPicUsrBuf(ply, picusr_p, 2048, 64);
    return sfd;
}
