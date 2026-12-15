# Copy in netwk

**You are in:** [start](../../../README.md) > [libraries](../../..) > [sony](../..) > [libnetcnfif](..) > **copy in netwk**

**This folder:** The copy of this library that is built into NETWK.BIN.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [create_mc2_socket.c](create_mc2_socket.c) | Both games | `create_mc2_socket` |
| [delete_mc2_socket.c](delete_mc2_socket.c) | Both games | `delete_mc2_socket` |
| [initialize_mc2_socket.c](initialize_mc2_socket.c) | Both games | `initialize_mc2_socket` |
| [my_open.c](my_open.c) | Both games | `my_open` |
| [my_read.c](my_read.c) | Both games | `my_read` |
| [netcnfif_glue.c](netcnfif_glue.c) | Both games | `my_close`, `delete_netcnf_cb_worker`, `sceNetcnfifSync`, `sceNetcnfifCheck` |
| [sceNetcnfifAddEntry_f2.c](sceNetcnfifAddEntry_f2.c) | File 2 only | `sceNetcnfifAddEntry` |
| [sceNetcnfifCheckAdditionalAT_f1.c](sceNetcnfifCheckAdditionalAT_f1.c) | File 1 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckAdditionalAT_f2.c](sceNetcnfifCheckAdditionalAT_f2.c) | File 2 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckAdditionalAT_2_f1.c](sceNetcnfifCheckAdditionalAT_2_f1.c) | File 1 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckAdditionalAT_2_f2.c](sceNetcnfifCheckAdditionalAT_2_f2.c) | File 2 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckAdditionalAT_3_f1.c](sceNetcnfifCheckAdditionalAT_3_f1.c) | File 1 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckAdditionalAT_3_f2.c](sceNetcnfifCheckAdditionalAT_3_f2.c) | File 2 only | `sceNetcnfifCheckAdditionalAT` |
| [sceNetcnfifCheckSpecialProvider_f2.c](sceNetcnfifCheckSpecialProvider_f2.c) | File 2 only | `sceNetcnfifCheckSpecialProvider` |
| [sceNetcnfifCreateMc2Thread.c](sceNetcnfifCreateMc2Thread.c) | Both games | `sceNetcnfifCreateMc2Thread` |
| [sceNetcnfifFreeWorkarea.c](sceNetcnfifFreeWorkarea.c) | Both games | `sceNetcnfifFreeWorkarea` |
| [sceNetcnfifGetAddr_f1.c](sceNetcnfifGetAddr_f1.c) | File 1 only | `sceNetcnfifGetAddr` |
| [sceNetcnfifGetAddr_f2.c](sceNetcnfifGetAddr_f2.c) | File 2 only | `sceNetcnfifGetAddr` |
| [sceNetcnfifGetCount.c](sceNetcnfifGetCount.c) | Both games | `sceNetcnfifGetCount` |
| [sceNetcnfifGetList.c](sceNetcnfifGetList.c) | Both games | `sceNetcnfifGetList` |
| [sceNetcnfifGetResult.c](sceNetcnfifGetResult.c) | Both games | `sceNetcnfifGetResult` |
| [sceNetcnfifLoadEntry.c](sceNetcnfifLoadEntry.c) | Both games | `sceNetcnfifLoadEntry` |
| [sceNetcnfifLoadEntryAuto.c](sceNetcnfifLoadEntryAuto.c) | Both games | `sceNetcnfifLoadEntryAuto` |
| [sceNetcnfifSetEnv.c](sceNetcnfifSetEnv.c) | Both games | `sceNetcnfifSetEnv` |
| [sceNetcnfifSetFNoDecode.c](sceNetcnfifSetFNoDecode.c) | Both games | `sceNetcnfifSetFNoDecode` |
| [sceNetcnfifSetup.c](sceNetcnfifSetup.c) | Both games | `sceNetcnfifSetup` |
| [sce_callback.c](sce_callback.c) | Both games | `offset`, `callC`, `callD`, `callE`, `sce_callback` |
| [sce_cbfunc.c](sce_cbfunc.c) | Both games | `sce_cbfunc` |
| [sce_create_callback_thread.c](sce_create_callback_thread.c) | Both games | `sce_create_callback_thread` |
| [sce_create_sema.c](sce_create_sema.c) | Both games | `sce_create_sema` |
| [sce_sync.c](sce_sync.c) | Both games | `sce_sync` |

Made by `tools/signs.py`.
