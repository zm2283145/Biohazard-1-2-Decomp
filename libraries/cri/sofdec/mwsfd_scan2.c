// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > mwsfd_scan2.c */
/* CRI Sofdec player library: starting the Sofdec library under it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c. */
#define mwsfd_sfd_iprm mwsfd_initsfdpara
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define SFD_VERSION_WORK 11136 /* sizeof(SfdPly) in Outbreak */

extern SfdInitPrm mwsfd_sfd_iprm;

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

#ifndef VERSION_F2
unsigned int D_00220A98[16] = {
    (unsigned int)D_00222460, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler,
    (unsigned int)D_002229B0, (unsigned int)sfadx_handler, (unsigned int)D_00222280,
    (unsigned int)D_00222978, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

char mwsfd_sfd_version[8] = "1.862";

char E011081_mwPlySfdInit_Not_compatible_SFD_Version[56] = "E011081 mwPlySfdInit: Not compatible SFD V"
    "ersion.";

#ifdef VERSION_F2
unsigned int D_00227698[16] = {
    (unsigned int)D_00229060, (unsigned int)sfmps_handler, (unsigned int)sfmpv_handler,
    (unsigned int)f2_D_002295B0, (unsigned int)sfadx_handler, (unsigned int)D_00228E80,
    (unsigned int)D_00229578, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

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

