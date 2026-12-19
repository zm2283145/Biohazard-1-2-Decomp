/* FILE 1 ONLY | engine > starting up > engine_const_tables_f1.c */
/* FILE 1 | engine > starting up > engine_const_tables_f1.c */
/* main ELF: initialized engine parameter, format, and lookup constants. */
#include "common.h"
#include "cri/sfd.h"
#include "pad.h"
#include "sprite2d.h"

char adxps2_rt_ver5[32] = " Build:Jul 28 2003 17:49:59\n";

SfdAdxCfg mwsfd_adxtpara = { 24012, 288, 0, 2, 48000, 33216, 0 };

PadMap gAnalogPadMap[16] = {
    { 0x1000, 1 },
    { 0x4000, 1 },
    { 0x8000, 1 },
    { 0x2000, 1 },
    { 0x40, 2 },
    { 0x20, 2 },
    { 0x2, 3 },
    { 0x1, 3 },
    { 0x80, 2 },
    { 0x10, 2 },
    { 0x8, 3 },
    { 0x4, 3 },
    { 0x200, 0 },
    { 0x400, 0 },
    { 0x100, 0 },
    { 0x800, 0 },
};

PadMap gDigitalPadMap[16] = {
    { 0x400, 0 },
    { 0x1000, 0 },
    { 0x2000, 0 },
    { 0x800, 0 },
    { 0x10, 0 },
    { 0x8, 0 },
    { 0x8000, 0 },
    { 0x4000, 0 },
    { 0x20, 0 },
    { 0x4, 0 },
    { 0x2, 0 },
    { 0x1, 0 },
    { 0x0, 0 },
    { 0x0, 0 },
    { 0x100, 0 },
    { 0x200, 0 },
};

Sprite2D D_00216880 = { 368, 320, 256, 128, 0xFFFFFFFFU, 0, 0, 255, 127 };

Sprite2D D_002168A0 = { 368, 320, 256, 128, 0xFFFFFFFFU, 0, 0, 255, 127 };

Sprite2D D_00217340[2] = {
    { 64, 0, 512, 448, 0xFFFFFFFFU, 0, 0, 512, 448 },
    { 0, 0, 640, 448, 0xFFFFFFFFU, 0, 0, 512, 448 },
};

char D_00219100[40] = "sceCdCbfunc= %d sceCdCbfunc_num= %d\n";

char D_00219160[16] = "search name %s\n";

char D_00219170[16] = "search size %d\n";

char D_00219180[24] = "search loc lbn %d\n";

char D_002191C0[24] = "Libcdvd bind err N CMD\n";

char D_00219220[24] = "Libcdvd bind err S cmd\n";

char D_00219280[32] = "Libcdvd bind err CdDiskReady\n";

char D_002192A0[24] = "DiskReady ended\n";

char D_002192D0[24] = "call cdread cmd\n";

char D_0021A280[48] = "sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n";

char D_0021A2B0[48] = "sceGsSyncPath: DMA Ch.1 does not terminate\r\n";

char D_0021A390[48] = "sceGsSyncPath: DMA Ch.2 does not terminate\r\n";

char D_0021A3C0[48] = "sceGsSyncPath: VIF1 does not terminate\r\n";

char D_0021A3F0[40] = "sceGsSyncPath: VU1 does not terminate\r\n";

char D_0021A440[48] = "sceGsSetDefLoadImage: too big size\r\n";

char D_0021A560[56] = "sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n";

char D_0021A5C0[16] = "DelayThread";

char D_0021A5D0[40] = "TTY: packet size larger than expect\n";

char D_0021A610[24] = "TTY: send err %d\n";

char D_0021A820[16] = "rom0:UDNL ";

char D_0021A830[32] = "too long parameter '%s'\n";

char D_0021A850[56] = "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n";

char D_0021A8A0[24] = "# TLB over flow (2)";

char D_0021A8D0[56] = {
    0, 0, 0, 0, 0, 0, 0, 0, 88, -13, -8, -62, 31, 110, -91, 1, 0, 0, 0, 0, 0, 0, 0, 0, 24, 45, 68, 84, -5,
    33, -23, 63, 24, 45, 68, 84, -5, 33, -7, 63, 24, 45, 68, 84, -5, 33, 9, 64, 6, 92, 20, 51, 38, -90, -95,
    60,
};

char D_0021AFB0[48] = "\nSKG/PS2EE Ver.0.64 Build:Jul 28 2003 17:49:54\n";

char D_0021B8B0[56] = "\nADXF/PS2EE Ver.7.10 Build:Jul 28 2003 17:49:52\n";

char D_0021CA20[56] = "\nADXENC/PS2EE Ver.1.08 Build:Jul 28 2003 17:49:56\n";

char ntmp0_4d_ntmp2_4d_sum_4d[32] = "ntmp0=%4d, ntmp2=%4d, sum=%4d\n";

char niop0_4d_niop2_4d_sum_4d[32] = "niop0=%4d, niop2=%4d, sum=%4d\n";

char stat_4d_ttl_4d[24] = "stat=%4d, ttl=%4d\n";

char E02080805_ADXT_Destroy_parameter_error[40] = "E02080805 ADXT_Destroy: parameter error";

char E02080813_ADXT_Stop_parameter_error[40] = "E02080813 ADXT_Stop: parameter error";

char E02080815_ADXT_GetTime_parameter_error[40] = "E02080815 ADXT_GetTime: parameter error";

char E02080836_ADXT_IsIbufSafety_parameter_error[48] = "E02080836 ADXT_IsIbufSafety: parameter error";

