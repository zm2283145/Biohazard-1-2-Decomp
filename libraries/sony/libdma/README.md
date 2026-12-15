# Libdma

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libdma**

**This folder:** Moving data by DMA.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_0019A628.c](func_0019A628.c) | Both games | `func_0019A628` |
| [func_0019A628_f2.c](func_0019A628_f2.c) | File 2 only | `sceDmaReset` |
| [func_0019A708.c](func_0019A708.c) | Both games | `func_0019A708` |
| [func_0019AA88.c](func_0019AA88.c) | Both games | `func_0019AA88` |
| [func_0019AAD0.c](func_0019AAD0.c) | Both games | `func_0019AAD0` |
| [func_0019AAD0_f2.c](func_0019AAD0_f2.c) | File 2 only | `sceDmaRecvN` |
| [func_0019AB50.c](func_0019AB50.c) | Both games | `func_0019AB50` |
| [func_0019AC40.c](func_0019AC40.c) | Both games | `func_0019AC40` |
| [func_00102678_f1.c](func_00102678_f1.c) | File 1 only | `resume_VU0_from_saved_low16_program_counter_for_status_codes_one_to_three_candidate` |
| [func_00102678_f2.c](func_00102678_f2.c) | File 2 only | `func_00101EB0` |
| [func_00102678_1_f1.c](func_00102678_1_f1.c) | File 1 only | `resume_VU1_from_window_saved_address_for_status_codes_one_to_three_candidate` |
| [func_00102678_2_f2.c](func_00102678_2_f2.c) | File 2 only | `func_001023E8` |
| [func_00102678_3_f2.c](func_00102678_3_f2.c) | File 2 only | `func_00101EB0` |
| [func_00102678_4_f2.c](func_00102678_4_f2.c) | File 2 only | `func_001023E8` |
| [libdma.c](libdma.c) | Both games | `memclr` |
| [libdma_f2.c](libdma_f2.c) | File 2 only | `WatchDma`, `CheckAddress`, `sceDmaPutEnv`, `sceDmaRecv`, `sceDmaRecvI` and 2 more |
| [libdma_4.c](libdma_4.c) | Both games | `sceDmaRestart` |
| [libdma_104020.c](libdma_104020.c) | Both games | `sceDmaGetEnv`, `sceDmaPutStallAddr` |
| [libdma_104070.c](libdma_104070.c) | Both games | `sceDmaSend`, `sceDmaSendN`, `sceDmaSendI` |
| [libdma_104070_f2.c](libdma_104070_f2.c) | File 2 only | `sceDmaSendI` |
| [libdma_scan.c](libdma_scan.c) | Both games | `WaitDma` |
| [obj_001049E0.gcc_f2.c](obj_001049E0.gcc_f2.c) | File 2 only | `sceDmaSync` |

Made by `tools/signs.py`.
