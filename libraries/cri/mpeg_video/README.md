# Mpeg video

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **mpeg video**

**This folder:** CRI's MPEG video decoder.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [adxt_3.c](adxt_3.c) | Both games | `M2V_SetUsrSj`, `SFLIB_UnlockCs`, `SFMEM_Init` |
| [adxt_4.c](adxt_4.c) | Both games | `M2V_SetPicUsrBuf`, `SFMEM_Finish` |
| [adxt_5.c](adxt_5.c) | Both games | `M2V_GetPicUsr` |
| [adxt_6.c](adxt_6.c) | Both games | `M2V_DecodePicAtr` |
| [adxt_7.c](adxt_7.c) | Both games | `M2V_GetPicAtr` |
| [adxt_8.c](adxt_8.c) | Both games | `M2V_GetBitRate` |
| [adxt_9.c](adxt_9.c) | Both games | `M2V_GetVbvBufSiz` |
| [adxt_10.c](adxt_10.c) | Both games | `M2V_GetLinkFlg` |
| [dvci_1.c](dvci_1.c) | Both games | `MPS_GetVersionStr` |
| [func_00BD9840.c](func_00BD9840.c) | Both games | `MPVM2V_Finish` |
| [func_00BD9840_1.c](func_00BD9840_1.c) | Both games | `MPVM2V_Create`, `MPVM2V_Destroy` |
| [m2verr.c](m2verr.c) | Both games | `M2VERR_Init`, `M2VERR_InitErrInf`, `M2V_SetErrFunc`, `M2V_GetErrInf`, `M2VERR_SetCode` and 1 more |
| [m2verr_f2.c](m2verr_f2.c) | File 2 only | `m2v_SetErrFunc`, `m2v_GetErrInf` |
| [m2verr_1.c](m2verr_1.c) | Both games | `MPVERR_Init`, `MPVERR_InitErrInf` |
| [m2vget.c](m2vget.c) | Both games | `m2v_GetBitRate`, `m2v_GetVbvBufSiz`, `m2v_GetLinkFlg`, `copy_M2V_public_metadata_record_after_handle_validation_candidate` |
| [m2vhdec.c](m2vhdec.c) | Both games | `calcNumberOfFrameCentreOffsets`, `calcDarSar` |
| [m2vhdec_scan.c](m2vhdec_scan.c) | Both games | `resetQuantiserMatrix`, `calcHvSize`, `calcPictureCodingExt`, `m2vhdec_SetPicAtr`, `m2vhdec_ParseSj` and 9 more |
| [m2vhdec_scan3.c](m2vhdec_scan3.c) | Both games | `M2VHDEC_InitHn`, `set_M2V_user_data_stream_completion_callback_and_userdata_at_unchecked_index_candidate`, `set_M2V_user_data_copy_buffer_capacity_and_clear_length_candidate`, `copy_optional_M2V_user_data_buffer_pointer_and_copied_length_candidate` |
| [m2vlib.c](m2vlib.c) | Both games | `M2V_GetVersionStr`, `M2V_Init`, `m2vlib_InitWork`, `M2V_Finish`, `M2V_Create` and 6 more |
| [m2vlib_f2.c](m2vlib_f2.c) | File 2 only | `m2vlib_SearchFreeHn` |
| [m2vlib_2_f2.c](m2vlib_2_f2.c) | File 2 only | `M2V_Destroy`, `M2V_SetCond` |
| [m2vlib_scan.c](m2vlib_scan.c) | Both games | `m2vlib_InitObjTbl`, `m2vlib_SearchFreeHn`, `m2vlib_SetCondAll` |
| [mps.c](mps.c) | Both games | `MPS_Init`, `mpslib_InitErr`, `MPSLIB_InitErrInf`, `MPSLIB_SetErr`, `mpslib_SetErrSub` and 7 more |
| [mps_1.c](mps_1.c) | Both games | `mpslib_InitPket` |
| [mps_get.c](mps_get.c) | Both games | `MPS_GetLastSysHd`, `MPS_GetSysHd`, `MPS_GetPketHd` |
| [mps_scan.c](mps_scan.c) | Both games | `MPS_GetPackHd`, `MPS_Finish`, `mpslib_SearchFreeHn`, `mpslib_InitPack`, `mpslib_InitHn` and 5 more |
| [mps_scan2.c](mps_scan2.c) | Both games | `mpslib_InitLibWork` |
| [mpsdel.c](mpsdel.c) | Both games | `MPSDEL_CheckDelim` |
| [mpsdmx.c](mpsdmx.c) | Both games | `MPS_SetPesSw` |
| [mpv.c](mpv.c) | Both games | `MPV_GetVersionStr`, `mpvlib_ChkFatal`, `mpvlib_ChkCacheMode`, `MPVLIB_ConvIix`, `MPVLIB_ConvOix` and 7 more |
| [mpv_f2.c](mpv_f2.c) | File 2 only | `MPVLIB_CheckHn` |
| [mpv_CallErrFn_f2.c](mpv_CallErrFn_f2.c) | File 2 only | `mpv_CallErrFn` |
| [mpv_frm.c](mpv_frm.c) | Both games | `m2v_DecodeFrm` |
| [mpv_m2v_f2.c](mpv_m2v_f2.c) | File 2 only | `func_0012C5B0` |
| [mpv_m2v_1_f2.c](mpv_m2v_1_f2.c) | File 2 only | `func_00132CD8` |
| [mpv_m2v_2_f2.c](mpv_m2v_2_f2.c) | File 2 only | `func_00164108` |
| [mpv_m2v_3_f2.c](mpv_m2v_3_f2.c) | File 2 only | `func_00166210` |
| [mpv_scan.c](mpv_scan.c) | Both games | `mpvlib_InitObjTbl`, `MPV_Finish`, `MPV_Create`, `mpvlib_SearchFreeHn`, `MPV_Destroy` and 2 more |
| [mpv_scan2.c](mpv_scan2.c) | Both games | `mpvlib_InitHn` |
| [mpv_scan3.c](mpv_scan3.c) | Both games | `MPV_Init`, `mpv_BindHnBuffers`, `MPV_SetCond` |
| [mpv_scan4.c](mpv_scan4.c) | Both games | `mpvlib_InitWork`, `mpv_ResetPicInf` |
| [mpvapi_0_MPVFRM_Init.c](mpvapi_0_MPVFRM_Init.c) | Both games | `MPVFRM_Init` |
| [mpvapi_0_MPV_DecPicSj.c](mpvapi_0_MPV_DecPicSj.c) | Both games | `MPV_DecPicSj` |
| [mpvapi_0_MPV_DecodeFrm.c](mpvapi_0_MPV_DecodeFrm.c) | Both games | `MPV_DecodeFrm` |
| [mpvapi_0_MPV_EntryErrFunc.c](mpvapi_0_MPV_EntryErrFunc.c) | Both games | `MPV_SetErrFunc`, `MPV_copy_handle_error_record_20_bytes_candidate` |
| [mpvapi_0_MPV_GetBitRate.c](mpvapi_0_MPV_GetBitRate.c) | Both games | `MPV_GetBitRate`, `MPV_copy_public_video_metadata_84_bytes_candidate` |
| [mpvapi_0_MPV_GetLinkFlg.c](mpvapi_0_MPV_GetLinkFlg.c) | Both games | `MPV_GetLinkFlg` |
| [mpvapi_0_MPV_GetVbvBufSiz.c](mpvapi_0_MPV_GetVbvBufSiz.c) | Both games | `MPV_GetVbvBufSiz` |
| [mpvapi_0_MPV_SkipFrm.c](mpvapi_0_MPV_SkipFrm.c) | Both games | `MPV_SkipFrm` |
| [mpvapi_0_MPV_SkipFrmSj.c](mpvapi_0_MPV_SkipFrmSj.c) | Both games | `m2v_SkipFrm` |
| [mpvapi_0_mpv_CallErrFn_f1.c](mpvapi_0_mpv_CallErrFn_f1.c) | File 1 only |  |
| [mpvapi_0_mpv_InitLibErr_f1.c](mpvapi_0_mpv_InitLibErr_f1.c) | File 1 only | `mpv_InitLibErr` |
| [mpvapi_0_mpv_ReportError.c](mpvapi_0_mpv_ReportError.c) | Both games | `MPVERR_SetCode` |
| [mpvhdr.c](mpvhdr.c) | Both games | `mpvhdec_GetCurDelim`, `MPV_DecodePicAtr`, `MPVHDEC_GoNextDelim`, `MPV_GoNextDelimSj`, `MPV_MoveChunk` |
| [mpvhdr_scan.c](mpvhdr_scan.c) | Both games | `MPV_SetUsrSj`, `MPV_GetPicUsr`, `MPV_DecodePicAtrSj`, `mpvhdec_GetCodec`, `mpvhdec_AnalyUd` and 8 more |
| [mpvhdr_scan2.c](mpvhdr_scan2.c) | Both games | `MPV_SetPicUsrBuf` |
| [mpvhdr_scan3.c](mpvhdr_scan3.c) | Both games | `mpv_GetLowerInf` |
| [mpvhook.c](mpvhook.c) | Both games | `mpvhook_IsInstalled`, `mpvhook_GetVersionStr`, `mpvhook_Init`, `mpvhook_Finish`, `mpvhook_Create` and 7 more |
| [mpvinst.c](mpvinst.c) | Both games | `mpv_InstallHooks` |
| [startcode.c](startcode.c) | Both games | `MPV_CheckDelim`, `MPV_BsearchDelim`, `MPV_SearchDelim`, `MPV_CopyStm`, `MPV_IsEmptyBpic` |

Made by `tools/signs.py`.
