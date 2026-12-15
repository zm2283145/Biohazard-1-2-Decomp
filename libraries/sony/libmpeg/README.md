# Libmpeg

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libmpeg**

**This folder:** Sony's MPEG video.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [_pictureData_f2.c](_pictureData_f2.c) | File 2 only | `_pictureData` |
| [_sceMpegError_f2.c](_sceMpegError_f2.c) | File 2 only | `func_0010BD90` |
| [_sceMpegError1_f2.c](_sceMpegError1_f2.c) | File 2 only | `_sceMpegError1` |
| [_slice0_f2.c](_slice0_f2.c) | File 2 only | `_slice0` |
| [csc.c](csc.c) | Both games | `_sprClear`, `_doCSC`, `_doCSC2`, `_cscStoreImage` |
| [csc_1.c](csc_1.c) | Both games | `_dmaRefImage` |
| [csc_port.c](csc_port.c) | Both games | `_ch3dmaCSC`, `_ch4dma` |
| [error.c](error.c) | Both games | `_ErrMessage`, `_sceMpegError1`, `_sceMpegError` |
| [ext.c](ext.c) | Both games | `_nextStartCode`, `_sliceHeader`, `_sceMpegNextHeader`, `_pictureHeader`, `_pictureCodingExtension` and 6 more |
| [ext_1.c](ext_1.c) | Both games | `_extensionAndUserData` |
| [func_0010B488.c](func_0010B488.c) | Both games | `ChangeGP_B488`, `SetGP_B488`, `_dispatchMpegCallback` |
| [func_0010B690.c](func_0010B690.c) | Both games | `_getpic` |
| [func_0010C2D8.c](func_0010C2D8.c) | Both games | `_initRefImages` |
| [func_00109150.c](func_00109150.c) | Both games | `_getPtsDtsFlags` |
| [mpc.c](mpc.c) | Both games | `_motionCompensation`, `_getAllRefs`, `_getRef0`, `_doMC`, `_ipuSetMpeg1` and 19 more |
| [mpc_2.c](mpc_2.c) | Both games | `_copyAddRefImage` |
| [mpc_port.c](mpc_port.c) | Both games | `_rix_000`, `_ri0_000`, `_rix_001`, `_ri0_001`, `_rix_010` and 11 more |
| [mpeg.c](mpeg.c) | Both games | `sceMpegInit`, `sceMpegCreate`, `sceMpegDelete`, `sceMpegAddBs`, `sceMpegGetPicture` and 33 more |
| [output.c](output.c) | Both games | `_checkImageBuffer`, `_cpr8`, `_endPicture`, `_outputFrame`, `_outputFieldPair` |
| [picture.c](picture.c) | Both games | `_decPicture`, `_sceMpegOutputFrame`, `_updateRefImage` |
| [sendipu.c](sendipu.c) | Both games | `_sendDataToIPU` |
| [sequence.c](sequence.c) | Both games | `_setPictureSize`, `_sequenceHeader`, `_initSeq`, `_loadQuantMatrix`, `_sequenceExtension` and 7 more |

Made by `tools/signs.py`.
