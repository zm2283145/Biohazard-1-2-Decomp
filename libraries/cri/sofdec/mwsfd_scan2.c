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

#ifndef VERSION_F2
int SFAOAP_Finish();

int SFAOAP_Init();

int SFUO_Destroy();

int SFUO_Finish();

int SFUO_Pause();

int SFUO_Seek();

int SFUO_Standby();

int SFUO_Start();

int SFUO_Stop();

int SFVOM_AddWrite();

int SFVOM_Create();

int SFVOM_Destroy();

int SFVOM_Finish();

int SFVOM_GetWrite();

int SFVOM_Init();

int SFVOM_Pause();

int SFVOM_Seek();

int SFVOM_Start();

int SFVOM_Stop();
void SFAOAP_Destroy();
void SFUO_Init();
void SFVOM_Standby();
#endif
int SFAOAP_Pause();
int SFAOAP_Seek();
int SFAOAP_Standby();
int SFAOAP_Start();
int SFAOAP_Stop();
int SFVOM_ExecServer();
int SFVOM_GetRead();
void SFAOAP_AddRead();
void SFAOAP_AddWrite();
void SFAOAP_ExecServer();
void SFAOAP_GetRead();
void SFAOAP_GetWrite();
void SFUO_AddRead();
void SFUO_AddWrite();
void SFUO_ExecServer();
void SFUO_GetRead();
void SFUO_GetWrite();
void Sofdec_bind_component_eight_child_workspace_and_three_descriptors_candidate();
void Sofdec_publish_audio_child_interface_pointer_under_property6_candidate();
void Sofdec_release_video_output_picture_through_selected_input_stream_candidate();
#ifdef VERSION_F2
int SFMEM_GetRead();

int func_00166210();

int sfsup_ExecServer();
void Sofdec_peek_selected_backend_SJ_channel_zero_candidate();
void func_00166068();
void func_00166070();
void func_00169BB8();
void func_00169BC0();
void func_00169BF0();
void func_00169BF8();
void func_00169C00();
void func_00169C08();
void func_00169C10();
void func_00169C18();
void func_00169C88();
void func_00169CA8();
void func_001786E0();
void func_001786E8();
void func_00178938();
void func_00178940();
void func_00178948();
void func_00178950();
void func_00178958();
void func_001789E0();
void func_001789E8();
void func_001789F0();
void func_00178BA8();
void func_00178BB0();
void func_00178BB8();
void func_00178BC0();
void func_00178BC8();
void func_00178BD0();
void func_00178BD8();
void func_00178BF8();
void func_00178CB0();
void sfsup_AddWrite();
#endif

#ifdef VERSION_F2
unsigned int D_00228E80[14] = {
    (unsigned int)func_00166068, (unsigned int)func_00166070, (unsigned int)SFAOAP_ExecServer,
    (unsigned int)Sofdec_publish_audio_child_interface_pointer_under_property6_candidate,
    (unsigned int)func_00166210, (unsigned int)SFAOAP_Standby, (unsigned int)SFAOAP_Start,
    (unsigned int)SFAOAP_Stop, (unsigned int)SFAOAP_Pause, (unsigned int)SFAOAP_GetWrite,
    (unsigned int)SFAOAP_AddWrite, (unsigned int)SFAOAP_GetRead, (unsigned int)SFAOAP_AddRead,
    (unsigned int)SFAOAP_Seek,
};

unsigned int D_00229060[14] = {
    (unsigned int)func_00169BB8, (unsigned int)func_00169BC0, (unsigned int)sfsup_ExecServer,
    (unsigned int)func_00169BF0, (unsigned int)func_00169BF8, (unsigned int)func_00169C00,
    (unsigned int)func_00169C08, (unsigned int)func_00169C10, (unsigned int)func_00169C18,
    (unsigned int)Sofdec_peek_selected_backend_SJ_channel_zero_candidate, (unsigned int)sfsup_AddWrite,
    (unsigned int)SFMEM_GetRead, (unsigned int)func_00169C88, (unsigned int)func_00169CA8,
};

unsigned int D_00229578[14] = {
    (unsigned int)func_001786E0, (unsigned int)func_001786E8, (unsigned int)SFUO_ExecServer,
    (unsigned int)Sofdec_bind_component_eight_child_workspace_and_three_descriptors_candidate,
    (unsigned int)func_00178938, (unsigned int)func_00178940, (unsigned int)func_00178948,
    (unsigned int)func_00178950, (unsigned int)func_00178958, (unsigned int)SFUO_GetWrite,
    (unsigned int)SFUO_AddWrite, (unsigned int)SFUO_GetRead, (unsigned int)SFUO_AddRead,
    (unsigned int)func_001789E0,
};