char E02080802_ADXT_IsCompleted_parameter_error[48] = "E02080802 ADXT_IsCompleted: parameter error";

char E02080843_ADXT_GetErrCode_parameter_error[48] = "E02080843 ADXT_GetErrCode: parameter error";

char E02080844_ADXT_ClearErrCode_parameter_error[48] = "E02080844 ADXT_ClearErrCode: parameter error";

char E02080829_ADXT_GetLpCnt_parameter_error[48] = "E02080829 ADXT_GetLpCnt: parameter error";

char E02080828_ADXT_SetLpFlg_parameter_error[48] = "E02080828 ADXT_SetLpFlg: parameter error";

char E02080833_ADXT_GetInputSj_parameter_error[48] = "E02080833 ADXT_GetInputSj: parameter error";

char E02080830_ADXT_SetWaitPlayStart_parameter_error[56] = "E02080830 ADXT_SetWaitPlayStart: parameter"
    " error";

char E02080846_ADXT_Pause_parameter_error[40] = "E02080846 ADXT_Pause: parameter error";

char E02080807_ADXT_StartFname_parameter_error[48] = "E02080807 ADXT_StartFname: parameter error";

char E02080809_ADXT_StartMem2_parameter_error[48] = "E02080809 ADXT_StartMem2: parameter error";

char E8101207_can_t_create_sj_ADXT_StartMem[48] = "E8101207: can't create sj (ADXT_StartMem)\n";

char E02080810_ADXT_StartMemIdx_parameter_error[48] = "E02080810 ADXT_StartMemIdx: parameter error";

char E8101207_can_t_create_sj_ADXT_StartMemIdx[48] = "E8101207: can't create sj (ADXT_StartMemIdx)";

char D_0021D340[48] = "E8101201 adxt_trap_entry: not enough data";

char cvFsSetDefDev_1_illegal_device_name[40] = "cvFsSetDefDev #1:illegal device name";

char cvFsOpen_1_illegal_file_name[32] = "cvFsOpen #1:illegal file name";

char cvFsOpen_3_failed_handle_alloced[72] = {
    99, 118, 70, 115, 79, 112, 101, 110, 32, 35, 51, 58, 102, 97, 105, 108, 101, 100, 32, 104, 97, 110, 100,
    108, 101, 32, 97, 108, 108, 111, 99, 101, 100, 0, 0, 0, 0, 0, 0, 0, 99, 118, 70, 115, 79, 112, 101, 110,
    32, 35, 50, 58, 105, 108, 108, 101, 103, 97, 108, 32, 100, 101, 118, 105, 99, 101, 32, 110, 97, 109,
    101, 0,
};

char cvFsOpen_6_open_failed[24] = "cvFsOpen #6:open failed";

char cvFsTell_1_handle_error[32] = "cvFsTell #1:handle error";

char cvFsTell_2_vtbl_error[24] = "cvFsTell #2:vtbl error";

char cvFsReqRd_1_handle_error[32] = "cvFsReqRd #1:handle error";

char cvFsReqRd_2_vtbl_error[24] = "cvFsReqRd #2:vtbl error";

char cvFsStopTr_1_handle_error[32] = "cvFsStopTr #1:handle error";

char cvFsStopTr_2_vtbl_error[32] = "cvFsStopTr #2:vtbl error";

char cvFsGetStat_1_handle_error[32] = "cvFsGetStat #1:handle error";

char cvFsGetStat_2_vtbl_error[32] = "cvFsGetStat #2:vtbl error";

char cvFsGetFileSize_1_illegal_file_name[80] = {
    99, 118, 70, 115, 71, 101, 116, 70, 105, 108, 101, 83, 105, 122, 101, 32, 35, 49, 58, 105, 108, 108,
    101, 103, 97, 108, 32, 102, 105, 108, 101, 32, 110, 97, 109, 101, 0, 0, 0, 0, 99, 118, 70, 115, 71, 101,
    116, 70, 105, 108, 101, 83, 105, 122, 101, 32, 35, 50, 58, 105, 108, 108, 101, 103, 97, 108, 32, 100,
    101, 118, 105, 99, 101, 32, 110, 97, 109, 101, 0, 0,
};

char cvFsGetFileSize_3_device_not_found[40] = "cvFsGetFileSize #3:device not found";

char cvFsGetFileSizeEx_3_device_not_found[40] = "cvFsGetFileSizeEx #3:device not found";

char cvFsGetFreeSize_6_vtbl_error[32] = "cvFsGetFreeSize #6:vtbl error";

char cvFsGetSctLen_1_handle_error[32] = "cvFsGetSctLen #1:handle error";

char cvFsGetSctLen_2_vtbl_error[32] = "cvFsGetSctLen #2:vtbl error";

char cvFsSetSctLen_3_handle_error[32] = "cvFsSetSctLen #3:handle error";

char cvFsSetSctLen_4_vtbl_error[32] = "cvFsSetSctLen #4:vtbl error";

char cvFsGetNumTr_1_handle_error[32] = "cvFsGetNumTr #1:handle error";

char cvFsGetNumTr_2_vtbl_error[32] = "cvFsGetNumTr #2:vtbl error";

char cvFsChangeDir_1_illegal_directory_name[80] = {
    99, 118, 70, 115, 67, 104, 97, 110, 103, 101, 68, 105, 114, 32, 35, 49, 58, 105, 108, 108, 101, 103, 97,
    108, 32, 100, 105, 114, 101, 99, 116, 111, 114, 121, 32, 110, 97, 109, 101, 0, 99, 118, 70, 115, 67,
    104, 97, 110, 103, 101, 68, 105, 114, 32, 35, 50, 58, 105, 108, 108, 101, 103, 97, 108, 32, 100, 101,
    118, 105, 99, 101, 32, 110, 97, 109, 101, 0, 0, 0, 0,
};

