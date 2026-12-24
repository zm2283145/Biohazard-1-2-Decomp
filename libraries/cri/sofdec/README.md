# Sofdec

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **sofdec**

**This folder:** CRI Sofdec: the movie player.

Built into the main executable, NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_nethttp/](copy_in_nethttp) | The copy of this library that is built into NETHTTP.BIN | 2 |

## Files here

| File | Game | Functions |
|---|---|---|
| [0034e140.c](0034e140.c) | Both games | `SFH_AnlyFtrShcFixFlg` |
| [0035e8.c](0035e8.c) | Both games | `SFH_AnlyFtrFxType` |
| [0035fc88.c](0035fc88.c) | Both games | `SFX_SetTagInf` |
| [00323a00.c](00323a00.c) | Both games | `SFH_AnlyElemChNum`, `SFH_AnlyElemSmpHz`, `SFH_AnlyElemCodecAud`, `SFH_AnlyElemCodecVid`, `SFH_AnlyElemPicRate` and 1 more |
| [00346fc0.c](00346fc0.c) | Both games | `mwsfsfx_SetSfxInfTag` |
| [00349e30_2.c](00349e30_2.c) | Both games | `func_0036CA38`, `SFX_CnvFrmRGB888`, `sfxcnv_CallYcc420plnToRgb888`, `SFX_MakeTblZ16`, `SFX_MakeTblZ32` |
| [003272c0.c](003272c0.c) | Both games | `SFH_AnlyElemLayer` |
| [00325360.c](00325360.c) | Both games | `SFX_Destroy` |
| [00325360_scan.c](00325360_scan.c) | Both games | `SFH_AnlyPketSizLen`, `SFH_AnlyPackSiz`, `SFH_AnlyMaxFrmNum`, `SFH_AnlyByteRate`, `SFH_AnlyFtrExpand` and 3 more |
| [00347008.c](00347008.c) | Both games | `mwsfsfx_SetPicFmtToSfx`, `mwsfsfx_CnvPictureStructure`, `mwsfsfx_CnvSfxChromaFormat` |
| [SFH_AnalyHdrComment_f1.c](SFH_AnalyHdrComment_f1.c) | File 1 only | `SFH_AnalyHdrComment` |
| [SFH_AnalyHdrComment_f2.c](SFH_AnalyHdrComment_f2.c) | File 2 only | `SFH_AnalyHdrComment` |
| [SFH_AnlyByteRate_f1.c](SFH_AnlyByteRate_f1.c) | File 1 only | `SFH_AnlyByteRate` |
| [SFH_AnlyByteRate_f2.c](SFH_AnlyByteRate_f2.c) | File 2 only | `SFH_AnlyByteRate` |
| [SFH_AnlyElemBitRate_f1.c](SFH_AnlyElemBitRate_f1.c) | File 1 only | `SFH_AnlyElemBitRate` |
| [SFH_AnlyElemBitRate_f2.c](SFH_AnlyElemBitRate_f2.c) | File 2 only | `SFH_AnlyElemBitRate` |
| [SFH_AnlyElemChNum_f1.c](SFH_AnlyElemChNum_f1.c) | File 1 only | `SFH_AnlyElemChNum` |
| [SFH_AnlyElemChNum_f2.c](SFH_AnlyElemChNum_f2.c) | File 2 only | `SFH_AnlyElemChNum` |
| [SFH_AnlyElemCodecAud_f1.c](SFH_AnlyElemCodecAud_f1.c) | File 1 only | `SFH_AnlyElemCodecAud` |
| [SFH_AnlyElemCodecAud_f2.c](SFH_AnlyElemCodecAud_f2.c) | File 2 only | `SFH_AnlyElemCodecAud` |
| [SFH_AnlyElemCodecVid_f1.c](SFH_AnlyElemCodecVid_f1.c) | File 1 only | `SFH_AnlyElemCodecVid` |
| [SFH_AnlyElemCodecVid_f2.c](SFH_AnlyElemCodecVid_f2.c) | File 2 only | `SFH_AnlyElemCodecVid` |
| [SFH_AnlyElemFname_f1.c](SFH_AnlyElemFname_f1.c) | File 1 only | `SFH_AnlyElemFname` |
| [SFH_AnlyElemLayer_f1.c](SFH_AnlyElemLayer_f1.c) | File 1 only | `SFH_AnlyElemLayer` |
| [SFH_AnlyElemLayer_f2.c](SFH_AnlyElemLayer_f2.c) | File 2 only | `SFH_AnlyElemLayer` |
| [SFH_AnlyElemPicRate_f1.c](SFH_AnlyElemPicRate_f1.c) | File 1 only | `SFH_AnlyElemPicRate` |
| [SFH_AnlyElemPicRate_f2.c](SFH_AnlyElemPicRate_f2.c) | File 2 only | `SFH_AnlyElemPicRate` |
| [SFH_AnlyElemPicSz_f1.c](SFH_AnlyElemPicSz_f1.c) | File 1 only | `SFH_AnlyElemPicSz` |
| [SFH_AnlyElemPicSz_f2.c](SFH_AnlyElemPicSz_f2.c) | File 2 only | `SFH_AnlyElemPicSz` |
| [SFH_AnlyElemSmpHz_f1.c](SFH_AnlyElemSmpHz_f1.c) | File 1 only | `SFH_AnlyElemSmpHz` |
| [SFH_AnlyElemSmpHz_f2.c](SFH_AnlyElemSmpHz_f2.c) | File 2 only | `SFH_AnlyElemSmpHz` |
| [SFH_AnlyElemTimStmp_f1.c](SFH_AnlyElemTimStmp_f1.c) | File 1 only | `SFH_AnlyElemTimStmp` |
| [SFH_AnlyFtrColType_f1.c](SFH_AnlyFtrColType_f1.c) | File 1 only | `SFH_AnlyFtrColType` |
| [SFH_AnlyFtrColType_f2.c](SFH_AnlyFtrColType_f2.c) | File 2 only | `SFH_AnlyFtrColType` |
| [SFH_AnlyFtrExpand_f1.c](SFH_AnlyFtrExpand_f1.c) | File 1 only | `SFH_AnlyFtrExpand` |
| [SFH_AnlyFtrExpand_f2.c](SFH_AnlyFtrExpand_f2.c) | File 2 only | `SFH_AnlyFtrExpand` |
| [SFH_AnlyFtrFixFlg_f1.c](SFH_AnlyFtrFixFlg_f1.c) | File 1 only | `SFH_AnlyFtrFixFlg` |
| [SFH_AnlyFtrFixFlg_f2.c](SFH_AnlyFtrFixFlg_f2.c) | File 2 only | `SFH_AnlyFtrFixFlg` |
| [SFH_AnlyFtrFxType_f1.c](SFH_AnlyFtrFxType_f1.c) | File 1 only | `SFH_AnlyFtrFxType` |
| [SFH_AnlyFtrFxType_f2.c](SFH_AnlyFtrFxType_f2.c) | File 2 only | `SFH_AnlyFtrFxType` |
| [SFH_AnlyFtrGopM_f1.c](SFH_AnlyFtrGopM_f1.c) | File 1 only | `SFH_AnlyFtrGopM` |
| [SFH_AnlyFtrGopM_f2.c](SFH_AnlyFtrGopM_f2.c) | File 2 only | `SFH_AnlyFtrGopM` |
| [SFH_AnlyFtrGopN_f1.c](SFH_AnlyFtrGopN_f1.c) | File 1 only | `SFH_AnlyFtrGopN` |
| [SFH_AnlyFtrGopN_f2.c](SFH_AnlyFtrGopN_f2.c) | File 2 only | `SFH_AnlyFtrGopN` |
| [SFH_AnlyFtrPicType_f1.c](SFH_AnlyFtrPicType_f1.c) | File 1 only | `SFH_AnlyFtrPicType` |
| [SFH_AnlyFtrPicType_f2.c](SFH_AnlyFtrPicType_f2.c) | File 2 only | `SFH_AnlyFtrPicType` |
| [SFH_AnlyFtrShcFixFlg_f1.c](SFH_AnlyFtrShcFixFlg_f1.c) | File 1 only | `SFH_AnlyFtrShcFixFlg` |
| [SFH_AnlyFtrShcFixFlg_f2.c](SFH_AnlyFtrShcFixFlg_f2.c) | File 2 only | `SFH_AnlyFtrShcFixFlg` |
| [SFH_AnlyHdrSiz_f1.c](SFH_AnlyHdrSiz_f1.c) | File 1 only | `SFH_AnlyHdrSiz` |
| [SFH_AnlyHdrSiz_f2.c](SFH_AnlyHdrSiz_f2.c) | File 2 only | `SFH_AnlyHdrSiz` |
| [SFH_AnlyHdrToolInf_f1.c](SFH_AnlyHdrToolInf_f1.c) | File 1 only | `SFH_AnlyHdrToolInf` |
| [SFH_AnlyHdrToolInf_f2.c](SFH_AnlyHdrToolInf_f2.c) | File 2 only | `SFH_AnlyHdrToolInf` |
| [SFH_AnlyHdrToolVer_f1.c](SFH_AnlyHdrToolVer_f1.c) | File 1 only | `SFH_AnlyHdrToolVer` |
| [SFH_AnlyHdrToolVer_f2.c](SFH_AnlyHdrToolVer_f2.c) | File 2 only | `SFH_AnlyHdrToolVer` |
| [SFH_AnlyMaxFrmNum_f1.c](SFH_AnlyMaxFrmNum_f1.c) | File 1 only | `SFH_AnlyMaxFrmNum` |
| [SFH_AnlyMaxFrmNum_f2.c](SFH_AnlyMaxFrmNum_f2.c) | File 2 only | `SFH_AnlyMaxFrmNum` |
| [SFH_AnlyMaxPlyLenAud_f1.c](SFH_AnlyMaxPlyLenAud_f1.c) | File 1 only | `SFH_AnlyMaxPlyLenAud` |
| [SFH_AnlyMaxPlyLenAud_f2.c](SFH_AnlyMaxPlyLenAud_f2.c) | File 2 only | `SFH_AnlyMaxPlyLenAud` |
| [SFH_AnlyMaxPlyLenVid_f1.c](SFH_AnlyMaxPlyLenVid_f1.c) | File 1 only | `SFH_AnlyMaxPlyLenVid` |
| [SFH_AnlyMaxPlyLenVid_f2.c](SFH_AnlyMaxPlyLenVid_f2.c) | File 2 only | `SFH_AnlyMaxPlyLenVid` |
| [SFH_AnlyNumElemAud_f1.c](SFH_AnlyNumElemAud_f1.c) | File 1 only | `SFH_AnlyNumElemAud` |
| [SFH_AnlyNumElemAud_f2.c](SFH_AnlyNumElemAud_f2.c) | File 2 only | `SFH_AnlyNumElemAud` |
| [SFH_AnlyNumElemPrv_f1.c](SFH_AnlyNumElemPrv_f1.c) | File 1 only | `SFH_AnlyNumElemPrv` |
| [SFH_AnlyNumElemPrv_f2.c](SFH_AnlyNumElemPrv_f2.c) | File 2 only | `SFH_AnlyNumElemPrv` |
| [SFH_AnlyNumElemTot_f1.c](SFH_AnlyNumElemTot_f1.c) | File 1 only | `SFH_AnlyNumElemTot` |
| [SFH_AnlyNumElemTot_f2.c](SFH_AnlyNumElemTot_f2.c) | File 2 only | `SFH_AnlyNumElemTot` |
| [SFH_AnlyNumElemVid_f1.c](SFH_AnlyNumElemVid_f1.c) | File 1 only | `SFH_AnlyNumElemVid` |
| [SFH_AnlyNumElemVid_f2.c](SFH_AnlyNumElemVid_f2.c) | File 2 only | `SFH_AnlyNumElemVid` |
| [SFH_AnlyPackSiz_f1.c](SFH_AnlyPackSiz_f1.c) | File 1 only | `SFH_AnlyPackSiz` |
| [SFH_AnlyPackSiz_f2.c](SFH_AnlyPackSiz_f2.c) | File 2 only | `SFH_AnlyPackSiz` |
| [SFH_AnlyPackType_f1.c](SFH_AnlyPackType_f1.c) | File 1 only | `SFH_AnlyPackType` |
| [SFH_AnlyPackType_f2.c](SFH_AnlyPackType_f2.c) | File 2 only | `SFH_AnlyPackType` |
| [SFH_AnlyPketSizLen_f1.c](SFH_AnlyPketSizLen_f1.c) | File 1 only | `SFH_AnlyPketSizLen` |
| [SFH_AnlyPketSizLen_f2.c](SFH_AnlyPketSizLen_f2.c) | File 2 only | `SFH_AnlyPketSizLen` |
| [SFH_AnlySfdTimStmp_f1.c](SFH_AnlySfdTimStmp_f1.c) | File 1 only | `SFH_AnlySfdTimStmp` |
| [SFH_AnlySfdTimStmp_f2.c](SFH_AnlySfdTimStmp_f2.c) | File 2 only | `SFH_AnlySfdTimStmp` |
| [SFH_Init_f2.c](SFH_Init_f2.c) | File 2 only | `SFH_Init` |
| [SFTIM_InitTtu_f1.c](SFTIM_InitTtu_f1.c) | File 1 only | `SFTIM_InitTtu` |
| [SFTIM_InitTtu_f2.c](SFTIM_InitTtu_f2.c) | File 2 only | `SFTIM_InitTtu` |
| [SUD_Init_f2.c](SUD_Init_f2.c) | File 2 only | `SUD_Init` |
| [adx_rnaa_3.c](adx_rnaa_3.c) | Both games | `CFT_Ycc420plnToYcc422pix2UserTable` |
| [cft.c](cft.c) | Both games | `CFT_Init`, `CFT_Finish`, `CFT_GetVersionStr`, `CFT_SetMaxAlpha`, `CFT_GetMaxAlpha` and 20 more |
| [cft_f2.c](cft_f2.c) | File 2 only | `CFT_GetVersionStr`, `CFT_GetMaxAlpha` |
| [cri_msg_tables_f1.c](cri_msg_tables_f1.c) | File 1 only |  |
| [cri_msg_tables_f2.c](cri_msg_tables_f2.c) | File 2 only |  |
| [cri_sdk_tables_f1.c](cri_sdk_tables_f1.c) | File 1 only |  |
| [cri_sdk_tables_f2.c](cri_sdk_tables_f2.c) | File 2 only |  |
| [func_00BF4F48_f2.c](func_00BF4F48_f2.c) | File 2 only | `mwPlyFxSetOutBufPitchHeight` |
| [func_00BF4F48_1_f2.c](func_00BF4F48_1_f2.c) | File 2 only | `mwPlyFxSetOutBufSize` |
| [func_0015D4E0_f2.c](func_0015D4E0_f2.c) | File 2 only | `mwPlyGetFrmSync` |
| [func_0015E5C8_f2.c](func_0015E5C8_f2.c) | File 2 only | `MWSFD_SetUsePicUsr` |
| [func_0015E610_f2.c](func_0015E610_f2.c) | File 2 only | `MWSFD_SetPauseBdr` |
| [func_0015F820_f2.c](func_0015F820_f2.c) | File 2 only | `mwPlyGetAdxtHn` |
| [func_0015F998_f2.c](func_0015F998_f2.c) | File 2 only | `mwPlySetAudioCh` |
| [func_0015FA70_f2.c](func_0015FA70_f2.c) | File 2 only | `mwPlySetVideoCh` |
| [func_0017D5F8_f2.c](func_0017D5F8_f2.c) | File 2 only | `SFXZ_GetTagInf` |
| [func_0017E2A8_f2.c](func_0017E2A8_f2.c) | File 2 only | `SUD_AnalyTypeCcs` |
| [func_0017E268_f2.c](func_0017E268_f2.c) | File 2 only | `SUD_AnalyTypeDivField` |
| [func_00167A08_f2.c](func_00167A08_f2.c) | File 2 only | `SFBUF_RingGetRoomSiz` |
| [func_00175E00_f1.c](func_00175E00_f1.c) | File 1 only | `SFTIM_GetAudioStartSample` |
| [func_00175E00_f2.c](func_00175E00_f2.c) | File 2 only | `SFTIM_GetAudioStartSample` |
| [func_001601B8_f2.c](func_001601B8_f2.c) | File 2 only | `mwSfdGetOutVol` |
| [func_001611D8_f2.c](func_001611D8_f2.c) | File 2 only | `mwPlyFxGetCompoMode` |
| [func_001613E0_f2.c](func_001613E0_f2.c) | File 2 only | `mwPlyFxSetOutZscale` |
| [func_001614A8_f2.c](func_001614A8_f2.c) | File 2 only | `mwPlyFxSetOutZoffset` |
| [func_001799A8_f2.c](func_001799A8_f2.c) | File 2 only | `SFH_AnlyElemTimStmp` |
| [func_00160660_f2.c](func_00160660_f2.c) | File 2 only | `mwPlySetSpeed` |
| [func_00161448_f2.c](func_00161448_f2.c) | File 2 only | `mwPlyFxGetOutZscale` |
| [func_00161510_f2.c](func_00161510_f2.c) | File 2 only | `mwPlyFxGetOutZoffset` |
| [func_00162108_f2.c](func_00162108_f2.c) | File 2 only | `MWSFD_SetMaxAlpha` |
| [func_00162170_f2.c](func_00162170_f2.c) | File 2 only | `MWSFD_GetMaxAlpha` |
| [func_00179938_f2.c](func_00179938_f2.c) | File 2 only | `SFH_AnlyElemFname` |
| [mwplyprm.c](mwplyprm.c) | Both games | `mwPlyGetInputSj`, `mwPlySetReloadTime`, `mwPlySetFloatSpeed` |
| [mwplyprm_f2.c](mwplyprm_f2.c) | File 2 only | `mwPlyGetAdxtHn`, `mwPlySetAudioCh`, `mwPlyGetNumAudioCh`, `mwPlySetVideoCh`, `mwPlyGetNumVideoCh` and 3 more |
| [mwplyprm_0_MWSFD_AdjustGetFrmTiming_f1.c](mwplyprm_0_MWSFD_AdjustGetFrmTiming_f1.c) | File 1 only | `MWSFD_AdjustGetFrmTiming` |
| [mwplyprm_0_MWSFD_GetAdxtHn.c](mwplyprm_0_MWSFD_GetAdxtHn.c) | Both games | `MWSFD_GetAdxtHn` |
| [mwplyprm_0_MWSFD_GetCond_f1.c](mwplyprm_0_MWSFD_GetCond_f1.c) | File 1 only | `MWSFD_GetCond` |
| [mwplyprm_0_MWSFD_GetFlowLimit.c](mwplyprm_0_MWSFD_GetFlowLimit.c) | Both games | `MWSFD_GetFlowLimit` |
| [mwplyprm_0_MWSFD_GetLscHn.c](mwplyprm_0_MWSFD_GetLscHn.c) | Both games | `MWSFD_GetLscHn` |
| [mwplyprm_0_MWSFD_GetMvInf_f1.c](mwplyprm_0_MWSFD_GetMvInf_f1.c) | File 1 only | `MWSFD_GetMvInf` |
| [mwplyprm_0_MWSFD_GetPlyInf_f1.c](mwplyprm_0_MWSFD_GetPlyInf_f1.c) | File 1 only | `MWSFD_GetPlyInf` |
| [mwplyprm_0_MWSFD_GetStmHn.c](mwplyprm_0_MWSFD_GetStmHn.c) | Both games | `MWSFD_GetStmHn` |
| [mwplyprm_0_MWSFD_IsEnableHndl.c](mwplyprm_0_MWSFD_IsEnableHndl.c) | Both games | `MWSFD_IsEnableHndl` |
| [mwplyprm_0_MWSFD_SetCond.c](mwplyprm_0_MWSFD_SetCond.c) | Both games | `MWSFD_SetCond` |
| [mwplyprm_0_MWSFD_SetFlowLimit.c](mwplyprm_0_MWSFD_SetFlowLimit.c) | Both games | `MWSFD_SetFlowLimit` |
| [mwplyprm_0_MWSFD_SetRdSct.c](mwplyprm_0_MWSFD_SetRdSct.c) | Both games | `MWSFD_SetRdSct` |
| [mwplyprm_0_MWSFD_SetTrSct.c](mwplyprm_0_MWSFD_SetTrSct.c) | Both games | `MWSFD_SetTrSct` |
| [mwplyprm_0_mwPlyEntryDecExecCb_f1.c](mwplyprm_0_mwPlyEntryDecExecCb_f1.c) | File 1 only |  |
| [mwplyprm_0_mwPlyEntryDecSkipCb_f1.c](mwplyprm_0_mwPlyEntryDecSkipCb_f1.c) | File 1 only |  |
| [mwplyprm_0_mwPlyGetAdxtHn_f1.c](mwplyprm_0_mwPlyGetAdxtHn_f1.c) | File 1 only | `mwPlyGetAdxtHn` |
| [mwplyprm_0_mwPlyGetFsizeByte.c](mwplyprm_0_mwPlyGetFsizeByte.c) | Both games | `mwPlyGetFsizeByte` |
| [mwplyprm_0_mwPlyGetNumAudioCh_f1.c](mwplyprm_0_mwPlyGetNumAudioCh_f1.c) | File 1 only | `mwPlyGetNumAudioCh` |
| [mwplyprm_0_mwPlyGetNumDecPool.c](mwplyprm_0_mwPlyGetNumDecPool.c) | Both games | `mwPlyGetNumDecPool` |
| [mwplyprm_0_mwPlyGetNumDropFrm.c](mwplyprm_0_mwPlyGetNumDropFrm.c) | Both games | `mwPlyGetNumDropFrm` |
| [mwplyprm_0_mwPlyGetNumIbufRoom.c](mwplyprm_0_mwPlyGetNumIbufRoom.c) | Both games | `mwPlyGetNumIbufRoom` |
| [mwplyprm_0_mwPlyGetNumSkipDec.c](mwplyprm_0_mwPlyGetNumSkipDec.c) | Both games | `mwPlyGetNumSkipDec` |
| [mwplyprm_0_mwPlyGetNumSkipEmptyB.c](mwplyprm_0_mwPlyGetNumSkipEmptyB.c) | Both games | `mwPlyGetNumSkipEmptyB` |
| [mwplyprm_0_mwPlyGetNumTotalDec_f1.c](mwplyprm_0_mwPlyGetNumTotalDec_f1.c) | File 1 only | `mwPlyGetNumTotalDec` |
| [mwplyprm_0_mwPlyGetNumVideoCh_f1.c](mwplyprm_0_mwPlyGetNumVideoCh_f1.c) | File 1 only | `mwPlyGetNumVideoCh` |
| [mwplyprm_0_mwPlyGetPlyInf.c](mwplyprm_0_mwPlyGetPlyInf.c) | Both games | `mwPlyGetPlyInf` |
| [mwplyprm_0_mwPlyGetSfdHn.c](mwplyprm_0_mwPlyGetSfdHn.c) | Both games | `mwPlyGetSfdHn` |
| [mwplyprm_0_mwPlyGetSyncMode.c](mwplyprm_0_mwPlyGetSyncMode.c) | Both games | `mwPlyGetSyncMode` |
| [mwplyprm_0_mwPlySetAsync.c](mwplyprm_0_mwPlySetAsync.c) | Both games | `mwPlySetAsync` |
| [mwplyprm_0_mwPlySetAudioCh_f1.c](mwplyprm_0_mwPlySetAudioCh_f1.c) | File 1 only | `mwPlySetAudioCh` |
| [mwplyprm_0_mwPlySetAudioSw.c](mwplyprm_0_mwPlySetAudioSw.c) | Both games | `mwPlySetAudioSw` |
| [mwplyprm_0_mwPlySetEmptyBpicSkip.c](mwplyprm_0_mwPlySetEmptyBpicSkip.c) | Both games | `mwPlySetEmptyBpicSkip` |
| [mwplyprm_0_mwPlySetLimitTime.c](mwplyprm_0_mwPlySetLimitTime.c) | Both games | `mwPlySetLimitTime` |
| [mwplyprm_0_mwPlySetNeverSkip_f1.c](mwplyprm_0_mwPlySetNeverSkip_f1.c) | File 1 only | `mwPlySetNeverSkip` |
| [mwplyprm_0_mwPlySetSpeed_f1.c](mwplyprm_0_mwPlySetSpeed_f1.c) | File 1 only | `mwPlySetSpeed` |
| [mwplyprm_0_mwPlySetVideoSw.c](mwplyprm_0_mwPlySetVideoSw.c) | Both games | `mwPlySetAdjustY16` |
| [mwplyprm_0_mwSfdGetOutPan.c](mwplyprm_0_mwSfdGetOutPan.c) | Both games | `mwSfdGetOutPan` |
| [mwplyprm_0_mwSfdGetStat.c](mwplyprm_0_mwSfdGetStat.c) | Both games | `mwSfdGetStat` |
| [mwplyprm_0_mwSfdGetTime.c](mwplyprm_0_mwSfdGetTime.c) | Both games | `mwSfdGetTime` |
| [mwplyprm_0_mwSfdSetOutPan.c](mwplyprm_0_mwSfdSetOutPan.c) | Both games | `mwSfdSetOutPan` |
| [mwplyprm_0_mwply_GetStmStatRead.c](mwplyprm_0_mwply_GetStmStatRead.c) | Both games | `mwply_GetStmStatRead` |
| [mwplyprm_1_f1.c](mwplyprm_1_f1.c) | File 1 only | `mwPlyGetAdxtHn`, `mwPlySetAudioCh` |
| [mwplyprm_2_f2.c](mwplyprm_2_f2.c) | File 2 only | `mwSfdGetOutVol` |
| [mwplyprm_3_f2.c](mwplyprm_3_f2.c) | File 2 only | `MWSFD_AdjustGetFrmTiming`, `mwPlySetNeverSkip` |
| [mwplyprm_scan.c](mwplyprm_scan.c) | Both games | `mwPlySetFastHalfpel`, `mwSfdSetOutVol`, `mwPlySetIpicOnly` |
| [mwplyprm_scan2.c](mwplyprm_scan2.c) | Both games | `mwPlySetBpicSkip` |
| [mwplyprm_scan3.c](mwplyprm_scan3.c) | Both games | `MWSFD_GetSfxHn`, `mwPlySetSyncMode` |
| [mwplyprm_scan4.c](mwplyprm_scan4.c) | Both games | `MWSFD_GetInputSjBufSize` |
| [mwsfcre.c](mwsfcre.c) | Both games | `mwsfcre_CalcWorkStmBuf`, `mwsfcre_CalcFrmRes`, `mwsfcre_ConvBufFmtFromMwsfd`, `mpv_GetFixedWorkSizes`, `mwsfcre_GetAlignMargin` and 12 more |
| [mwsfcre_0_MWSFD_Free.c](mwsfcre_0_MWSFD_Free.c) | Both games | `MWSFD_Free`, `MWSFCRE_SetCondSfd` |
| [mwsfcre_0_MWSFD_Malloc.c](mwsfcre_0_MWSFD_Malloc.c) | Both games | `MWSFD_Malloc` |
| [mwsfcre_0_mwsfcre_AllFree.c](mwsfcre_0_mwsfcre_AllFree.c) | Both games | `mwsfcre_AllFree` |
| [mwsfcre_0_mwsfcre_AttachPicUsrBuf.c](mwsfcre_0_mwsfcre_AttachPicUsrBuf.c) | Both games | `mwsfcre_SetupInnerPicUsrBuf`, `mwsfcre_AttachPicUsrBuf` |
| [mwsfcre_0_mwsfcre_OrgMalloc.c](mwsfcre_0_mwsfcre_OrgMalloc.c) | Both games | `mwsfcre_OrgMalloc` |
| [mwsfcre_scan.c](mwsfcre_scan.c) | Both games | `MWSFCRE_SetSupplySj`, `mwPlyAttachPicUsrBuf`, `mwsfcre_CreateSj`, `mwsfcre_InitMemMng`, `mwsfcre_MallocCompoWork` and 3 more |
| [mwsfcre_scan2.c](mwsfcre_scan2.c) | Both games | `mwSfdDestroy` |
| [mwsfcre_scan3.c](mwsfcre_scan3.c) | Both games | `mwsfcre_CalcWorkFrmBuf` |
| [mwsfcre_scan4.c](mwsfcre_scan4.c) | Both games | `mwsfcre_MallocRfb`, `mwsfcre_MallocTab`, `mwPlyGetHdrInf`, `mwsfdcre_IsPlayableByHdrInf` |
| [mwsfcre_scan5.c](mwsfcre_scan5.c) | Both games | `mwPlyCreateSofdec` |
| [mwsfcre_scan6.c](mwsfcre_scan6.c) | Both games | `mwsfcre_CreateSfd` |
| [mwsfd.c](mwsfd.c) | Both games | `mwsflib_LscErrFunc`, `MWSFD_SetUsePicUsr`, `MWSFD_GetUsePicUsr`, `MWSFD_SetPauseBdr`, `MWSFD_GetPauseBdr` and 6 more |
| [mwsfd_f2.c](mwsfd_f2.c) | File 2 only | `MWSFD_GetErrCode` |
| [mwsfd_scan_f1.c](mwsfd_scan_f1.c) | File 1 only | `MWSFD_GetErrCode` |
| [mwsfd_scan2.c](mwsfd_scan2.c) | Both games | `mwPlySfdInit` |
| [mwsfd_scan3.c](mwsfd_scan3.c) | Both games | `mwsflib_InitLibWork`, `mwPlyInitSfdFx`, `MWSFLIB_SfdErrFunc` |
| [mwsfd_scan4.c](mwsfd_scan4.c) | Both games | `mwsflib_SetSvrFunc`, `mwPlyFinishSfdFx`, `MWSFLIB_SetErrCode` |
| [mwsfdfrm.c](mwsfdfrm.c) | Both games | `mwPlyGetTotalFrmNum` |
| [mwsfdlib_f2.c](mwsfdlib_f2.c) | File 2 only | `func_0013C758` |
| [mwsfdlib_1_f2.c](mwsfdlib_1_f2.c) | File 2 only | `func_0013C7D0` |
| [mwsfdply.c](mwsfdply.c) | Both games | `mwPlyStartAfs`, `MWSFPLY_ReqStartAfs` |
| [mwsfdrna_f2.c](mwsfdrna_f2.c) | File 2 only | `MWSFD_GetPlyInf` |
| [mwsfdrna_1_f2.c](mwsfdrna_1_f2.c) | File 2 only | `MWSFD_GetMvInf` |
| [mwsfdrsc.c](mwsfdrsc.c) | Both games | `mwrsc_WaitSprDmaEnd`, `MWSPR_SaveSprMem`, `MWSPR_RestoreSprMem`, `MWDMA_WaitEnd`, `MWDMA_GetStat` and 3 more |
| [mwsfdrsc_scan.c](mwsfdrsc_scan.c) | Both games | `mwPlySwitchToIdle` |
| [mwsfdset_f2.c](mwsfdset_f2.c) | File 2 only | `MWSFD_GetCond` |
| [mwsfdsfx_f2.c](mwsfdsfx_f2.c) | File 2 only | `mwPlyFxSetZclip` |
| [mwsfdsvm.c](mwsfdsvm.c) | Both games | `MWSFSVM_LockVar`, `MWSFSVM_UnlockVar`, `MWSFSVM_LockSync` |
| [mwsfdsvm_f2.c](mwsfdsvm_f2.c) | File 2 only | `MWSFSVM_LockSync` |
| [mwsfdsvm_1.c](mwsfdsvm_1.c) | Both games | `MWSFSVM_LockRsc` |
| [mwsffrm.c](mwsffrm.c) | Both games | `mwl_convBufFmtFromSFD`, `mwl_convPtypeFromSFD`, `mwPlyCalcYccPlane`, `mwl_convFrmInfToSFD`, `mwl_convBufFmtToSFD` and 4 more |
| [mwsffrm_f2.c](mwsffrm_f2.c) | File 2 only | `mwPlyGetFrmSync`, `mwPlyGetNumSkipDisp` |
| [mwsffrm_2_f2.c](mwsffrm_2_f2.c) | File 2 only | `mwl_convFrmInfToSFD` |
| [mwsffrm_scan.c](mwsffrm_scan.c) | Both games | `mwPlySetFrmSync`, `mwsffrm_SetPicUsrInf`, `mwsffrm_CalcFrmCnt` |
| [mwsffrm_scan2.c](mwsffrm_scan2.c) | Both games | `mwsffrm_DecideFrmType`, `mwsffrm_SaveFrmDetail`, `MWSFD_GetPicUsrDat`, `MWSFD_IsEnablePicUsr`, `mwPlyRelCurFrm` and 4 more |
| [mwsffrm_scan3.c](mwsffrm_scan3.c) | Both games | `MWSFD_GetFrmSync`, `mwsffrm_CheckAinf`, `mwsffrm_CheckColAdjByFrm`, `mwsffrm_CheckColAdj`, `mwsffrm_SfhColAdj` and 4 more |
| [mwsflsc.c](mwsflsc.c) | Both games | `mwPlyEntryFname`, `mwPlyStartSeamless`, `mwPlyEntryAfs` |
| [mwsflsc_f2.c](mwsflsc_f2.c) | File 2 only | `MWSFLSC_GetStat`, `MWSFLSC_GetStmFname`, `MWSFLSC_GetStmStat`, `MWSFLSC_GetStmRdSct`, `MWSFLSC_GetFlowLimit` |
| [mwsflsc_0_MWSFLSC_GetFlowLimit_f1.c](mwsflsc_0_MWSFLSC_GetFlowLimit_f1.c) | File 1 only | `MWSFLSC_GetFlowLimit` |
| [mwsflsc_0_MWSFLSC_GetStat_f1.c](mwsflsc_0_MWSFLSC_GetStat_f1.c) | File 1 only | `MWSFLSC_GetStat` |
| [mwsflsc_0_MWSFLSC_GetStmFname.c](mwsflsc_0_MWSFLSC_GetStmFname.c) | Both games | `MWSFLSC_GetStmFname` |
| [mwsflsc_0_MWSFLSC_GetStmId.c](mwsflsc_0_MWSFLSC_GetStmId.c) | Both games | `MWSFLSC_GetStmId` |
| [mwsflsc_0_MWSFLSC_GetStmRdSct_f1.c](mwsflsc_0_MWSFLSC_GetStmRdSct_f1.c) | File 1 only | `MWSFLSC_GetStmRdSct` |
| [mwsflsc_0_MWSFLSC_GetStmStat_f1.c](mwsflsc_0_MWSFLSC_GetStmStat_f1.c) | File 1 only | `MWSFLSC_GetStmStat` |
| [mwsflsc_0_MWSFLSC_IsFsStatErr.c](mwsflsc_0_MWSFLSC_IsFsStatErr.c) | Both games | `MWSFLSC_IsFsStatErr` |
| [mwsflsc_0_mwPlyGetNumSlFiles.c](mwsflsc_0_mwPlyGetNumSlFiles.c) | Both games | `mwPlyGetNumSlFiles` |
| [mwsflsc_0_mwPlyGetSlFname.c](mwsflsc_0_mwPlyGetSlFname.c) | Both games | `mwPlyGetSlFname` |
| [mwsflsc_0_mwPlyReleaseLp.c](mwsflsc_0_mwPlyReleaseLp.c) | Both games | `mwPlyReleaseLp` |
| [mwsflsc_0_mwPlyReleaseSeamless.c](mwsflsc_0_mwPlyReleaseSeamless.c) | Both games | `mwPlyReleaseSeamless` |
| [mwsflsc_0_mwPlySetLpFlg.c](mwsflsc_0_mwPlySetLpFlg.c) | Both games | `mwPlySetLpFlg` |
| [mwsflsc_0_mwPlyStartAfsLp.c](mwsflsc_0_mwPlyStartAfsLp.c) | Both games | `mwPlyStartAfsLp` |
| [mwsflsc_scan.c](mwsflsc_scan.c) | Both games | `mwPlyLinkStm` |
| [mwsflsc_scan2.c](mwsflsc_scan2.c) | Both games | `mwPlyStartFnameLp` |
| [mwsfply.c](mwsfply.c) | Both games | `mwPlySfdStandby`, `mwPlySfdStart`, `mwPlySfdGetWritePtr`, `mwPlySfdAddWritePtr`, `mwPlyIsPause` and 2 more |
| [mwsfply_scan.c](mwsfply_scan.c) | Both games | `mwSfdStartFnameSub`, `mwSfdStop`, `mwSfdPause` |
| [mwsfply_scan2.c](mwsfply_scan2.c) | Both games | `mwsfd_InitForStart`, `mwSfdStartMem`, `mwSfdStartSj`, `MWSFPLY_RecordFname`, `MWSFPLY_ReqStartFname` and 1 more |
| [mwsfply_scan3.c](mwsfply_scan3.c) | Both games | `mw_sfd_start_ex` |
| [mwsfply_scan4.c](mwsfply_scan4.c) | Both games | `MWSFPLY_SetFlowLimit` |
| [mwsfrna_f2.c](mwsfrna_f2.c) | File 2 only | `MWSFRNA_GetOutPan` |
| [mwsfrna_scan.c](mwsfrna_scan.c) | Both games | `MWSFRNA_GetOutPan`, `MWRSC_RestoreRsc`, `MWRSC_SaveRsc` |
| [mwsfsfx.c](mwsfsfx.c) | Both games | `MWSFSFX_CalcHnWorkSiz`, `MWSFSFX_Create`, `MWSFSFX_Destroy`, `MWSFD_CnvFrmInfToSfx`, `mwsfsfx_CnvFrmInfToSfx` and 22 more |
| [mwsfsfx_f2.c](mwsfsfx_f2.c) | File 2 only | `mwPlyFxGetCompoMode`, `mwPlyFxSetOutZscale`, `mwPlyFxGetOutZscale`, `mwPlyFxSetOutZoffset`, `mwPlyFxGetOutZoffset` and 3 more |
| [mwsfsfx_1_f1.c](mwsfsfx_1_f1.c) | File 1 only | `MWSFD_MakeTblZ16` |
| [mwsfsfx_2_f2.c](mwsfsfx_2_f2.c) | File 2 only | `MWSFSFX_SetColAdj`, `MWSFD_IsFrmDivField`, `MWSFD_SetMaxAlpha` |
| [mwsfsfx_scan.c](mwsfsfx_scan.c) | Both games | `MWSFTAG_CreateAinfSj`, `MWSFTAG_DestroyAinfSj`, `MWSFTAG_SetAinfSj`, `MWSFTAG_ResetAinfSj`, `MWSFTAG_SetTagInf` and 7 more |
| [mwsfsfx_scan2.c](mwsfsfx_scan2.c) | Both games | `MWSFSFX_GetSfxHn`, `MWSFSFX_SetSfxHn`, `MWSFD_SetSfxCnvTbl`, `MWSFD_GetSfxCnvTbl`, `mwPlyFxCnvFrmZ16` and 22 more |
| [mwsfsfx_scan3.c](mwsfsfx_scan3.c) | Both games | `mwPlyFxSetCompoMode` |
| [mwsfsst.c](mwsfsst.c) | Both games | `MWSST_CalcWorkAlt`, `MWSST_CalcWorkLarge`, `mwsst_GetWorkSizesLarge`, `MWSST_SetStmNo`, `mwsst_Init` and 15 more |
| [mwsfsst_f2.c](mwsfsst_f2.c) | File 2 only | `mwsst_Init`, `mwsst_Finish`, `mwsst_CalcWork`, `mwsst_CreateExt`, `mwsst_DestroyExt` and 8 more |
| [mwsfsst_2_f2.c](mwsfsst_2_f2.c) | File 2 only | `mwsst_Call44` |
| [mwsfsst_scan.c](mwsfsst_scan.c) | Both games | `mwsst_ChangeStm`, `MWSST_Create`, `MWSST_Reset`, `mwPlyGetSstInputSj`, `mwPlyGetSstCoreHn` |
| [mwsfsst_scan2.c](mwsfsst_scan2.c) | Both games | `mwsst_GetWorkSizes` |
| [mwsfsvr.c](mwsfsvr.c) | Both games | `mwsfsvr_ExecForceSvrBdr`, `mwsfsvr_StartSfd`, `mwsfsvr_VsyncProc`, `mwsfd_ExecSvrHndl`, `MWSFSVR_SetMwsfdSvrFlg` and 2 more |
| [mwsfsvr_f2.c](mwsfsvr_f2.c) | File 2 only | `mwsfsvr_VsyncEnd`, `mwsfsvr_UnlockEtc` |
| [mwsfsvr_0_MWSFD_GetReqSvrBdrHn.c](mwsfsvr_0_MWSFD_GetReqSvrBdrHn.c) | Both games | `MWSFSVR_GetHnMwplySvrFlg`, `MWSFSVR_SetHnMwplySvrFlg`, `MWSFD_GetReqSvrBdrHn` |
| [mwsfsvr_0_MWSFD_GetReqSvrBdrLib.c](mwsfsvr_0_MWSFD_GetReqSvrBdrLib.c) | Both games | `MWSFD_GetReqSvrBdrLib` |
| [mwsfsvr_0_MWSFSVM_DeleteIdleFunc.c](mwsfsvr_0_MWSFSVM_DeleteIdleFunc.c) | Both games | `MWSFSVM_DeleteIdleFunc` |
| [mwsfsvr_0_MWSFSVM_DeleteMainFunc.c](mwsfsvr_0_MWSFSVM_DeleteMainFunc.c) | Both games | `MWSFSVM_DeleteMainFunc` |
| [mwsfsvr_0_MWSFSVM_DeleteVfunc.c](mwsfsvr_0_MWSFSVM_DeleteVfunc.c) | Both games | `MWSFSVM_DeleteVfunc` |
| [mwsfsvr_0_MWSFSVM_DeleteVint.c](mwsfsvr_0_MWSFSVM_DeleteVint.c) | Both games | `MWSFSVM_DeleteVint` |
| [mwsfsvr_0_MWSFSVM_EntryIdVfunc.c](mwsfsvr_0_MWSFSVM_EntryIdVfunc.c) | Both games | `MWSFSVM_EntryIdVfunc` |
| [mwsfsvr_0_MWSFSVM_EntryIdleFunc.c](mwsfsvr_0_MWSFSVM_EntryIdleFunc.c) | Both games | `MWSFSVM_EntryIdleFunc` |
| [mwsfsvr_0_MWSFSVM_EntryMainFunc.c](mwsfsvr_0_MWSFSVM_EntryMainFunc.c) | Both games | `MWSFSVM_EntryMainFunc` |
| [mwsfsvr_0_MWSFSVM_EntryVfunc_f1.c](mwsfsvr_0_MWSFSVM_EntryVfunc_f1.c) | File 1 only | `MWSFSVM_EntryVfunc` |
| [mwsfsvr_0_MWSFSVM_EntryVint.c](mwsfsvr_0_MWSFSVM_EntryVint.c) | Both games | `MWSFSVM_EntryVint` |
| [mwsfsvr_0_MWSFSVM_Error.c](mwsfsvr_0_MWSFSVM_Error.c) | Both games | `MWSFSVM_Error` |
| [mwsfsvr_0_MWSFSVM_Finish.c](mwsfsvr_0_MWSFSVM_Finish.c) | Both games | `MWSFSVM_Finish` |
| [mwsfsvr_0_MWSFSVM_GotoIdleBorder.c](mwsfsvr_0_MWSFSVM_GotoIdleBorder.c) | Both games | `MWSFSVM_GotoIdleBorder` |
| [mwsfsvr_0_MWSFSVM_Init.c](mwsfsvr_0_MWSFSVM_Init.c) | Both games | `MWSFSVM_Init` |
| [mwsfsvr_0_MWSFSVM_Lock.c](mwsfsvr_0_MWSFSVM_Lock.c) | Both games | `MWSFSVM_Lock` |
| [mwsfsvr_0_MWSFSVM_Unlock.c](mwsfsvr_0_MWSFSVM_Unlock.c) | Both games | `MWSFSVM_Unlock` |
| [mwsfsvr_0_MWSFSVR_GetHnMwplySvrFlg.c](mwsfsvr_0_MWSFSVR_GetHnMwplySvrFlg.c) | Both games | `MWSFSVR_GetHnSfdSvrFlg` |
| [mwsfsvr_0_MWSFSVR_IsEndDec.c](mwsfsvr_0_MWSFSVR_IsEndDec.c) | Both games | `MWSFSVR_IsEndDec` |
| [mwsfsvr_0_MWSFSVR_IsSvrBdrHndl.c](mwsfsvr_0_MWSFSVR_IsSvrBdrHndl.c) | Both games | `MWSFSVR_IsSvrBdrHndl` |
| [mwsfsvr_0_MWSFSVR_SetHnMwplySvrFlg.c](mwsfsvr_0_MWSFSVR_SetHnMwplySvrFlg.c) | Both games | `MWSFSVR_SetHnSfdSvrFlg` |
| [mwsfsvr_0_MWSFSVR_Vint.c](mwsfsvr_0_MWSFSVR_Vint.c) | Both games | `MWSFSVR_Vint` |
| [mwsfsvr_0_mwPlyEntryErrFn.c](mwsfsvr_0_mwPlyEntryErrFn.c) | Both games | `mwPlyEntryErrFn` |
| [mwsfsvr_0_mwPlyExecSvrHndl.c](mwsfsvr_0_mwPlyExecSvrHndl.c) | Both games | `mwPlyExecSvrHndl` |
| [mwsfsvr_0_mwPlyIsSvrBdr.c](mwsfsvr_0_mwPlyIsSvrBdr.c) | Both games | `mwPlyIsSvrBdr` |
| [mwsfsvr_0_mwl_callErrCb.c](mwsfsvr_0_mwl_callErrCb.c) | Both games | `mwl_callErrCb` |
| [mwsfsvr_0_mwsfsvr_CallPostSvr.c](mwsfsvr_0_mwsfsvr_CallPostSvr.c) | Both games | `mwsfsvr_CallPostSvr` |
| [mwsfsvr_0_mwsfsvr_CallPreSvr.c](mwsfsvr_0_mwsfsvr_CallPreSvr.c) | Both games | `mwsfsvr_CallPreSvr` |
| [mwsfsvr_0_mwsfsvr_CheckStmErr.c](mwsfsvr_0_mwsfsvr_CheckStmErr.c) | Both games | `mwsfsvr_CheckStmErr` |
| [mwsfsvr_0_mwsfsvr_Exec.c](mwsfsvr_0_mwsfsvr_Exec.c) | Both games | `mwsfsvr_Exec` |
| [mwsfsvr_0_mwsfsvr_IdleSvr.c](mwsfsvr_0_mwsfsvr_IdleSvr.c) | Both games | `mwsfsvr_IdleSvr` |
| [mwsfsvr_0_mwsfsvr_IsDecSvr.c](mwsfsvr_0_mwsfsvr_IsDecSvr.c) | Both games | `mwsfsvr_IsDecSvr` |
| [mwsfsvr_0_mwsfsvr_MainSvr.c](mwsfsvr_0_mwsfsvr_MainSvr.c) | Both games | `mwsfsvr_MainSvr` |
| [mwsfsvr_0_mwsfsvr_SetSvrHooks.c](mwsfsvr_0_mwsfsvr_SetSvrHooks.c) | Both games | `mwsfsvr_SetSvrHooks` |
| [mwsfsvr_0_mwsfsvr_UnlockDev.c](mwsfsvr_0_mwsfsvr_UnlockDev.c) | Both games | `mwsfsvr_UnlockDev` |
| [mwsfsvr_0_mwsfsvr_UnlockEtc.c](mwsfsvr_0_mwsfsvr_UnlockEtc.c) | Both games | `mwsfsvr_UnlockEtc` |
| [mwsfsvr_0_mwsfsvr_VsyncEnd.c](mwsfsvr_0_mwsfsvr_VsyncEnd.c) | Both games | `mwsfsvr_VsyncEnd` |
| [mwsfsvr_0_mwsfsvr_VsyncSvr.c](mwsfsvr_0_mwsfsvr_VsyncSvr.c) | Both games | `mwsfsvr_VsyncSvr` |
| [mwsfsvr_2_f2.c](mwsfsvr_2_f2.c) | File 2 only | `MWSFSVM_EntryVfunc` |
| [mwsfsvr_scan.c](mwsfsvr_scan.c) | Both games | `MWSFSVR_GetMwsfdSvrFlg` |
| [mwsfsvr_scan2.c](mwsfsvr_scan2.c) | Both games | `mwlSfdExecDecSvrPlaying`, `mwsfsvr_ExecVsync` |
| [mwsfsvr_scan3.c](mwsfsvr_scan3.c) | Both games | `mwsfsvr_ExecServer` |
| [mwsfsvr_scan4.c](mwsfsvr_scan4.c) | Both games | `mwSfdExecDecSvrHndl`, `mwsfsvr_SyncStartSst`, `mwsfsvr_StartStream`, `mwlSfdExecDecSvrPrep` |
| [mwstm_0_MWSTM_Create.c](mwstm_0_MWSTM_Create.c) | Both games | `MWSTM_Create` |
| [mwstm_0_MWSTM_Destroy.c](mwstm_0_MWSTM_Destroy.c) | Both games | `MWSTM_Destroy` |
| [mwstm_0_MWSTM_Finish_f1.c](mwstm_0_MWSTM_Finish_f1.c) | File 1 only | `MWSTM_Finish` |
| [mwstm_0_MWSTM_FinishStatic.c](mwstm_0_MWSTM_FinishStatic.c) | Both games | `MWSTM_FinishStatic` |
| [mwstm_0_MWSTM_GetFlowLimit.c](mwstm_0_MWSTM_GetFlowLimit.c) | Both games | `MWSTM_GetFlowLimit` |
| [mwstm_0_MWSTM_GetFsizeByte.c](mwstm_0_MWSTM_GetFsizeByte.c) | Both games | `MWSTM_GetFsizeByte` |
| [mwstm_0_MWSTM_GetStat.c](mwstm_0_MWSTM_GetStat.c) | Both games | `MWSTM_GetStat` |
| [mwstm_0_MWSTM_GetStatRead.c](mwstm_0_MWSTM_GetStatRead.c) | Both games | `MWSTM_GetStatRead` |
| [mwstm_0_MWSTM_IsFsStatErr.c](mwstm_0_MWSTM_IsFsStatErr.c) | Both games | `MWSTM_IsFsStatErr` |
| [mwstm_0_MWSTM_ReqStart.c](mwstm_0_MWSTM_ReqStart.c) | Both games | `MWSTM_ReqStart` |
| [mwstm_0_MWSTM_ReqStop.c](mwstm_0_MWSTM_ReqStop.c) | Both games | `set_both_htci_and_dvci_diagnostic_verbosity_words` |
| [mwstm_0_MWSTM_SeekSct.c](mwstm_0_MWSTM_SeekSct.c) | Both games | `MWSTM_SeekSct` |
| [mwstm_0_MWSTM_SetFileRange.c](mwstm_0_MWSTM_SetFileRange.c) | Both games | `MWSTM_SetFileRange` |
| [mwstm_0_MWSTM_SetFlowLimit.c](mwstm_0_MWSTM_SetFlowLimit.c) | Both games | `MWSTM_SetFlowLimit` |
| [mwstm_0_MWSTM_SetFname.c](mwstm_0_MWSTM_SetFname.c) | Both games | `MWSTM_SetFname` |
| [mwstm_0_MWSTM_SetRdSct.c](mwstm_0_MWSTM_SetRdSct.c) | Both games | `MWSTM_SetRdSct` |
| [mwstm_0_MWSTM_SetTrSct_f1.c](mwstm_0_MWSTM_SetTrSct_f1.c) | File 1 only | `MWSTM_SetTrSct` |
| [mwstm_0_MWSTM_Start_f1.c](mwstm_0_MWSTM_Start_f1.c) | File 1 only | `MWSTM_Start` |
| [mwstm_0_MWSTM_Stop_f1.c](mwstm_0_MWSTM_Stop_f1.c) | File 1 only | `MWSTM_Stop` |
| [mwstm_1.c](mwstm_1.c) | Both games | `MWSTM_ExecServer`, `MWSTM_ReqStop` |
| [obj_0017D290.gcc.c](obj_0017D290.gcc.c) | Both games | `SFX_GetMaxAlpha` |
| [obj_00145A80.gcc_10.c](obj_00145A80.gcc_10.c) | Both games | `func_00145E38`, `MWSFD_CnvFrmUpHalfARGB8888`, `MWSFD_CnvFrmLowHalfARGB8888`, `MWSFD_CnvFrmUpHalfYUV422`, `MWSFD_CnvFrmLowHalfYUV422` |
| [obj_00177750.gcc_g8_f1.c](obj_00177750.gcc_g8_f1.c) | File 1 only | `func_00177750`, `func_001777B8` |
| [sceInsockSetErrnoMode_f2.c](sceInsockSetErrnoMode_f2.c) | File 2 only | `sceInsockSetErrnoMode` |
| [sfadx.c](sfadx.c) | Both games | `SFADXT_IsHeader`, `SFADXT_IsEndcode`, `SFD_SetAdxtPara`, `SFADXT_Init`, `SFADXT_Finish` and 25 more |
| [sfadx_scan.c](sfadx_scan.c) | Both games | `SFADXT_SetSpeed`, `sfadxt_CopyData`, `sfadxt_AdjustSync`, `sfadxt_ExcludeHdr`, `sfadxt_ExcludeSilence` and 10 more |
| [sfbuf_RingGetSub.c](sfbuf_RingGetSub.c) | Both games | `sfbuf_RingGetSub` |
| [sfd_con.c](sfd_con.c) | Both games | `fn_12_22FBC` |
| [sfd_hds_f2.c](sfd_hds_f2.c) | File 2 only | `SFHDS_Finish` |
| [sfd_mem.c](sfd_mem.c) | Both games | `fn_12_24E00`, `SFMEM_GetRead` |
| [sfd_mem_f1.c](sfd_mem_f1.c) | File 1 only | `SFMEM_Pause`, `SFMEM_Stop` |
| [sfd_mem_f2.c](sfd_mem_f2.c) | File 2 only | `SFMEM_Destroy`, `SFMEM_Standby`, `SFMEM_Start`, `SFMEM_Stop`, `SFMEM_Pause` and 2 more |
| [sfd_mem_scan_f1.c](sfd_mem_scan_f1.c) | File 1 only | `SFMEM_Seek` |
| [sfd_mps.c](sfd_mps.c) | Both games | `sfmps_InitInf` |
| [sfd_mps_f2.c](sfd_mps_f2.c) | File 2 only | `func_001641B0`, `SFMPS_ExecServer`, `sfvom_IsPrepEnd`, `SFMPS_GetRead`, `SFMPS_GetWrite` and 1 more |
| [sfd_mps_1_f2.c](sfd_mps_1_f2.c) | File 2 only | `SFMPS_Finish`, `SFMPV_ExecServer`, `SFMPS_AddRead` |
| [sfd_mps_2_f2.c](sfd_mps_2_f2.c) | File 2 only | `SFMPV_Finish` |
| [sfd_pl2_f2.c](sfd_pl2_f2.c) | File 2 only | `SFD_SetAudioCh`, `SFD_SetVideoCh` |
| [sfd_ply_f2.c](sfd_ply_f2.c) | File 2 only | `func_0012B200`, `func_0012BA68` |
| [sfd_ply_1_f2.c](sfd_ply_1_f2.c) | File 2 only | `func_0012B218` |
| [sfd_ply_2_f2.c](sfd_ply_2_f2.c) | File 2 only | `func_0012B230` |
| [sfd_ply_3_f2.c](sfd_ply_3_f2.c) | File 2 only | `func_0012B248` |
| [sfd_tim.c](sfd_tim.c) | Both games | `fn_12_2E9E4` |
| [sfd_vom.c](sfd_vom.c) | Both games | `fn_12_2FB5C` |
| [sfd_vom_f2.c](sfd_vom_f2.c) | File 2 only | `SFVOM_Start`, `SFVOM_Stop`, `SFVOM_Pause`, `SFVOM_GetWrite`, `SFVOM_AddWrite` and 1 more |
| [sfdainf.c](sfdainf.c) | Both games | `sfuo_IsPrepEnd`, `sfuo_OutputServer`, `sfuo_InitInf`, `sfuo_InitUoch`, `sfuo_SetUoch` and 5 more |
| [sfdainf_1.c](sfdainf_1.c) | Both games | `sfuo_ChkPrepFlg` |
| [sfdainf_scan.c](sfdainf_scan.c) | Both games | `SFD_SetSystemUsrSj`, `SFD_SetUsrSj` |
| [sfdainf_scan2.c](sfdainf_scan2.c) | Both games | `sfuo_ChkPrepFlg` |
| [sfdainf_scan3_f1.c](sfdainf_scan3_f1.c) | File 1 only | `SFUO_Finish`, `SFUO_Pause`, `SFUO_Seek` |
| [sfdana.c](sfdana.c) | Both games | `sfcre_SetDflCreInf`, `sfcre_AnalyMps`, `sfcre_AnalyPackSiz`, `sfcre_AnalySfh`, `sfcre_ProcessHdr` and 11 more |
| [sfdana_scan.c](sfdana_scan.c) | Both games | `sfcre_AnalyMuxRate` |
| [sfdana_scan2.c](sfdana_scan2.c) | Both games | `sfcre_AnalyCreInf` |
| [sfdana_scan3.c](sfdana_scan3.c) | Both games | `SFD_AnalyCreInf` |
| [sfdbuf.c](sfdbuf.c) | Both games | `sfbuf_MakeBufPtr`, `SFBUF_DestroySj`, `sfbuf_InitAringBuf`, `sfbuf_InitUoSjBuf`, `sfbuf_InitBufData` and 11 more |
| [sfdbuf_f2.c](sfdbuf_f2.c) | File 2 only | `SFBUF_RingGetWrite` |
| [sfdbuf_0_SFBUF_InitHn.c](sfdbuf_0_SFBUF_InitHn.c) | Both games | `SFBUF_InitHn` |
| [sfdbuf_0_sfbuf_CreateSj.c](sfdbuf_0_sfbuf_CreateSj.c) | Both games | `sfbuf_CreateSj` |
| [sfdbuf_0_sfbuf_InitRingSj.c](sfdbuf_0_sfbuf_InitRingSj.c) | Both games | `sfbuf_InitRingSj` |
| [sfdbuf_scan.c](sfdbuf_scan.c) | Both games | `sfbuf_DestroySjSub`, `SFBUF_FixAringBuf`, `sfbuf_SetSupplySjSub`, `SFBUF_SetUoch`, `SFBUF_GetUoch` and 13 more |
| [sfdbuf_scan2.c](sfdbuf_scan2.c) | Both games | `sfbuf_InitVfrmBuf`, `SFBUF_GetRingBufSiz`, `SFBUF_GetRTot`, `SFBUF_SetPrepFlg`, `SFBUF_SetTermFlg` and 1 more |
| [sfdbuf_scan3.c](sfdbuf_scan3.c) | Both games | `sfbuf_RingAddSub` |
| [sfdbuf_scan4.c](sfdbuf_scan4.c) | Both games | `SFBUF_RingGetWrite` |
| [sfdcond.c](sfdcond.c) | Both games | `SFD_GetSvrStat`, `SFD_GetHnStat`, `SFD_SetCond`, `sfset_SetCondAll`, `sfset_IsCondValid` and 4 more |
| [sfdcond_scan.c](sfdcond_scan.c) | Both games | `SFSET_SetCond`, `SFD_GetTmrInf`, `SFSET_GetTrHn` |
| [sfdcond_scan2.c](sfdcond_scan2.c) | Both games | `sfset_SetUsrCond`, `SFSET_GetCond`, `SFD_GetPlyInf` |
| [sfdhdr.c](sfdhdr.c) | Both games | `SFHDS_Init`, `SFHDS_Finish`, `SFHDS_InitFhd`, `SFHDS_FinishFhd`, `SFHDS_SetHdr` and 19 more |
| [sfdhdr_f2.c](sfdhdr_f2.c) | File 2 only | `sfhds_GetHd` |
| [sfdhdr_scan.c](sfdhdr_scan.c) | Both games | `sfhds_GetHd` |
| [sfdhdr_scan2.c](sfdhdr_scan2.c) | Both games | `sfhdr_SetHdr` |
| [sfdlib.c](sfdlib.c) | Both games | `SFD_GetVersionStr`, `sfd_ClearSvrCnt`, `SFD_Finish`, `sfd_InitErr`, `sfd_ClearErr` and 7 more |
| [sfdlib_f2.c](sfdlib_f2.c) | File 2 only | `SFD_IsHnSize`, `SFD_Finish` |
| [sfdlib_0_SFD_GetErrInf.c](sfdlib_0_SFD_GetErrInf.c) | Both games | `SFD_GetErrInf` |
| [sfdlib_0_SFD_SetErrFn.c](sfdlib_0_SFD_SetErrFn.c) | Both games | `SFD_SetErrFn` |
| [sfdlib_0_sfd_ReportError.c](sfdlib_0_sfd_ReportError.c) | Both games | `sfd_ReportError` |
| [sfdlib_1.c](sfdlib_1.c) | Both games | `sfd_InitModules` |
| [sfdlib_2_f2.c](sfdlib_2_f2.c) | File 2 only | `sfd_FinishModules` |
| [sfdlib_scan.c](sfdlib_scan.c) | Both games |  |
| [sfdlib_scan2.c](sfdlib_scan2.c) | Both games | `SFD_IsHnSize` |
| [sfdout.c](sfdout.c) | Both games | `SFVOM_ExecServer`, `sfvom_IsTerm`, `sfvom_IsPrepEnd`, `sfvom_OutputServer`, `SFVOM_Create` |
| [sfdout_f2.c](sfdout_f2.c) | File 2 only | `sfvom_ChkTermFlg`, `sfvom_ChkPrepFlg` |
| [sfdout_scan.c](sfdout_scan.c) | Both games | `sfvom_ChkPrepFlg`, `SFVOM_GetRead` |
| [sfdout_scan2.c](sfdout_scan2.c) | Both games | `SFVOM_Init`, `SFVOM_Finish`, `sfvom_ChkTermFlg`, `SFVOM_Destroy`, `SFVOM_Pause` |
| [sfdply.c](sfdply.c) | Both games | `sfply_FixAvPlay`, `sfply_AdjustSyncMode`, `sfply_IsBpaOn`, `sfply_IsBpaOff`, `sfply_EnoughViData` and 9 more |
| [sfdply_0_SFD_AddWritePtr.c](sfdply_0_SFD_AddWritePtr.c) | Both games | `SFD_AddWritePtr` |
| [sfdply_0_SFD_Destroy.c](sfdply_0_SFD_Destroy.c) | Both games | `SFD_Destroy` |
| [sfdply_0_SFD_ExecServer.c](sfdply_0_SFD_ExecServer.c) | Both games | `SFD_ExecServer` |
| [sfdply_0_SFD_GetPaStat.c](sfdply_0_SFD_GetPaStat.c) | Both games | `SFD_GetPaStat` |
| [sfdply_0_SFD_GetWritePtr.c](sfdply_0_SFD_GetWritePtr.c) | Both games | `SFD_GetWritePtr` |
| [sfdply_0_SFD_IsHnSvrWait.c](sfdply_0_SFD_IsHnSvrWait.c) | Both games | `SFD_IsHnSvrWait` |
| [sfdply_0_SFD_IsSvrDone.c](sfdply_0_SFD_IsSvrDone.c) | Both games | `SFD_IsSvrDone` |
| [sfdply_0_SFD_Pause.c](sfdply_0_SFD_Pause.c) | Both games | `SFD_Pause` |
| [sfdply_0_SFD_SetAudioCh_f1.c](sfdply_0_SFD_SetAudioCh_f1.c) | File 1 only | `SFD_SetAudioCh` |
| [sfdply_0_SFD_SetSpeed.c](sfdply_0_SFD_SetSpeed.c) | Both games | `SFD_SetSpeed` |
| [sfdply_0_SFD_SetVideoCh_f1.c](sfdply_0_SFD_SetVideoCh_f1.c) | File 1 only | `SFD_SetVideoCh` |
| [sfdply_0_SFD_Standby.c](sfdply_0_SFD_Standby.c) | Both games | `SFD_Standby` |
| [sfdply_0_SFD_Start.c](sfdply_0_SFD_Start.c) | Both games | `SFD_Start` |
| [sfdply_0_SFD_Stop.c](sfdply_0_SFD_Stop.c) | Both games | `SFD_Stop` |
| [sfdply_0_SFD_VbOut.c](sfdply_0_SFD_VbOut.c) | Both games | `SFD_VbOut` |
| [sfdply_0_SFD_VsyncSvr.c](sfdply_0_SFD_VsyncSvr.c) | Both games | `SFPLY_Init` |
| [sfdply_0_SFPL2_Pause.c](sfdply_0_SFPL2_Pause.c) | Both games | `SFPL2_Pause` |
| [sfdply_0_SFPL2_Standby.c](sfdply_0_SFPL2_Standby.c) | Both games | `SFPL2_Standby` |
| [sfdply_0_SFPLY_DecideSvrStat.c](sfdply_0_SFPLY_DecideSvrStat.c) | Both games | `SFPLY_DecideSvrStat` |
| [sfdply_0_SFPLY_GetResetFlg.c](sfdply_0_SFPLY_GetResetFlg.c) | Both games | `SFPLY_GetResetFlg` |
| [sfdply_0_SFPLY_SetResetFlg.c](sfdply_0_SFPLY_SetResetFlg.c) | Both games | `SFPLY_SetResetFlg` |
| [sfdply_0_sfpl2_PauseExec.c](sfdply_0_sfpl2_PauseExec.c) | Both games | `sfpl2_PauseExec` |
| [sfdply_0_sfpl2_TrPause.c](sfdply_0_sfpl2_TrPause.c) | Both games | `sfpl2_TrPause` |
| [sfdply_0_sfply_AdjustPrepEnd.c](sfdply_0_sfply_AdjustPrepEnd.c) | Both games | `sfply_AdjustPrepEnd` |
| [sfdply_0_sfply_ChkCondDfl.c](sfdply_0_sfply_ChkCondDfl.c) | Both games | `sfply_ChkCondDfl` |
| [sfdply_0_sfply_ChkFin.c](sfdply_0_sfply_ChkFin.c) | Both games | `sfply_ChkFin` |
| [sfdply_0_sfply_ExecOneSub.c](sfdply_0_sfply_ExecOneSub.c) | Both games | `sfply_ExecOneSub` |
| [sfdply_0_sfply_Fin.c](sfdply_0_sfply_Fin.c) | Both games | `sfply_Fin` |
| [sfdply_0_sfply_InitMvInf.c](sfdply_0_sfply_InitMvInf.c) | Both games | `sfply_InitMvInf`, `sfply_InitPlyInf` |
| [sfdply_0_sfply_InitTmrInf.c](sfdply_0_sfply_InitTmrInf.c) | Both games | `sfply_InitTmrInf` |
| [sfdply_0_sfply_IsAnyoneTerm.c](sfdply_0_sfply_IsAnyoneTerm.c) | Both games | `sfply_IsAnyoneTerm` |
| [sfdply_0_sfply_IsPrepEnd.c](sfdply_0_sfply_IsPrepEnd.c) | Both games | `sfply_IsPrepEnd` |
| [sfdply_0_sfply_SearchFreeHn.c](sfdply_0_sfply_SearchFreeHn.c) | Both games | `sfply_SearchFreeHn` |
| [sfdply_0_sfply_Start.c](sfdply_0_sfply_Start.c) | Both games | `sfply_Start` |
| [sfdply_0_sfply_StatFin.c](sfdply_0_sfply_StatFin.c) | Both games | `sfply_StatFin` |
| [sfdply_0_sfply_StatPlay.c](sfdply_0_sfply_StatPlay.c) | Both games | `sfply_StatPlay` |
| [sfdply_0_sfply_StatPrep.c](sfdply_0_sfply_StatPrep.c) | Both games | `sfply_StatPrep` |
| [sfdply_0_sfply_StatStby.c](sfdply_0_sfply_StatStby.c) | Both games | `sfply_StatStby` |
| [sfdply_0_sfply_StatStop.c](sfdply_0_sfply_StatStop.c) | Both games | `sfply_StatStop` |
| [sfdply_0_sfply_TrCreate.c](sfdply_0_sfply_TrCreate.c) | Both games | `sfply_TrCreate` |
| [sfdply_0_sfply_TrDestroy.c](sfdply_0_sfply_TrDestroy.c) | Both games | `sfply_TrDestroy` |
| [sfdply_0_sfply_TrExecServer.c](sfdply_0_sfply_TrExecServer.c) | Both games | `sfply_TrExecServer` |
| [sfdply_0_sfply_TrStart.c](sfdply_0_sfply_TrStart.c) | Both games | `sfply_TrStart` |
| [sfdply_0_sfply_TrStop.c](sfdply_0_sfply_TrStop.c) | Both games | `sfply_TrStop` |
| [sfdply_1.c](sfdply_1.c) | Both games | `SFD_VbIn` |
| [sfdply_1_scan.c](sfdply_1_scan.c) | Both games | `sfply_ChkCrePara` |
| [sfdply_scan.c](sfdply_scan.c) | Both games | `sfply_IsStartSync`, `sfply_ChkBpa` |
| [sfdply_scan2.c](sfdply_scan2.c) | Both games | `SFD_ExecOne`, `SFD_Create`, `sfply_InitHn`, `SFPLY_Stop`, `SFD_TermSupply` and 1 more |
| [sfdply_scan3.c](sfdply_scan3.c) | Both games | `SFD_GetFrm` |
| [sfdply_scan4.c](sfdply_scan4.c) | Both games | `sfply_AdjustEtrg` |
| [sfdply_scan5.c](sfdply_scan5.c) | Both games | `sfply_ExecOne` |
| [sfdrec.c](sfdrec.c) | Both games | `SFD_StartHeadAnaly`, `sfsee_IsHeadAnalyEnd`, `sfsee_IsAudioAnalyzing`, `sfsee_IsVideoAnalyzing`, `sfsee_IsMpsStream` and 2 more |
| [sfdrec_f2.c](sfdrec_f2.c) | File 2 only | `SFD_EntrySeek`, `SFD_IsHeadAnalyEnd`, `SFD_IsSeekAble`, `SFD_SetFileSize`, `SFD_SetByteRate` |
| [sfdrec_0_SFD_CnvPosToTime.c](sfdrec_0_SFD_CnvPosToTime.c) | Both games | `SFD_CnvPosToTime` |
| [sfdrec_0_SFD_CnvTimeToPos.c](sfdrec_0_SFD_CnvTimeToPos.c) | Both games | `SFD_CnvTimeToPos` |
| [sfdrec_0_SFD_EntrySeek_f1.c](sfdrec_0_SFD_EntrySeek_f1.c) | File 1 only | `SFD_EntrySeek` |
| [sfdrec_0_SFD_InitSeek.c](sfdrec_0_SFD_InitSeek.c) | Both games | `SFD_InitSeek` |
| [sfdrec_0_SFD_IsHeadAnalyEnd_f1.c](sfdrec_0_SFD_IsHeadAnalyEnd_f1.c) | File 1 only | `SFD_IsHeadAnalyEnd` |
| [sfdrec_0_SFD_IsSeekAble_f1.c](sfdrec_0_SFD_IsSeekAble_f1.c) | File 1 only | `SFD_IsSeekAble` |
| [sfdrec_0_SFD_Seek.c](sfdrec_0_SFD_Seek.c) | Both games | `SFD_Seek` |
| [sfdrec_0_SFD_SetByteRate_f1.c](sfdrec_0_SFD_SetByteRate_f1.c) | File 1 only | `SFD_SetByteRate` |
| [sfdrec_0_SFD_SetFileSize_f1.c](sfdrec_0_SFD_SetFileSize_f1.c) | File 1 only | `SFD_SetFileSize` |
| [sfdrec_0_SFD_SetSeekPos.c](sfdrec_0_SFD_SetSeekPos.c) | Both games | `SFD_SetSeekPos` |
| [sfdrec_0_SFD_SetSeekPosTbl.c](sfdrec_0_SFD_SetSeekPosTbl.c) | Both games | `SFD_SetSeekPosTbl` |
| [sfdrec_0_SFD_SetTotTime.c](sfdrec_0_SFD_SetTotTime.c) | Both games | `SFD_SetTotTime` |
| [sfdrec_0_SFSEE_ExecServer.c](sfdrec_0_SFSEE_ExecServer.c) | Both games | `SFSEE_ExecServer` |
| [sfdrec_0_SFSEE_FixAvPlay.c](sfdrec_0_SFSEE_FixAvPlay.c) | Both games | `SFSEE_FixAvPlay` |
| [sfdrec_0_SFSEE_InitHn.c](sfdrec_0_SFSEE_InitHn.c) | Both games | `SFSEE_InitHn` |
| [sfdrec_0_sfsee_CnvPosToTime.c](sfdrec_0_sfsee_CnvPosToTime.c) | Both games | `sfsee_CnvPosToTime` |
| [sfdrec_0_sfsee_CnvTimeToPos.c](sfdrec_0_sfsee_CnvTimeToPos.c) | Both games | `sfsee_CnvTimeToPos` |
| [sfdrec_0_sfsee_ExecHeadAnaly.c](sfdrec_0_sfsee_ExecHeadAnaly.c) | Both games | `sfsee_ExecHeadAnaly` |
| [sfdrec_0_sfsee_InitHeadInf.c](sfdrec_0_sfsee_InitHeadInf.c) | Both games | `sfsee_InitHeadInf` |
| [sfdrec_0_sfsee_InitSeekInf.c](sfdrec_0_sfsee_InitSeekInf.c) | Both games | `sfsee_InitSeekInf` |
| [sfdrec_0_sfsee_IsSeekAble.c](sfdrec_0_sfsee_IsSeekAble.c) | Both games | `sfsee_IsSeekAble` |
| [sfdrec_0_sfsee_UpdateEByteRate.c](sfdrec_0_sfsee_UpdateEByteRate.c) | Both games |  |
| [sfdrec_scan.c](sfdrec_scan.c) | Both games | `sfsee_ExecFinAnaly` |
| [sfdrec_scan2.c](sfdrec_scan2.c) | Both games | `sfsee_GetInSjReadTot` |
| [sfdring.c](sfdring.c) | Both games | `SFD_SetVideoPts` |
| [sfdring_scan.c](sfdring_scan.c) | Both games | `SFPTS_ReadPtsQue`, `sfpts_ReadPtsQueSub`, `sfpts_SearchPtsQue` |
| [sfdring_scan2.c](sfdring_scan2.c) | Both games | `SFPTS_InitPtsQue`, `SFPTS_WritePtsQue` |
| [sfdring_scan3.c](sfdring_scan3.c) | Both games | `sfpts_SetupPtsQue` |
| [sfdring_scan4.c](sfdring_scan4.c) | Both games | `sfpts_WritePtsQueSub` |
| [sfdsup.c](sfdsup.c) | Both games | `sfsup_ExecServer`, `sfsup_AddWrite` |
| [sfdsync.c](sfdsync.c) | Both games | `SFD_SetConcatPlay`, `SFCON_IsEndcodeSkip`, `SFCON_IsSystemEndcodeSkip`, `SFCON_IsVideoEndcodeSkip` |
| [sfdsync_scan.c](sfdsync_scan.c) | Both games | `SFD_GetTimePerFile` |
| [sfdsync_scan2.c](sfdsync_scan2.c) | Both games | `SFCON_UpdateConcatTime` |
| [sfdsync_scan3.c](sfdsync_scan3.c) | Both games | `SFCON_WriteTotSmplQue` |
| [sfdtrn.c](sfdtrn.c) | Both games | `SFTRN_Init`, `SFTRN_Finish`, `sftrn_CallTrEntry`, `SFTRN_InitHn`, `sftrn_InitTrData` and 7 more |
| [sfdtrn_scan.c](sfdtrn_scan.c) | Both games | `sftrn_BuildAll`, `sftrn_BuildSystem`, `SFTRN_CallTrSetup`, `SFTRN_CallTrtTrif` |
| [sfdtrn_scan2.c](sfdtrn_scan2.c) | Both games | `sftrn_ConnTrnBuf`, `sftrn_ConnBufTrn`, `SFTRN_SetPrepFlg`, `SFTRN_GetPrepFlg`, `SFTRN_GetTermFlg` and 2 more |
| [sfdtst.c](sfdtst.c) | Both games | `SFTST_Create`, `sftst_ResetHist`, `SFTST_SetTstFlg`, `SFTST_SetTolerance`, `SFTST_SetExcessErr` and 12 more |
| [sfdtst_f2.c](sfdtst_f2.c) | File 2 only | `SFDEB_InitTst` |
| [sfdusr.c](sfdusr.c) | Both games | `SFAOAP_Init`, `SFAOAP_Finish`, `SFAOAP_ExecServer`, `sfaoap_OutputServer`, `sfaoap_InitInf` and 9 more |
| [sfdusr_f2.c](sfdusr_f2.c) | File 2 only | `sfaoap_ChkTermFlg` |
| [sfdusr_1.c](sfdusr_1.c) | Both games | `SFBUF_Init` |
| [sfdusr_2.c](sfdusr_2.c) | Both games | `SFBUF_Finish` |
| [sfdusr_scan.c](sfdusr_scan.c) | Both games | `SFD_SetOutPan`, `SFD_GetOutPan`, `SFD_SetOutVol`, `SFD_GetOutVol`, `SFAOAP_SetSpeed` and 1 more |
| [sfdusr_scan2.c](sfdusr_scan2.c) | Both games | `sfaoap_ChkTermFlg`, `SFAOAP_Create` |
| [sfh.c](sfh.c) | Both games | `SFH_GetSbverStr`, `SFH_CheckStructSiz`, `SFH_Init`, `SFH_Finish`, `SFH_Create` and 20 more |
| [sfmps.c](sfmps.c) | Both games | `SFMPS_Finish`, `SFMPS_ExecServer`, `sfmps_SkipNext`, `sfmps_IsZero`, `sfmps_IsEndOfRingBuf` and 9 more |
| [sfmps_f2.c](sfmps_f2.c) | File 2 only | `sfmps_GetHd`, `sfmps_UpdateOther` |
| [sfmps_2_f2.c](sfmps_2_f2.c) | File 2 only | `sfmps_RingAddRead` |
| [sfmps_scan.c](sfmps_scan.c) | Both games | `sfmps_RingGetRead`, `sfmps_PutUoch`, `sfmps_GetTermDst`, `sfmps_ChkPrepFlg`, `sfmps_GetPrepDst` and 7 more |
| [sfmps_scan2.c](sfmps_scan2.c) | Both games | `sfmps_GetSupSj`, `sfmps_SetMvInf`, `SFMPS_Standby`, `SFMPS_Start`, `SFMPS_Stop` and 8 more |
| [sfmps_scan3.c](sfmps_scan3.c) | Both games | `SFD_SetElementOutSj`, `sfmps_CopyVideo`, `sfmps_CopyAudio` |
| [sfmps_scan4.c](sfmps_scan4.c) | Both games | `SFMPS_Seek`, `SFMPS_GetConcatCnt` |
| [sfmps_scan5.c](sfmps_scan5.c) | Both games | `sfmps_DecodeSomeUnit`, `sfmps_ExecServerSub`, `sfmps_RingAddRead`, `sfmps_ProcPrep`, `sfmps_CopyDstBuft` and 2 more |
| [sfmps_scan6.c](sfmps_scan6.c) | Both games | `SFMPS_Create` |
| [sfmps_scan7.c](sfmps_scan7.c) | Both games | `sfmps_AdjustAvPlay` |
| [sfmpv.c](sfmpv.c) | Both games | `SFD_SetMpvPara`, `SFD_SetMpvParaTbl`, `SFD_MakeRfbInfo`, `SFD_CalcYccPlane`, `SFD_GetNumFrm` and 29 more |
| [sfmpv_0_SFD_IsNextFrmReady.c](sfmpv_0_SFD_IsNextFrmReady.c) | Both games | `SFD_IsNextFrmReady` |
| [sfmpv_0_sfmpv_DecodeSomePic.c](sfmpv_0_sfmpv_DecodeSomePic.c) | Both games | `sfmpv_DecodeSomePic` |
| [sfmpv_0_sfmpv_ExecServerSub.c](sfmpv_0_sfmpv_ExecServerSub.c) | Both games | `sfmpv_ExecServerSub` |
| [sfmpv_0_sfmpv_InitInf.c](sfmpv_0_sfmpv_InitInf.c) | Both games | `sfmpv_InitInf`, `sfmpv_InitFrmObj` |
| [sfmpv_0_sfmpv_InitPicAtr.c](sfmpv_0_sfmpv_InitPicAtr.c) | Both games | `sfmpv_InitPicAtr` |
| [sfmpv_0_sfmpv_RingAddRead.c](sfmpv_0_sfmpv_RingAddRead.c) | Both games | `sfmpv_RingAddRead` |
| [sfmpv_2_f2.c](sfmpv_2_f2.c) | File 2 only | `sfmpv_RingAddRead` |
| [sfmpv_scan.c](sfmpv_scan.c) | Both games | `SFD_SetMpvCond`, `SFD_SetVideoUsrSj`, `sfmpv_ChkPrepFlg`, `sfmpv_IsPrepFrmEnough`, `sfmpv_ChkTermFlg` and 13 more |
| [sfmpv_scan2.c](sfmpv_scan2.c) | Both games | `sfmpv_GoDdelim`, `sfmpv_IsVbvEnough`, `sfmpv_FixedStartTtu`, `sfmpv_SetTermDst`, `SFD_SetPicUsrBuf` and 21 more |
| [sfmpv_scan3.c](sfmpv_scan3.c) | Both games | `sfmpv_SetMpvHd`, `sfmpv_GetHd` |
| [sfmpv_scan4.c](sfmpv_scan4.c) | Both games | `SFMPV_Seek` |
| [sfmpv_scan5.c](sfmpv_scan5.c) | Both games | `sfmpv_Nfrm2Pts`, `sfmpv_ReformTc`, `sfmpv_DetectTcErr`, `sfmpv_DoReformTc`, `sfmpv_Pts2Tc` and 5 more |
| [sfmpv_scan6.c](sfmpv_scan6.c) | Both games | `SFMPV_Create` |
| [sfmpv_scan7.c](sfmpv_scan7.c) | Both games | `sfmpv_CalcVideoTotTime`, `sfmpv_CalcAudioTotTime` |
| [sfmpv_scan8.c](sfmpv_scan8.c) | Both games | `sfmpv_GetTermDst`, `sfmpv_GetTermSrc`, `sfmpv_ChkMpvErr`, `sfmpv_ReadPtsQue`, `sfmpv_InitComplementPts` and 4 more |
| [sfmpv_scan9.c](sfmpv_scan9.c) | Both games | `sfmpv_DecodeOneUnit`, `sfmpv_DecodeFrm`, `Sofdec_reserve_or_reuse_picture_record_and_prepare_reference_request_candidate`, `sfmpv_DecodePicAtr`, `SFMPVF_IsNextFrmReady` |
| [sfmpvps2.c](sfmpvps2.c) | Both games | `getFIFOindex`, `sfmpvps2_setD3_CHCR`, `setD4_CHCR`, `scTag2`, `viBufEndPut` and 12 more |
| [sfmpvps2_scan.c](sfmpvps2_scan.c) | Both games | `SFMPVP_IsSceMpegUsed`, `SFMPVP_GetViBufInf`, `SFMPVP_Create`, `SFD_GetSceErrMessage`, `SFMPVP_Destroy` and 8 more |
| [sfmpvps2_scan2.c](sfmpvps2_scan2.c) | Both games | `mpegError`, `mpegStopDMA`, `mpegRestartDMA`, `sfmpvp_SaveMpvp`, `sfmpvp_RestoreMpvp` and 1 more |
| [sftim.c](sftim.c) | Both games | `SFTIM_Init`, `SFTIM_Finish`, `SFTIM_IsStagnant`, `SFD_GetTime`, `SFD_GetTimeAfterSeek` and 22 more |
| [sftim_f2.c](sftim_f2.c) | File 2 only | `SFD_SetUsrIsSkipFn` |
| [sftim_scan.c](sftim_scan.c) | Both games | `sftim_IsVbinStIncre`, `sftim_IsAudioStagnant`, `SFTIM_GetNowTime`, `sftim_GetTimeVsync`, `SFD_SetUsrIsSkipFn` and 4 more |
| [sftim_scan2.c](sftim_scan2.c) | Both games | `SFTIM_InitTtu`, `SFTIM_UpdateItime`, `SFTIM_GetNextItime`, `sftim_CntupHnVbIn`, `sftim_IsTimeIncre` and 12 more |
| [sftim_scan3.c](sftim_scan3.c) | Both games | `sftim_ResetVtimeTmr` |
| [sftim_scan4.c](sftim_scan4.c) | Both games | `SFTIM_VbIn`, `SFD_SetUsrTimeFn`, `Sofdec_choose_available_video_position_pair_and_convert_to_audio_rate_candidate`, `SFD_SetExtClockFn`, `sftim_Tc2TimeN` |
| [sftim_scan5.c](sftim_scan5.c) | Both games | `sftim_AddHnVbIn`, `sftim_AddExtClock` |
| [sftim_scan6.c](sftim_scan6.c) | Both games | `SFTIM_GetTime` |
| [sfx.c](sfx.c) | Both games | `sfx_InitLibWork`, `sfx_InitHn`, `SFX_SetCnvTable`, `SFX_GetTagInf`, `SFX_GetTypeDivField` |
| [sfx_f2.c](sfx_f2.c) | File 2 only | `SFX_GetTypeDivField` |
| [sfx_0_SFXLIB_Error.c](sfx_0_SFXLIB_Error.c) | Both games | `SFXLIB_Error` |
| [sfx_0_SFX_Finish.c](sfx_0_SFX_Finish.c) | Both games | `SFX_Finish` |
| [sfx_0_SFX_GetCompoMode.c](sfx_0_SFX_GetCompoMode.c) | Both games | `SFX_GetCompoMode` |
| [sfx_0_SFX_GetForceSplit_f1.c](sfx_0_SFX_GetForceSplit_f1.c) | File 1 only | `SFX_GetForceSplit` |
| [sfx_0_SFX_GetMaxAlpha.c](sfx_0_SFX_GetMaxAlpha.c) | Both games | `SFX_GetMaxAlpha` |
| [sfx_0_SFX_GetSplitField.c](sfx_0_SFX_GetSplitField.c) | Both games | `SFX_GetProgOut` |
| [sfx_0_SFX_Init.c](sfx_0_SFX_Init.c) | Both games | `SFX_Init` |
| [sfx_0_SFX_SetCompoMode.c](sfx_0_SFX_SetCompoMode.c) | Both games | `SFX_SetCompoMode` |
| [sfx_0_SFX_SetErrFn.c](sfx_0_SFX_SetErrFn.c) | Both games | `SFX_SetErrFn` |
| [sfx_0_SFX_SetForceSplit_f1.c](sfx_0_SFX_SetForceSplit_f1.c) | File 1 only | `SFX_SetForceSplit` |
| [sfx_0_SFX_SetMaxRowToYccPln.c](sfx_0_SFX_SetMaxRowToYccPln.c) | Both games | `SFX_SetMaxRowToYccPln` |
| [sfx_0_SFX_SetOptimizeSpeed.c](sfx_0_SFX_SetOptimizeSpeed.c) | Both games | `SFXSUD_Init` |
| [sfx_0_SFX_SetSplitField.c](sfx_0_SFX_SetSplitField.c) | Both games | `SFX_SetProgOut` |
| [sfx_0_SFX_ShiftYccPtrByLine.c](sfx_0_SFX_ShiftYccPtrByLine.c) | Both games | `SFX_ShiftYccPtrByLine` |
| [sfx_0_sfx_ClipBufInf.c](sfx_0_sfx_ClipBufInf.c) | Both games | `sfx_ClipBufInf` |
| [sfx_0_sfx_ClipFrame.c](sfx_0_sfx_ClipFrame.c) | Both games | `sfx_ClipFrame` |
| [sfx_0_sfx_GetVersionStr.c](sfx_0_sfx_GetVersionStr.c) | Both games | `sfx_GetVersionStr` |
| [sfx_0_sfx_IsEnoughHnWorkSize.c](sfx_0_sfx_IsEnoughHnWorkSize.c) | Both games | `sfx_IsEnoughHnWorkSize` |
| [sfx_0_sfxset_ShiftBufInfByLine.c](sfx_0_sfxset_ShiftBufInfByLine.c) | Both games | `sfxset_ShiftBufInfByLine` |
| [sfx_1_f1.c](sfx_1_f1.c) | File 1 only | `SFX_GetTypeCcs` |
| [sfx_1_f2.c](sfx_1_f2.c) | File 2 only | `SFX_GetTypeCcs` |
| [sfx_2_f1.c](sfx_2_f1.c) | File 1 only | `SFX_GetTypeInterlace` |
| [sfx_2_f2.c](sfx_2_f2.c) | File 2 only | `SFX_GetTypeInterlace` |
| [sfx_alp.c](sfx_alp.c) | Both games | `SFXA_MakeAlp3Tbl` |
| [sfx_alp_f2.c](sfx_alp_f2.c) | File 2 only | `func_00130AF8` |
| [sfx_cnv_f2.c](sfx_cnv_f2.c) | File 2 only | `SFX_CnvFrmZ32`, `SFX_CnvFrmZ16` |
| [sfx_scan.c](sfx_scan.c) | Both games | `SFX_SetCcirFx`, `SFX_GetCcirFx`, `SFX_SetOutBufSize`, `SFX_GetOutBufSize`, `SFX_GetCnvTable` and 6 more |
| [sfx_scan2.c](sfx_scan2.c) | Both games | `SFX_SetMaxAlpha` |
| [sfxa.c](sfxa.c) | Both games | `SFXA_Init`, `SFXA_Finish`, `SFXA_Create`, `SFXA_MakeAlpLumiTbl`, `SFXA_IsNeedUpdateLumiTbl` and 2 more |
| [sfxa_f2.c](sfxa_f2.c) | File 2 only |  |
| [sfxa_1.c](sfxa_1.c) | Both games | `SFX_CnvFrmARGB8888`, `SFXZ_Finish`, `SFX_CnvFrmYUV422`, `sfxcnv_CallYcc420plnToYuv422`, `sfxcnv_CallYcc420plnToArgb8888` and 2 more |
| [sfxa_2.c](sfxa_2.c) | Both games | `SFXZ_Init` |
| [sfxa_scan.c](sfxa_scan.c) | Both games | `sfxalp_InitLibWork`, `sfxalp_InitHn` |
| [sfxalp_InitLibWork_f1.c](sfxalp_InitLibWork_f1.c) | File 1 only | `sfxalp_InitLibWork` |
| [sfxalp_InitLibWork_f2.c](sfxalp_InitLibWork_f2.c) | File 2 only | `sfxalp_InitLibWork` |
| [sfxcnv.c](sfxcnv.c) | Both games | `SFXCNV_MakeCcirFromY` |
| [sfxcnv_f2.c](sfxcnv_f2.c) | File 2 only | `sfxcnv_MakeYuv422ColAdjTbl` |
| [sfxcnv_convert.c](sfxcnv_convert.c) | Both games | `SFX_CnvFrmYUV420FromDivField` |
| [sfxcnv_scan.c](sfxcnv_scan.c) | Both games | `sfxcnv_MakeAlpLumiTbl`, `sfxcnv_MakeAlp3Tbl` |
| [sfxcnv_scan2.c](sfxcnv_scan2.c) | Both games | `sfxcnv_MakeTable`, `sfxcnv_IsNeedUpdateTbl`, `sfxcnv_MakeZ16Tbl`, `sfxcnv_MakeZ32Tbl`, `sfxcnv_IsCnvUpHalf` |
| [sfxcnv_scan3.c](sfxcnv_scan3.c) | Both games | `sfxcnv_CnvFrmArgb8888mbToArgb8888`, `sfxcnv_CnvFrmArgb8888mbToArgb8888mb`, `sfxcnv_CnvFrmARGB8888`, `sfxcnv_CnvFrmYUV422`, `sfxcnv_CnvFrmRGB888` and 15 more |
| [sfxz.c](sfxz.c) | Both games | `SFXZ_Create`, `SFXZ_Destroy`, `SFXZ_SetTagInf`, `sfxzmv_SetTagGrp`, `SFXZ_GetTagInf` and 16 more |
| [sfxz_f2.c](sfxz_f2.c) | File 2 only |  |
| [sfxz_scan.c](sfxz_scan.c) | Both games | `sfxzmv_InitLibWork`, `sfxcnv_CnvFrmZcmn`, `sfxcnv_CnvFrmYcc420plnToZ`, `sfxcnv_CnvFrmArgb8888mbToZ` |
| [sfxz_scan2.c](sfxz_scan2.c) | Both games | `SFXZ_GetZfrmRange`, `sfxzmv_GetZfrmInf` |
| [sfxz_scan3.c](sfxz_scan3.c) | Both games | `SFX_CnvFrmZ16`, `SFX_CnvFrmZ24`, `SFX_CnvFrmZ32` |
| [sfxz_scan4.c](sfxz_scan4.c) | Both games | `sfxzmv_InitHn` |
| [sfxzmv_InitLibWork_f1.c](sfxzmv_InitLibWork_f1.c) | File 1 only | `sfxzmv_InitLibWork` |
| [sfxzmv_InitLibWork_f2.c](sfxzmv_InitLibWork_f2.c) | File 2 only | `sfxzmv_InitLibWork` |
| [sud.c](sud.c) | Both games | `SUD_Init`, `sud_GetVersionStr`, `SUD_Finish`, `SUD_AnalyTypeDivField`, `SUD_AnalyTypeCcs` and 7 more |
| [sud_f2.c](sud_f2.c) | File 2 only | `SUD_Init` |
| [sud_scan.c](sud_scan.c) | Both games | `SUD_MakePicUsrDat` |
| [vuGetDMAUseState_f2.c](vuGetDMAUseState_f2.c) | File 2 only | `vuGetDMAUseState` |

Made by `tools/signs.py`.
