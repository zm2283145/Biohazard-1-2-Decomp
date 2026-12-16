// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_mwsfcre_AttachPicUsrBuf.c */
/* CRI Sofdec player, creation: the buffer for the pictures' user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

const char E02120501_Internal_Error_mwsfcre_AttachPicUsrBuf[] =
    "E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().";
const char E02120502_mwsfcre_AttachPicUsrBuf_usrdatbuf_is_short[] =
    "E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.";

/* Gives the player a picture user buffer of its own: the first unit bytes of buf as its work, the rest as the
   buffer. */
void mwsfcre_SetupInnerPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit) {
    MwsfdPicUsrBuf *pu = &ply->sysPicUsrBuf;

    ply->udbuf = buf;
    ply->udbufsize = unit;
    ply->ud = 0;
    ply->udsize = 0;
    pu->addr = buf + unit;
    pu->size = size - unit;
    pu->unit = unit;
    ply->picUsrBuf = pu;
}

/* Hands the player's picture user buffer to the Sofdec library; it must hold a unit for each frame of the pool and
   4 more. */
// src: DW4 src/cri/mwsfcre.c mwsfcre_AttachPicUsrBuf
void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply) {
    MwsfdPicUsrBuf *buf = ply->picUsrBuf;
    char *addr;
    int count;
    int unit;

    if (buf == 0) {
        MWSFSVM_Error(E02120501_Internal_Error_mwsfcre_AttachPicUsrBuf);
        return;
    }
    unit = buf->unit;
    count = ply->cre.nfrmPoolWk + 4;
    addr = buf->addr;
    if (buf->size < count * unit) {
        MWSFSVM_Error(E02120502_mwsfcre_AttachPicUsrBuf_usrdatbuf_is_short);
        return;
    }
    if (MWSFD_GetUsePicUsr() != 1) {
        return;
    }
    SFD_SetPicUsrBuf(ply->sfd, addr, count, unit);
}
