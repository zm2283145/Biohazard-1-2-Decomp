# Libgcc

**You are in:** [start](../../README.md) > [libraries](../..) > [open source](..) > **libgcc**

**This folder:** The compiler's own helpers (GNU).

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [_div_df.c](_div_df.c) | Both games | `dfIsNaN`, `dfIsZero`, `dfIsInfinity`, `dfDivideParts`, `dpdiv` |
| [_mul_df.c](_mul_df.c) | Both games | `dfIsNaN`, `dfIsZero`, `dfIsInfinity`, `dfMultiplyParts`, `dpmul` |
| [_umoddi3.c](_umoddi3.c) | Both games | `__udivmoddi4`, `__umoddi3` |
| [dp_bit.c](dp_bit.c) | Both games | `__pack_d`, `_fpadd_parts`, `dpadd`, `dpsub`, `__fpcmp_parts_d` and 4 more |
| [dp_bit_scan.c](dp_bit_scan.c) | Both games | `dpcmp` |
| [fp-bit_df.c](fp-bit_df.c) | Both games | `__make_fp` |
| [fp-bit_sf.c](fp-bit_sf.c) | Both games | `__make_fp` |
| [fp_bit.c](fp_bit.c) | Both games | `__pack_f` |
| [libgcc.c](libgcc.c) | Both games | `SoftFloat_UnpackFloat`, `SoftFloat_UnpackDouble` |
| [libgcc_f2.c](libgcc_f2.c) | File 2 only | `sdfUnpackFloat`, `sdfUnpackDouble` |
| [libgcc_2.c](libgcc_2.c) | Both games | `SoftFloat_IntToDouble`, `Math_AcosKernel`, `Math_Atan2Kernel` |
| [libgcc_11ACF8.c](libgcc_11ACF8.c) | Both games |  |
| [libgcc_11ACF8_port.c](libgcc_11ACF8_port.c) | Both games | `Libgcc_Floatdidf` |
| [libgcc_11B888.c](libgcc_11B888.c) | Both games | `SoftFloat_S64ToFloat`, `__fixunsdfdi` |
| [libgcc_11E950.c](libgcc_11E950.c) | Both games | `Math_Sqrtf` |
| [libgcc_11E950_1.c](libgcc_11E950_1.c) | Both games | `Math_RemPio2` |
| [libgcc_11FBF8.c](libgcc_11FBF8.c) | Both games | `Math_CosKernel`, `Math_SinKernel` |
| [libgcc_119F58.c](libgcc_119F58.c) | Both games | `__muldi3` |
| [libgcc_port.c](libgcc_port.c) | Both games | `func_0011BA88` |
| [moddi3.c](moddi3.c) | Both games | `__moddi3` |
| [run6_donor_fixunssfdi.c](run6_donor_fixunssfdi.c) | Both games | `__fixunssfdi` |

Made by `tools/signs.py`.
