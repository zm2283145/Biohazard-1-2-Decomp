# File 1, File 2 and regional handoff (2026-12-27)

This note records where the Japanese File 1 (`SLPM_654.28`), Japanese File 2 (`SLPM_656.92`), US and PAL builds stand on `main` (`d45f7f1d8`), what blocks the single remaining Japanese function, and the highest-yield regional tasks next.

## Current state across all seven retail discs

- **Japanese File 1 (`SLPM_654.28`)**: **`14,473 / 14,474` (`100.0%`, `1` left)** — all 8 non-`game` modules (`main`, `netwk`, `nethttp`, `single`, `submain`, `demo`, `netaq`, `netdnas`) are at **`100.0%` (`0` left)**. ByteMatch: **`99.98%` Code / `99.99%` Functions (`16,118 / 16,119`) / `99.55%` Fully linked** (`79.96%` Data).
- **Japanese File 2 (`SLPM_656.92`)**: **`15,454 / 15,455` (`100.0%`, `1` left)** — all 9 non-`game` modules (`main`, `netwk`, `nethttp`, `single`, `submain`, `demo`, `netaq`, `netdnas`, `insdnas`) are at **`100.0%` (`0` left)**. ByteMatch: **`99.98%` Code / `99.99%` Functions (`17,382 / 17,383`) / `99.82%` Fully linked** (`81.10%` Data).
- **US and PAL regional builds (`d45f7f1d8`, plus incoming `*_reg.c` SDK donors)**:
  - `SLES_515.89` (PAL File 1): `8,917 / 9,926` (`89.8%` overall; ~`8,920` / `89.9%` with `*_reg.c`), `4,125` gameplay (`91.0%`, `407` left)
  - `SLUS_207.65_v1.01` (US File 1 v1.01): `12,909 / 14,659` (`88.1%` overall; ~`12,922` / `88.2%` with `*_reg.c`), `4,315` gameplay (`94.7%`, `244` left)
  - `SLUS_207.65_v2.00` (US File 1 v2.00): `12,777 / 14,669` (`87.1%` overall; ~`12,792` / `87.2%` with `*_reg.c`), `4,309` gameplay (`94.5%`, `250` left)
  - `SLUS_209.84` (US File 2): `13,189 / 15,710` (`84.0%` overall; ~`13,200` with `*_reg.c`), `4,810` gameplay (`91.4%`, `455` left)
  - `SLES_533.19` (PAL File 2): `11,965 / 15,339` (`78.0%` overall; ~`12,003` / `78.3%` with `*_reg.c`), `4,473` gameplay (`84.9%`, `796` left)

## Sole remaining Japanese function: `func_00605140` (`0x00605140` F1 / `0x006137F0` F2)

