// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvinst.c */
/* Sofdec's video decoder hooks: the player reaches the MPEG-2 decoder only through these pointers. Source
   order follows the Digimon World 4 decomp's mpvinst.c; Outbreak's build has no IsDecodable hook. */

extern void (*mpvhook_fn_GetVersionStr)(void);
extern void (*m2vapi_Init)(void);
extern void (*m2vapi_Finish)(void);
extern void (*m2vapi_Create)(void);
extern void (*m2vapi_Destroy)(void);
extern void (*m2vapi_SetCond)(void);
extern void (*m2vapi_MbCbFn)(void);
extern void (*m2vapi_SetErrFunc)(void);
extern void (*m2vapi_GetErrInf)(void);
extern void (*m2vapi_DecodeFrm)(void);
extern void (*m2vapi_SkipFrm)(void);
extern void (*m2vapi_SetUsrSj)(void);
extern void (*m2vapi_SetPicUsrBuf)(void);
extern void (*m2vapi_GetPicUsr)(void);
extern void (*m2vapi_DecodePicAtr)(void);
extern void (*m2vapi_GetPicAtr)(void);
extern void (*m2vapi_GetBitRate)(void);
extern void (*m2vapi_GetVbvBufSiz)(void);
extern void (*m2vapi_GetLinkFlg)(void);
extern int mpvhook_installed;

void M2V_GetVersionStr(void);
void M2V_Init(void);
void M2V_Finish(void);
void M2V_Create(void);
void M2V_Destroy(void);
void M2V_SetCond(void);
void M2V_MbCbFn(void);
void m2v_SetErrFunc(void);
void m2v_GetErrInf(void);
void m2v_DecodeFrm(void);
void m2v_SkipFrm(void);
void set_M2V_user_data_stream_completion_callback_and_userdata_at_unchecked_index_candidate(void);
void set_M2V_user_data_copy_buffer_capacity_and_clear_length_candidate(void);
void copy_optional_M2V_user_data_buffer_pointer_and_copied_length_candidate(void);
void m2v_DecodePicAtr(void);
void copy_M2V_public_metadata_record_after_handle_validation_candidate(void);
void m2v_GetBitRate(void);
void m2v_GetVbvBufSiz(void);
void m2v_GetLinkFlg(void);

/* Points every decoder hook at its M2V entry point and marks the decoder installed. */
void mpv_InstallHooks(void) {
    mpvhook_fn_GetVersionStr = M2V_GetVersionStr;
    m2vapi_Init = M2V_Init;
    m2vapi_Finish = M2V_Finish;
    m2vapi_Create = M2V_Create;
    m2vapi_Destroy = M2V_Destroy;
    m2vapi_SetCond = M2V_SetCond;
    m2vapi_MbCbFn = M2V_MbCbFn;
    m2vapi_SetErrFunc = m2v_SetErrFunc;
    m2vapi_GetErrInf = m2v_GetErrInf;
    m2vapi_DecodeFrm = m2v_DecodeFrm;
    m2vapi_SkipFrm = m2v_SkipFrm;
    m2vapi_SetUsrSj = set_M2V_user_data_stream_completion_callback_and_userdata_at_unchecked_index_candidate;
    m2vapi_SetPicUsrBuf = set_M2V_user_data_copy_buffer_capacity_and_clear_length_candidate;
    m2vapi_GetPicUsr = copy_optional_M2V_user_data_buffer_pointer_and_copied_length_candidate;
    m2vapi_DecodePicAtr = m2v_DecodePicAtr;
    m2vapi_GetPicAtr = copy_M2V_public_metadata_record_after_handle_validation_candidate;
    m2vapi_GetBitRate = m2v_GetBitRate;
    m2vapi_GetVbvBufSiz = m2v_GetVbvBufSiz;
    m2vapi_GetLinkFlg = m2v_GetLinkFlg;
    mpvhook_installed = 1;
}
