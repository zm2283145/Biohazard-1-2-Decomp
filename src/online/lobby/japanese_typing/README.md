# Japanese typing

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **japanese typing**

**This folder:** Turning typed letters into Japanese.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [kanji_candidates.c](kanji_candidates.c)

| Function | What it does |
|---|---|
| `yn_kouho_work_set` | Makes candidate line `line` the symbol number first + line, for choosing a symbol |
| `yn_kigou_inbuf_set` | For a symbol: copies the candidate chosen into the current clause and into the typed text |
| `Set_KouhoTableSub` | Fills the three candidate lines from entry start on: forwards (rev 0) or backwards through the dictionary |
| `Set_KouhoTable` | Fills the first candidate lines of a new conversion |
| `cmd_prev_kouho` | Steps to the previous candidate, turning the page of three when it leaves it, and copies it out |
| `cmd_next_kouho` | Steps to the next candidate, turning the page of three when it leaves it, and copies it out |
| `cmd_prev_bun` | Goes back to the previous clause: settles the current one, converts the previous one again and cuts it off the text before |
| `cmd_next_bun` | Goes on to the next clause: settles the current one, adds it to the text before and converts the next |
| `sk_zenkaku_ck` | Whether the keyboard's current board types full-width characters, from a table of one byte per board |

### [symbol_cand_tables_f1.c](symbol_cand_tables_f1.c)

**File 1 only.**

### [symbol_cand_tables_f2.c](symbol_cand_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
