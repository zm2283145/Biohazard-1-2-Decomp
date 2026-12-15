// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017A5E0.gcc.c */
/* CRI Sofdec player (MWSFD): stopping the decode server at a safe point; MWSTM: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0017A5E0.gcc.c. */
#define func_001758A8 mwPlySaveRsc
#define func_001758C0 mwPlyRestoreRsc
#define func_00179980 MWSFSVM_GotoIdleBorder
#define func_001799F0 MWSFSVR_CheckForceSvrBdr
#define SFX_CnvFrmARGB8888 MWSFD_SetReqSvrBdrHn
#define func_0017A5E0 mwlSfdSleepDecSvr
#define func_0017A630 MWSTM_Init
#define func_0017A638 MWSTM_InitStatic
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int func_001799F0(MwsfdPly *ply);
void SFX_CnvFrmARGB8888(MwsfdPly *ply, int sw);

/* Waits until the decode server has left this player, so that the caller can work on it. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A5E0
void func_0017A5E0(MwsfdPly *ply) {
    func_001758A8();
    SFX_CnvFrmARGB8888(ply, 1);
    func_00179980();
    SFX_CnvFrmARGB8888(ply, 0);
    func_001758C0();
    func_001799F0(ply);
}

/* Nothing to start: returns 0. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A630
int func_0017A630(void) {
    return 0;
}

/* Nothing to start: returns 0. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A638
int func_0017A638(void) {
    return 0;
}
