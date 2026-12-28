# Moving data tables into the files that use them

These are the working scripts behind the data linking of the two Japanese games. They are rough: they were written for
one job, they are not tested on other setups, and they are on this branch only. `docs/JP_DATA_LINKING_HANDOFF.md` on
`main` says what is done and what is left.

## Setting up

1. Copy this folder to `linkdata`, **next to** your clone, not inside it. The scripts look for `../linkdata` and must be
   run from the clone's top folder.
2. `pip install pycparser` in the clone's environment (`.venv`).
3. Build once, with all 19 programs OK, then `python tools/bytematch.py build`. The scripts read `build/`.
4. Commit before you start. `strip.py`, `remake2.py` and `giveback.py` compare with the last commit, so keep moved tables
   uncommitted until they build.

`clean.sh` and `reg.sh` hold this PC's folder names. Change them first.

## One round

| Step | What it does |
|---|---|
| `own2.py` | Reads the linked programs and writes who uses each table (`own_<disc>.pickle`, `byaddr_<disc>.txt`) |
| `order.py --write` | Adds owners from the order the linker placed tables in (`owners.json`) |
| `stem.py` | Adds owners for tables named after one file |
| `move.py --jobs N` | Moves each table into its owner, and keeps it only if the file's code compiles the same. Writes `moved.json`. `--only REGEX` limits it to some files. `BUD=90` in the environment is the seconds allowed per file |
| `finish.sh` | Cuts the moved tables out of the data files, repairs names and symbol lists, then builds |
| `giveback.py` | Returns moved tables that nothing defines correctly. It should report 0. It rewrites data files from the last commit, so redo hand edits after it |
| `dedupe.py [--write]` | By address: cuts tables that two files now define, and reports any table that got lost |
| `pbm.py` | Builds all 19 programs side by side (`PB` programs at once, `BUILD_JOBS` each) |
| `left.py`, `why2.py`, `fails2.py N LEN` | What is left, why, and why moves failed |
| `evidence.py OUT` | Writes the lists of tables that are left |

Other useful ones: `join.py --write` (rejoins tables that were cut in two), `usename.py --write` (gives a table the name
the code uses), `split2.py --write` (splits a block that holds several tables), `dnasdup.py --write` (netdnas links its own
copy of the RSA files, so a table moved there may exist twice), `putback.py` (undoes moves with weak evidence).

`move.py` has a `HOLD` pattern of files that other people were working in. Empty it if nobody is.

## The stopped batch

`moved_13.json` is the result of the last `move.py` run: 41,849 bytes over both games that compiled unchanged in their
new file. **It is a list, not finished source.** Applied as it was, it left four or five programs that did not build, so
the source changes were dropped. Run the round again to get them back. What went wrong, so you can expect it:

- `notowned.json` lists 30 tables whose only evidence was a reference to the middle of the table. `move.py` now skips them.
- `D_0071D260` was moved without its neighbour `D_0071D2C0`, and they overlapped in netdnas.
- Tables that both a File 1 name and a File 2 name point to were defined twice. `dedupe.py` finds them.
- Leave out `dvci.c`, `htci.c`, `vfprintf_r.c`, `crypto_access.c` and `getenv_r.c`. Moves into them did not work.

## Lists

`evidence/<disc>_tables_left.tsv` has one row per table that is still in a data-only file. The `state` column:

| State | Meaning |
|---|---|
| `ready` | Moved in the stopped batch with the code unchanged. Do these first |
| `ready to try` | Has one owner, not tried yet |
| `failed` | Has one owner, but the move failed. The note says why |
| `held` | The owner was in use by another thread |
| `shared` | Several files use it. The note names them |
| `other program` | Only another program's code uses it |
| `weak` | Only the middle of the table is referenced |
| `no user` | No reference was found |
