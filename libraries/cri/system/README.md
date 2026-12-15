# System

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **system**

**This folder:** CRI's shared helpers.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [DTR_Create_f1.c](DTR_Create_f1.c) | File 1 only | `DTR_Create` |
| [DTR_Create_f2.c](DTR_Create_f2.c) | File 2 only | `DTR_Create` |
| [DTX_Open_f1.c](DTX_Open_f1.c) | File 1 only | `DTX_Open` |
| [DTX_Open_f2.c](DTX_Open_f2.c) | File 2 only | `DTX_Open` |
| [UTY_GetTmr.c](UTY_GetTmr.c) | Both games | `UTY_GetTmr` |
| [UTY_MulDiv_f1.c](UTY_MulDiv_f1.c) | File 1 only | `UTY_MulDiv` |
| [UTY_MulDiv_f2.c](UTY_MulDiv_f2.c) | File 2 only | `UTY_MulDiv` |
| [UTY_MulDivRound_f1.c](UTY_MulDivRound_f1.c) | File 1 only | `UTY_MulDivRound` |
| [UTY_MulDivRound_f2.c](UTY_MulDivRound_f2.c) | File 2 only | `UTY_MulDivRound` |
| [UTY_TmrToMsec_f1.c](UTY_TmrToMsec_f1.c) | File 1 only | `UTY_TmrToMsec` |
| [UTY_TmrToMsec_f2.c](UTY_TmrToMsec_f2.c) | File 2 only | `UTY_TmrToMsec` |
| [UTY_TmrToUsec_f1.c](UTY_TmrToUsec_f1.c) | File 1 only | `UTY_TmrToUsec` |
| [UTY_TmrToUsec_f2.c](UTY_TmrToUsec_f2.c) | File 2 only | `UTY_TmrToUsec` |
| [cmptime.c](cmptime.c) | Both games | `UTY_CmpTime` |
| [cri_srd_f2.c](cri_srd_f2.c) | File 2 only | `srd_wait_hst` |
| [dtr.c](dtr.c) | Both games | `DTR_GetStat`, `DTR_Init`, `DTR_Finish`, `DTR_Destroy`, `DTR_Start` and 1 more |
| [dtr_f2.c](dtr_f2.c) | File 2 only | `DTR_Create` |
| [dtr_2.c](dtr_2.c) | Both games | `DTR_ExecHndl`, `DTR_ExecServer` |
| [dtx.c](dtx.c) | Both games | `dtx_create_rmt`, `dtx_destroy_rmt`, `dtx_def_rcvcbf`, `dtx_def_sndcbf`, `DTX_Close` and 2 more |
| [dtx_2.c](dtx_2.c) | Both games | `DTX_Create`, `DTX_SetRcvCbf`, `DTX_SetSndCbf`, `DTX_Init`, `DTX_Finish` and 2 more |
| [dtx_scan.c](dtx_scan.c) | Both games | `DTX_Open`, `DTX_ExecHndl` |
| [dtx_svr_proc_f1.c](dtx_svr_proc_f1.c) | File 1 only | `dtx_svr_proc` |
| [dtx_svr_proc_f2.c](dtx_svr_proc_f2.c) | File 2 only | `dtx_svr_proc` |
| [func_0017E728_f2.c](func_0017E728_f2.c) | File 2 only | `UTY_AddTsum` |
| [mpsutl.c](mpsutl.c) | Both games | `UTY_MemcpyByte`, `UTY_MemcpyDword`, `UTY_MemsetByte`, `UTY_MemsetDword`, `mpsutl_Init` and 1 more |
| [srd.c](srd.c) | Both games | `srd_reset_obj`, `SRD_Create`, `SRD_Destroy`, `SRD_ReqRdDvd`, `SRD_ReqRdHst` and 38 more |
| [srd_0_srd_exec_hst.c](srd_0_srd_exec_hst.c) | Both games | `srd_exec_hst` |
| [srd_check_dvd_error_f1.c](srd_check_dvd_error_f1.c) | File 1 only | `srd_check_dvd_error` |
| [srd_check_dvd_error_f2.c](srd_check_dvd_error_f2.c) | File 2 only | `srd_check_dvd_error` |
| [srd_exec_hst_f1.c](srd_exec_hst_f1.c) | File 1 only | `srd_exec_hst` |
| [srd_exec_hst_f2.c](srd_exec_hst_f2.c) | File 2 only | `srd_exec_hst` |
| [srd_wait_hst_f2.c](srd_wait_hst_f2.c) | File 2 only | `srd_wait_hst` |
| [sud_scan2.c](sud_scan2.c) | Both games | `sud_GetSudDatSize`, `UTY_TmrToSec` |
| [svm.c](svm.c) | Both games | `svm_lock`, `svm_unlock`, `SVM_Unlock`, `SVM_LockVar`, `SVM_LockSync` and 36 more |
| [svm_2.c](svm_2.c) | Both games | `svm_reset_variable`, `SVM_Finish`, `SVM_SetCbTestAndSet` |
| [svm_2_SVM_ItoA.c](svm_2_SVM_ItoA.c) | Both games | `SVM_ItoA` |

Made by `tools/signs.py`.
