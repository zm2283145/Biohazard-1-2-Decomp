// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm_scan.c */
/* CRI Sofdec player: the frame sync switch, and a frame's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

char E1122629_mwPlySetFrmSync_inv_hn[48] = "E1122629: mwPlySetFrmSync: handle is invalid.";

/* With 1, frames that are late are still handed out instead of dropped. */
// src: DW4 src/cri/mwsffrm.c mwPlySetFrmSync
void mwPlySetFrmSync(MwsfdPly *ply, int frmSync) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122629_mwPlySetFrmSync_inv_hn);
        return;
    }
    ply->frmSync = frmSync;
}

/* Puts the frame's user data, without its 4-byte start code, into the frame record; none while user data is
   switched off or the player still uses its own buffer. */
// src: DW4 src/cri/mwsffrm.c mwply_GetFrmUsrData
void mwsffrm_SetPicUsrInf(MwsfdPly *ply, SfdFrameInfo *frm, MwsfdFrm *out) {
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;
    MwsfdPicUsrBuf *cur = ply->picUsrBuf;
    char *data = frm->picUsr->data;
    int size = frm->picUsr->len;

    if (MWSFD_GetUsePicUsr() != 1 || cur == sys) {
        out->usrdat = 0;
        out->usrdatlen = 0;
        return;
    }
    if (data != 0 && size >= 5) {
        data += 4;
        size -= 4;
    }
    out->usrdat = data;
    out->usrdatlen = size;
}

/* The frame number at `time` (in `tunit` per second) for `fps`, the frame rate times 1000, worked out in 64 bits. */
// src: DW4 src/cri/mwsffrm.c mwply_MulDivMs, which does the same through UTY_MulDiv
int mwsffrm_CalcFrmCnt(int time, int fps, int tunit) {
    long t = time;
    long f = fps;
    long u = tunit;

    return t * f / (u * 1000);
}
