# Stream joint

**You are in:** [start](../../README.md) > [libraries](../..) > [cri](..) > **stream joint**

**This folder:** CRI's stream joints: the buffers that pass data between its parts.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_001407B0_f2.c](func_001407B0_f2.c) | File 2 only | `SJRBF_CreateRmt` |
| [func_00140808_f2.c](func_00140808_f2.c) | File 2 only | `SJMEM_CreateRmt` |
| [sj_mem_f2.c](sj_mem_f2.c) | File 2 only | `SJMEM_EntryErrFunc`, `SJMEM_GetUuid`, `func_0013E920` |
| [sj_mem_0_SJMEM_Create.c](sj_mem_0_SJMEM_Create.c) | Both games | `SJMEM_Create` |
| [sj_mem_0_SJMEM_Destroy.c](sj_mem_0_SJMEM_Destroy.c) | Both games | `SJMEM_Destroy` |
| [sj_mem_0_SJMEM_EntryErrFunc_f1.c](sj_mem_0_SJMEM_EntryErrFunc_f1.c) | File 1 only | `SJMEM_EntryErrFunc` |
| [sj_mem_0_SJMEM_Error.c](sj_mem_0_SJMEM_Error.c) | Both games | `SJMEM_Error` |
| [sj_mem_0_SJMEM_Finish.c](sj_mem_0_SJMEM_Finish.c) | Both games | `SJMEM_Finish` |
| [sj_mem_0_SJMEM_GetBufPtr_f1.c](sj_mem_0_SJMEM_GetBufPtr_f1.c) | File 1 only | `SJMEM_GetBufPtr` |
| [sj_mem_0_SJMEM_GetBufSize_f1.c](sj_mem_0_SJMEM_GetBufSize_f1.c) | File 1 only | `SJMEM_GetBufSize` |
| [sj_mem_0_SJMEM_GetChunk.c](sj_mem_0_SJMEM_GetChunk.c) | Both games | `SJMEM_GetChunk` |
| [sj_mem_0_SJMEM_GetNumData.c](sj_mem_0_SJMEM_GetNumData.c) | Both games | `SJMEM_GetNumData` |
| [sj_mem_0_SJMEM_GetUuid_f1.c](sj_mem_0_SJMEM_GetUuid_f1.c) | File 1 only | `SJMEM_GetUuid` |
| [sj_mem_0_SJMEM_Init.c](sj_mem_0_SJMEM_Init.c) | Both games | `SJMEM_Init` |
| [sj_mem_0_SJMEM_IsGetChunk.c](sj_mem_0_SJMEM_IsGetChunk.c) | Both games | `SJMEM_IsGetChunk` |
| [sj_mem_0_SJMEM_PutChunk.c](sj_mem_0_SJMEM_PutChunk.c) | Both games | `SJMEM_PutChunk` |
| [sj_mem_0_SJMEM_Reset.c](sj_mem_0_SJMEM_Reset.c) | Both games | `SJMEM_Reset` |
| [sj_mem_0_SJMEM_UngetChunk.c](sj_mem_0_SJMEM_UngetChunk.c) | Both games | `SJMEM_UngetChunk` |
| [sj_mem_1.c](sj_mem_1.c) | Both games | `SJMEM_Error` |
| [sj_mem_2_f2.c](sj_mem_2_f2.c) | File 2 only | `func_0013EDF0` |
| [sj_mem_3_f2.c](sj_mem_3_f2.c) | File 2 only | `func_0013EE40` |
| [sj_mem_4_f2.c](sj_mem_4_f2.c) | File 2 only | `func_0013E940` |
| [sj_rbf.c](sj_rbf.c) | Both games | `SJRBF_Init`, `SJRBF_Finish`, `SJRBF_Create`, `SJRBF_Destroy`, `SJRBF_GetUuid` and 9 more |
| [sj_rbf_f2.c](sj_rbf_f2.c) | File 2 only | `SJRBF_EntryErrFunc`, `SJRBF_GetUuid` |
| [sj_uni.c](sj_uni.c) | Both games | `SJUNI_Init`, `SJUNI_Finish`, `SJUNI_Create`, `SJUNI_Destroy`, `SJUNI_GetUuid` and 9 more |
| [sjcrs.c](sjcrs.c) | Both games | `SJCRS_Finish`, `SJCRS_BeginSvr`, `SJCRS_EndSvr`, `SJCRS_ClearWord`, `SJCRS_Lock` and 1 more |
| [sjrbf.c](sjrbf.c) | Both games | `SJUNI_Error`, `SJRBF_GetXtrSize`, `SJRBF_SetFlowCnt`, `SJRBF_GetFlowCnt` |
| [sjrmt.c](sjrmt.c) | Both games | `SJRBF_CreateRmt`, `SJMEM_CreateRmt`, `SJUNI_CreateRmt`, `SJRMT_Destroy`, `SJRMT_GetUuid` and 8 more |
| [sjutl.c](sjutl.c) | Both games | `SJ_SplitChunk`, `sj_val_to_hexstr`, `sj_hexstr_to_val`, `SJ_MakeTag`, `SJ_GetTagContent` and 1 more |
| [sjx_0_SJX_Create.c](sjx_0_SJX_Create.c) | Both games | `SJX_Create` |
| [sjx_0_SJX_Destroy.c](sjx_0_SJX_Destroy.c) | Both games | `SJX_Destroy` |
| [sjx_0_SJX_ExecServer.c](sjx_0_SJX_ExecServer.c) | Both games | `SJX_ExecServer` |
| [sjx_0_SJX_Finish.c](sjx_0_SJX_Finish.c) | Both games | `SJX_Finish` |
| [sjx_0_SJX_Init.c](sjx_0_SJX_Init.c) | Both games | `SJX_Init` |
| [sjx_0_SJX_Reset.c](sjx_0_SJX_Reset.c) | Both games | `SJX_Reset` |
| [sjx_0_sjx_rcvcbf.c](sjx_0_sjx_rcvcbf.c) | Both games | `sjx_rcvcbf`, `sjx_rcvcbf_iop` |
| [sjx_0_sjx_sndcbf.c](sjx_0_sjx_sndcbf.c) | Both games | `sjx_sndcbf` |
| [sjx_1_f1.c](sjx_1_f1.c) | File 1 only | `sjx_sndcbf_iop` |

Made by `tools/signs.py`.
