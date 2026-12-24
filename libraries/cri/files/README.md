# Files

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **files**

**This folder:** CRI's file system, and its disc and host file reading.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [00323a00_f2.c](00323a00_f2.c) | File 2 only | `htCiExecServer` |
| [00334038_f2.c](00334038_f2.c) | File 2 only | `htci_is_exec_hn` |
| [00335248.c](00335248.c) | Both games | `htCiSetAccessName` |
| [adx_fcch_1.c](adx_fcch_1.c) | Both games | `htCiSetFileSystem64` |
| [cvfs_0_addDevName.c](cvfs_0_addDevName.c) | Both games | `addDevName` |
| [cvfs_0_allocCvFsHn.c](cvfs_0_allocCvFsHn.c) | Both games | `allocCvFsHn` |
| [cvfs_0_cvFsAddDev.c](cvfs_0_cvFsAddDev.c) | Both games | `cvFsAddDev` |
| [cvfs_0_cvFsAddVolume.c](cvfs_0_cvFsAddVolume.c) | Both games | `cvFsAddVolume` |
| [cvfs_0_cvFsCallUsrErrFn.c](cvfs_0_cvFsCallUsrErrFn.c) | Both games | `cvFsCallUsrErrFn` |
| [cvfs_0_cvFsClose.c](cvfs_0_cvFsClose.c) | Both games | `cvFsClose` |
| [cvfs_0_cvFsDelDev.c](cvfs_0_cvFsDelDev.c) | Both games | `cvFsDelDev` |
| [cvfs_0_cvFsEntryErrFunc.c](cvfs_0_cvFsEntryErrFunc.c) | Both games | `cvFsEntryErrFunc` |
| [cvfs_0_cvFsError.c](cvfs_0_cvFsError.c) | Both games | `cvFsError`, `cvFsGetFileSize`, `cvFsGetFileSizeEx`, `cvFsGetFreeSize`, `cvFsChangeDir` and 3 more |
| [cvfs_0_cvFsExecServer.c](cvfs_0_cvFsExecServer.c) | Both games | `cvFsExecServer` |
| [cvfs_0_cvFsFinish.c](cvfs_0_cvFsFinish.c) | Both games | `cvFsFinish` |
| [cvfs_0_cvFsGetDefDev.c](cvfs_0_cvFsGetDefDev.c) | Both games | `cvFsGetDefDev` |
| [cvfs_0_cvFsGetDevName.c](cvfs_0_cvFsGetDevName.c) | Both games | `cvFsGetDevName` |
| [cvfs_0_cvFsGetFileSize64.c](cvfs_0_cvFsGetFileSize64.c) | Both games | `cvFsGetFileSize64` |
| [cvfs_0_cvFsGetFileSizeByHndl.c](cvfs_0_cvFsGetFileSizeByHndl.c) | Both games | `cvFsGetFileSizeByHndl` |
| [cvfs_0_cvFsGetFileSizeEx64.c](cvfs_0_cvFsGetFileSizeEx64.c) | Both games | `cvFsGetFileSizeEx64` |
| [cvfs_0_cvFsGetFsys64Info.c](cvfs_0_cvFsGetFsys64Info.c) | Both games | `cvFsGetFsys64Info` |
| [cvfs_0_cvFsGetMaxByteRate.c](cvfs_0_cvFsGetMaxByteRate.c) | Both games | `cvFsGetMaxByteRate` |
| [cvfs_0_cvFsGetNumTr_f1.c](cvfs_0_cvFsGetNumTr_f1.c) | File 1 only | `cvFsGetNumTr` |
| [cvfs_0_cvFsGetNumTr64.c](cvfs_0_cvFsGetNumTr64.c) | Both games | `cvFsGetNumTr64` |
| [cvfs_0_cvFsGetSctLen_f1.c](cvfs_0_cvFsGetSctLen_f1.c) | File 1 only | `cvFsGetSctLen` |
| [cvfs_0_cvFsGetStat.c](cvfs_0_cvFsGetStat.c) | Both games | `cvFsGetStat` |
| [cvfs_0_cvFsInit.c](cvfs_0_cvFsInit.c) | Both games | `cvFsInit` |
| [cvfs_0_cvFsIsExistDevice.c](cvfs_0_cvFsIsExistDevice.c) | Both games | `cvFsIsExistDevice` |
| [cvfs_0_cvFsIsExistFile.c](cvfs_0_cvFsIsExistFile.c) | Both games | `cvFsIsExistFile` |
| [cvfs_0_cvFsLoadDirInfo.c](cvfs_0_cvFsLoadDirInfo.c) | Both games | `cvFsLoadDirInfo` |
| [cvfs_0_cvFsOpen.c](cvfs_0_cvFsOpen.c) | Both games | `cvFsOpen` |
| [cvfs_0_cvFsOptFn1_f1.c](cvfs_0_cvFsOptFn1_f1.c) | File 1 only | `cvFsOptFn1` |
| [cvfs_0_cvFsOptFn2_f1.c](cvfs_0_cvFsOptFn2_f1.c) | File 1 only | `cvFsOptFn2` |
| [cvfs_0_cvFsReqRd.c](cvfs_0_cvFsReqRd.c) | Both games | `cvFsReqRd` |
| [cvfs_0_cvFsReqWr_f1.c](cvfs_0_cvFsReqWr_f1.c) | File 1 only | `cvFsReqWr` |
| [cvfs_0_cvFsSeek.c](cvfs_0_cvFsSeek.c) | Both games | `cvFsSeek` |
| [cvfs_0_cvFsSetDefDev.c](cvfs_0_cvFsSetDefDev.c) | Both games | `cvFsSetDefDev` |
| [cvfs_0_cvFsSetSctLen.c](cvfs_0_cvFsSetSctLen.c) | Both games | `cvFsSetSctLen` |
| [cvfs_0_cvFsStopTr.c](cvfs_0_cvFsStopTr.c) | Both games | `cvFsStopTr` |
| [cvfs_0_cvFsTell.c](cvfs_0_cvFsTell.c) | Both games | `cvFsTell` |
| [cvfs_0_getDefDev.c](cvfs_0_getDefDev.c) | Both games | `getDefDev` |
| [cvfs_0_getDevice.c](cvfs_0_getDevice.c) | Both games | `getDevice` |
| [cvfs_0_isExistDev.c](cvfs_0_isExistDev.c) | Both games | `isExistDev` |
| [cvfs_0_isNeedDevName.c](cvfs_0_isNeedDevName.c) | Both games | `isNeedDevName` |
| [cvfs_0_releaseCvFsHn.c](cvfs_0_releaseCvFsHn.c) | Both games | `releaseCvFsHn` |
| [cvfs_0_toUpperStr.c](cvfs_0_toUpperStr.c) | Both games | `toUpperStr`, `getDevName` |
| [cvfs_0_variousProc.c](cvfs_0_variousProc.c) | Both games | `variousProc` |
| [dvCiExecHndl_f1.c](dvCiExecHndl_f1.c) | File 1 only | `dvCiExecHndl` |
| [dvCiExecServer_f2.c](dvCiExecServer_f2.c) | File 2 only | `dvCiExecServer` |
| [dvCiGetStat_f2.c](dvCiGetStat_f2.c) | File 2 only | `htCiGetStat` |
| [dvCiLoadFcache_f1.c](dvCiLoadFcache_f1.c) | File 1 only | `dvCiLoadFcache` |
| [dvCiLoadFcache_f2.c](dvCiLoadFcache_f2.c) | File 2 only | `dvCiLoadFcache` |
| [dvCiOpen_f1.c](dvCiOpen_f1.c) | File 1 only | `dvCiOpen` |
| [dvCiOpen_f2.c](dvCiOpen_f2.c) | File 2 only | `dvCiOpen` |
| [dvci.c](dvci.c) | Both games | `dvCiGetInterface`, `dvci_call_errfn`, `dvCiCdSearchFile`, `dvci_is_exec_hn`, `dvCiExecServer` and 19 more |
| [dvci_f2.c](dvci_f2.c) | File 2 only | `dvci_call_errfn`, `dvCiExecServer`, `dvCiGetStat` |
| [dvci_2.c](dvci_2.c) | Both games | `dvCiIsExistFile`, `dvCiGetFileSize`, `dvci_alloc`, `dvci_free`, `dvCiClose` and 5 more |
| [dvci_call_errfn_f2.c](dvci_call_errfn_f2.c) | File 2 only | `dvci_call_errfn` |
| [dvci_get_fstate_f1.c](dvci_get_fstate_f1.c) | File 1 only | `dvci_get_fstate` |
| [dvci_get_fstate_f2.c](dvci_get_fstate_f2.c) | File 2 only | `dvci_get_fstate` |
| [dvci_sub.c](dvci_sub.c) | Both games | `load_flist`, `search_fstate`, `get_fp_from_fname`, `dvci_init_flist` |
| [func_0013A040_f2.c](func_0013A040_f2.c) | File 2 only | `dvci_stricmp` |
| [func_0013B9B0_f2.c](func_0013B9B0_f2.c) | File 2 only | `htCiOptFn1` |
| [func_0016BEC8_f2.c](func_0016BEC8_f2.c) | File 2 only | `cvFsSetCurVolume` |
| [func_0016C098_f2.c](func_0016C098_f2.c) | File 2 only | `cvFsDelVolume` |
| [func_00135AF0_f2.c](func_00135AF0_f2.c) | File 2 only | `cvFsReqWr` |
| [func_00135FA8_f2.c](func_00135FA8_f2.c) | File 2 only | `cvFsGetSctLen` |
| [func_00139CA8_f2.c](func_00139CA8_f2.c) | File 2 only | `dvCiGetNumTr` |
| [func_00139E40_f2.c](func_00139E40_f2.c) | File 2 only | `dvCiOptFn1` |
| [func_00139FE8_f2.c](func_00139FE8_f2.c) | File 2 only | `dvci_charicmp` |
| [func_001367D0_f2.c](func_001367D0_f2.c) | File 2 only | `cvFsOptFn2` |
| [func_001398F0_f2.c](func_001398F0_f2.c) | File 2 only | `dvCiSeek` |
| [func_00136068_f2.c](func_00136068_f2.c) | File 2 only | `cvFsGetNumTr` |
| [func_00136768_f2.c](func_00136768_f2.c) | File 2 only | `cvFsOptFn1` |
| [func_00139390_f2.c](func_00139390_f2.c) | File 2 only | `dvCiExecHndl` |
| [func_00139988_f2.c](func_00139988_f2.c) | File 2 only | `dvCiTell` |
| [htCiGetStat_f2.c](htCiGetStat_f2.c) | File 2 only | `htCiGetStat` |
| [htci.c](htci.c) | Both games | `htCiGetFileSystem64`, `htCiSetLockHost`, `htCiGetLockHost`, `htCiGetInterface`, `htci_wait` and 37 more |
| [htci_f2.c](htci_f2.c) | File 2 only | `htci_alloc` |
| [htci_0_htci_conv_fname.c](htci_0_htci_conv_fname.c) | Both games | `htci_is_bgn_host`, `htci_conv_fname` |
| [htci_call_errfn_f2.c](htci_call_errfn_f2.c) | File 2 only | `htci_call_errfn` |
| [obj_0015A2E0.gcc.c](obj_0015A2E0.gcc.c) | Both games | `func_0015A368`, `htCiGetOutputDebugLevel` |

Made by `tools/signs.py`.
