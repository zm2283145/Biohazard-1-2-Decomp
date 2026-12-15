# Libvu0

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libvu0**

**This folder:** Vector maths on the vector unit.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [devvu1.c](devvu1.c) | Both games | `sceVu0MemReadQ` |
| [libvu0.c](libvu0.c) | Both games | `_sceVu0ecossin` |
| [libvu0_f2.c](libvu0_f2.c) | File 2 only | `sceVu0RotMatrix`, `sceVu0NormalLightMatrix`, `sceVu0LightColorMatrix` |
| [libvu0_2.c](libvu0_2.c) | Both games | `sceVu0ViewScreenMatrix`, `sceVu0DropShadowMatrix`, `sceVu0CopyVectorXYZ` |
| [run6_lib_devvu.c](run6_lib_devvu.c) | Both games | `test_VU0_low_status_nibble_equals_one_candidate`, `sceDevVu0Reset`, `sceDevVu1Reset`, `read_VU_control_vi28_bit_two`, `read_VU_control_vi28_bit_three` and 12 more |
| [run6_lib_libvu0.c](run6_lib_libvu0.c) | Both games | `sceVu0ApplyMatrix`, `sceVu0MulMatrix`, `sceVu0OuterProduct`, `sceVu0InnerProduct`, `sceVu0Normalize` and 28 more |
| [sceDevVu1PutDBit_f1.c](sceDevVu1PutDBit_f1.c) | File 1 only | `sceDevVu1PutDBit` |
| [sceDevVu1PutDBit_f2.c](sceDevVu1PutDBit_f2.c) | File 2 only | `sceDevVu1PutDBit` |
| [sceDevVu1PutDBit_2_f2.c](sceDevVu1PutDBit_2_f2.c) | File 2 only | `sceDevVu1PutDBit` |
| [sceDevVu1PutTBit_f1.c](sceDevVu1PutTBit_f1.c) | File 1 only | `sceDevVu1PutTBit` |
| [sceDevVu1PutTBit_f2.c](sceDevVu1PutTBit_f2.c) | File 2 only | `sceDevVu1PutTBit` |
| [sceDevVu1PutTBit_2_f2.c](sceDevVu1PutTBit_2_f2.c) | File 2 only | `sceDevVu1PutTBit` |

Made by `tools/signs.py`.
