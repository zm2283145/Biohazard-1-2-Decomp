# Unidentified

**You are in:** [start](../README.md) > [libraries](..) > **unidentified**

**This folder:** Library functions whose maker is not known.

Built into the main executable, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_insdnas/](copy_in_insdnas) | The copy of this library that is built into the disc check installer (File 2) | 1 |
| [copy_in_netdnas/](copy_in_netdnas) | The copy of this library that is built into NETDNAS.BIN | 5 |

## Files here

| File | Game | Functions |
|---|---|---|
| [003b66c0.c](003b66c0.c) | Both games | `func_003B7C08` |
| [func_00BCF860.c](func_00BCF860.c) | Both games | `func_001A8BA0` |
| [func_00CEFEB0.c](func_00CEFEB0.c) | Both games | `func_001A83F0` |
| [func_002B6A00_f2.c](func_002B6A00_f2.c) | File 2 only | `func_002B6A00` |
| [func_002B6318_f2.c](func_002B6318_f2.c) | File 2 only | `func_002B6318` |
| [func_002B6448_f2.c](func_002B6448_f2.c) | File 2 only | `func_002B6448` |
| [func_002BB188_f1.c](func_002BB188_f1.c) | File 1 only | `func_002BB188` |
| [func_002BB188_f2.c](func_002BB188_f2.c) | File 2 only | `func_002BB188` |
| [func_002BB358_f2.c](func_002BB358_f2.c) | File 2 only | `func_002BB358` |
| [func_002BB520_f1.c](func_002BB520_f1.c) | File 1 only | `SyncDma` |
| [func_0017E600.c](func_0017E600.c) | Both games | `release_scene_model_motion_caches_and_mode3_service_candidate` |
| [func_0017E600_1_f1.c](func_0017E600_1_f1.c) | File 1 only | `release_global_character_additional_and_scene_motion_stores_candidate` |
| [nh9_a_f2.c](nh9_a_f2.c) | File 2 only | `SdrGetStateSend` |
| [scriptBase_4.c](scriptBase_4.c) | Both games | `merge_flush_func_003D7590`, `merge_flush_func_003D75C0`, `merge_flush_func_003D75E0`, `SD_Alloc_003D76D0`, `merge_flush_func_003D76D0` and 31 more |

Made by `tools/signs.py`.