char cvFsChangeDir_3_device_not_found[40] = "cvFsChangeDir #3:device not found";

char cvFsIsExistFile_2_illegal_device_name[40] = "cvFsIsExistFile #2:illegal device name";

char cvFsIsExistFile_4_vtbl_error[32] = "cvFsIsExistFile #4:vtbl error";

char cvFsGetMaxByteRate_1_handle_error[40] = "cvFsGetMaxByteRate #1:handle error";

char cvFsMakeDir_1_illegal_directory_name[80] = {
    99, 118, 70, 115, 77, 97, 107, 101, 68, 105, 114, 32, 35, 49, 58, 105, 108, 108, 101, 103, 97, 108, 32,
    100, 105, 114, 101, 99, 116, 111, 114, 121, 32, 110, 97, 109, 101, 0, 0, 0, 99, 118, 70, 115, 77, 97,
    107, 101, 68, 105, 114, 32, 35, 50, 58, 105, 108, 108, 101, 103, 97, 108, 32, 100, 101, 118, 105, 99,
    101, 32, 110, 97, 109, 101, 0, 0, 0, 0, 0, 0,
};

char cvFsMakeDir_3_device_not_found[32] = "cvFsMakeDir #3:device not found";

char cvFsMakeDir_4_vtbl_error[32] = "cvFsMakeDir #4:vtbl error";

char cvFsRemoveDir_1_illegal_directory_name[80] = {
    99, 118, 70, 115, 82, 101, 109, 111, 118, 101, 68, 105, 114, 32, 35, 49, 58, 105, 108, 108, 101, 103,
    97, 108, 32, 100, 105, 114, 101, 99, 116, 111, 114, 121, 32, 110, 97, 109, 101, 0, 99, 118, 70, 115, 82,
    101, 109, 111, 118, 101, 68, 105, 114, 32, 35, 50, 58, 105, 108, 108, 101, 103, 97, 108, 32, 100, 101,
    118, 105, 99, 101, 32, 110, 97, 109, 101, 0, 0, 0, 0,
};

char cvFsRemoveDir_3_device_not_found[40] = "cvFsRemoveDir #3:device not found";

char cvFsDeleteFile_4_vtbl_error[32] = "cvFsDeleteFile #4:vtbl error";

char cvFsGetDevName_1_vtbl_error[32] = "cvFsGetDevName #1:vtbl error";

char cvFsOptFn1_1_handle_error[32] = "cvFsOptFn1 #1:handle error";

char cvFsOptFn1_2_vtbl_error[32] = "cvFsOptFn1 #2:vtbl error";

char cvFsOptFn2_1_handle_error[32] = "cvFsOptFn2 #1:handle error";

char cvFsOptFn2_2_vtbl_error[32] = "cvFsOptFn2 #2:vtbl error";

u8 D_0021DFE0[40] = {
    0x63, 0x76, 0x46, 0x73, 0x53, 0x65, 0x74, 0x44, 0x65, 0x66, 0x56, 0x6F, 0x6C, 0x20, 0x23, 0x31, 0x3A,
    0x69, 0x6C, 0x6C, 0x65, 0x67, 0x61, 0x6C, 0x20, 0x64, 0x65, 0x76, 0x69, 0x63, 0x65, 0x20, 0x6E, 0x61,
    0x6D, 0x65, 0, 0, 0, 0,
};

u8 D_0021E030[40] = {
    0x63, 0x76, 0x46, 0x73, 0x53, 0x65, 0x74, 0x44, 0x65, 0x66, 0x56, 0x6F, 0x6C, 0x20, 0x23, 0x33, 0x3A,
    0x64, 0x65, 0x76, 0x69, 0x63, 0x65, 0x20, 0x6E, 0x6F, 0x74, 0x20, 0x66, 0x6F, 0x75, 0x6E, 0x64, 0, 0, 0,
    0, 0, 0, 0,
};

char cvFsGetNumTr64_1_handle_error[32] = "cvFsGetNumTr64 #1:handle error";

char cvFsGetFsys64Info_1_handle_error[48] = "cvFsGetFsys64Info #1:handle error";

char D_0021E0B0[56] = "\nSRD/PS2EE Ver.2.18a Build:Jul 28 2003 17:50:12\n";

char D_0021E440[48] = "\nDTR Ver.1.03 Build:Jul 28 2003 17:50:08\n";

char D_0021E5A0[48] = "\nDTX Ver.1.04 Build:Jul 28 2003 17:50:08\n";

char Hello_from_EE_d[24] = "Hello from EE (%d)";

char D_0021E6A0[64] = "\nDVCI/PS2EE Ver.2.64 Build:Jul 28 2003 17:50:09\n";

char D_0021EA70[64] = "\nHTCI/PS2EE Ver.2.68 Build:Jul 28 2003 17:50:10\n";

char D_0021EB50[56] = "HTCI: sceOpen failed. IOP Module version is invalid.\n";

char D_0021EBB0[56] = "HTCI: sceOpen failed. file desc is insufficient.\n";

char D_0021EC70[40] = "E0092709:rw is illigal.(htCiOpen)";

char D_0021ECF0[40] = "E0092711:sceOpen fail.(htCiOpen)";

char D_0021ED90[24] = "E0082401:handl is null.";

char D_0021EE00[32] = "HTCI: \"%s\" Opened.(sceOpen)\n";

