# Newlib

**You are in:** [start](../../README.md) > [libraries](../..) > [open source](..) > **newlib**

**This folder:** The C library (newlib).

Built into the main executable, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_insdnas/](copy_in_insdnas) | The copy of this library that is built into the disc check installer (File 2) | 6 |
| [copy_in_netdnas/](copy_in_netdnas) | The copy of this library that is built into NETDNAS.BIN | 4 |

## Files here

| File | Game | Functions |
|---|---|---|
| [001915C8_f2.c](001915C8_f2.c) | File 2 only | `calloc` |
| [001915C8_1_f2.c](001915C8_1_f2.c) | File 2 only | `calloc` |
| [Libc_Fabs.c](Libc_Fabs.c) | Both games | `Libc_Fabs`, `Libc_Floor` |
| [Libc_Sinf.c](Libc_Sinf.c) | Both games | `Libc_Sinf`, `Math_Acos`, `Libc_Asinf`, `Libc_Atan2f` |
| [Libc_Sinf_f2.c](Libc_Sinf_f2.c) | File 2 only | `Libc_Sinf`, `Math_Acos`, `Libc_Asinf` |
| [atof.c](atof.c) | Both games | `atof`, `atoi` |
| [atol.c](atol.c) | Both games | `atol`, `Libc_Bsearch`, `Libc_Calloc`, `Newlib_CallocR`, `Newlib_CloseR` and 1 more |
| [calloc.c](calloc.c) | Both games | `calloc` |
| [closer_f2.c](closer_f2.c) | File 2 only | `_close_r` |
| [dtoa_r.c](dtoa_r.c) | Both games |  |
| [e_atan2.c](e_atan2.c) | Both games | `__ieee754_atan2` |
| [e_log.c](e_log.c) | Both games | `__ieee754_log` |
| [e_sqrt.c](e_sqrt.c) | Both games | `Math_AsinfImpl` |
| [fflush.c](fflush.c) | Both games |  |
| [findfp_0___sfmoreglue.c](findfp_0___sfmoreglue.c) | Both games | `__sfmoreglue` |
| [findfp_0___sfp.c](findfp_0___sfp.c) | Both games | `__sfp` |
| [findfp_0___sinit.c](findfp_0___sinit.c) | Both games | `__sinit` |
| [findfp_0__cleanup.c](findfp_0__cleanup.c) | Both games | `_cleanup` |
| [findfp_0__cleanup_r.c](findfp_0__cleanup_r.c) | Both games | `_cleanup_r` |
| [findfp_0_std.c](findfp_0_std.c) | Both games | `std` |
| [freer.c](freer.c) | Both games | `_malloc_trim_r` |
| [fstatr_f2.c](fstatr_f2.c) | File 2 only | `_fstat_r` |
| [func_0011D310.c](func_0011D310.c) | Both games | `func_0011D310` |
| [func_0011D310_f2.c](func_0011D310_f2.c) | File 2 only | `modff` |
| [func_00120F38.c](func_00120F38.c) | Both games | `func_00120F38`, `Double_IsNaN`, `Libc_Atanf`, `func_00121648`, `Libc_Cosf` and 2 more |
| [func_00120F38_f2.c](func_00120F38_f2.c) | File 2 only | `func_00120F38`, `Double_IsNaN`, `Libc_Atanf`, `func_00121648`, `Libc_Cosf` and 2 more |
| [fvwrite.c](fvwrite.c) | Both games |  |
| [getenv.c](getenv.c) | Both games | `_findenv`, `getenv` |
| [getenv_r.c](getenv_r.c) | Both games | `_findenv_r`, `_getenv_r` |
| [libc.c](libc.c) | Both games | `__env_lock`, `__errno` |
| [libc_1.c](libc_1.c) | Both games | `__env_unlock` |
| [libc_11_f2.c](libc_11_f2.c) | File 2 only | `strtok` |
| [libc_12AC90.c](libc_12AC90.c) | Both games | `func_0012AC90` |
| [libc_12DD18.c](libc_12DD18.c) | Both games | `Libc_Vsprintf`, `Newlib_VsprintfR`, `Newlib_WriteR`, `__swsetup` |
| [libc_123AE0.c](libc_123AE0.c) | Both games | `Newlib_FopenR` |
| [libc_123BE8.c](libc_123BE8.c) | Both games | `fread`, `_free_r` |
| [libc_124C58.c](libc_124C58.c) | Both games | `Libc_Fwrite` |
| [libc_124F60.c](libc_124F60.c) | Both games | `Newlib_LseekR`, `Newlib_Smakebuf` |
| [libc_127E38.c](libc_127E38.c) | Both games | `Newlib_ReadR`, `Libc_Realloc` |
| [libc_129C30.c](libc_129C30.c) | Both games | `strrchr`, `strstr` |
| [libc_1234E0.c](libc_1234E0.c) | Both games | `Libc_Fgets` |
| [libc_1246D8.c](libc_1246D8.c) | Both games | `Libc_Ftell`, `Newlib_Fwalk` |
| [libc_1261B0.c](libc_1261B0.c) | Both games | `Newlib_MallocLock`, `Newlib_MallocUnlock` |
| [libc_123330.c](libc_123330.c) | Both games | `Libc_Exit` |
| [libc_123940.c](libc_123940.c) | Both games | `Libc_Fiprintf`, `Newlib_Sflags` |
| [libc_124058.c](libc_124058.c) | Both games | `Libc_Fseek` |
| [libc_125368.c](libc_125368.c) | Both games | `Libc_Malloc`, `Libc_Free` |
| [libc_125368_f2.c](libc_125368_f2.c) | File 2 only | `Libc_Malloc`, `Libc_Free` |
| [libc_125660.c](libc_125660.c) | Both games | `_mbtowc_r` |
| [libc_127158.c](libc_127158.c) | Both games | `Newlib_Ratio` |
| [libc_127228.c](libc_127228.c) | Both games | `Newlib_OpenR` |
| [locale.c](locale.c) | Both games | `_setlocale_r`, `_localeconv_r`, `setlocale`, `localeconv` |
| [locale_f2.c](locale_f2.c) | File 2 only | `_findenv` |
| [locale_1_f2.c](locale_1_f2.c) | File 2 only | `setlocale` |
| [lseekr_f2.c](lseekr_f2.c) | File 2 only | `_lseek_r` |
| [lseekr_1_f2.c](lseekr_1_f2.c) | File 2 only | `_lseek_r` |
| [mallocr.c](mallocr.c) | Both games | `_malloc_r` |
| [mallocr_2.c](mallocr_2.c) | Both games | `malloc_extend_top` |
| [memcpy.c](memcpy.c) | Both games | `memcpy` |
| [mlock_f2.c](mlock_f2.c) | File 2 only | `__malloc_lock`, `__malloc_unlock` |
| [mprec.c](mprec.c) | Both games | `_ulp` |
| [mprec_2.c](mprec_2.c) | Both games |  |
| [newlib_2.c](newlib_2.c) | Both games | `memchr`, `memmove` |
| [newlib_3.c](newlib_3.c) | Both games | `strchr`, `strcmp`, `strncpy` |
| [newlib_8.c](newlib_8.c) | Both games | `func_0019F6E8` |
| [newlib_9.c](newlib_9.c) | Both games |  |
| [newlib_fclose_0011B380.c](newlib_fclose_0011B380.c) | Both games | `func_0011B380` |
| [printf.c](printf.c) | Both games | `_printf_r`, `printf` |
| [qsort.c](qsort.c) | Both games | `swapfunc`, `med3`, `qsort` |
| [rand.c](rand.c) | Both games | `srand` |
| [rand_2.c](rand_2.c) | Both games |  |
| [readr_f2.c](readr_f2.c) | File 2 only | `_read_r` |
| [reallocr.c](reallocr.c) | Both games | `_realloc_r` |
| [refill.c](refill.c) | Both games |  |
| [s_atan.c](s_atan.c) | Both games | `atan` |
| [sf_atan_tables.c](sf_atan_tables.c) | Both games |  |
| [sf_scalbn.c](sf_scalbn.c) | Both games |  |
| [signal_reg.c](signal_reg.c) | US and PAL only | `_init_signal_r`, `_signal_r`, `_raise_r`, `__sigtramp_r`, `raise` and 5 more |
| [sprintf.c](sprintf.c) | Both games | `_sprintf_r`, `sprintf` |
| [sscanf_0_eofread.c](sscanf_0_eofread.c) | Both games | `eofread` |
| [sscanf_0_sscanf.c](sscanf_0_sscanf.c) | Both games | `sscanf` |
| [stdio.c](stdio.c) | Both games | `__sread`, `__swrite`, `__sseek`, `__sclose` |
| [strcasecmp.c](strcasecmp.c) | Both games | `strcasecmp` |
| [strcspn.c](strcspn.c) | Both games | `strcspn` |
| [strtod.c](strtod.c) | Both games | `strtod`, `strtodf` |
| [strtod_r.c](strtod_r.c) | Both games |  |
| [strtok.c](strtok.c) | Both games | `strtok` |
| [strtol.c](strtol.c) | Both games | `strtol` |
| [strtol_1.c](strtol_1.c) | Both games | `strtol` |
| [strtol_2.c](strtol_2.c) | Both games |  |
| [strtoul.c](strtoul.c) | Both games |  |
| [strupr.c](strupr.c) | Both games | `strupr` |
| [ungetc.c](ungetc.c) | Both games | `__submore`, `ungetc` |
| [vfprintf.c](vfprintf.c) | Both games | `__sprint`, `__sbprintf`, `vfprintf`, `exponent` |
| [vfprintf_r.c](vfprintf_r.c) | Both games | `_vfprintf_r`, `cvt` |
| [vfscanf.c](vfscanf.c) | Both games | `__sccl` |

Made by `tools/signs.py`.
