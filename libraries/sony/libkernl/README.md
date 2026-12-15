# Libkernl

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libkernl**

**This folder:** The PlayStation 2 kernel: threads, interrupts, modules, files.

Built into the main executable, NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_netwk/](copy_in_netwk) | The copy of this library that is built into NETWK.BIN | 1 |

## Files here

| File | Game | Functions |
|---|---|---|
| [SetT2.c](SetT2.c) | Both games | `SetT2` |
| [_sceFs_Poff_Intr.c](_sceFs_Poff_Intr.c) | Both games | `_sceFs_Poff_Intr` |
| [_sceFs_Rcv_Intr.c](_sceFs_Rcv_Intr.c) | Both games | `_sceFs_Rcv_Intr` |
| [_sceSifCmdIntrHdlr.c](_sceSifCmdIntrHdlr.c) | Both games | `SetGP`, `SetHandlerGP`, `_sceSifCmdIntrHdlr` |
| [cache.c](cache.c) | Both games | `iSyncDCache`, `iInvalidDCache` |
| [deci2.c](deci2.c) | Both games | `sceDeci2Open`, `sceDeci2Close`, `sceDeci2ReqSend`, `sceDeci2Poll`, `sceDeci2GrpOpen` and 3 more |
| [deci2_f1.c](deci2_f1.c) | File 1 only | `sceDeci2ExReqSend` |
| [deci2_f2.c](deci2_f2.c) | File 2 only | `sceDeci2Close`, `sceDeci2GrpClose`, `sceDeci2ExReqSend` |
| [deci2_2_f2.c](deci2_2_f2.c) | File 2 only | `sceDeci2ExLock`, `sceDeci2ExUnLock` |
| [diei.c](diei.c) | Both games | `DIntr` |
| [diei_2.c](diei_2.c) | Both games | `EIntr` |
| [eeloadfile.c](eeloadfile.c) | Both games | `_lf_version`, `sceSifLoadFileReset`, `sceSifUnloadModule`, `sceSifSearchModuleByName`, `sceSifSearchModuleByAddress` and 9 more |
| [eeloadfile_f2.c](eeloadfile_f2.c) | File 2 only | `_lf_version`, `sceSifUnloadModule`, `sceSifSearchModuleByName`, `sceSifSearchModuleByAddress`, `_sceSifLoadElfPart` and 2 more |
| [eeloadfile_scan.c](eeloadfile_scan.c) | Both games | `_lf_bind`, `_sceSifLoadModuleBuffer`, `sceSifStopModule`, `_sceSifLoadModule` |
| [exit.c](exit.c) | Both games | `kCopy`, `SetArg`, `TerminateLibrary`, `ExecPS2`, `LoadExecPS2` and 2 more |
| [fileio.c](fileio.c) | Both games | `sceIoctl` |
| [fileio_1.c](fileio_1.c) | Both games | `sceFsInit` |
| [filestub.c](filestub.c) | Both games | `new_iob`, `get_iob`, `_sceFsSemInit`, `_sceFsWaitS`, `_sceFsSigSema` and 26 more |
| [filestub_f2.c](filestub_f2.c) | File 2 only | `_fs_version`, `sceOpen`, `sceRmdir`, `sceDelDrv`, `sceChdir` and 1 more |
| [filestub_0_scePowerOffHandler.c](filestub_0_scePowerOffHandler.c) | Both games | `scePowerOffHandler` |
| [filestub_scan.c](filestub_scan.c) | Both games | `sceLseek`, `sceWrite`, `sceLseek64` |
| [func_001A6CE0.c](func_001A6CE0.c) | Both games | `func_001A6CE0` |
| [func_001A8738.c](func_001A8738.c) | Both games | `func_001A8738` |
| [func_001AD9A8.c](func_001AD9A8.c) | Both games | `func_001AD9A8` |
| [glue.c](glue.c) | Both games | `sceResetttyinit`, `write`, `read`, `open`, `close` and 8 more |
| [glue_2_f2.c](glue_2_f2.c) | File 2 only | `lseek` |
| [initsys_0_GetSystemCallEntry.c](initsys_0_GetSystemCallEntry.c) | Both games | `GetSystemCallEntry` |
| [initsys_0_InitSystemCallTableAddress.c](initsys_0_InitSystemCallTableAddress.c) | Both games | `InitSystemCallTableAddress` |
| [initsys_0__InitSys.c](initsys_0__InitSys.c) | Both games | `_InitSys` |
| [initsys_0___sce_eh_sema_id_get.c](initsys_0___sce_eh_sema_id_get.c) | Both games | `__sce_eh_sema_id_get` |
| [initsys_0_kCopy_f1.c](initsys_0_kCopy_f1.c) | File 1 only | `kCopy` |
| [initsys_0_kFindAddress.c](initsys_0_kFindAddress.c) | Both games | `kFindAddress` |
| [initsys_0_supplement_crt0.c](initsys_0_supplement_crt0.c) | Both games | `supplement_crt0` |
| [initsys_1.c](initsys_1.c) | Both games | `kCopy` |
| [initsys_2_f1.c](initsys_2_f1.c) | File 1 only | `kCopy` |
| [initsys_3_f1.c](initsys_3_f1.c) | File 1 only | `kCopy` |
| [intr.c](intr.c) | Both games | `DisableIntc` |
| [intr_f2.c](intr_f2.c) | File 2 only | `iEnableIntc`, `iDisableIntc` |
| [intr_1.c](intr_1.c) | Both games | `DisableIntc` |
| [intr_2.c](intr_2.c) | Both games | `DisableIntc` |
| [intr_3.c](intr_3.c) | Both games | `DisableIntc` |
| [intr_4.c](intr_4.c) | Both games | `iEnableIntc`, `iDisableIntc`, `iEnableDmac`, `iDisableDmac` |
| [intr_5.c](intr_5.c) | Both games | `setup` |
| [intr_6_f2.c](intr_6_f2.c) | File 2 only | `iDisableDmac` |
| [intr_7_f2.c](intr_7_f2.c) | File 2 only | `iEnableDmac` |
| [intr_scan.c](intr_scan.c) | Both games | `GetEntryAddress` |
| [iopheap.c](iopheap.c) | Both games | `sceSifAllocIopHeap`, `sceSifAllocSysMemory`, `sceSifFreeSysMemory`, `sceSifFreeIopHeap`, `sceSifLoadIopHeap` and 4 more |
| [iopheap_f2.c](iopheap_f2.c) | File 2 only | `sceSifQueryBlockSize` |
| [iopheap_2_f2.c](iopheap_2_f2.c) | File 2 only | `sceSifQueryMemSize`, `sceSifQueryMaxFreeMemSize`, `sceSifQueryTotalFreeMemSize`, `sceSifQueryBlockTopAddress` |
| [iopheap_scan.c](iopheap_scan.c) | Both games | `sceSifInitIopHeap` |
| [iopnotify.c](iopnotify.c) | Both games | `sceSifInitRebootNotify`, `sceSifSetRebootNotifyBuffer`, `sceSifAddRebootNotifyHandler`, `sceSifRemoveRebootNotifyHandler`, `sceSifExecNotifyHandler` |
| [iopreset.c](iopreset.c) | Both games | `sceSifIsAliveIop`, `sceSifSyncIop`, `sceSifRebootIop` |
| [kprintf2.c](kprintf2.c) | Both games | `kvprintf` |
| [kprintf2_0_deci2Putchar.c](kprintf2_0_deci2Putchar.c) | Both games | `deci2Putchar` |
| [kprintf2_0_ftoi.c](kprintf2_0_ftoi.c) | Both games | `ftoi` |
| [kprintf2_0_kprintf.c](kprintf2_0_kprintf.c) | Both games | `kprintf` |
| [kprintf2_0_kputchar.c](kprintf2_0_kputchar.c) | Both games | `kputchar` |
| [kprintf2_0_scePrintf.c](kprintf2_0_scePrintf.c) | Both games | `scePrintf` |
| [kprintf2_0_serialPutchar.c](kprintf2_0_serialPutchar.c) | Both games | `serialPutchar` |
| [libkernl.c](libkernl.c) | Both games | `VSync`, `VSync2`, `printfloat`, `SetDebugHandler` |
| [libkernl_f2.c](libkernl_f2.c) | File 2 only | `kCopy`, `GetSystemCallTableEntry` |
| [libkernl_1.c](libkernl_1.c) | Both games | `SyncDCache` |
| [libkernl_2.c](libkernl_2.c) | Both games | `SyncDCache` |
| [libkernl_3_f2.c](libkernl_3_f2.c) | File 2 only | `kCopy` |
| [libkernl_4.c](libkernl_4.c) | Both games | `sceDeci2ExLock`, `sceDeci2ExUnLock` |
| [libkernl_6_f2.c](libkernl_6_f2.c) | File 2 only | `Exit` |
| [libkernl_7_f2.c](libkernl_7_f2.c) | File 2 only | `kCopy` |
| [libkernl_8_f2.c](libkernl_8_f2.c) | File 2 only | `kCopy` |
| [libkernl_9_f2.c](libkernl_9_f2.c) | File 2 only | `Exit` |
| [libkernl_10DA58_f2.c](libkernl_10DA58_f2.c) | File 2 only | `iSyncDCache` |
| [libkernl_10E3A8.c](libkernl_10E3A8.c) | Both games | `QueueInit` |
| [libkernl_1108C8.c](libkernl_1108C8.c) | Both games | `_sceFsIobSemaMK` |
| [libkernl_1158F8.c](libkernl_1158F8.c) | Both games | `SetTLBHandler` |
| [libkernl_114668_f1.c](libkernl_114668_f1.c) | File 1 only | `sceSifQueryBlockSize` |
| [libkernl_115448.c](libkernl_115448.c) | Both games | `sceSifResetIop` |
| [libkernl_116508.c](libkernl_116508.c) | Both games | `PatchIsNeeded`, `InitExecPS2` |
| [libkernl_116928.c](libkernl_116928.c) | Both games | `InitAlarm` |
| [libkernl_00310048.c](libkernl_00310048.c) | Both games | `func_00310670`, `func_003107e8`, `func_00310890`, `func_00310900` |
| [sifcmd_0__change_addr.c](sifcmd_0__change_addr.c) | Both games | `_change_addr` |
| [sifcmd_0__sceSifSendCmd.c](sifcmd_0__sceSifSendCmd.c) | Both games | `_sceSifSendCmd` |
| [sifcmd_0__set_sreg.c](sifcmd_0__set_sreg.c) | Both games | `_set_sreg` |
| [sifcmd_0_isceSifSendCmd.c](sifcmd_0_isceSifSendCmd.c) | Both games | `isceSifSendCmd` |
| [sifcmd_0_sceSifAddCmdHandler.c](sifcmd_0_sceSifAddCmdHandler.c) | Both games | `sceSifAddCmdHandler` |
| [sifcmd_0_sceSifExitCmd.c](sifcmd_0_sceSifExitCmd.c) | Both games | `sceSifExitCmd` |
| [sifcmd_0_sceSifGetDataTable.c](sifcmd_0_sceSifGetDataTable.c) | Both games | `sceSifGetDataTable` |
| [sifcmd_0_sceSifGetSreg.c](sifcmd_0_sceSifGetSreg.c) | Both games | `sceSifGetSreg` |
| [sifcmd_0_sceSifInitCmd.c](sifcmd_0_sceSifInitCmd.c) | Both games | `sceSifInitCmd` |
| [sifcmd_0_sceSifRemoveCmdHandler.c](sifcmd_0_sceSifRemoveCmdHandler.c) | Both games | `sceSifRemoveCmdHandler` |
| [sifcmd_0_sceSifSendCmd.c](sifcmd_0_sceSifSendCmd.c) | Both games | `sceSifSendCmd` |
| [sifcmd_0_sceSifSetCmdBuffer.c](sifcmd_0_sceSifSetCmdBuffer.c) | Both games | `sceSifSetCmdBuffer` |
| [sifcmd_0_sceSifSetSreg.c](sifcmd_0_sceSifSetSreg.c) | Both games | `sceSifSetSreg` |
| [sifcmd_0_sceSifSetSysCmdBuffer.c](sifcmd_0_sceSifSetSysCmdBuffer.c) | Both games | `sceSifSetSysCmdBuffer` |
| [sifrpc.c](sifrpc.c) | Both games | `sceSifExecRequest` |
| [sifrpc_0__alarm_bind.c](sifrpc_0__alarm_bind.c) | Both games | `_alarm_bind` |
| [sifrpc_0__alarm_rdata.c](sifrpc_0__alarm_rdata.c) | Both games | `_alarm_rdata` |
| [sifrpc_0__request_bind.c](sifrpc_0__request_bind.c) | Both games | `_request_bind` |
| [sifrpc_0__request_call.c](sifrpc_0__request_call.c) | Both games | `_request_call` |
| [sifrpc_0__request_end.c](sifrpc_0__request_end.c) | Both games | `_request_end` |
| [sifrpc_0__request_rdata.c](sifrpc_0__request_rdata.c) | Both games | `_request_rdata` |
| [sifrpc_0__sceRpcFreePacket.c](sifrpc_0__sceRpcFreePacket.c) | Both games | `_sceRpcFreePacket` |
| [sifrpc_0__sceRpcGetFPacket.c](sifrpc_0__sceRpcGetFPacket.c) | Both games | `_sceRpcGetFPacket` |
| [sifrpc_0__sceRpcGetFPacket2.c](sifrpc_0__sceRpcGetFPacket2.c) | Both games | `_sceRpcGetFPacket2` |
| [sifrpc_0__sceRpcGetPacket.c](sifrpc_0__sceRpcGetPacket.c) | Both games | `_sceRpcGetPacket` |
| [sifrpc_0__search_svdata.c](sifrpc_0__search_svdata.c) | Both games | `_search_svdata` |
| [sifrpc_0_sceSifBindRpc.c](sifrpc_0_sceSifBindRpc.c) | Both games | `sceSifBindRpc` |
| [sifrpc_0_sceSifCallRpc.c](sifrpc_0_sceSifCallRpc.c) | Both games | `sceSifCallRpc` |
| [sifrpc_0_sceSifCheckStatRpc.c](sifrpc_0_sceSifCheckStatRpc.c) | Both games | `sceSifCheckStatRpc` |
| [sifrpc_0_sceSifExitRpc.c](sifrpc_0_sceSifExitRpc.c) | Both games | `sceSifExitRpc` |
| [sifrpc_0_sceSifGetNextRequest.c](sifrpc_0_sceSifGetNextRequest.c) | Both games | `sceSifGetNextRequest` |
| [sifrpc_0_sceSifGetOtherData.c](sifrpc_0_sceSifGetOtherData.c) | Both games | `sceSifGetOtherData` |
| [sifrpc_0_sceSifInitRpc.c](sifrpc_0_sceSifInitRpc.c) | Both games | `sceSifInitRpc` |
| [sifrpc_0_sceSifRegisterRpc.c](sifrpc_0_sceSifRegisterRpc.c) | Both games | `sceSifRegisterRpc` |
| [sifrpc_0_sceSifRemoveRpc.c](sifrpc_0_sceSifRemoveRpc.c) | Both games | `sceSifRemoveRpc` |
| [sifrpc_0_sceSifRemoveRpcQueue.c](sifrpc_0_sceSifRemoveRpcQueue.c) | Both games | `sceSifRemoveRpcQueue` |
| [sifrpc_0_sceSifSetRpcQueue.c](sifrpc_0_sceSifSetRpcQueue.c) | Both games | `sceSifSetRpcQueue` |
| [sifrpc_2.c](sifrpc_2.c) | Both games | `sceSifRpcLoop` |
| [sifrpc_3.c](sifrpc_3.c) | Both games | `sceSifRpcLoop` |
| [thread.c](thread.c) | Both games | `DelayThread`, `_DelayThreadHandler` |
| [thread_0_InitThread.c](thread_0_InitThread.c) | Both games | `InitThread` |
| [thread_0_iRotateThreadReadyQueue.c](thread_0_iRotateThreadReadyQueue.c) | Both games | `iRotateThreadReadyQueue` |
| [thread_0_iSuspendThread.c](thread_0_iSuspendThread.c) | Both games | `iGetThreadId`, `iSuspendThread` |
| [thread_0_iWakeupThread.c](thread_0_iWakeupThread.c) | Both games | `iGetThreadId`, `iWakeupThread` |
| [thread_0_topThread.c](thread_0_topThread.c) | Both games | `topThread` |
| [timer.c](timer.c) | Both games | `SetT2_COUNT`, `SetT2_MODE`, `SetT2_COMP`, `InitTimer`, `EndTimer` and 27 more |
| [timer_port.c](timer_port.c) | Both games | `sceTimerFreq2BusClock` |
| [timeralarm_0_AlarmHandler.c](timeralarm_0_AlarmHandler.c) | Both games | `AlarmHandler` |
| [timeralarm_0_ReleaseTimerAlarm.c](timeralarm_0_ReleaseTimerAlarm.c) | Both games | `ReleaseTimerAlarm` |
| [timeralarm_0_SetTimerAlarm.c](timeralarm_0_SetTimerAlarm.c) | Both games | `SetTimerAlarm` |
| [timeralarm_0__sceTimerAlarmInit.c](timeralarm_0__sceTimerAlarmInit.c) | Both games | `_sceTimerAlarmInit` |
| [timeralarm_0_iReleaseTimerAlarm.c](timeralarm_0_iReleaseTimerAlarm.c) | Both games | `iReleaseTimerAlarm` |
| [timeralarm_0_iSetTimerAlarm.c](timeralarm_0_iSetTimerAlarm.c) | Both games | `iSetTimerAlarm` |
| [tlbfunc.c](tlbfunc.c) | Both games | `ExpandScratchPad` |
| [tlbfunc_1.c](tlbfunc_1.c) | Both games | `GetTLBEntry` |
| [tlbfunc_2.c](tlbfunc_2.c) | Both games | `ProbeTLBEntry` |
| [tlbfunc_3.c](tlbfunc_3.c) | Both games | `PutTLBEntry` |
| [tlbfunc_4.c](tlbfunc_4.c) | Both games | `iGetTLBEntry` |
| [tlbfunc_5.c](tlbfunc_5.c) | Both games | `iProbeTLBEntry` |
| [tlbfunc_6.c](tlbfunc_6.c) | Both games | `iPutTLBEntry` |
| [tlbfunc_7.c](tlbfunc_7.c) | Both games | `iSetTLBEntry` |
| [tlbfunc_8.c](tlbfunc_8.c) | Both games | `InitTLB32MB` |
| [tty_0_QueuePeekReadDone.c](tty_0_QueuePeekReadDone.c) | Both games | `QueuePeekReadDone` |
| [tty_0_QueuePeekWriteDone.c](tty_0_QueuePeekWriteDone.c) | Both games | `QueuePeekWriteDone` |
| [tty_0_sceTtyHandler.c](tty_0_sceTtyHandler.c) | Both games | `sceTtyHandler` |
| [tty_0_sceTtyInit.c](tty_0_sceTtyInit.c) | Both games | `sceTtyInit` |
| [tty_0_sceTtyRead.c](tty_0_sceTtyRead.c) | Both games | `sceTtyRead` |
| [tty_0_sceTtyWrite.c](tty_0_sceTtyWrite.c) | Both games | `sceTtyWrite` |

Made by `tools/signs.py`.
