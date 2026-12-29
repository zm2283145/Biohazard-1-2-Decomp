# Netgui

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **netgui**

**This folder:** Sony's network settings screens and network configuration library (netcnfif).

Built into the main executable, NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_main/](copy_in_main) | The copy of this library that is built into the main executable | 5 |

## Files here

| File | Game | Functions |
|---|---|---|
| [callback_reg.c](callback_reg.c) | US and PAL only | `sce_callback_function` |
| [func_002D9D28.c](func_002D9D28.c) | Both games | `func_002D9D28` |
| [func_002D9D68.c](func_002D9D68.c) | Both games | `func_002D9D68` |
| [func_002D9E30.c](func_002D9E30.c) | Both games | `func_002D9E30` |
| [func_002DA6B0.c](func_002DA6B0.c) | Both games | `func_002DA6B0` |
| [func_002DA8F8.c](func_002DA8F8.c) | Both games | `func_002DA8F8` |
| [func_002DA9C0.c](func_002DA9C0.c) | Both games | `func_002DA9C0` |
| [func_002DA508_f1.c](func_002DA508_f1.c) | File 1 only | `func_002DA508` |
| [func_002DA590.c](func_002DA590.c) | Both games | `func_002DA590` |
| [func_002DA630.c](func_002DA630.c) | Both games | `func_002DA630` |
| [func_002DA838_f1.c](func_002DA838_f1.c) | File 1 only | `func_002DA838` |
| [func_002DA938.c](func_002DA938.c) | Both games | `sceNetcnfifFreeWorkarea` |
| [func_002DAAE8.c](func_002DAAE8.c) | Both games | `func_002DAAE8` |
| [func_002DAC08.c](func_002DAC08.c) | Both games | `func_002DAC08` |
| [func_002DAC60.c](func_002DAC60.c) | Both games | `sceNetcnfifDataInit` |
| [func_002DACD8.c](func_002DACD8.c) | Both games | `func_002DACD8` |
| [func_002DAFD0.c](func_002DAFD0.c) | Both games | `func_002DAFD0` |
| [func_002DB028.c](func_002DB028.c) | Both games | `func_002DB028` |
| [netifmc2_reg.c](netifmc2_reg.c) | US and PAL only | `initialize_mc2_socket`, `create_mc2_socket`, `delete_mc2_socket`, `my_open`, `my_read` and 2 more |

Made by `tools/signs.py`.