`func_00605140` (`Enemy_RaiseInterest` in `src/game/enemies/targeting/targeting.c`) matches `209 / 211` words in both Japanese games. Only `+0x4C` and `+0x68` swap (`daddu $s3, $a1, $zero` vs `mov.s $f20, $f12` in `bgez`'s delay slot).

**Binary-oracle root cause in `mwcps2-3.0b52-030722` (`mwccps2.exe`):**
1. `score *= 1.5` in the second half (`0x00605348..0x006053B4`) emits `jal litodp` / `jal dpmul` / `jal dptoli`. In `mwccps2.exe` (`0x4bb080`), `jal` (`opcode 0x3c`) attaches a leftover 32-bit MIPS phantom `USE $a1` (`r5`), putting `$a1` into `BB0->live_out` (`initial use_count = 2`).
2. Pre-RA (`0x4c4140` -> `0x4c3630`) scores ready register copies as `16 - (1 + W if last_use_and_not_live_out(src) else 0) + (W if used_or_live_out(dst) else 0)`. `$a0, $t0, $t1, $f12` score `15`, while `$a1` (`target`) scores `17`, ordering Pre-RA `[s4, s2, s1, f20, ..., s3]`.
3. Post-RA (`0x4c4200`, `POST_RA_VTBL[7] = 0x4c2790`) gives `swc1 $f20 -> mov.s $f20` a 3-cycle WAR latency (`earliest_ready = cycle(swc1) + 3`). With `(s32)(dist << 1) / D_006FB4A0[a]` (the LHS `(s32)` cast is required for retail's `div $zero, $a2, $a0`; omitting it evaluates `D_006FB4A0[a]` first and emits `div $zero, $a0, $a2` with 14 diffs), `swc1 $f20` issues at `+0x34` (Cycle 6), making `mov.s $f20` ready at Cycle 9 (`<= 10`) ahead of `daddu $s3, $a1`.
4. Already tested and ruled out: all 14 `mwcps2-*` builds (`2.4` through `3.0.1b103`), 20 flag sets (`-O4,p`, `-O3,s`, `-sym on`, `-inline *`, `-sdatathreshold *`, `-fp single`, `-opt *`, `-lang=c`), the full 5-file retail `targeting` TU (`0x006030A0..0x00605690`) with `static` `func_00605490` and preceding `double` soft-float helpers (the mechanism that solved `Crowd_DebugMoveFigure` `0x00663560` in `52d257aad`), and 150+ BB0/tail/local/parameter/cast AST permutations.

## High-yield regional roadmap

### 1. US and PAL File 1 gameplay Wave 5
- **Both US and PAL File 1**:
  - `src/menus/inventory_map_and_files/map_doors_draw.c:46` (`Map_DrawDoors`, 673i): replace literal `*(u8 *)VER(0x3065D5, 0x3137F5)` with `extern u8 D_003065D5[], D_003137F5[];` and `*(u8 *)VER_LABEL(D_003065D5, D_003137F5)` (as in `files_and_map_5.c:97`). Grep `src/` for any remaining literal `VER(0x30..., 0x31...)` / `VER(0x48..., 0x49...)` addresses.
  - `src/menus/inventory_map_and_files/files_and_map_9_f1.c` (`place_inventory_cursor`, 272i): wrap `0x3109` (`MENU_AT`), `0x98` (`INVCELL_EXTRA`) and storage offsets.
  - `src/menus/inventory_map_and_files/files_and_map_13_f1.c` (`func_006AB9D0` and `copy_special_item_description`, 20i each): item description stride `0x108` (+4/+0x18) JP vs `0x100` (+4/+0x2E) US (`JP_WEST`).
  - `src/game/not_sorted_yet/not_sorted_yet_12.c`: split the two intra-TU regional copies of `D_00239D7C` (`spawn_linked_effects_72_73_74` vs `tick_upward_falling_pose_work`).
  - `tools/us_gameplay.py` `action_data()`: allow callback pointers at non-zero word offsets inside 32–64B static structs when non-pointer words match (`D_006DAF18` `AlphaHunter_RiseAndDropIn`, `D_006DAE10` `AlphaHunter_Update`, `D_006DD8F8` `Char_HeldInLeapingJaws`, `D_006DD8A8`/`B8` `Char_HeldByLeechman`).
- **PAL File 1 (`SLES_515.89` past `90.0%+`)**:
  - Wrap `ENM(...)` / `CHR(...)` offsets in `include/thanatos_apart.h` (`0xD14`, 165i), `src/game/enemies/licker/licker_goal_and_heading_f1.c` (`0xBA3`/`0xD2C`/`0xD28`/`0xBDA`, 176i), `include/hit_sweep_f1.h` (`#else` branch `0xBA0`/`0xC94` for `Hit_SweepLine`, 747i), `src/game/scripts/scripts_24.c` (`Thanatos_ScriptedLeapAlongRoute`, 473i), `src/game/enemies/scissortail/scissortail_11.c` (`Scissortail_StepOntoWall`, 210i), `src/game/enemies/leechman/leechman_4_f1.c` (`Leechman_UseDoorAction29` 150i + `Leechman_StrikeDoor` 189i; check `Character *` cast in `Leechman_TakeHit`), `src/game/player/player_3.c` (597i across 3 functions), `src/game/player/player_25_f1.c` (`update_actor_6cf0c0_alignment...`, 235i), and `CHR(0x10E0)` / `CHR_VER(0x10E0, 0x1100)` across `files_and_map_4.c`, `files_and_map_11.c`, `scripts_15_f1.c`, `not_sorted_yet_32/34/36/51`, `queen_leech_choose.c`, and `npc_follow_through_door.c`.

### 2. PAL File 2 (`SLES_533.19`) compiler discovery and File 2 symbol aliases
- `SLES_533.19` built specific File 2 gameplay TUs with **`mwcps2-3.0b50-030527` / `mwcps2-3.0b52-030722 -O4,p`** instead of `3.0b38` (for example `motion_set_find_animation_f2.c::func_0055F9D0` matches `SLES_533.19 @ 0x5f3b80` `87/87` bit-for-bit under `3.0b50`/`3.0b52`), plus `-O2`/`-O3` on `rooms_5.c` and `scissortail_2_f2.c`.
- Adding `(mwcps2-3.0b52-030722, -O4,p)` to `pal_layouts()` / `file2_pal()` in `tools/us_gameplay.py` alongside shared non-`_f2.c` symbol-alias unification will unlock hundreds of `SLES_533.19` and `SLUS_209.84` functions.

### 3. Regional-only `*_reg.c` SDK donors (`US AND PAL ONLY`)
- `tools/folders.py` and `tools/region_objects.py` support `*_reg.c` regional donors (`signal_reg.c`, `mc2_async_reg.c`, `callback_reg.c`, `netifmc2_reg.c`).
- Next high-yield donors from `/mnt/d/Claude/syphon-filter-omega-strain-decomp/src/lib/`: `libinsck/`, `libnet/`, `libezcnf/`, `libezctl/`, plus PAL `submain` `movie.c` 50Hz/60Hz branches and Western Sega/Nokia SNAP `netwk`.

## Rules and verification

- Keep `VER()` strictly numeric (`VER_LABEL(f1, f2)` for functions/labels/fields, `ENM_VER` / `ENM` for enemy offsets, `CHR_VER` / `CHR` for character/NPC offsets).
- Full 7-disc staging order: `python configure.py f1 f2`, `python -I tools/build.py f1 f2` (`19/19 OK`), `python -I tools/functions.py --from-disc`, `python -I tools/bytematch.py build/verify/stage`, `python -I tools/region_objects.py` (before `us_gameplay.py`), `python -I tools/us_gameplay.py --all-regions`, `python -I tools/region_progress.py --stage-us --stage-pal`.
- Verify `0` lost functions across all 7 discs before pushing, and delete `build/`, `asm/`, `linker_scripts/`, `assets/` and scratch files afterward.
