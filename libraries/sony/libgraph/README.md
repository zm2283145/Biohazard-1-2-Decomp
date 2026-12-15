# Libgraph

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libgraph**

**This folder:** The graphics synthesiser.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_001938B0.c](func_001938B0.c) | Both games | `func_001938B0` |
| [func_001938B0_f2.c](func_001938B0_f2.c) | File 2 only | `sceGsExecLoadImage` |
| [func_00192560.c](func_00192560.c) | Both games | `func_00192560` |
| [func_00192560_f2.c](func_00192560_f2.c) | File 2 only | `sceGsSetDefDispEnv` |
| [gs_resetpath.c](gs_resetpath.c) | Both games | `sceGsResetPath` |
| [gs_setdefclear.c](gs_setdefclear.c) | Both games | `sceGsSetDefClear` |
| [gs_setdefdrawenv.c](gs_setdefdrawenv.c) | Both games | `sceGsSetDefDrawEnv` |
| [gs_setdefloadimage.c](gs_setdefloadimage.c) | Both games | `sceGsSetDefLoadImage` |
| [gs_syncpath.c](gs_syncpath.c) | Both games | `sceGsSyncPath` |
| [libgraph_6_f2.c](libgraph_6_f2.c) | File 2 only | `_doMC` |
| [libgraph_102EB8.c](libgraph_102EB8.c) | Both games | `sceGsPutDispEnv`, `sceGszbufaddr` |
| [libgraph_103D08.c](libgraph_103D08.c) | Both games | `memclr`, `sceDmaGetChan` |
| [libgraph_1037A8.c](libgraph_1037A8.c) | Both games | `sceGsSyncVCallback` |
| [libgraph_103228_0_sceGsPutDrawEnv.c](libgraph_103228_0_sceGsPutDrawEnv.c) | Both games | `sceGsPutDrawEnv` |
| [libgraph_103228_0_sceGsSwapDBuff.c](libgraph_103228_0_sceGsSwapDBuff.c) | Both games | `sceGsSwapDBuff` |
| [libgraph_103228_0_sceGsSyncV.c](libgraph_103228_0_sceGsSyncV.c) | Both games | `sceGsSyncV` |
| [sceGsResetGraph.c](sceGsResetGraph.c) | Both games | `sceGsResetGraph`, `sceGsGetGParam` |
| [sceGsResetGraph_f2.c](sceGsResetGraph_f2.c) | File 2 only | `sceGsResetGraph`, `sceGsGetGParam` |
| [sceGsSetDefDBuff.c](sceGsSetDefDBuff.c) | Both games | `sceGsSetDefDBuff` |

Made by `tools/signs.py`.
