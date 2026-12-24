# Libcdvd

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libcdvd**

**This folder:** The disc drive.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [cd_clock.c](cd_clock.c) | Both games | `sceCdReadClock` |
| [cdvd000.c](cdvd000.c) | Both games | `Newlib_SysExit_Thunk`, `_dpfne`, `_sceCd_cd_callback`, `_sceCd_cbLoop`, `sceCdInitEeCB` and 8 more |
| [cdvd000_f2.c](cdvd000_f2.c) | File 2 only | `sceCdLayerSearchFile`, `sceCdDiskReady` |
| [cdvd000_scan.c](cdvd000_scan.c) | Both games | `_sceCd_cd_read_intr`, `sceCdLayerSearchFile`, `_sceCd_ncmd_prechk`, `_sceCd_scmd_prechk`, `sceCdDiskReady_old` and 1 more |
| [func_001924B0.c](func_001924B0.c) | Both games | `checkModelVersion` |
| [func_00192008_f1.c](func_00192008_f1.c) | File 1 only | `func_00192008` |
| [libcdvd.c](libcdvd.c) | Both games | `sceCdPOffCallback`, `_sceCd_Poff_Intr` |
| [libcdvd_1_f2.c](libcdvd_1_f2.c) | File 2 only | `_sceCd_scmd_prechk` |
| [libcdvd_2.c](libcdvd_2.c) | Both games | `func_002E1C70` |
| [libcdvd_callback.c](libcdvd_callback.c) | Both games | `sceCdCallback` |
| [sceCdBreak.c](sceCdBreak.c) | Both games | `sceCdBreak` |
| [sceCdGetError.c](sceCdGetError.c) | Both games | `sceCdGetError` |
| [sceCdMmode.c](sceCdMmode.c) | Both games | `sceCdMmode` |
| [sceCdRead.c](sceCdRead.c) | Both games | `sceCdRead` |
| [sceCdSeek.c](sceCdSeek.c) | Both games | `sceCdSeek` |
| [text_00260000_s8_w4.c](text_00260000_s8_w4.c) | Both games | `sceCdInit` |

Made by `tools/signs.py`.