char D_0021EE20[24] = "HTCI: Total %d files.\n";

char D_0021EE90[32] = "HTCI: \"%s\" Closed.(sceClose)\n";

char D_0021EEB0[24] = "HTCI: Total %d files\n";

char D_0021EF50[48] = "E0111501:can't read filelist.(htCiLoadDirInfo)";

char D_0021F130[48] = "\nPS2RNA Ver 1.21 Build:Jul 28 2003 17:50:11\n";

char D_0021F430[40] = "E1072601: not enough PSJ handle\n";

char D_0021F480[40] = "E1072602: can't create DTR handle\n";

char D_0021F4F0[40] = "PS2RNA_SetPcmType: not implemented\n";

char D_0021F660[40] = "PS2RNA_SetStmHdInfo: not implemented\n";

char D_0021FBD0[48] = "load_chroma_non_intra_quantizer_matrix == 1";

char D_0021FC00[32] = "odd number of field pictures";

char D_0021FC20[32] = "unknown picture sutructure";

char D_0021FC40[48] = "Too small buffer size for %dx%d picture\n";

char D_0021FC70[32] = "CSC handler error\n";

char D_0021FC90[40] = "The size of work area is too small";

char MPSLIB_version_str[56] = "\nCRI MPS/PS2EE Ver.1.860 Build:Jul 29 2003 15:13:43\n";

