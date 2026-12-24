# Adx

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **adx**

**This folder:** CRI ADX: music and sound streams.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [ADXB_DecodeHeaderAc3_f1.c](ADXB_DecodeHeaderAc3_f1.c) | File 1 only | `ADXB_DecodeHeaderAc3` |
| [ADXB_DecodeHeaderAc3_f2.c](ADXB_DecodeHeaderAc3_f2.c) | File 2 only | `ADXB_DecodeHeaderAc3` |
| [ADXB_DecodeHeaderSpsd_f1.c](ADXB_DecodeHeaderSpsd_f1.c) | File 1 only | `ADXB_DecodeHeaderSpsd` |
| [ADXB_DecodeHeaderSpsd_f2.c](ADXB_DecodeHeaderSpsd_f2.c) | File 2 only | `ADXB_DecodeHeaderSpsd` |
| [ADXB_ExecOneAc3_f1.c](ADXB_ExecOneAc3_f1.c) | File 1 only | `ADXB_ExecOneAc3` |
| [ADXB_ExecOneAc3_f2.c](ADXB_ExecOneAc3_f2.c) | File 2 only | `ADXB_ExecOneAc3` |
| [ADXB_Stop_f1.c](ADXB_Stop_f1.c) | File 1 only | `ADXB_Stop` |
| [ADXB_Stop_f2.c](ADXB_Stop_f2.c) | File 2 only | `ADXB_Stop` |
| [ADXSJD_SetInSj_f2.c](ADXSJD_SetInSj_f2.c) | File 2 only | `ADXSJD_SetInSj` |
| [ADXT_ExecRdCompChk_f1.c](ADXT_ExecRdCompChk_f1.c) | File 1 only | `ADXT_ExecRdCompChk` |
| [ADXT_ExecRdCompChk_f2.c](ADXT_ExecRdCompChk_f2.c) | File 2 only | `ADXT_ExecRdCompChk` |
| [ADX_DecodeSteFloat_f1.c](ADX_DecodeSteFloat_f1.c) | File 1 only | `ADX_DecodeSteFloat` |
| [ADX_DecodeSteFloat_f2.c](ADX_DecodeSteFloat_f2.c) | File 2 only | `ADX_DecodeSteFloat` |
| [ADX_GetCoefficient.c](ADX_GetCoefficient.c) | Both games | `ADX_GetCoefficient` |
| [PS2RNA_Init.c](PS2RNA_Init.c) | Both games | `PS2RNA_Init`, `PS2RNA_SendOutMode` |
| [PS2RNA_Init_f2.c](PS2RNA_Init_f2.c) | File 2 only | `PS2RNA_Init` |
| [PS2RNA_SetBitPerSmpl_f1.c](PS2RNA_SetBitPerSmpl_f1.c) | File 1 only | `PS2RNA_SetBitPerSmpl` |
| [PS2RNA_SetBitPerSmpl_f2.c](PS2RNA_SetBitPerSmpl_f2.c) | File 2 only | `PS2RNA_SetBitPerSmpl` |
| [PS2RNA_Stop_f1.c](PS2RNA_Stop_f1.c) | File 1 only | `PS2RNA_Stop` |
| [PS2RNA_Stop_f2.c](PS2RNA_Stop_f2.c) | File 2 only | `PS2RNA_Stop` |
| [adx_bahx.c](adx_bahx.c) | Both games | `ADXB_SetAc3InSj`, `ADXB_SetAc3DecSmpl`, `ADXB_Ac3TermSupply`, `ADXB_SetAhxInSj`, `ADXB_SetAhxDecSmpl` and 1 more |
| [adx_bahx_f2.c](adx_bahx_f2.c) | File 2 only | `ADXB_ExecOneAhx` |
| [adx_bahx_2.c](adx_bahx_2.c) | Both games | `ADXB_ExecOneAhx` |
| [adx_bsc.c](adx_bsc.c) | Both games | `ADXB_GetNumChan` |
| [adx_bsc_f2.c](adx_bsc_f2.c) | File 2 only | `ADXSTM_GetSj`, `ADXSJD_GetDecPos`, `ADXSJD_GetDecDtLen`, `func_0013EDA0`, `ADXB_GetBlkSmpl` and 1 more |
| [adx_bsc_1_f2.c](adx_bsc_1_f2.c) | File 2 only | `func_0012FA70` |
| [adx_bsc_2.c](adx_bsc_2.c) | Both games | `ADXB_GetOutBps`, `ADXB_GetAinfLen`, `ADXB_GetDefOutVol`, `ADXB_GetDefPan`, `adxb_get_key` and 4 more |
| [adx_bsc_3_f2.c](adx_bsc_3_f2.c) | File 2 only | `func_0013EDA8` |
| [adx_bsc_4_f2.c](adx_bsc_4_f2.c) | File 2 only | `func_0012FA80` |
| [adx_dcd.c](adx_dcd.c) | Both games | `ADX_DecodeInfoAinf` |
| [adx_dcd3.c](adx_dcd3.c) | Both games | `ADX_DecodeMonoFloat`, `ADX_DecodeSteFloatAsSte`, `ADX_DecodeSteFloatAsMono` |
| [adx_fcch.c](adx_fcch.c) | Both games | `atan2` |
| [adx_fcch_2.c](adx_fcch_2.c) | Both games | `SJERR_CallErr` |
| [adx_fini.c](adx_fini.c) | Both games | `ADXF_Init`, `ADXF_Finish` |
| [adx_fs.c](adx_fs.c) | Both games | `adxf_CloseLdptnwHn`, `ADXF_GetPtStatEx`, `ADXF_GetPtStat`, `adxf_CreateAdxFs`, `adxf_SetAfsFileInfo` and 1 more |
| [adx_fsvr.c](adx_fsvr.c) | Both games | `ADXT_ExecFsSvr` |
| [adx_inis_f2.c](adx_inis_f2.c) | File 2 only | `adxt_exec_main_thrd` |
| [adx_inis_0_ADXT_Finish.c](adx_inis_0_ADXT_Finish.c) | Both games | `ADXT_Finish` |
| [adx_inis_0_ADXT_Init.c](adx_inis_0_ADXT_Init.c) | Both games | `ADXT_Init` |
| [adx_inis_0_ADXT_ResetLibrary.c](adx_inis_0_ADXT_ResetLibrary.c) | Both games | `ADXT_ResetLibrary` |
| [adx_inis_0_adxt_exec_fssvr.c](adx_inis_0_adxt_exec_fssvr.c) | Both games | `adxt_exec_fssvr` |
| [adx_inis_0_adxt_exec_main_nothrd.c](adx_inis_0_adxt_exec_main_nothrd.c) | Both games | `adxt_exec_main_nothrd` |
| [adx_inis_0_adxt_exec_main_thrd.c](adx_inis_0_adxt_exec_main_thrd.c) | Both games | `adxt_exec_main_thrd` |
| [adx_inis_0_adxt_exec_tsvr.c](adx_inis_0_adxt_exec_tsvr.c) | Both games | `adxt_exec_tsvr` |
| [adx_lsc.c](adx_lsc.c) | Both games | `ADXT_EntryFname`, `ADXT_EntryAfs`, `ADXT_SetSeamlessLp`, `ADXT_StartFnameLp`, `ADXT_ReleaseSeamless` and 2 more |
| [adx_mps2_0_ADXM_SetupThrd.c](adx_mps2_0_ADXM_SetupThrd.c) | Both games | `ADXM_SetupThrd` |
| [adx_mps2_0_ADXM_ShutdownThrd.c](adx_mps2_0_ADXM_ShutdownThrd.c) | Both games | `ADXM_ShutdownThrd` |
| [adx_mps2_0__adxm_lock.c](adx_mps2_0__adxm_lock.c) | Both games | `_adxm_lock` |
| [adx_mps2_0__adxm_unlock.c](adx_mps2_0__adxm_unlock.c) | Both games | `_adxm_unlock` |
| [adx_mps2_0_adxm_ShutdownMwIdleThrd.c](adx_mps2_0_adxm_ShutdownMwIdleThrd.c) | Both games | `adxm_ShutdownMwIdleThrd` |
| [adx_mps2_0_adxm_ShutdownVsyncThrd.c](adx_mps2_0_adxm_ShutdownVsyncThrd.c) | Both games | `adxm_ShutdownVsyncThrd` |
| [adx_mps2_0_adxm_goto_mwidle_border.c](adx_mps2_0_adxm_goto_mwidle_border.c) | Both games | `adxm_goto_mwidle_border` |
| [adx_mps2_0_adxm_goto_svr_border.c](adx_mps2_0_adxm_goto_svr_border.c) | Both games | `adxm_goto_svr_border` |
| [adx_mps2_0_adxm_safe_proc.c](adx_mps2_0_adxm_safe_proc.c) | Both games | `adxm_safe_proc` |
| [adx_mps2_0_adxm_safe_trap.c](adx_mps2_0_adxm_safe_trap.c) | Both games | `adxm_safe_trap` |
| [adx_mps2_0_adxm_vsync_proc.c](adx_mps2_0_adxm_vsync_proc.c) | Both games | `adxm_vsync_proc` |
| [adx_rnaa.c](adx_rnaa.c) | Both games | `ADXRNA_ClearBuf`, `ADXRNA_GetSfreq`, `ADXRNA_GetOutVol`, `ADXRNA_GetOutPan` |
| [adx_rnaa_f2.c](adx_rnaa_f2.c) | File 2 only | `f2_func_0013ED78` |
| [adx_rnaa_1.c](adx_rnaa_1.c) | Both games | `ADXRNA_SetPcmType` |
| [adx_rnaa_2.c](adx_rnaa_2.c) | Both games | `ADXRNA_SetWavFname` |
| [adx_rnaa_3_f2.c](adx_rnaa_3_f2.c) | File 2 only | `func_00132C70`, `ADXRNA_SetBitPerSmpl` |
| [adx_rnaa_4.c](adx_rnaa_4.c) | Both games | `sflib_InitCs` |
| [adx_rnaa_5.c](adx_rnaa_5.c) | Both games | `ADXRNA_SetBitPerSmpl` |
| [adx_rnaa_6_f2.c](adx_rnaa_6_f2.c) | File 2 only | `func_0013EDC8` |
| [adx_rnaa_7_f2.c](adx_rnaa_7_f2.c) | File 2 only | `func_00132C88` |
| [adx_sjd.c](adx_sjd.c) | Both games | `adxsjd_decode_prep` |
| [adx_sjd_f2.c](adx_sjd_f2.c) | File 2 only | `ADXSJD_GetFmtBps`, `func_00132CD0` |
| [adx_sjd_2.c](adx_sjd_2.c) | Both games | `adxsjd_clear`, `adxsjd_decode_exec`, `ADXSJD_ExecHndl` |
| [adx_sjd_3_f2.c](adx_sjd_3_f2.c) | File 2 only | `ADXSJD_SetInSj`, `ADXSJD_GetSfreq`, `ADXSJD_GetBlkSmpl` |
| [adx_stmc.c](adx_stmc.c) | Both games | `ADXSTM_BindFileNw` |
| [adx_stmc_f2.c](adx_stmc_f2.c) | File 2 only | `adxstm_sj_internal_error` |
| [adx_stmc_2_f2.c](adx_stmc_2_f2.c) | File 2 only | `func_0012FDB8` |
| [adx_suht.c](adx_suht.c) | Both games | `ADXPS2_SetupHostFs` |
| [adx_suht_f2.c](adx_suht_f2.c) | File 2 only | `ADXPS2_SetupHostFs` |
| [adx_tlk.c](adx_tlk.c) | Both games | `adxt_start_stm`, `ADXT_GetTimeSfreq2`, `ADXT_ExecServer`, `ADXT_StartSj` |
| [adx_tlk_f2.c](adx_tlk_f2.c) | File 2 only | `adxt_time_adjust_trap` |
| [adx_tlk_scan.c](adx_tlk_scan.c) | Both games | `ADXT_SetDefSvrFreq` |
| [adx_tsvr.c](adx_tsvr.c) | Both games | `adxt_trap_entry` |
| [adx_xpnd_f2.c](adx_xpnd_f2.c) | File 2 only | `ADXPD_Init` |
| [adx_xpnd_1_f2.c](adx_xpnd_1_f2.c) | File 2 only | `ADXPD_Finish` |
| [adxac3.c](adxac3.c) | Both games | `ADXB_ExecOneAc3`, `ADXB_DecodeHeaderAc3` |
| [adxac3_f2.c](adxac3_f2.c) | File 2 only | `ADXB_SetAc3InSj` |
| [adxac3_scan.c](adxac3_scan.c) | Both games | `ADXB_CheckAc3` |
| [adxaiff.c](adxaiff.c) | Both games | `AIFF_GetInfo`, `ADXB_CheckAiff`, `ADX_DecodeInfoAiff`, `ADXB_ExecOneAiff16` |
| [adxaiff_scan.c](adxaiff_scan.c) | Both games | `ADXB_DecodeHeaderAiff`, `ADXB_ExecOneAiff` |
| [adxamp.c](adxamp.c) | Both games | `ADXAMP_Init`, `ADXAMP_Finish`, `ADXAMP_Create`, `ADXAMP_Destroy`, `ADXAMP_GetStat` and 9 more |
| [adxau.c](adxau.c) | Both games | `AU_GetInfo`, `ADXB_CheckAu`, `ADX_DecodeInfoAu`, `ADXB_ExecOneAu16`, `ADXB_ExecOneAiff8` and 2 more |
| [adxau_1.c](adxau_1.c) | Both games | `ADXB_ExecOneAu8` |
| [adxau_scan.c](adxau_scan.c) | Both games | `ADXB_DecodeHeaderAu` |
| [adxb.c](adxb.c) | Both games | `adxb_DefGetWr`, `adxb_DefAddWr`, `ADXB_DecodeHeader`, `ADXB_EntryGetWrFunc`, `ADXB_EntryAddWrFunc` and 16 more |
| [adxb_f2.c](adxb_f2.c) | File 2 only | `ADXB_Init` |
| [adxb_1_f1.c](adxb_1_f1.c) | File 1 only | `ADXB_Finish` |
| [adxb_1_f2.c](adxb_1_f2.c) | File 2 only | `ADXB_Finish` |
| [adxb_2.c](adxb_2.c) | Both games | `ADXB_EvokeExpandMono`, `ADXB_EvokeDecode` |
| [adxb_scan.c](adxb_scan.c) | Both games | `ADXB_Init`, `ADXB_Destroy`, `ADXB_DecodeHeaderAdx`, `ADXB_ExecServer` |
| [adxb_scan2.c](adxb_scan2.c) | Both games | `ADXB_Create`, `ADXB_GetDataId`, `ADXB_TakeSnapshot`, `ADXB_RestoreSnapshot`, `ADXB_SetExtString` |
| [adxcrs.c](adxcrs.c) | Both games | `ADXCRS_Init`, `ADXCRS_Lock`, `ADXCRS_Unlock` |
| [adxdcd.c](adxdcd.c) | Both games | `ADX_ScanInfoCode`, `ADX_IsAdxFmt`, `ADX_DecodeInfo`, `ADX_DecodeInfoExADPCM2`, `ADX_DecodeInfoExVer` and 9 more |
| [adxdvd.c](adxdvd.c) | Both games | `adxps2_err_dvd`, `ADXPS2_SetupDvdFs`, `ADXPS2_LoadFcacheDvd`, `ADXPS2_LoadFcacheDvdMem`, `ADXPS2_SetRdModeDvd` and 5 more |
| [adxdvd_f2.c](adxdvd_f2.c) | File 2 only | `ADXPS2_IsExistFileDvd`, `ADXPS2_SetDvdLayer`, `ADXPS2_GetDvdLayer`, `ADXPS2_SeekDvd`, `ADXT_SetSrdRmodeSw` |
| [adxenc.c](adxenc.c) | Both games | `ADXSJE_Finish`, `ADXSJE_Create`, `ADXSJE_ExecServer` |
| [adxenc_f2.c](adxenc_f2.c) | File 2 only | `ADXSJE_Init`, `ADXSJE_Finish`, `ADXSJE_ExecServer` |
| [adxenc_0_ADXKEY_CallErrFunc_f1.c](adxenc_0_ADXKEY_CallErrFunc_f1.c) | File 1 only | `ADXKEY_CallErrFunc` |
| [adxenc_0_ADXKEY_EntryErrFunc_f1.c](adxenc_0_ADXKEY_EntryErrFunc_f1.c) | File 1 only | `ADXKEY_EntryErrFunc` |
| [adxenc_0_ADXKEY_Finish.c](adxenc_0_ADXKEY_Finish.c) | Both games | `ADXKEY_Finish` |
| [adxenc_0_ADXKEY_GenerateKey.c](adxenc_0_ADXKEY_GenerateKey.c) | Both games | `ADXKEY_GenerateKey` |
| [adxenc_0_ADXKEY_GetDefKey.c](adxenc_0_ADXKEY_GetDefKey.c) | Both games | `ADXKEY_GetDefKey` |
| [adxenc_0_ADXKEY_GetNextKey.c](adxenc_0_ADXKEY_GetNextKey.c) | Both games | `ADXKEY_GetNextKey` |
| [adxenc_0_ADXKEY_Init.c](adxenc_0_ADXKEY_Init.c) | Both games | `ADXKEY_Init` |
| [adxenc_0_ADXKEY_NopFunc_f1.c](adxenc_0_ADXKEY_NopFunc_f1.c) | File 1 only | `ADXKEY_NopFunc` |
| [adxenc_0_ADXSJE_CalcLpInfo.c](adxenc_0_ADXSJE_CalcLpInfo.c) | Both games | `ADXSJE_CalcLpInfo` |
| [adxenc_0_ADXSJE_ClearAinf.c](adxenc_0_ADXSJE_ClearAinf.c) | Both games | `ADXSJE_ClearAinf` |
| [adxenc_0_ADXSJE_Destroy.c](adxenc_0_ADXSJE_Destroy.c) | Both games | `ADXSJE_Destroy` |
| [adxenc_0_ADXSJE_GetEncDtLen.c](adxenc_0_ADXSJE_GetEncDtLen.c) | Both games | `ADXSJE_GetEncDtLen` |
| [adxenc_0_ADXSJE_GetEncNumSmpl_f1.c](adxenc_0_ADXSJE_GetEncNumSmpl_f1.c) | File 1 only | `ADXSJE_GetEncNumSmpl` |
| [adxenc_0_ADXSJE_GetEncPos_f1.c](adxenc_0_ADXSJE_GetEncPos_f1.c) | File 1 only | `ADXSJE_GetEncPos` |
| [adxenc_0_ADXSJE_GetInfo.c](adxenc_0_ADXSJE_GetInfo.c) | Both games | `ADXSJE_GetInfo` |
| [adxenc_0_ADXSJE_GetStat.c](adxenc_0_ADXSJE_GetStat.c) | Both games | `ADXSJE_GetStat` |
| [adxenc_0_ADXSJE_GetVerStr.c](adxenc_0_ADXSJE_GetVerStr.c) | Both games | `ADXSJE_GetVerStr` |
| [adxenc_0_ADXSJE_GetVersion.c](adxenc_0_ADXSJE_GetVersion.c) | Both games | `ADXSJE_GetVersion` |
| [adxenc_0_ADXSJE_SetAinfDataId.c](adxenc_0_ADXSJE_SetAinfDataId.c) | Both games | `ADXSJE_SetAinfDataId` |
| [adxenc_0_ADXSJE_SetAinfOutputPan.c](adxenc_0_ADXSJE_SetAinfOutputPan.c) | Both games | `ADXSJE_SetAinfOutputPan` |
| [adxenc_0_ADXSJE_SetAinfOutputVol.c](adxenc_0_ADXSJE_SetAinfOutputVol.c) | Both games | `ADXSJE_SetAinfOutputVol` |
| [adxenc_0_ADXSJE_SetBlkLen.c](adxenc_0_ADXSJE_SetBlkLen.c) | Both games | `ADXSJE_SetBlkLen` |
| [adxenc_0_ADXSJE_SetBlkSmpl.c](adxenc_0_ADXSJE_SetBlkSmpl.c) | Both games | `ADXSJE_SetBlkSmpl` |
| [adxenc_0_ADXSJE_SetCof.c](adxenc_0_ADXSJE_SetCof.c) | Both games | `ADXSJE_SetCof` |
| [adxenc_0_ADXSJE_SetConfigSfa.c](adxenc_0_ADXSJE_SetConfigSfa.c) | Both games | `ADXSJE_SetConfigSfa` |
| [adxenc_0_ADXSJE_SetEncPos.c](adxenc_0_ADXSJE_SetEncPos.c) | Both games | `ADXSJE_SetEncPos` |
| [adxenc_0_ADXSJE_SetExtString_f1.c](adxenc_0_ADXSJE_SetExtString_f1.c) | File 1 only | `ADXSJE_SetExtString` |
| [adxenc_0_ADXSJE_SetHdInfoSize.c](adxenc_0_ADXSJE_SetHdInfoSize.c) | Both games | `ADXSJE_SetHdInfoSize` |
| [adxenc_0_ADXSJE_SetInSj.c](adxenc_0_ADXSJE_SetInSj.c) | Both games | `ADXSJE_SetInSj` |
| [adxenc_0_ADXSJE_SetLpEndOfst.c](adxenc_0_ADXSJE_SetLpEndOfst.c) | Both games | `ADXSJE_SetLpEndOfst` |
| [adxenc_0_ADXSJE_SetLpEndPos.c](adxenc_0_ADXSJE_SetLpEndPos.c) | Both games | `ADXSJE_SetLpEndPos` |
| [adxenc_0_ADXSJE_SetLpInsNsmpl.c](adxenc_0_ADXSJE_SetLpInsNsmpl.c) | Both games | `ADXSJE_SetLpInsNsmpl` |
| [adxenc_0_ADXSJE_SetLpStartPos.c](adxenc_0_ADXSJE_SetLpStartPos.c) | Both games | `ADXSJE_SetLpStartPos` |
| [adxenc_0_ADXSJE_SetNumChan.c](adxenc_0_ADXSJE_SetNumChan.c) | Both games | `ADXSJE_SetNumChan` |
| [adxenc_0_ADXSJE_SetNumLoop.c](adxenc_0_ADXSJE_SetNumLoop.c) | Both games | `ADXSJE_SetNumLoop` |
| [adxenc_0_ADXSJE_SetOutBps.c](adxenc_0_ADXSJE_SetOutBps.c) | Both games | `ADXSJE_SetOutBps` |
| [adxenc_0_ADXSJE_SetOutSj.c](adxenc_0_ADXSJE_SetOutSj.c) | Both games | `ADXSJE_SetOutSj` |
| [adxenc_0_ADXSJE_SetSfreq.c](adxenc_0_ADXSJE_SetSfreq.c) | Both games | `ADXSJE_SetSfreq` |
| [adxenc_0_ADXSJE_SetTotalNumSmpl.c](adxenc_0_ADXSJE_SetTotalNumSmpl.c) | Both games | `ADXSJE_SetTotalNumSmpl` |
| [adxenc_0_ADXSJE_Start.c](adxenc_0_ADXSJE_Start.c) | Both games | `ADXSJE_Start` |
| [adxenc_0_ADXSJE_Stop.c](adxenc_0_ADXSJE_Stop.c) | Both games | `ADXSJE_Stop` |
| [adxenc_0_adxsje_nsmpl_to_ofst.c](adxenc_0_adxsje_nsmpl_to_ofst.c) | Both games | `adxsje_nsmpl_to_ofst` |
| [adxenc_0_adxsje_write_end_code.c](adxenc_0_adxsje_write_end_code.c) | Both games | `adxsje_write_end_code` |
| [adxenc_0_iirflt_create.c](adxenc_0_iirflt_create.c) | Both games | `iirflt_create` |
| [adxenc_0_iirflt_destroy_f1.c](adxenc_0_iirflt_destroy_f1.c) | File 1 only | `iirflt_destroy` |
| [adxenc_0_iirflt_init_f1.c](adxenc_0_iirflt_init_f1.c) | File 1 only | `iirflt_init` |
| [adxenc_0_iirflt_put_sig.c](adxenc_0_iirflt_put_sig.c) | Both games | `iirflt_put_sig` |
| [adxenc_0_iirflt_set_coef.c](adxenc_0_iirflt_set_coef.c) | Both games | `iirflt_set_coef` |
| [adxenc_0_iirflt_set_delay.c](adxenc_0_iirflt_set_delay.c) | Both games | `iirflt_set_delay` |
| [adxenc_0_pflt_calc_coef.c](adxenc_0_pflt_calc_coef.c) | Both games | `pflt_calc_coef` |
| [adxenc_0_pflt_create.c](adxenc_0_pflt_create.c) | Both games | `pflt_create` |
| [adxenc_0_pflt_destroy.c](adxenc_0_pflt_destroy.c) | Both games | `pflt_destroy` |
| [adxenc_0_pflt_get_rsig.c](adxenc_0_pflt_get_rsig.c) | Both games | `pflt_get_rsig` |
| [adxenc_0_pflt_get_rsig_q.c](adxenc_0_pflt_get_rsig_q.c) | Both games | `pflt_get_rsig_q` |
| [adxenc_0_pflt_set_coef.c](adxenc_0_pflt_set_coef.c) | Both games | `pflt_set_coef` |
| [adxenc_0_pflt_set_delay.c](adxenc_0_pflt_set_delay.c) | Both games | `pflt_set_delay` |
| [adxenc_0_pflt_set_rsig_q.c](adxenc_0_pflt_set_rsig_q.c) | Both games | `pflt_set_rsig_q` |
| [adxenc_1.c](adxenc_1.c) | Both games | `ADXKEY_EntryErrFunc`, `ADXKEY_CallErrFunc`, `ADXKEY_Init`, `ADXKEY_Finish`, `ADXKEY_GenerateKey` and 2 more |
| [adxenc_1_scan.c](adxenc_1_scan.c) | Both games | `pflt_calc_gain` |
| [adxenc_2.c](adxenc_2.c) | Both games | `iirflt_get_delay`, `pflt_put_sig`, `adxsje_get_pcm_data`, `adxsje_calc_rsig`, `adxsje_encode_blk` and 6 more |
| [adxenc_3_f2.c](adxenc_3_f2.c) | File 2 only | `iirflt_init`, `iirflt_destroy`, `ADXSJE_SetExtString` |
| [adxenc_scan.c](adxenc_scan.c) | Both games | `ADXSJE_Init` |
| [adxenc_scan2.c](adxenc_scan2.c) | Both games | `adxsje_set_rsig` |
| [adxerrs.c](adxerrs.c) | Both games | `ADXERR_Init`, `ADXERR_Finish`, `ADXERR_EntryErrFunc`, `ADXERR_CallErrFunc1`, `ADXERR_CallErrFunc2` and 2 more |
| [adxf_f2.c](adxf_f2.c) | File 2 only | `ADXF_LoadPartition`, `ADXF_LoadPartitionNw`, `ADXF_LoadPartitionFromAfsNw`, `ADXF_LoadPartitionFmgLongNw`, `ADXF_LoadPartitionFromAfsFmgLongNw` and 6 more |
| [adxf_0_ADXF_CALC_BYTE2SCT.c](adxf_0_ADXF_CALC_BYTE2SCT.c) | Both games | `ADXF_CALC_BYTE2SCT` |
| [adxf_0_ADXF_Close.c](adxf_0_ADXF_Close.c) | Both games | `ADXF_Close` |
| [adxf_0_ADXF_CloseAll.c](adxf_0_ADXF_CloseAll.c) | Both games | `ADXF_CloseAll` |
| [adxf_0_ADXF_ExecServer.c](adxf_0_ADXF_ExecServer.c) | Both games | `ADXF_ExecServer` |
| [adxf_0_ADXF_GetFileSize_f1.c](adxf_0_ADXF_GetFileSize_f1.c) | File 1 only | `ADXF_GetFileSize` |
| [adxf_0_ADXF_GetFnameFromPt.c](adxf_0_ADXF_GetFnameFromPt.c) | Both games | `ADXF_GetFnameFromPt` |
| [adxf_0_ADXF_GetFnameRange.c](adxf_0_ADXF_GetFnameRange.c) | Both games | `ADXF_GetFnameRange` |
| [adxf_0_ADXF_GetFnameRangeEx.c](adxf_0_ADXF_GetFnameRangeEx.c) | Both games | `ADXF_GetFnameRangeEx` |
| [adxf_0_ADXF_GetNumReadSct_f1.c](adxf_0_ADXF_GetNumReadSct_f1.c) | File 1 only | `ADXF_GetNumReadSct` |
| [adxf_0_ADXF_GetNumReqSct.c](adxf_0_ADXF_GetNumReqSct.c) | Both games | `ADXF_GetNumReqSct` |
| [adxf_0_ADXF_GetPtinfoSize.c](adxf_0_ADXF_GetPtinfoSize.c) | Both games | `ADXF_GetPtinfoSize` |
| [adxf_0_ADXF_GetStat.c](adxf_0_ADXF_GetStat.c) | Both games | `ADXF_GetStat` |
| [adxf_0_ADXF_GetStatRead.c](adxf_0_ADXF_GetStatRead.c) | Both games | `ADXF_GetStatRead` |
| [adxf_0_ADXF_LoadPartition_f1.c](adxf_0_ADXF_LoadPartition_f1.c) | File 1 only | `ADXF_LoadPartition` |
| [adxf_0_ADXF_LoadPartitionEx.c](adxf_0_ADXF_LoadPartitionEx.c) | Both games | `ADXF_LoadPartitionEx` |
| [adxf_0_ADXF_LoadPartitionFmgLongNw_f1.c](adxf_0_ADXF_LoadPartitionFmgLongNw_f1.c) | File 1 only | `ADXF_LoadPartitionFmgLongNw` |
| [adxf_0_ADXF_LoadPartitionFromAfsFmgLongNw.c](adxf_0_ADXF_LoadPartitionFromAfsFmgLongNw.c) | Both games | `ADXF_LoadPartitionFromAfsFmgLongNw` |
| [adxf_0_ADXF_LoadPartitionFromAfsNw_f1.c](adxf_0_ADXF_LoadPartitionFromAfsNw_f1.c) | File 1 only | `ADXF_LoadPartitionFromAfsNw` |
| [adxf_0_ADXF_LoadPartitionNw.c](adxf_0_ADXF_LoadPartitionNw.c) | Both games | `ADXF_LoadPartitionNw` |
| [adxf_0_ADXF_LoadPtFmgLongNwEx.c](adxf_0_ADXF_LoadPtFmgLongNwEx.c) | Both games | `ADXF_LoadPtFmgLongNwEx` |
| [adxf_0_ADXF_LoadPtFromAfsFmgLongNwEx.c](adxf_0_ADXF_LoadPtFromAfsFmgLongNwEx.c) | Both games | `ADXF_LoadPtFromAfsFmgLongNwEx` |
| [adxf_0_ADXF_LoadPtFromAfsNwEx.c](adxf_0_ADXF_LoadPtFromAfsNwEx.c) | Both games | `ADXF_LoadPtFromAfsNwEx` |
| [adxf_0_ADXF_LoadPtNwEx.c](adxf_0_ADXF_LoadPtNwEx.c) | Both games | `ADXF_LoadPtNwEx` |
| [adxf_0_ADXF_Ocbi.c](adxf_0_ADXF_Ocbi.c) | Both games | `ADXF_Ocbi` |
| [adxf_0_ADXF_Open.c](adxf_0_ADXF_Open.c) | Both games | `ADXF_Open` |
| [adxf_0_ADXF_ReadNw.c](adxf_0_ADXF_ReadNw.c) | Both games | `ADXF_ReadNw` |
| [adxf_0_ADXF_ReadNw32.c](adxf_0_ADXF_ReadNw32.c) | Both games | `ADXF_ReadNw32` |
| [adxf_0_ADXF_ReadSj_f1.c](adxf_0_ADXF_ReadSj_f1.c) | File 1 only | `ADXF_ReadSj` |
| [adxf_0_ADXF_ReadSj32.c](adxf_0_ADXF_ReadSj32.c) | Both games | `ADXF_ReadSj32` |
| [adxf_0_ADXF_Seek.c](adxf_0_ADXF_Seek.c) | Both games | `ADXF_Seek` |
| [adxf_0_ADXF_SetOcbiSw_f1.c](adxf_0_ADXF_SetOcbiSw_f1.c) | File 1 only | `ADXF_SetOcbiSw` |
| [adxf_0_ADXF_SetReqRdSct.c](adxf_0_ADXF_SetReqRdSct.c) | Both games | `ADXF_SetReqRdSct` |
| [adxf_0_ADXF_Stop.c](adxf_0_ADXF_Stop.c) | Both games | `ADXF_Stop` |
| [adxf_0_ADXF_StopNw.c](adxf_0_ADXF_StopNw.c) | Both games | `ADXF_StopNw` |
| [adxf_0_ADXF_StopPtLd.c](adxf_0_ADXF_StopPtLd.c) | Both games | `ADXF_StopPtLd` |
| [adxf_0_ADXF_Tell_f1.c](adxf_0_ADXF_Tell_f1.c) | File 1 only | `ADXF_Tell` |
| [adxf_0_adxf_AllocAdxFs.c](adxf_0_adxf_AllocAdxFs.c) | Both games | `adxf_AllocAdxFs` |
| [adxf_0_adxf_ChkPrmGfr.c](adxf_0_adxf_ChkPrmGfr.c) | Both games | `adxf_ChkPrmGfr` |
| [adxf_0_adxf_ChkPrmPt.c](adxf_0_adxf_ChkPrmPt.c) | Both games | `adxf_ChkPrmPt` |
| [adxf_0_adxf_CloseSjStm.c](adxf_0_adxf_CloseSjStm.c) | Both games | `adxf_CloseSjStm` |
| [adxf_0_adxf_ExecOne.c](adxf_0_adxf_ExecOne.c) | Both games | `adxf_ExecOne` |
| [adxf_0_adxf_SetCmdHstry.c](adxf_0_adxf_SetCmdHstry.c) | Both games | `adxf_SetCmdHstry` |
| [adxf_0_adxf_read_sj32.c](adxf_0_adxf_read_sj32.c) | Both games | `adxf_read_sj32` |
| [adxf_0_adxf_wait_1ms.c](adxf_0_adxf_wait_1ms.c) | Both games | `adxf_wait_1ms` |
| [adxf_LoadPtBothNw_f1.c](adxf_LoadPtBothNw_f1.c) | File 1 only | `adxf_LoadPtBothNw` |
| [adxf_LoadPtBothNw_f2.c](adxf_LoadPtBothNw_f2.c) | File 2 only | `adxf_LoadPtBothNw` |
| [adxf_scan.c](adxf_scan.c) | Both games | `adxf_SetFileInfoEx` |
| [adxf_scan2.c](adxf_scan2.c) | Both games | `ADXF_GetFsizeSct`, `ADXF_GetFsizeByte` |
| [adxfssvr.c](adxfssvr.c) | Both games | `ADXT_IsActiveFsSvr` |
| [adxfssvr_scan.c](adxfssvr_scan.c) | Both games | `ADXT_ExecFsServer` |
| [adxhst.c](adxhst.c) | Both games | `adxps2_err_host`, `ADXPS2_LoadFcacheHost`, `ADXPS2_IsExistFcacheHost`, `ADXPS2_SetRdModeHost` |
| [adxhst_f2.c](adxhst_f2.c) | File 2 only | `ADXPS2_IsExistFcacheHost` |
| [adxps2_f2.c](adxps2_f2.c) | File 2 only | `adxm_SetupVsyncThrd` |
| [adxps2_0_ADXM_ExecMain.c](adxps2_0_ADXM_ExecMain.c) | Both games | `ADXM_ExecMain` |
| [adxps2_0_ADXM_ExecSvrAll.c](adxps2_0_ADXM_ExecSvrAll.c) | Both games | `ADXM_ExecSvrAll` |
| [adxps2_0_ADXM_ExecSvrFs_f1.c](adxps2_0_ADXM_ExecSvrFs_f1.c) | File 1 only | `ADXM_ExecSvrFs` |
| [adxps2_0_ADXM_ExecSvrMain_f1.c](adxps2_0_ADXM_ExecSvrMain_f1.c) | File 1 only | `ADXM_ExecSvrMain` |
| [adxps2_0_ADXM_ExecSvrMwIdle.c](adxps2_0_ADXM_ExecSvrMwIdle.c) | Both games | `ADXM_ExecSvrMwIdle` |
| [adxps2_0_ADXM_ExecSvrUsrIdle.c](adxps2_0_ADXM_ExecSvrUsrIdle.c) | Both games | `ADXM_ExecSvrUsrIdle` |
| [adxps2_0_ADXM_ExecSvrUsrVsync_f1.c](adxps2_0_ADXM_ExecSvrUsrVsync_f1.c) | File 1 only | `ADXM_ExecSvrUsrVsync` |
| [adxps2_0_ADXM_ExecSvrVsync_f1.c](adxps2_0_ADXM_ExecSvrVsync_f1.c) | File 1 only | `ADXM_ExecSvrVsync` |
| [adxps2_0_ADXM_ExecVint.c](adxps2_0_ADXM_ExecVint.c) | Both games | `ADXM_ExecVint` |
| [adxps2_0_ADXM_GetLockLevel_f1.c](adxps2_0_ADXM_GetLockLevel_f1.c) | File 1 only | `ADXM_GetLockLevel` |
| [adxps2_0_ADXM_GotoUsrIdleBdr.c](adxps2_0_ADXM_GotoUsrIdleBdr.c) | Both games | `ADXM_GotoUsrIdleBdr` |
| [adxps2_0_ADXM_IsSetupThrd.c](adxps2_0_ADXM_IsSetupThrd.c) | Both games | `ADXM_IsSetupThrd` |
| [adxps2_0_ADXM_Lock.c](adxps2_0_ADXM_Lock.c) | Both games | `ADXM_Lock` |
| [adxps2_0_ADXM_SetCbErr.c](adxps2_0_ADXM_SetCbErr.c) | Both games | `ADXM_SetCbErr` |
| [adxps2_0_ADXM_SetCbUsrIdle_f1.c](adxps2_0_ADXM_SetCbUsrIdle_f1.c) | File 1 only | `ADXM_SetCbUsrIdle` |
| [adxps2_0_ADXM_SetCbUsrVsync_f1.c](adxps2_0_ADXM_SetCbUsrVsync_f1.c) | File 1 only | `ADXM_SetCbUsrVsync` |
| [adxps2_0_ADXM_SetupThrdEx.c](adxps2_0_ADXM_SetupThrdEx.c) | Both games | `ADXM_SetupThrdEx` |
| [adxps2_0_ADXM_ShutdownThrdEx.c](adxps2_0_ADXM_ShutdownThrdEx.c) | Both games | `ADXM_ShutdownThrdEx` |
| [adxps2_0_ADXM_Unlock.c](adxps2_0_ADXM_Unlock.c) | Both games | `ADXM_Unlock` |
| [adxps2_0_ADXPS2_ExecServerEx.c](adxps2_0_ADXPS2_ExecServerEx.c) | Both games | `ADXPS2_ExecServerEx` |
| [adxps2_0_ADXPS2_ExecServerLocked.c](adxps2_0_ADXPS2_ExecServerLocked.c) | Both games | `ADXPS2_ExecServerLocked` |
| [adxps2_0_ADXPS2_ExecVint.c](adxps2_0_ADXPS2_ExecVint.c) | Both games | `ADXPS2_ExecVint` |
| [adxps2_0_ADXPS2_Lock.c](adxps2_0_ADXPS2_Lock.c) | Both games | `ADXPS2_Lock` |
| [adxps2_0_ADXPS2_ResumeIdleThrd.c](adxps2_0_ADXPS2_ResumeIdleThrd.c) | Both games | `ADXPS2_ResumeIdleThrd` |
| [adxps2_0_ADXPS2_SetupThrd.c](adxps2_0_ADXPS2_SetupThrd.c) | Both games | `ADXPS2_SetupThrd` |
| [adxps2_0_ADXPS2_ShutdownThrd.c](adxps2_0_ADXPS2_ShutdownThrd.c) | Both games | `ADXPS2_ShutdownThrd` |
| [adxps2_0_ADXPS2_SleepMainThrd.c](adxps2_0_ADXPS2_SleepMainThrd.c) | Both games | `ADXPS2_SleepMainThrd` |
| [adxps2_0_ADXPS2_Unlock.c](adxps2_0_ADXPS2_Unlock.c) | Both games | `ADXPS2_Unlock` |
| [adxps2_0_ADXPS2_WaitVsync.c](adxps2_0_ADXPS2_WaitVsync.c) | Both games | `ADXPS2_WaitVsync` |
| [adxps2_0_ADXPS2_WakeupMainThrd.c](adxps2_0_ADXPS2_WakeupMainThrd.c) | Both games | `ADXPS2_WakeupMainThrd` |
| [adxps2_0_adxm_IsSetupThrdEx.c](adxps2_0_adxm_IsSetupThrdEx.c) | Both games | `adxm_IsSetupThrdEx` |
| [adxps2_0_adxm_ResumeThread.c](adxps2_0_adxm_ResumeThread.c) | Both games | `adxm_ResumeThread` |
| [adxps2_0_adxm_SetupFsThrd.c](adxps2_0_adxm_SetupFsThrd.c) | Both games | `adxm_SetupUsrVsyncThrd` |
| [adxps2_0_adxm_SetupMwIdleThrd.c](adxps2_0_adxm_SetupMwIdleThrd.c) | Both games | `adxm_SetupMwIdleThrd`, `adxm_SetupUsrIdleThrd` |
| [adxps2_0_adxm_SetupSafeThrd.c](adxps2_0_adxm_SetupSafeThrd.c) | Both games | `adxm_SetupSafeThrd` |
| [adxps2_0_adxm_SetupVsyncThrd.c](adxps2_0_adxm_SetupVsyncThrd.c) | Both games | `adxm_SetupVsyncThrd` |
| [adxps2_0_adxm_ShutdownFsThrd.c](adxps2_0_adxm_ShutdownFsThrd.c) | Both games | `adxm_ShutdownFsThrd` |
| [adxps2_0_adxm_ShutdownPreProcedure.c](adxps2_0_adxm_ShutdownPreProcedure.c) | Both games | `adxm_ShutdownPreProcedure` |
| [adxps2_0_adxm_ShutdownSafeThrd.c](adxps2_0_adxm_ShutdownSafeThrd.c) | Both games | `adxm_ShutdownSafeThrd` |
| [adxps2_0_adxm_ShutdownVsyncThrd.c](adxps2_0_adxm_ShutdownVsyncThrd.c) | Both games | `adxm_ShutdownVsyncThrd` |
| [adxps2_0_adxm_SleepThread.c](adxps2_0_adxm_SleepThread.c) | Both games | `adxm_SleepThread` |
| [adxps2_0_adxm_SuspendThread.c](adxps2_0_adxm_SuspendThread.c) | Both games | `adxm_SuspendThread` |
| [adxps2_0_adxm_WakeupThread.c](adxps2_0_adxm_WakeupThread.c) | Both games | `adxm_WakeupThread` |
| [adxps2_0_adxm_delete_usrvsync_thrd.c](adxps2_0_adxm_delete_usrvsync_thrd.c) | Both games | `adxm_delete_usrvsync_thrd` |
| [adxps2_0_adxm_fs_proc.c](adxps2_0_adxm_fs_proc.c) | Both games | `adxm_fs_proc` |
| [adxps2_0_adxm_goto_mwidle_border.c](adxps2_0_adxm_goto_mwidle_border.c) | Both games | `adxm_goto_mwidle_border` |
| [adxps2_0_adxm_iWakeupThread.c](adxps2_0_adxm_iWakeupThread.c) | Both games | `adxm_iWakeupThread` |
| [adxps2_0_adxm_usridle_thrd.c](adxps2_0_adxm_usridle_thrd.c) | Both games | `adxm_usridle_thrd`, `adxm_mwidle_proc` |
| [adxps2_0_adxm_usrvsync_proc.c](adxps2_0_adxm_usrvsync_proc.c) | Both games | `adxm_usrvsync_proc` |
| [adxps2_1.c](adxps2_1.c) | Both games | `adxm_SetupFsThrd` |
| [adxps2_2_f2.c](adxps2_2_f2.c) | File 2 only | `ADXM_SetCbUsrVsync`, `ADXM_SetCbUsrIdle` |
| [adxrna.c](adxrna.c) | Both games | `ADXPS2_SetupVoice`, `ADXPS2_GetNumDataSjtmp`, `ADXPS2_GetNumRoomSjtmp`, `ADXPS2_GetNumDataSjiop`, `ADXPS2_GetNumRoomSjiop` and 20 more |
| [adxrna_f2.c](adxrna_f2.c) | File 2 only | `ADXPS2_SendOutMode`, `ADXPS2_StartAux`, `ADXPS2_StopAux`, `ADXPS2_RestoreIopSnd`, `ADXRNA_Start` and 3 more |
| [adxsjd.c](adxsjd.c) | Both games | `ADXSJD_TermSupply`, `ADXSJD_Start`, `ADXSJD_Stop`, `adxsjd_get_wr`, `adxsjd_decexec_start` and 27 more |
| [adxsjd_f2.c](adxsjd_f2.c) | File 2 only | `ADXSJD_Init` |
| [adxsjd_scan.c](adxsjd_scan.c) | Both games | `ADXSJD_Finish`, `ADXSJD_Create`, `ADXSJD_Destroy`, `ADXSJD_ExecServer` |
| [adxsjd_scan2.c](adxsjd_scan2.c) | Both games | `ADXSJD_Init`, `ADXSJD_GetNumChan`, `ADXSJD_GetOutBps` |
| [adxspsd.c](adxspsd.c) | Both games | `ADX_DecodeInfoSpsd`, `ADXB_ExecOneSpsd`, `ADXB_CheckSpsd` |
| [adxspsd_scan.c](adxspsd_scan.c) | Both games | `ADXB_DecodeHeaderSpsd` |
| [adxstm.c](adxstm.c) | Both games | `ADXT_SetupRtimeNumStm`, `ADXSTMF_SetRtimNum`, `ADXSTM_Reset`, `ADXSTM_Finish`, `ADXSTM_Create` and 10 more |
| [adxstm_f2.c](adxstm_f2.c) | File 2 only | `ADXSTMF_CreateCvfs` |
| [adxstm_scan.c](adxstm_scan.c) | Both games | `ADXSTM_Init`, `ADXSTM_Destroy`, `ADXSTM_BindFile`, `ADXSTM_Start`, `ADXSTM_Start2` and 3 more |
| [adxstm_scan2.c](adxstm_scan2.c) | Both games | `ADXSTM_ReleaseFileNw`, `ADXSTM_ReleaseFile`, `ADXSTM_GetStat`, `ADXSTM_Tell`, `adxstm_start_sub` and 10 more |
| [adxstm_scan3.c](adxstm_scan3.c) | Both games | `ADXSTMF_SetupHandleMember`, `ADXSTMF_CreateCvfs`, `ADXSTMF_CreateCvfsRt`, `adxstmf_stat_exec`, `ADXSTMF_ExecHndl` |
| [adxstm_scan4.c](adxstm_scan4.c) | Both games | `ADXSTM_Seek`, `ADXSTM_SetEos` |
| [adxt.c](adxt.c) | Both games | `ADXT_Destroy`, `ADXT_SetSvrFreq`, `ADXT_SetOutputMono`, `ADXT_SetKeyString`, `ADXT_StartAfs` and 5 more |
| [adxt_f2.c](adxt_f2.c) | File 2 only | `ADXT_GetHdrLen`, `ADXT_GetFmtBps`, `ADXT_GetOutBalance`, `ADXT_GetOutVol`, `ADXT_GetLpCnt` and 3 more |
| [adxt_0_ADXT_ClearErrCode.c](adxt_0_ADXT_ClearErrCode.c) | Both games | `ADXT_ClearErrCode` |
| [adxt_0_ADXT_CloseAllHandles.c](adxt_0_ADXT_CloseAllHandles.c) | Both games | `ADXT_CloseAllHandles` |
| [adxt_0_ADXT_DestroyAll.c](adxt_0_ADXT_DestroyAll.c) | Both games | `ADXT_DestroyAll` |
| [adxt_0_ADXT_DetachPl2.c](adxt_0_ADXT_DetachPl2.c) | Both games | `ADXT_DetachPl2` |
| [adxt_0_ADXT_DiscardSmpl.c](adxt_0_ADXT_DiscardSmpl.c) | Both games | `ADXT_DiscardSmpl` |
| [adxt_0_ADXT_EntryErrFunc.c](adxt_0_ADXT_EntryErrFunc.c) | Both games | `ADXT_EntryErrFunc` |
| [adxt_0_ADXT_EntryFltFunc.c](adxt_0_ADXT_EntryFltFunc.c) | Both games | `ADXT_EntryFltFunc` |
| [adxt_0_ADXT_ExecSvr.c](adxt_0_ADXT_ExecSvr.c) | Both games | `ADXT_ExecSvr` |
| [adxt_0_ADXT_GetDataId.c](adxt_0_ADXT_GetDataId.c) | Both games | `ADXT_GetDataId` |
| [adxt_0_ADXT_GetDecNumSmpl_f1.c](adxt_0_ADXT_GetDecNumSmpl_f1.c) | File 1 only | `ADXT_GetDecNumSmpl` |
| [adxt_0_ADXT_GetDefOutVol.c](adxt_0_ADXT_GetDefOutVol.c) | Both games | `ADXT_GetDefOutVol` |
| [adxt_0_ADXT_GetDefPan.c](adxt_0_ADXT_GetDefPan.c) | Both games | `ADXT_GetDefPan` |
| [adxt_0_ADXT_GetDrctLvl.c](adxt_0_ADXT_GetDrctLvl.c) | Both games | `ADXRNA_GetOutBalance`, `ADXRNA_GetBitPerSmpl` |
| [adxt_0_ADXT_GetErrCode.c](adxt_0_ADXT_GetErrCode.c) | Both games | `ADXT_GetErrCode` |
| [adxt_0_ADXT_GetFilter.c](adxt_0_ADXT_GetFilter.c) | Both games | `ADXT_GetFx` |
| [adxt_0_ADXT_GetFmtBps_f1.c](adxt_0_ADXT_GetFmtBps_f1.c) | File 1 only | `ADXT_GetFmtBps` |
| [adxt_0_ADXT_GetHdrLen_f1.c](adxt_0_ADXT_GetHdrLen_f1.c) | File 1 only | `ADXT_GetHdrLen` |
| [adxt_0_ADXT_GetIbufRemainTime.c](adxt_0_ADXT_GetIbufRemainTime.c) | Both games | `ADXT_GetIbufRemainTime` |
| [adxt_0_ADXT_GetInputSj.c](adxt_0_ADXT_GetInputSj.c) | Both games | `ADXT_GetInputSj` |
| [adxt_0_ADXT_GetLnkSw.c](adxt_0_ADXT_GetLnkSw.c) | Both games | `ADXT_GetLnkSw` |
| [adxt_0_ADXT_GetLpCnt_f1.c](adxt_0_ADXT_GetLpCnt_f1.c) | File 1 only | `ADXT_GetLpCnt` |
| [adxt_0_ADXT_GetNumChan.c](adxt_0_ADXT_GetNumChan.c) | Both games | `ADXT_GetNumChan` |
| [adxt_0_ADXT_GetNumSctIbuf.c](adxt_0_ADXT_GetNumSctIbuf.c) | Both games | `ADXT_GetNumSctIbuf` |
| [adxt_0_ADXT_GetNumSmpl.c](adxt_0_ADXT_GetNumSmpl.c) | Both games | `ADXT_GetNumSmpl` |
| [adxt_0_ADXT_GetNumSmplObuf.c](adxt_0_ADXT_GetNumSmplObuf.c) | Both games | `ADXT_GetNumSmplObuf` |
| [adxt_0_ADXT_GetOutBalance_f1.c](adxt_0_ADXT_GetOutBalance_f1.c) | File 1 only | `ADXT_GetOutBalance` |
| [adxt_0_ADXT_GetOutMode.c](adxt_0_ADXT_GetOutMode.c) | Both games | `ADXRNA_DiscardData` |
| [adxt_0_ADXT_GetOutPan.c](adxt_0_ADXT_GetOutPan.c) | Both games | `ADXT_GetOutPan` |
| [adxt_0_ADXT_GetOutVol_f1.c](adxt_0_ADXT_GetOutVol_f1.c) | File 1 only | `ADXT_GetOutVol` |
| [adxt_0_ADXT_GetRna.c](adxt_0_ADXT_GetRna.c) | Both games | `ADXT_GetRna` |
| [adxt_0_ADXT_GetSfreq.c](adxt_0_ADXT_GetSfreq.c) | Both games | `ADXT_GetSfreq` |
| [adxt_0_ADXT_GetStat.c](adxt_0_ADXT_GetStat.c) | Both games | `ADXT_GetStat` |
| [adxt_0_ADXT_GetStat_f2.c](adxt_0_ADXT_GetStat_f2.c) | File 2 only | `ADXT_GetStat` |
| [adxt_0_ADXT_GetStatPause.c](adxt_0_ADXT_GetStatPause.c) | Both games | `ADXT_GetStatPause` |
| [adxt_0_ADXT_GetStm.c](adxt_0_ADXT_GetStm.c) | Both games | `ADXT_GetStm` |
| [adxt_0_ADXT_GetSurround.c](adxt_0_ADXT_GetSurround.c) | Both games | `ADXT_GetFilter` |
| [adxt_0_ADXT_GetTime.c](adxt_0_ADXT_GetTime.c) | Both games | `ADXT_GetTime` |
| [adxt_0_ADXT_GetTimeReal.c](adxt_0_ADXT_GetTimeReal.c) | Both games | `ADXT_GetTimeReal` |
| [adxt_0_ADXT_GetTimeSfreq.c](adxt_0_ADXT_GetTimeSfreq.c) | Both games | `ADXT_GetTimeSfreq` |
| [adxt_0_ADXT_GetTranspose.c](adxt_0_ADXT_GetTranspose.c) | Both games | `ADXT_GetTranspose` |
| [adxt_0_ADXT_IsCompleted.c](adxt_0_ADXT_IsCompleted.c) | Both games | `ADXT_IsCompleted` |
| [adxt_0_ADXT_IsEndcode.c](adxt_0_ADXT_IsEndcode.c) | Both games | `ADXT_IsEndcode` |
| [adxt_0_ADXT_IsHeader.c](adxt_0_ADXT_IsHeader.c) | Both games | `ADXT_IsHeader` |
| [adxt_0_ADXT_IsIbufSafety.c](adxt_0_ADXT_IsIbufSafety.c) | Both games | `ADXT_IsIbufSafety` |
| [adxt_0_ADXT_IsReadyPlayStart.c](adxt_0_ADXT_IsReadyPlayStart.c) | Both games | `ADXT_IsReadyPlayStart` |
| [adxt_0_ADXT_IsReadyPlayStart_f2.c](adxt_0_ADXT_IsReadyPlayStart_f2.c) | File 2 only | `ADXT_IsReadyPlayStart` |
| [adxt_0_ADXT_Pause.c](adxt_0_ADXT_Pause.c) | Both games | `ADXT_Pause` |
| [adxt_0_ADXT_SetAutoRcvr.c](adxt_0_ADXT_SetAutoRcvr.c) | Both games | `ADXT_SetAutoRcvr` |
| [adxt_0_ADXT_SetDefKeyString_f1.c](adxt_0_ADXT_SetDefKeyString_f1.c) | File 1 only | `ADXT_SetDefKeyString` |
| [adxt_0_ADXT_SetDrctLvl_f1.c](adxt_0_ADXT_SetDrctLvl_f1.c) | File 1 only | `ADXT_SetDrctLvl` |
| [adxt_0_ADXT_SetFilter.c](adxt_0_ADXT_SetFilter.c) | Both games | `ADXT_SetFx` |
| [adxt_0_ADXT_SetKeyString_f1.c](adxt_0_ADXT_SetKeyString_f1.c) | File 1 only | `ADXT_SetKeyString` |
| [adxt_0_ADXT_SetLpFlg_f1.c](adxt_0_ADXT_SetLpFlg_f1.c) | File 1 only | `ADXT_SetLpFlg` |
| [adxt_0_ADXT_SetOutMode_f1.c](adxt_0_ADXT_SetOutMode_f1.c) | File 1 only | `ADXT_SetOutMode` |
| [adxt_0_ADXT_SetOutVol.c](adxt_0_ADXT_SetOutVol.c) | Both games | `ADXT_SetOutVol` |
| [adxt_0_ADXT_SetSurround.c](adxt_0_ADXT_SetSurround.c) | Both games | `ADXT_SetFilter` |
| [adxt_0_ADXT_SetTimeMode.c](adxt_0_ADXT_SetTimeMode.c) | Both games | `ADXT_SetTimeMode` |
| [adxt_0_ADXT_SetTimeOfst.c](adxt_0_ADXT_SetTimeOfst.c) | Both games | `ADXT_SetTimeOfst`, `ADXT_SetLnkSw` |
| [adxt_0_ADXT_SetTranspose.c](adxt_0_ADXT_SetTranspose.c) | Both games | `ADXT_SetTranspose` |
| [adxt_0_ADXT_SetWaitPlayStart.c](adxt_0_ADXT_SetWaitPlayStart.c) | Both games | `ADXT_SetWaitPlayStart` |
| [adxt_0_ADXT_SetWaitPlayStart_f2.c](adxt_0_ADXT_SetWaitPlayStart_f2.c) | File 2 only | `ADXT_SetWaitPlayStart` |
| [adxt_0_ADXT_Stop.c](adxt_0_ADXT_Stop.c) | Both games | `ADXT_Stop` |
| [adxt_0_ADXT_StopWithoutLsc.c](adxt_0_ADXT_StopWithoutLsc.c) | Both games | `ADXT_StopWithoutLsc` |
| [adxt_0_ADXT_TermSupply.c](adxt_0_ADXT_TermSupply.c) | Both games | `ADXT_TermSupply` |
| [adxt_0_adxt_detach_ac3.c](adxt_0_adxt_detach_ac3.c) | Both games | `adxt_detach_ac3` |
| [adxt_0_adxt_disp_rna_stat.c](adxt_0_adxt_disp_rna_stat.c) | Both games | `adxt_disp_rna_stat` |
| [adxt_0_adxt_start_sj.c](adxt_0_adxt_start_sj.c) | Both games | `adxt_start_sj` |
| [adxt_0_adxt_time_adjust_trap.c](adxt_0_adxt_time_adjust_trap.c) | Both games | `adxt_time_adjust_trap` |
| [adxt_1_ADXT_GetDrctLvl_f1.c](adxt_1_ADXT_GetDrctLvl_f1.c) | File 1 only | `ADXT_GetDrctLvl` |
| [adxt_1_ADXT_GetOutMode_f1.c](adxt_1_ADXT_GetOutMode_f1.c) | File 1 only | `ADXT_GetOutMode` |
| [adxt_1_ADXT_GetTranspose.c](adxt_1_ADXT_GetTranspose.c) | Both games | `sflib_FinishCs` |
| [adxt_1_ADXT_SetDefKeyString.c](adxt_1_ADXT_SetDefKeyString.c) | Both games | `ADXT_SetDefKeyString` |
| [adxt_2.c](adxt_2.c) | Both games | `ADXT_GetOutMode`, `ADXT_GetDrctLvl` |
| [adxt_3_f2.c](adxt_3_f2.c) | File 2 only | `ADXT_StartSj`, `ADXT_InsertSilence`, `ADXT_StartMemIdx` |
| [adxt_scan.c](adxt_scan.c) | Both games | `ADXT_SetReloadTime`, `ADXT_SetReloadSct` |
| [adxt_scan2.c](adxt_scan2.c) | Both games | `ADXT_SetOutPan`, `ADXT_SetOutBalance` |
| [adxt_scan3_f1.c](adxt_scan3_f1.c) | File 1 only | `ADXT_InsertSilence` |
| [adxtinit.c](adxtinit.c) | Both games | `adxini_rnaerr_cbfn`, `adxini_lscerr_cbfn`, `ADXT_VsyncProc`, `ADXT_InsertHdrSfa` |
| [adxtsml.c](adxtsml.c) | Both games | `ADXT_StartSeamless` |
| [adxtsvr.c](adxtsvr.c) | Both games | `adxt_trap_entry_lps`, `adxt_eos_entry`, `adxt_set_outpan`, `adxt_nlp_trap_entry`, `adxt_stat_decinfo` and 9 more |
| [adxwav.c](adxwav.c) | Both games | `ADX_DecodeInfoWav`, `ADXB_ExecOneWav16`, `ADXB_ExecOneWav8`, `ADXB_ExecOneWav4`, `ADXB_CheckWav` and 1 more |
| [adxwav_scan.c](adxwav_scan.c) | Both games | `ADXB_DecodeHeaderWav` |
| [ax_rna_f2.c](ax_rna_f2.c) | File 2 only | `func_00139E28` |
| [convjobs.c](convjobs.c) | Both games | `ADXPD_Init`, `ADXPD_Finish`, `ADXPD_Create`, `ADXPD_SetCoef`, `ADXPD_SetDly` and 14 more |
| [func_00BB5A30_f2.c](func_00BB5A30_f2.c) | File 2 only | `func_0012D4B0` |
| [func_00BB5A30_1_f2.c](func_00BB5A30_1_f2.c) | File 2 only | `func_0012D4E0` |
| [func_00BB5A30_2_f2.c](func_00BB5A30_2_f2.c) | File 2 only | `func_0012D510` |
| [func_0013CD00_f2.c](func_0013CD00_f2.c) | File 2 only | `LSC_ExecServer` |
| [func_0013CE50_f2.c](func_0013CE50_f2.c) | File 2 only | `LSC_GetStmFname` |
| [func_0013CF80_f2.c](func_0013CF80_f2.c) | File 2 only | `LSC_GetStmRdSct` |
| [func_0013D080_f2.c](func_0013D080_f2.c) | File 2 only | `LSC_GetFlowLimit` |
| [func_0013ED98_f1.c](func_0013ED98_f1.c) | File 1 only | `PS2RNA_SetOutPan` |
| [func_0013ED98_f2.c](func_0013ED98_f2.c) | File 2 only | `PS2RNA_SetOutPan` |
| [func_0019A5A0.c](func_0019A5A0.c) | Both games | `func_0019A5A0` |
| [func_00122B00_f2.c](func_00122B00_f2.c) | File 2 only | `ADXB_SetAc3InSj` |
| [func_00122CB0_f2.c](func_00122CB0_f2.c) | File 2 only | `ADXB_SetAhxInSj` |
| [func_00130A88_f2.c](func_00130A88_f2.c) | File 2 only | `ADXSTM_GetCurSct` |
| [func_00130B18_f2.c](func_00130B18_f2.c) | File 2 only | `ADXSTM_GetCvdfsStat` |
| [func_00130BB0_f2.c](func_00130BB0_f2.c) | File 2 only | `ADXSTM_GetFsizeByte` |
| [func_00134CE0_f1.c](func_00134CE0_f1.c) | File 1 only | `ADXPD_EntryMono` |
| [func_00134CE0_f2.c](func_00134CE0_f2.c) | File 2 only | `ADXPD_EntryMono` |
| [func_00157B98_f2.c](func_00157B98_f2.c) | File 2 only | `SKG_GenerateKey` |
| [lsc.c](lsc.c) | Both games | `LSC_Create`, `LSC_Destroy`, `LSC_SetStmHndl`, `LSC_EntryFname`, `LSC_EntryFileRange` and 20 more |
| [lsc_2.c](lsc_2.c) | Both games | `lsc_Alloc`, `LSC_Pause`, `LSC_ExecServer`, `LSC_GetStat`, `LSC_GetNumStm` and 2 more |
| [lsc_ini.c](lsc_ini.c) | Both games | `LSC_Init`, `LSC_Finish` |
| [mpvapi_1.c](mpvapi_1.c) | Both games | `PS2RNA_SetTotalNumSmpl`, `MPV_SkipFrmSj` |
| [mwstm_0_MWSTM_ExecServer.c](mwstm_0_MWSTM_ExecServer.c) | Both games | `ADXRNA_SetTotalNumSmpl` |
| [obj_0015E830.gcc_g8.c](obj_0015E830.gcc_g8.c) | Both games | `MWSFLIB_SetErrCode` |
| [obj_0015E830.gcc_g8_1.c](obj_0015E830.gcc_g8_1.c) | Both games | `MWSFLIB_SetErrCode`, `PS2RNA_GetTime` |
| [obj_001498E0.gcc.c](obj_001498E0.gcc.c) | Both games | `func_00149940`, `func_00149948`, `func_00149988`, `func_00149998` |
| [ps2_rna.c](ps2_rna.c) | Both games | `ps2rna_get_psj`, `ps2rna_release_psj`, `ps2rna_rcvcbf`, `PS2RNA_FinishIopSnd`, `PS2RNA_Finish` and 7 more |
| [ps2_rna_scan.c](ps2_rna_scan.c) | Both games | `PS2RNA_SetTransSw`, `PS2RNA_SetPlaySw`, `PS2RNA_SetDiscardSw`, `PS2RNA_ExecHndl`, `PS2RNA_ExecServer` and 11 more |
| [ps2_rna_scan2.c](ps2_rna_scan2.c) | Both games | `PS2RNA_FinishIopSnd` |
| [ps2rna.c](ps2rna.c) | Both games | `PS2RNA_SetupVoice`, `ps2rna_init_psj`, `ps2rna_finish_psj` |
| [ps2rna_scan.c](ps2rna_scan.c) | Both games | `PS2RNA_Flush` |
| [ps2rna_tables_f1.c](ps2rna_tables_f1.c) | File 1 only |  |
| [ps2rna_tables_f2.c](ps2rna_tables_f2.c) | File 2 only |  |
| [rna_crs_init.c](rna_crs_init.c) | Both games | `func_0015E788` |
| [stubDecode_f2.c](stubDecode_f2.c) | File 2 only | `stubDecode`, `NetISetBufferSize` |

Made by `tools/signs.py`.
