// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan2.c */
/* CRI Sofdec player library: starting the Sofdec library under it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#define mwsfd_sfd_iprm mwsfd_initsfdpara
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define SFD_VERSION_WORK 11136 /* sizeof(SfdPly) in Outbreak */

extern SfdInitPrm mwsfd_sfd_iprm;
extern char mwsfd_sfd_version[];
extern char E011081_mwPlySfdInit_Not_compatible_SFD_Version[];

/* Checks the Sofdec library's version, starts it with arg as the vertical sync rate in thousandths, and registers
   the error function. */
// src: DW4 src/cri/mwsfd.c mwPlySfdInit
int mwPlySfdInit(int arg) {
    SfdInitPrm prm = mwsfd_sfd_iprm;
    int result;

    prm.vrate = arg;
    if (SFD_IsHnSize(mwsfd_sfd_version, SFD_VERSION_WORK) != 1) {
        MWSFSVM_Error(E011081_mwPlySfdInit_Not_compatible_SFD_Version);
        return -1;
    }
    if (SFD_Init(&prm) != 0) {
        return MWSFLIB_SetErrCode(-301);
    }
    result = SFD_SetErrFn(0, MWSFLIB_SfdErrFunc, 0);
    if (result != 0) {
        result = MWSFLIB_SetErrCode(-303);
    }
    return result;
}