char cri_mpv_version[80] = {
    10, 67, 82, 73, 32, 77, 80, 86, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    52, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

char E206011_MwsfdCrePrm_illigal_buffmt[96] = {
    69, 50, 48, 54, 48, 49, 49, 58, 32, 77, 119, 115, 102, 100, 67, 114, 101, 80, 114, 109, 58, 32, 105,
    108, 108, 105, 103, 97, 108, 32, 98, 117, 102, 102, 109, 116, 46, 0, 0, 0, 69, 51, 48, 49, 48, 57, 49,
    58, 32, 73, 110, 116, 101, 114, 110, 97, 108, 32, 69, 114, 114, 111, 114, 58, 32, 115, 102, 100, 95,
    104, 110, 99, 116, 114, 108, 95, 119, 111, 114, 107, 32, 105, 115, 32, 115, 104, 111, 114, 116, 46, 0,
    0, 0, 0, 0, 0,
};

char E1122613_mwPlyCalcWorkCprmSfd_cprm_is_NULL[48] = "E1122613 mwPlyCalcWorkCprmSfd: cprm is NULL.";

char E20010703B_MWSFCRE_SetSupplySj[40] = "E20010703B MWSFCRE_SetSupplySj: ";

char E20010703E_MWSFCRE_DestroySfd[32] = "E20010703E MWSFCRE_DestroySfd: ";

char E0203261_MWSFCRE_ResetSfdHn_SFD_Stop_failed[56] = "E0203261: MWSFCRE_ResetSfdHn: SFD_Stop() failed.";

char E3012100_M1V_Decode_is_not_support_yet[48] = "E3012100: M1V Decode is not support yet.";

char E3012101_Buffer_format_is_invalid[40] = "E3012101: Buffer format is invalid.";

char E2053004_not_enough_work_ainfsj_buf[40] = "E2053004: not enough work: ainfsj_buf";

char E204161_mwPlyGetHdrInf_NULL_pointer[40] = "E204161: mwPlyGetHdrInf(): NULL pointer";

char E1122629_mwPlySetFrmSync_inv_hn[48] = "E1122629: mwPlySetFrmSync: handle is invalid.";

char mwl_convPtypeFromSFD_Invalid_Ptype[40] = "mwl_convPtypeFromSFD : Invalid Ptype";

char mwl_convPtypeToSFD_Invalid_Ptype[40] = "mwl_convPtypeToSFD : Invalid Ptype";

char E202231_mwPlyGetNumSkipDisp_inv_hn[56] = "E202231: mwPlyGetNumSkipDisp: handle is invalid.";

char E011081_mwPlySfdInit_Not_compatible_SFD_Version[56] = "E011081 mwPlySfdInit: Not compatible SFD V"
    "ersion.";

char D_00221550[40] = "E301272 : picture_structure is invalid.";

char D_002215C0[56] = "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid.";

char D_00221630[56] = "E201197: mwPlyFxCnvFrmYUV422: handle is invalid.";

char D_002216D0[56] = "E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed.";

char D_00221740[56] = "E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed.";

char D_002217B0[48] = "E301285: mwPlyFxCnvFrmRGB888: getfrm is failed.";

char E2011911_mwPlyFxCnvFrmZ16_inv_hn[48] = "E2011911: mwPlyFxCnvFrmZ16: handle is invalid.";

char E2011912_mwPlyFxCnvFrmZ16_no_frm[48] = "E2011912: mwPlyFxCnvFrmZ16: getfrm is failed.";

char E2011913_mwPlyFxCnvFrmZ32_inv_hn[48] = "E2011913: mwPlyFxCnvFrmZ32: handle is invalid.";

char E2011914_mwPlyFxCnvFrmZ32_no_frm[48] = "E2011914: mwPlyFxCnvFrmZ32: getfrm is failed.";

char D_00221C80[56] = "E306166: MWSFD_CnvFrmClipARGB8888: getfrm is failed.";

char D_00221CF0[56] = "E306168: MWSFD_CnvFrmClipYUV422: getfrm is failed.";

char cri_sfd_version[80] = {
    10, 67, 82, 73, 32, 83, 70, 68, 47, 80, 83, 50, 69, 69, 32, 86, 101, 114, 46, 49, 46, 56, 54, 50, 32,
    66, 117, 105, 108, 100, 58, 74, 117, 108, 32, 50, 57, 32, 50, 48, 48, 51, 32, 49, 53, 58, 49, 51, 58,
    51, 53, 10, 0, 65, 112, 112, 101, 110, 100, 58, 32, 71, 67, 67, 50, 48, 57, 54, 32, 83, 67, 69, 50, 56,
    48, 48, 10, 0, 0, 0,
};

int sfmpv_conv_29_97[8] = {
    107891, 17981, 1800, 1798, 28, 30, 10, 2,
};

int sfmpv_conv_59_94[8] = {
    215783, 35963, 3600, 3596, 56, 60, 10, 4,
};

int sfmpv_ptype_tbl[6] = {
    0, 1, 2, 3, 4, 0,
};

int SFTIM_prate[10] = {
    1, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0,
};

char SFH_sbver_str[56] = "\nCRI SFH/PS2EE Ver.1.15 Build:Jul 29 2003 15:13:47\n";

char sfx_ver_str[56] = "\nCRI SFX/PS2EE Ver.1.30 Build:Jul 29 2003 15:13:54\n";

char D_00223220[56] = "libpad2: buffer addr is not 64 byte align. %08x\n";

char D_00223280[32] = "libmc2: TerminateTread faild\n";

char D_00223450[32] = "Sony PS2 Memory Card Format";

char D_00223470[16] = " 1.2.0.0";

char D_00223480[32] = "libmc2: Fatal Error [%08x]\n";

char lit_401_0035BEB0[64] = "Not supported width...%d @flPS2GetTextureInfoFromContext";

char lit_402_0035BEF0[64] = "Not supported height...%d @flPS2GetTextureInfoFromContext";

char D_00223AC0[16] = "acrout.txt";

char D_00223AD0[32] = "Debug Message Output for PS2\r\n";

char D_00224280[24] = "PROG\\SUBMAIN.BIN";

char D_002242D0[32] = "PROG\\NETDNAS.BIN";

char D_002242F0[32] = "PROG\\NETHTTP.BIN";

char D_00224310[16] = "PROG\\EDITOR.BIN";

char D_00224320[16] = "PROG\\NETAQ.BIN";

char D_00224330[16] = "PROG\\SINGLE.BIN";

char D_00231B40[16] = "outbreak";

char D_00231B50[24] = "below freezing point";

char D_00231B90[32] = "decisions, decisions";

char D_00231BB0[32] = "outbreak             ";

char D_00231BD0[32] = "below freezing point ";

char D_00231BF0[32] = "the hive             ";

char D_00231C10[32] = "hellfire             ";

char D_00231C30[24] = "decisions, decisions ";

char D_00231CD0[32] = "DATA\\ROM\\FONT\\SCE20I22.GF";

char D_00231CF0[32] = "DATA\\ROM\\FONT\\SCE20I22.BN";

char D_00231D10[32] = "DATA\\ROM\\FONT\\SCE20I22.NEC";

char D_00231D30[32] = "DATA\\ROM\\FONT\\SCE20I22.NE1";

char D_00231D50[32] = "DATA\\ROM\\FONT\\S20RM04.BIN";

char D_00231D70[32] = "DATA\\ROM\\FONT\\S20RM16.BIN";

char D_00231D90[32] = "DATA\\ROM\\FONT\\S20LE04.BIN";

char D_00231DB0[32] = "DATA\\ROM\\FONT\\D20GO04.BIN";

char D_00231DD0[264] = "\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201@\201I"
    "\201h\201\224\201\220\201\223\201\225\201f\201i\201j\201\226\201{\201C\201|\201D\201^\202O\202P"
    "\202Q\202R\202S\202T\202U\202V\202W\202X\201F\201G\201\203\201\201\201\204\201H\201\227\202`\202a"
    "\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t"
    "\202u\202v\202w\202x\202y\201m\201\217\201n\201O\201Q\201e\202\201\202\202\202\203\202\204\202"
    "\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202"
    "\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201o\201b\201p\201`"
    "\201E";

char D_00232080[16] = "netbio00.dat";

char D_00232090[16] = "hddrc.bin";

char D_002320A0[16] = "gcres.bin";

char D_002320B0[16] = "/res/info.sys";

char D_002320C0[32] = "/res/jkt_001.png";

char D_002320E0[16] = "/res/jkt_cp.png";

char D_00232240[32] = "\203o\203C\203I\203n\203U\201[\203h\201@\203A\203E\203g\203u\203\214\203C\203N";

char D_00232260[16] = "\203\201\203C\203\223\203f\201[\203^";

char D_00232270[24] = "BISLPM-65428NETBIO";

char D_002322E0[16] = "BISLPM-65286NET";

char D_002322F0[16] = "icon_20.ico";

char D_00232300[16] = "icon_21.ico";

char D_00232310[16] = "icon_22.ico";

char D_00232320[32] = "\202r\202n\202e\202s\202c\202h\202o \202c\202`\202s\202`";

char D_00232340[24] = "BISLPM-99999BIODIP";

char D_00232740[32] = "\215\241\202\315\216g\202\244\225K\227v\202\252\202\310\202\242";

char D_00232760[48] = "\202\340\202\244\202\261\202\352\210\310\217\343\202\261\202\314\225\224\211"
    "\256\202\311\202\315\222u\202\257\202\310\n\202\242";

char D_00232A70[16] = " \203\212\203\215\201[\203h";

char D_00232A80[16] = "\221g\202\335\215\207\202\355\202\271";

char D_00232A90[16] = "  \222\262\202\327\202\351";

char D_00232AA0[16] = " \215\267\202\265\217o\202\265";

char D_00232B00[16] = " \216g\227p\216w\216\246";

char D_00232B70[16] = "\203V\203\223\203f\203B";

char D_00232C60[64] = "\202\240\202\351\225\275\211\270\202\310\226\351\201A\202\273\202\352\202\315"
    "\203o\201[\202\314\224\340\202\360\212J\202\257\202\304\202\342\202\301\202\304\202\253\202\275"
    "\201B\n";

char D_00232CA0[32] = "\213\260\225|\202\306\202\242\202\244\226\274\202\314\201A\217\265\202\251\202"
    "\352\202\264\202\351\213q\201B\n";

char D_00232CC0[64] = "\211\344\201X\202\311\202\305\202\253\202\351\202\314\202\315\201A\202\275\202"
    "\276\223\246\202\260\230f\202\244\202\261\202\306\202\276\202\257\202\276\202\301\202\275\201c"
    "\201B\n";

char D_00232D00[64] = "\213\266\221\233\202\251\202\347\223\246\202\352\201A\211\344\201X\202\315\202"
    "\306\202\240\202\351\222n\211\272\216{\220\335\202\326\202\306\227U\202\355\202\352\202\351\201B"
    "\n";

char D_00232D40[48] = "\202\273\202\261\202\315\227\342\213C\202\306\220\303\216\342\201A\202\273\202"
    "\265\202\304\216\200\202\314\225a\202\252\226\240\211\204\202\265\202\304\202\242\202\275\201B\n";

char D_00232D70[48] = "\213\251\212\253\202\314\211\312\202\304\201A\202\275\202\307\202\350\222\205"
    "\202\255\220^\216\300\202\306\202\315\204\237\204\237\201H\n";

char D_00232DA0[64] = "\226{\224\\\202\314\202\334\202\334\202\244\202\262\202\337\202\255\226\263\220"
    "\224\202\314\227\245\223\256\201\\\201\\\210\303\210\305\202\315\212\371\202\311\224\336\202\347"
    "\202\311\n";

char D_00232DE0[64] = "\216x\224z\202\263\202\352\202\304\202\242\202\275\201B\226\202\214A\202\306"
    "\211\273\202\265\202\275\225a\211@\202\305\201A\234\337\202\350\202\302\202\255\210\253\226\262\n";

char D_00232E20[48] = "\202\360\222\307\202\242\225\245\202\244\201B\202\261\202\314\213\266\221\324"
    "\202\315\201A\202\242\202\302\202\334\202\305\221\261\202\255\202\314\202\251\201c\201B\n";

char D_00232E50[64] = "\215\225\211\214\202\311\225\357\202\334\202\352\202\275\203z\203e\203\213\201B"
    "\211\212\202\315\220l\202\314\226\263\227\315\202\263\202\360\202\240\202\264\217\316\202\242\201"
    "A\n";

char D_00232E90[64] = "\210\331\214`\202\314\217b\202\306\202\310\202\301\202\304\227x\202\350\213\266"
    "\202\244\201B\202\255\202\256\202\350\224\262\202\257\202\313\202\316\201A\216\200\202\240\202"
    "\351\n";

char D_00232ED0[48] = "\202\314\202\335\201\\\201\\\212\350\202\355\202\255\202\316\210\352\210\254"
    "\202\350\202\314\227E\213C\202\306\215K\211^\202\360\201B\n";

char D_00232F00[48] = "\212X\202\311\224\227\202\351\225\366\211\363\202\314\221\253\211\271\201B\227"
    "\247\202\277\202\323\202\263\202\252\202\351\216\275\215\225\202\314\220\342\226]\201B\n";

char D_00232F30[48] = "\211^\226\275\202\314\212\362\230H\202\305\201A\226\300\202\242\227\257\202\334"
    "\202\301\202\304\202\242\202\351\227P\227\\\202\315\202\310\202\242\201B\n";

char D_00232F60[48] = "\226\351\226\276\202\257\202\306\202\306\202\340\202\311\226K\202\352\202\351"
    "\202\314\202\315\201A\212\363\226]\202\251\201A\217I\340\201\202\251\201B\n";

char D_00233380[32] = "\203\201\203C\203\223\203f\201[\203^\202\252\224j\221\271\202\265\202\304\202"
    "\242\202\334\202\267\201B";

char D_002333E0[32] = "\203t\203H\201[\203}\203b\203g\202\265\202\334\202\267\202\251\201H";

char D_00233400[32] = "\203t\203H\201[\203}\203b\203g\222\206\202\305\202\267\201B";

char D_00233420[48] = "\220\263\202\265\202\255\203t\203H\201[\203}\203b\203g\202\305\202\253\202\334"
    "\202\271\202\361\202\305\202\265\202\275\201B%r";

char D_00233490[48] = "\202\267\202\305\202\311\203\201\203C\203\223\203f\201[\203^\202\252\221\266"
    "\215\335\202\265\202\334\202\267\201B";

char D_002334C0[32] = "\217\343\217\221\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202"
    "\242\202\305\202\267\202\251\201H";

char D_002334E0[48] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\304\202"
    "\242\202\334\202\267\201B";

char D_00233530[48] = "\220\263\202\265\202\255\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361"
    "\202\305\202\265\202\275\201B%r";

char D_00233560[32] = "\217\\\225\252\202\310\213\363\202\253\227e\227\312\202\252\202\240\202\350\202"
    "\334\202\271\202\361\201B";

char D_00233580[48] = "\202\261\202\314\203Q\201[\203\200\202\314\203\201\203C\203\223\203f\201[\203^"
    "\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315";

char D_002335B0[48] = "%a\202j\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B%r";

char D_002335E0[32] = "\222\206\222f\203f\201[\203^\202\252\221\266\215\335\202\265\202\334\202\267\201B";

char D_00233600[48] = "\222\206\222f\203f\201[\203^\202\251\202\347\203Q\201[\203\200\202\360\215\304"
    "\212J\202\265\202\334\202\267\202\251\201H";

char D_00233630[48] = "\215\304\212J\202\267\202\351\202\306\222\206\222f\203f\201[\203^\202\315\217"
    "\301\213\216\202\263\202\352\202\334\202\267\201B";

char D_00233660[32] = "\202l\202d\202l\202n\202q\202x \202b\202`\202q\202c\215\267\215\236\214\373%s"
    "\202\314";

char D_00233680[48] = "\203\201\203\202\203\212\201[\203J\201[\203h(PS2)\202\326\203e\203X\203g\217"
    "\221\202\253\215\236\202\335\222\206\202\305\202\267\201c";

char D_002336E0[48] = "MEMORY CARD\215\267\215\236\214\373%s\202\311\215\267\202\263\202\352\202\304"
    "\202\242\202\334\202\271\202\361\201B";

char D_00233710[48] = "%a\202j\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B";

char D_00233740[32] = "\202\261\202\314\202\334\202\334\203Q\201[\203\200\202\360\216n\202\337\202\334"
    "\202\267\202\251\201H";

char D_002337A0[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\265\202\334\202"
    "\267\202\251\201H";

char D_002337C0[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334"
    "\202\267\202\251\201H";

char D_002337E0[48] = "\203\201\203C\203\223\203f\201[\203^\202\360\203I\201[\203g\203Z\201[\203u\202"
    "\265\202\304\202\242\202\334\202\267\201B";

char D_00233830[48] = "\203\201\203C\203\223\203f\201[\203^\202\360\203I\201[\203g\203\215\201[\203h"
    "\202\265\202\304\202\242\202\334\202\267\201B";

char D_00233860[32] = "\222\206\222f\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\265"
    "\202\275\201B";

char D_00233880[32] = "\203Q\201[\203\200\202\360\215\304\212J\202\265\202\334\202\267\201B";

char D_002338A0[32] = "\220V\202\275\202\311\203V\203i\203\212\203I\202\360\216n\202\337\202\351\202"
    "\275\202\337\202\311";

char D_002338C0[48] = "\222\206\222f\203f\201[\203^\202\360\217\301\213\216\202\265\202\334\202\267"
    "\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";

char D_002338F0[32] = "\222\206\222f\203f\201[\203^\202\360\217\301\213\216\202\265\202\304\202\242"
    "\202\334\202\267\201B";

char D_00233910[32] = "\203I\201[\203g\203Z\201[\203u\202\360\220\335\222\350\202\265\202\334\202\265"
    "\202\275\201B";

char D_00233930[32] = "\210\310\215~\201AMEMORY CARD\215\267\215\236\214\373%s\202\314";

char D_00233950[32] = "\203I\201[\203g\203Z\201[\203u\202\263\202\352\202\334\202\267\201B";

char D_00233990[32] = "\215\267\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B";

char D_002339B0[32] = "\203I\201[\203g\203Z\201[\203u\202\360\211\360\217\234\202\265\202\334\202\265"
    "\202\275\201B%r";

char D_002339D0[32] = "\224\262\202\253\215\267\202\265\202\263\202\352\202\334\202\265\202\275\201B";

char D_002339F0[32] = "\220\263\202\265\202\255\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361"
    "\202\305\202\265\202\275\201B";

char D_00233A30[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203Z\201[\203u\202\271\202\270\202\311";

char D_00233A50[48] = "\203Q\201[\203\200\202\360\217I\227\271\202\265\202\304\202\340\202\346\202\353"
    "\202\265\202\242\202\305\202\267\202\251\201H";

char D_00233A80[32] = "\203`\203F\203b\203N\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B";

char D_00233AA0[32] = "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305"
    "\202\267\202\251\201H";

char D_00233AC0[32] = "\203\201\203C\203\223\203f\201[\203^\202\360\203\215\201[\203h\202\271\202\270"
    "\202\311";

char D_00233AE0[32] = "\220\263\202\265\202\255\203\215\201[\203h\202\305\202\253\202\334\202\271\202"
    "\361\202\305\202\265\202\275\201B";

char D_00233DE0[48] = "\203Q\201[\203\200\203f\201[\203^\202\360\203n\201[\203h\203f\203B\203X\203N"
    "\203h\203\211\203C\203u\202\311";

char D_00233E10[48] = "\203C\203\223\203X\203g\201[\203\213\202\267\202\351\202\306\201A\203Q\201[\203"
    "\200\202\360\202\346\202\350\211\365\223K\202\311";

char D_00233E40[32] = "\227V\202\324\216\226\202\252\202\305\202\253\202\334\202\267\201B";

char D_00233E60[48] = "\203C\203\223\203X\203g\201[\203\213\202\267\202\351\202\311\202\315\203n\201["
    "\203h\203f\203B\203X\203N\203h\203\211\203C\203u\202\311";

char D_00233E90[48] = "%a\202l\202a\210\310\217\343\202\314\213\363\202\253\227e\227\312\202\252\225K"
    "\227v\202\305\202\267\201B";

char D_00233EC0[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\215s\202\242\202\334\202\267\202"
    "\251\201H";

char D_00233F00[16] = "\201@\202\315\202\242";

char D_00233FD0[32] = "\203C\203\223\203X\203g\201[\203\213\202\252\212\256\227\271\202\265\202\334"
    "\202\265\202\275\201B";

char D_00233FF0[32] = "\203C\203\223\203X\203g\201[\203\213\202\311\216\270\224s\202\265\202\334\202"
    "\265\202\275\201B";

char D_00234010[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\267\202\251\201H";

char D_00234030[32] = "\203C\203\223\203X\203g\201[\203\213\202\360\222\206\216~\202\265\202\334\202"
    "\265\202\275\201B";

char D_00234630[16] = "SP ITEM";

char D_00234640[32] = "NO DAMAGE CLEAR!!";

char D_00234660[24] = "NO WEAPON CLEAR!!";

char D_002346C0[16] = "\202\250\202\334\202\361\202\261";

char D_002346D0[16] = "\202\250\202\334\202\361\203R";

char D_002346E0[16] = "\202\250\202\334\203\223\203R";

char D_002346F0[16] = "\202\250\202\334\203\223\202\261";

char D_00234700[16] = "\202\250\203}\202\361\202\261";

char D_00234710[16] = "\202\250\203}\202\361\203R";

char D_00234720[16] = "\202\250\203}\203\223\203R";

char D_00234730[16] = "\202\250\203}\203\223\202\261";

char D_00234740[16] = "\203I\202\334\202\361\202\261";

char D_00234750[16] = "\203I\202\334\202\361\203R";

char D_00234760[16] = "\203I\202\334\203\223\203R";

char D_00234770[16] = "\203I\202\334\203\223\202\261";

char D_00234780[16] = "\203I\203}\202\361\202\261";

char D_00234790[16] = "\203I\203}\202\361\203R";

char D_002347A0[16] = "\203I\203}\203\223\203R";

char D_002347B0[16] = "\203I\203}\203\223\202\261";

char D_00234920[16] = "\203o\203J\203`\203\207\203\223";

char D_00234930[16] = "\202\316\202\251\202\277\202\345\202\361";

char D_00234990[16] = "\225s\211\302\220G\226\257";

char D_00234A10[16] = "\203C\203\223\203o\203C";

char D_00234A30[16] = "\203`\203\223\203`\203\223";

char D_00234A40[16] = "\203\215\203\223\203p\203\212";

char D_00234A50[16] = "\203`\203\223\203`\203N\203\212\203\223";

char D_00234C80[32] = "V.90 Modem with USB Interface";

char D_00234CF0[32] = "Ethernet (Network Adaptor)";

char lit_295_0036CD70[23] = "Capcom_AVE_TCP_Wrapper";

char lit_296_0036CD90[19] = "INET_LANEGG_driver";

char lit_297_0036CDB0[17] = "INET_SMAP_driver";

char lit_317_0036CDD0[32] = "Capcom_USB_Device_Searcher";

char lit_456_0036CE10[16] = "dev9";

char lit_365_0036CF10[33] = "%03x NETR:%02d %02d %02d  ERR:%d";

char D_00234E40[32] = "TCP&PPP DISCONNECTING...\n";

char D_00236620[32] = "DATA\\ROM\\TEX\\IT\\OBJS01.TEX";

char D_00236640[32] = "DATA\\ROM\\TEX\\IT\\OBJS02.TEX";

char D_00236660[32] = "DATA\\ROM\\TEX\\IT\\OBJS24.TEX";

char D_00236680[32] = "DATA\\ROM\\TEX\\IT\\OBJS26.TEX";

char D_002366A0[32] = "DATA\\ROM\\TEX\\IT\\OBJS28.TEX";

char D_002366C0[32] = "DATA\\ROM\\TEX\\IT\\OBJS35.TEX";

char D_002366E0[32] = "DATA\\ROM\\TEX\\IT\\OBJS41.TEX";

char D_00236700[32] = "DATA\\ROM\\ETC\\DE01.TEX";

char D_00236720[48] = "DATA\\ROM\\SCENE\\PIT_TEX\\GAME_ETC.TEX";

char D_00237E30[32] = "DATA\\ROM\\MODEL\\IT\\OBJS01";

char D_00237E50[32] = "DATA\\ROM\\MODEL\\IT\\OBJS02";

char D_00237E70[32] = "DATA\\ROM\\MODEL\\IT\\OBJS24";

char D_00237E90[32] = "DATA\\ROM\\MODEL\\IT\\OBJS26";

char D_00237EB0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS28";

char D_00237ED0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS35";

char D_00237EF0[32] = "DATA\\ROM\\MODEL\\IT\\OBJS41";

char D_00237F10[24] = "DATA\\ROM\\ETC\\DE01";

char D_00237F40[16] = "DATA\\ROM\\MODEL\\";

char D_00238C00[32] = "data/rom/netwk/player_03.tm2";

char D_00238C20[32] = "data/rom/netwk/player_04.tm2";

char D_00238C40[32] = "data/rom/netwk/player_06.tm2";

char D_00238C60[32] = "data/rom/netwk/player_05.tm2";

char D_00238C80[32] = "data/rom/netwk/player_02.tm2";

char D_00238CA0[32] = "data/rom/netwk/player_07.tm2";

char D_00238CC0[32] = "data/rom/netwk/player_09.tm2";

char D_00238CE0[32] = "data/rom/netwk/player_08.tm2";

char D_00238D00[32] = "data/rom/netwk/player_10.tm2";

char D_00238D60[24] = "libusbkb : bind errr\n";
