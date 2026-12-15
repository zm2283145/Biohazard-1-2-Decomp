# Zlib

**You are in:** [start](../../README.md) > [libraries](../..) > [open source](..) > **zlib**

**This folder:** zlib: unpacking compressed data, for the lobby's PNG pictures.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [infblock.c](infblock.c) | Both games | `inflate_blocks_reset` |
| [infcodes.c](infcodes.c) | Both games | `inflate_codes` |
| [inflate.c](inflate.c) | Both games | `inflate_blocks_new`, `inflate_blocks`, `inflate_blocks_free`, `inflate_codes_new`, `inflate_codes_free` and 7 more |
| [inftrees.c](inftrees.c) | Both games | `inflate_trees_fixed` |
| [infutil.c](infutil.c) | Both games | `inflate_flush`, `adler32` |

Made by `tools/signs.py`.
