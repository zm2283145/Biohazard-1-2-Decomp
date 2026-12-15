# Libusbkb

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libusbkb**

**This folder:** USB keyboards.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_0019A518.c](func_0019A518.c) | Both games | `func_0019A518` |
| [func_00197FE0.c](func_00197FE0.c) | Both games | `func_00197FE0` |
| [func_00223B90.c](func_00223B90.c) | Both games | `push_repbuf` |
| [func_00223DB8.c](func_00223DB8.c) | Both games | `sceUsbKbCnvRawCode` |
| [func_001993B8.c](func_001993B8.c) | Both games | `func_001993B8` |
| [func_001994E0.c](func_001994E0.c) | Both games | `func_001994E0` |
| [func_001995A0.c](func_001995A0.c) | Both games | `func_001995A0` |
| [func_00198030.c](func_00198030.c) | Both games | `func_00198030` |
| [func_00198768.c](func_00198768.c) | Both games | `func_00198768` |
| [func_00199430.c](func_00199430.c) | Both games | `copy_scratchpad_render_vectors` |
| [libusbkb.c](libusbkb.c) | Both games | `sceUsbKbEnd`, `sceUsbKbGetInfo`, `sceUsbKbRead`, `sceUsbKbGetLocation`, `sceUsbKbSetLEDStatus` and 1 more |
| [libusbkb_f2.c](libusbkb_f2.c) | File 2 only | `sceUsbKbSetCodeType` |
| [libusbkb_1.c](libusbkb_1.c) | Both games | `sceUsbKbInit` |
| [usbkb_3.c](usbkb_3.c) | Both games | `sceUsbKbSetRepeat` |
| [usbkb_5.c](usbkb_5.c) | Both games | `sceUsbKbSync`, `rpccall_end`, `SetResult`, `vblank_e_handler` |
| [usbkb_6.c](usbkb_6.c) | Both games | `SetResult_GetInfo`, `SetResult_SetLEDStatus`, `SetResult_SetLEDMode`, `clear_repbuf` |
| [usbkb_6_scan.c](usbkb_6_scan.c) | Both games | `SetResult_Read` |
| [usbkb_7.c](usbkb_7.c) | Both games | `pop_repbuf`, `cnv_keycode` |
| [usbkb_8.c](usbkb_8.c) | Both games | `cnv_keypad`, `sceUsbKbSetReadMode` |
| [usbkb_8_1.c](usbkb_8_1.c) | Both games | `sceUsbKbClearRbuf` |
| [usbkb_9_f2.c](usbkb_9_f2.c) | File 2 only | `SetResult_SetLEDStatus`, `SetResult_SetLEDMode` |
| [usbkb_10_f2.c](usbkb_10_f2.c) | File 2 only | `SetResult_Read` |

Made by `tools/signs.py`.
