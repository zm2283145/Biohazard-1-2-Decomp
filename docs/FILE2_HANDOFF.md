# File 2 handoff

This note is for whoever picks up File 2 (SLPM_656.92) matching next. It covers how the work is split, which functions came close but did not match, and the tricks that worked.

## The split with File 1

- The File 1 agent takes the functions that are still left in both games and matches them for both.
- The File 2 agent takes the functions that only File 2 has. It also writes File 2 copies of the functions that File 1 has already matched.
- If you are partway through a function that is left in both games, finish it and tell the File 1 side its name.

## Finding work

- `config/SLPM_656.92/game.shared_skip.txt` lists the shared functions that File 2 does not build from C yet. The note on each line says how far off the File 2 build was.
- To find candidates, look for a function that is still `left` in `config/SLPM_656.92/functions.tsv` whose callees match a function File 1 has already matched. Then try File 1's C against File 2's code.
- `python -I tools/try.py f2.game FILE FUNC` compares one function with File 2's code. If File 2 calls the function by another name, copy the file with the File 1 name changed to the File 2 name, and try that copy.

## Making a shared function build for File 2

1. Wrap File 2's version in `#ifdef VERSION_F2`, or use `VER(f1, f2)` for a constant or offset that differs between the games. Include `ver.h` first.
2. Remove the function's line from `game.shared_skip.txt`.
3. Run `tools/skipped.py --mark` and `tools/game_lines.py --mark`.
4. These two tools also rewrite other people's files. Revert every file you did not mean to change.
5. If an `_f2.c` file already has a copy of the function, remove that copy, or the link fails with "multiple definition".
6. If the File 2 name differs, the function's mapping must be in the program's own `*.shared.symbol_addrs.txt` (game, netwk and so on). A mapping in another program's list is not enough: the build drops the C copy and keeps the asm. `func_006AB0C0` was such a case.
7. A function built from C makes its jump table's data copy obsolete. Remove the table from `src/menus/in_game/game_ptr_tables_f2.c` or `src/online/lobby/menus/lobby_ptr_tables_f2.c`, and its extern from the `.h`. Leave the line `/* D_xxx is the jump table of NAME, built from C. */` in its place.
8. Build with `python configure.py f1 f2` and then `python -I tools/build.py f1 f2`. A good build prints 19 " OK" lines.

## Tricks that worked

- If two saved registers swap places, try declaring the locals in the opposite order (`func_006AB0C0`).
- If the build keeps both `r` and a copy of it, read the record through a separate `u32 *` local (`func_006AB0C0`).
- If a signed modulo appears where File 2 has an unsigned one, write `(u16)random_number(1) % 2U` (`Dog_StartStepTimers`).
- To fix the order of case blocks, reorder the `case` labels in the C (`Dog_StartStepTimers`).
- If a field offset is CSE'd into one register, use a struct field in place of a `FIELD()` offset (`Dog_LieDownAndTwitchF2`, `net_login_f2.c`).
- If a callee takes an `s16` motion in File 2, declare it with `s16` under `VERSION_F2` (`Zombie_SetMotion`, `Zombie_SetMotionBlend`).
- If the link fails with "discarded section", the callee has a different name in File 2. Map it with a `#define` under `VERSION_F2`.
- `#pragma optimization_level 4` with `optimize_for_size` matched none of the 22 near misses tried.

## Near misses, parked

| Function | How far off | What blocks it |
| --- | --- | --- |
| Thing_IsInView (File 2) | 10 instructions | register allocation only |
| Zombie_SetMotionFromFrame (File 2) | 10 instructions | the register that holds the 10.0f constant |
| Char_StartMotion | 3 instructions | scheduling |
| Enemy45_IsStrongerHit | close | registers |
| actor_action_one_state1d_motion_three (File 2, func_006448B0) | 106 instructions | File 2 changed the logic |
| Npc_PlaceModel, GammaHunter_SetStepTimers, Job_SpawnEffectsOnPlayer, Portal_ShowErrorPage, Prim_Sprite twin | various | not worked through yet |
| CharChoice_Build (netwk) | File 2 has 107 instructions, File 1 has 68 | File 2 calls a function first; not started |
| func_00712C60, func_005440F0, func_00562600, f2_func_005B92F0, func_005AF1F0, func_006AA0B0 | 41 to 64 instructions | File 2 twins of matched File 1 functions (Job_SpawnEffectsOnPlayer, camera_halfspace_ramp, GammaHunter_RollVariant, Crow_CircleStep, create_delayed_sample_effect, GiantBee_PickAttackNearPoint); need File 2 differences written in |

## Where things stand

After batch 52, File 2 matches the 14,070 functions from batch 51 plus the 4 in batch 52. Check `PROGRESS.md` for the current count.
