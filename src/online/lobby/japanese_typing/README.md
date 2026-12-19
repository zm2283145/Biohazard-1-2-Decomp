# Japanese typing

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **japanese typing**

**This folder:** Turning typed letters into Japanese.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [kana_conversion.c](kana_conversion.c)

| Function | What it does |
|---|---|
| `sk_conv_init` | sk_conv_init: soft keyboard, conversion init |
| `cmd_henkan` | cmd_henkan: command, henkan (convert) |
| `cmd_muhenkan` | cmd_muhenkan: command, muhenkan (no conversion) |
| `handle_convert_key` | handle_convert_key: handle the convert key |
| `kbd_yn_kigou_kakutei` | kbd_yn_kigou_kakutei: keyboard, symbol settle (kakutei = settle) |
| `kata_kouho_set` | Runs after every change to the clause (conversion start, revert to hiragana, clause move) |
| `get_kouho_suu` | get_kouho_suu: get kouho (candidate) count |

### [kanji_candidates.c](kanji_candidates.c)

| Function | What it does |
|---|---|
| `kouhogun_table_set` | kouhogun_table_set: kouhogun (the set of candidates), table set |
| `yn_kouho_work_set` | yn_kouho_work_set: yn_ (symbol board) candidate work set |
| `yn_kigou_inbuf_set` | yn_kigou_inbuf_set: yn_ (symbol board) kigou (symbol), input buffer set |
| `load_page_of_choices` | load_page_of_choices: loads one page of the candidate choices |
| `load_first_page_of_choices` | load_first_page_of_choices: loads the first page of the candidate choices |
| `cmd_prev_kouho` | cmd_prev_kouho: command, previous kouho (candidate) |
| `cmd_next_kouho` | cmd_next_kouho: command, next kouho (candidate) |
| `cmd_prev_bun` | cmd_prev_bun: command, previous bun (clause) |
| `cmd_next_bun` | cmd_next_bun: command, next bun (clause) |
| `sk_zenkaku_ck` | sk_zenkaku_ck: soft keyboard, zenkaku (full-width) check |

### [symbol_cand_tables_f1.c](symbol_cand_tables_f1.c)

**File 1 only.**

### [symbol_cand_tables_f2.c](symbol_cand_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
