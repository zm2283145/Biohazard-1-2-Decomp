# Libscf

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libscf**

**This folder:** The console's own settings: language, clock.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [lgaud_326080.c](lgaud_326080.c) | Both games | `GetRomName`, `sceScfGetLanguage` |
| [lgaud_326190.c](lgaud_326190.c) | Both games | `sceScfSetT10kConfig` |
| [lgaud_326230.c](lgaud_326230.c) | Both games | `sceScfGetTimeZone`, `sceScfGetDateNotation`, `sceScfGetSummerTime`, `sceScfGetTimeNotation` |
| [lgaud_326590.c](lgaud_326590.c) | Both games | `subdate`, `addhour`, `subhour` |
| [libscf_f2.c](libscf_f2.c) | File 2 only | `sceScfGetAspect`, `sceScfGetSpdif`, `sceScfGetLocalTimefromRTC` |
| [sceScfGetGMTfromRTC.c](sceScfGetGMTfromRTC.c) | Both games | `sceScfGetGMTfromRTC` |

Made by `tools/signs.py`.