unsigned int f2_D_002295B0[32] = {
    (unsigned int)func_001789E8, (unsigned int)func_001789F0, (unsigned int)SFVOM_ExecServer,
    (unsigned int)func_00178BA8, (unsigned int)func_00178BB0, (unsigned int)func_00178BB8,
    (unsigned int)func_00178BC0, (unsigned int)func_00178BC8, (unsigned int)func_00178BD0,
    (unsigned int)func_00178BD8, (unsigned int)func_00178BF8, (unsigned int)SFVOM_GetRead,
    (unsigned int)Sofdec_release_video_output_picture_through_selected_input_stream_candidate,
    (unsigned int)func_00178CB0, 0x00000000U, 0x00000000U, 0x48465320U, 0x72655620U, 0x6E6F6973U,
    0x312E3120U, 0x48465335U, 0x5245565FU, 0x5441445FU, 0x00000045U, 0x79706F43U, 0x68676972U, 0x63282074U,
    0x39312029U, 0x322D3939U, 0x20333030U, 0x2D495243U, 0x0000574DU,
};
#else
unsigned int D_00222280[14] = {
    (unsigned int)SFAOAP_Init, (unsigned int)SFAOAP_Finish, (unsigned int)SFAOAP_ExecServer,
    (unsigned int)Sofdec_publish_audio_child_interface_pointer_under_property6_candidate,
    (unsigned int)SFAOAP_Destroy, (unsigned int)SFAOAP_Standby, (unsigned int)SFAOAP_Start,
    (unsigned int)SFAOAP_Stop, (unsigned int)SFAOAP_Pause, (unsigned int)SFAOAP_GetWrite,
    (unsigned int)SFAOAP_AddWrite, (unsigned int)SFAOAP_GetRead, (unsigned int)SFAOAP_AddRead,
    (unsigned int)SFAOAP_Seek,
};

unsigned char D_00222460[56] = {
    0x38, 0x9C, 0x16, 0, 0x40, 0x9C, 0x16, 0, 0x48, 0x9C, 0x16, 0, 0x70, 0x9C, 0x16, 0, 0x78, 0x9C, 0x16, 0, 0x80,
    0x9C, 0x16, 0, 0x88, 0x9C, 0x16, 0, 0x90, 0x9C, 0x16, 0, 0x98, 0x9C, 0x16, 0, 0xA0, 0x9C, 0x16, 0, 0xC0, 0x9C,
    0x16, 0, 0xE8, 0x9C, 0x16, 0, 8, 0x9D, 0x16, 0, 0x28, 0x9D, 0x16, 0,
};

unsigned int D_00222978[14] = {
    (unsigned int)SFUO_Init, (unsigned int)SFUO_Finish, (unsigned int)SFUO_ExecServer,
    (unsigned int)Sofdec_bind_component_eight_child_workspace_and_three_descriptors_candidate,
    (unsigned int)SFUO_Destroy, (unsigned int)SFUO_Standby, (unsigned int)SFUO_Start,
    (unsigned int)SFUO_Stop, (unsigned int)SFUO_Pause, (unsigned int)SFUO_GetWrite,
    (unsigned int)SFUO_AddWrite, (unsigned int)SFUO_GetRead, (unsigned int)SFUO_AddRead,
    (unsigned int)SFUO_Seek,
};

unsigned int D_002229B0[32] = {
    (unsigned int)SFVOM_Init, (unsigned int)SFVOM_Finish, (unsigned int)SFVOM_ExecServer,
    (unsigned int)SFVOM_Create, (unsigned int)SFVOM_Destroy, (unsigned int)SFVOM_Standby,
    (unsigned int)SFVOM_Start, (unsigned int)SFVOM_Stop, (unsigned int)SFVOM_Pause,
    (unsigned int)SFVOM_GetWrite, (unsigned int)SFVOM_AddWrite, (unsigned int)SFVOM_GetRead,
    (unsigned int)Sofdec_release_video_output_picture_through_selected_input_stream_candidate,
    (unsigned int)SFVOM_Seek, 0x00000000U, 0x00000000U, 0x48465320U, 0x72655620U, 0x6E6F6973U, 0x312E3120U,
    0x48465335U, 0x5245565FU, 0x5441445FU, 0x00000045U, 0x79706F43U, 0x68676972U, 0x63282074U, 0x39312029U,
    0x322D3939U, 0x20333030U, 0x2D495243U, 0x0000574DU,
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

#ifdef VERSION_F2
unsigned int __tbl_mwsfd_initsfdpara_f2_0[4] __asm__("mwsfd_initsfdpara") __attribute__((section(".data.mwsfd_initsfdpara"))) = {
    (unsigned int)D_00227698, 0x0000EA24U, 0x00000210U, 0x00000000U,
};
#else
unsigned int __tbl_mwsfd_initsfdpara_f1_0[4] __asm__("mwsfd_initsfdpara") __attribute__((section(".data.mwsfd_initsfdpara"))) = {
    (unsigned int)D_00220A98, 0x0000EA24U, 0x00000210U, 0x00000000U,
};
#endif
