# Libipu

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libipu**

**This folder:** The image processing unit.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [ipu_init.c](ipu_init.c) | Both games | `sceIpuInit` |
| [libipu.c](libipu.c) | Both games | `setD3_CHCR`, `setD4_CHCR`, `sceIpuStopDMA`, `sceIpuRestartDMA`, `sceIpuSync` |
| [libipu_1.c](libipu_1.c) | Both games | `setD4_CHCR` |

Made by `tools/signs.py`.
