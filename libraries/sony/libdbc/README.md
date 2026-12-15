# Libdbc

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libdbc**

**This folder:** Controller ports.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [libdbc.c](libdbc.c) | Both games | `sceDbcGetModVersion`, `sceDbcEnd`, `sceDbcSetWorkAddr`, `sceDbcCreateSocket`, `sceDbcDeleteSocket` and 12 more |
| [libdbc_f2.c](libdbc_f2.c) | File 2 only | `sceDbcInitSocket`, `sceDbcResetSocket`, `sceDbcGetDeviceStatus` |
| [libdbc_2_f2.c](libdbc_2_f2.c) | File 2 only | `sceDbcInit` |
| [libdbc_26B960.c](libdbc_26B960.c) | Both games | `scePad2CheckDma`, `scePad2SetButtonOrder`, `scePad2StateIntToStr`, `sceVibGetProfile` |
| [libdbc_scan.c](libdbc_scan.c) | Both games | `sceDbcInit` |

Made by `tools/signs.py`.
