# Libmc2

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libmc2**

**This folder:** Memory cards, the second library, with its file system.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_002B4D08_f1.c](func_002B4D08_f1.c) | File 1 only | `sceMc2Init` |
| [func_002B4E50.c](func_002B4E50.c) | Both games | `sceMc2End` |
| [func_002B4F10.c](func_002B4F10.c) | Both games | `sceMc2CreateSocket` |
| [func_002B4FA8.c](func_002B4FA8.c) | Both games | `sceMc2DeleteSocket` |
| [func_002B5EA8_f1.c](func_002B5EA8_f1.c) | File 1 only | `sceMc2Sync2` |
| [func_002B5EA8_f2.c](func_002B5EA8_f2.c) | File 2 only | `sceMc2Sync2` |
| [func_002B5F48.c](func_002B5F48.c) | Both games | `sceMc2CheckAsync`, `sceMc2WaitAsync` |
| [func_002B6B28_f1.c](func_002B6B28_f1.c) | File 1 only | `_sceMcFatFlushFatCache` |
| [func_002B6B28_f2.c](func_002B6B28_f2.c) | File 2 only | `_sceMcFatFlushFatCache` |
| [func_002B6BB0_f1.c](func_002B6BB0_f1.c) | File 1 only | `_sceMcFatReadFatData` |
| [func_002B6D20_f1.c](func_002B6D20_f1.c) | File 1 only | `_sceMcFatGetNextClust` |
| [func_002B6D60_f1.c](func_002B6D60_f1.c) | File 1 only | `_sceMcFatWriteFatData` |
| [func_002B6D60_f2.c](func_002B6D60_f2.c) | File 2 only | `_sceMcFatWriteFatData` |
| [func_002B6FF0_f2.c](func_002B6FF0_f2.c) | File 2 only | `_sceMcFatGetFreeClustSize` |
| [func_002B9F10_f2.c](func_002B9F10_f2.c) | File 2 only | `func_002B9F10` |
| [func_002B51E0.c](func_002B51E0.c) | Both games | `sceMc2GetInfoAsync` |
| [func_002B56E0.c](func_002B56E0.c) | Both games | `sceMc2GetDirAsync` |
| [func_002B69A0_f1.c](func_002B69A0_f1.c) | File 1 only | `_sceMcFatInit` |
| [func_002B69A0_f2.c](func_002B69A0_f2.c) | File 2 only | `_sceMcFatInit` |
| [func_002B84E0_f1.c](func_002B84E0_f1.c) | File 1 only | `_sceMcFatSearchFile` |
| [func_002B96D0_f1.c](func_002B96D0_f1.c) | File 1 only | `_sceMcFatReadFile` |
| [func_002B96D0_f2.c](func_002B96D0_f2.c) | File 2 only | `_sceMcFatReadFile` |
| [func_002B5000.c](func_002B5000.c) | Both games | `sceMc2SearchSocket` |
| [func_002B5070_f1.c](func_002B5070_f1.c) | File 1 only | `sceMc2ChangeThreadPriority` |
| [func_002B5070_f2.c](func_002B5070_f2.c) | File 2 only | `sceMc2ChangeThreadPriority` |
| [func_002B5070_1_f1.c](func_002B5070_1_f1.c) | File 1 only | `sceMc2ChangeThreadPriority` |
| [func_002B5070_1_f2.c](func_002B5070_1_f2.c) | File 2 only | `sceMc2ChangeThreadPriority` |
| [func_002B6258_f1.c](func_002B6258_f1.c) | File 1 only | `sceMc2Chmod` |
| [func_002B6258_f2.c](func_002B6258_f2.c) | File 2 only | `sceMc2Chmod` |
| [func_002B6258_1.c](func_002B6258_1.c) | Both games | `sceMc2WriteFile`, `sceMc2CreateFile`, `sceMc2Delete`, `sceMc2Rename`, `sceMc2Mkdir` and 6 more |
| [func_002B6258_1_f2.c](func_002B6258_1_f2.c) | File 2 only | `sceMc2GetInfo`, `func_00181E68`, `func_00181EA8`, `sceMc2ReadFile`, `func_00181F28` and 6 more |
| [func_002B7360_f1.c](func_002B7360_f1.c) | File 1 only | `_sceMcFatGetInfo` |
| [func_002B8070_f1.c](func_002B8070_f1.c) | File 1 only | `_sceMcFatUnFormat` |
| [func_002B8070_f2.c](func_002B8070_f2.c) | File 2 only | `_sceMcFatUnFormat` |
| [func_002BA9E8_f1.c](func_002BA9E8_f1.c) | File 1 only | `_sceMcpInit` |
| [func_002BA110_f1.c](func_002BA110_f1.c) | File 1 only | `_sceMcFatChDir` |
| [func_002BA110_f2.c](func_002BA110_f2.c) | File 2 only | `_sceMcFatChDir` |
| [func_002BA220_f1.c](func_002BA220_f1.c) | File 1 only | `_sceMcFatGetDir` |
| [func_002BA790_f1.c](func_002BA790_f1.c) | File 1 only | `_sceMcFatRename` |
| [func_002BA790_f2.c](func_002BA790_f2.c) | File 2 only | `_sceMcFatRename` |
| [func_002BAA68_f1.c](func_002BAA68_f1.c) | File 1 only | `_sceMcpReadSysInfo` |
| [func_002BAA68_f2.c](func_002BAA68_f2.c) | File 2 only | `_sceMcpReadSysInfo` |
| [func_002BAB88_f1.c](func_002BAB88_f1.c) | File 1 only | `_sceMcpWriteSysInfo` |
| [func_002BAB88_f2.c](func_002BAB88_f2.c) | File 2 only | `_sceMcpWriteSysInfo` |
| [func_002BADC0_f1.c](func_002BADC0_f1.c) | File 1 only | `_sceMcpWriteUserClustOnCache` |
| [func_002BADC0_f2.c](func_002BADC0_f2.c) | File 2 only | `_sceMcpWriteUserClustOnCache` |
| [func_002BB7C8_f1.c](func_002BB7C8_f1.c) | File 1 only | `_sceMcCoreCreateSocket` |
| [func_002BB8C8_f1.c](func_002BB8C8_f1.c) | File 1 only | `_sceMcCoreDeleteSocket` |
| [func_002BB8C8_f2.c](func_002BB8C8_f2.c) | File 2 only | `_sceMcCoreDeleteSocket` |
| [func_002BB9C8_f1.c](func_002BB9C8_f1.c) | File 1 only | `_sceMcCoreGetCardSpec` |
| [func_002BB660.c](func_002BB660.c) | Both games | `sceMc2SifCallback` |
| [func_002BB690_f1.c](func_002BB690_f1.c) | File 1 only | `_sceMcCoreInit` |
| [func_002BB738_f1.c](func_002BB738_f1.c) | File 1 only | `_sceMcCoreEnd` |
| [func_002BB928_f1.c](func_002BB928_f1.c) | File 1 only | `_sceMcCoreChangeSocketTypeDbc2Mc` |
| [func_002BB928_f2.c](func_002BB928_f2.c) | File 2 only | `_sceMcCoreChangeSocketTypeDbc2Mc` |
| [func_002BBD00_f1.c](func_002BBD00_f1.c) | File 1 only | `_sceMcCoreCheckNewCard` |
| [func_002BBE18_f1.c](func_002BBE18_f1.c) | File 1 only | `_sceMcCoreWriteBack` |
| [func_002BBF98_f1.c](func_002BBF98_f1.c) | File 1 only | `_sceMcCoreReadClock` |
| [func_002BC0C8_f1.c](func_002BC0C8_f1.c) | File 1 only | `_sceMcCoreReadPage2` |
| [func_002BC2D8_f1.c](func_002BC2D8_f1.c) | File 1 only | `_sceMcCoreWritePage` |
| [func_002BC4A0_f1.c](func_002BC4A0_f1.c) | File 1 only | `_sceMcCoreWriteSameData` |
| [func_002BC620_f1.c](func_002BC620_f1.c) | File 1 only | `_sceMcCoreBlockErase` |
| [libmc2_00181B18_f2.c](libmc2_00181B18_f2.c) | File 2 only | `func_00181B18` |
| [libmc2_00187F80_f2.c](libmc2_00187F80_f2.c) | File 2 only | `func_00187F80` |
| [libmc2_00188138_f2.c](libmc2_00188138_f2.c) | File 2 only | `func_00188138` |
| [libmc2_own_f2.c](libmc2_own_f2.c) | File 2 only | `sceMc2CheckAsync`, `func_00181E00`, `func_00187838`, `func_00187860`, `func_001886C0` and 46 more |
| [mc2_async_reg.c](mc2_async_reg.c) | US and PAL only | `sceMc2SearchFileAsync`, `sceMc2ReadFileAsync`, `sceMc2WriteFileAsync`, `sceMc2CreateFileAsync`, `sceMc2DeleteAsync` and 5 more |
| [mc2fat_f2.c](mc2fat_f2.c) | File 2 only | `_sceMcFatGetNextClust` |
| [run6_donor_mc2fat_f1.c](run6_donor_mc2fat_f1.c) | File 1 only | `bcd_to_int`, `_sceMcFatGetFreeClust`, `_sceMcFatGetFreeClustSize`, `_make_path`, `_sceMcFatFormat` and 2 more |
| [run6_lib_mc2_f2.c](run6_lib_mc2_f2.c) | File 2 only | `func_00180848`, `sceMc2End`, `sceMc2CreateSocket`, `sceMc2DeleteSocket`, `sceMc2SearchSocket` and 11 more |

Made by `tools/signs.py`.
