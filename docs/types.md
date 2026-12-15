# The shared types

The game keeps everything that moves in a room in one family of structs: the actors. This page says what each one is,
where it is described, and how the two games differ. Every offset in the headers is File 1's first, then File 2's when it
differs (`0xDB0 / 0xDC0`).

## Actors

| Type | Header | What it is | Size (File 1 / File 2) | Pool |
|---|---|---|---|---|
| `Character` | include/character.h | a character someone plays: ours, the other players', and the partners the computer runs | 0x10E0 / 0x1100 | `D_00476DD0`, eight of them |
| `Npc` | include/npc.h | the survivors and other people the scenario places | 0x1170 / 0x1180 | `D_003E8230`, ten of them |
| `Enemy` | include/enemy.h | an enemy the room's enemy sets place | 0xD90 / 0xDB0 | `D_003FFCA0` |

All three start with the same members, listed once in include/actor_fields.h: whether it is active and drawn, its type,
its action (`act`), its pool links, its model, position, rotation, speed, matrix, hits taken, floor and wall contact, its
collision sphere, its room, its motion tracks and its health (`hp`, `maxHp`). Code that only needs these works on any actor.

`Character` and `Npc` then share the person's members (include/person_fields.h): the character it is, its condition and
status, virus level, items in hand and in the inventory, where it looks, its fade, and the start of its controls. After that:

- `Character` has the talk and item exchange members, the controller (`ctrl`), and at the end the computer partner's
  thinking: its goal, its steps, what it has seen, the item it wants, how stuck it is.
- `Npc` has its walk (way points, follow distance, the goal it walks to) and its script step.
- `Enemy` has, after the shared start, its enemy set (`set`), what it targets and how far and at what angle, its sight
  and chase ranges, its interest in each player, the push it is given, and the parameters its set gave it (`params`).

`include/actor.h` holds the small types they use: `IkChain` (a two-bone arm or leg bent towards a target), `MotionTrack` (one
motion being played, with frame, end frame and weight), `EnemyMotions`.

### Where the games differ

File 2 moved some members and added others. The difference sits in one place per member, either as `VER(a, b)` in a size or
as an `#ifdef VERSION_F1 / #else / #endif` block in the field list. Each header checks its size for both games with
`SIZE_CHECK` (include/common.h): a struct of the wrong size stops the build. Where the size is not known, `OFFSET_CHECK`
checks the members' offsets instead.

### Unknown members

A member nobody has explained yet is named by its offset (`unkB34`). Where an older header gave that offset a different
shape, the new header writes `unk_B34` so the two cannot be mixed up. Unknowns that were looked at and not settled are listed
in the project's unknowns list with what was tried.

## Old names, for now

Before these headers the same structs had several names: `DrawObjFull` for a character, `Thing` for an enemy, and private
copies in many files. The old names still compile while files are converted:

- `object.h` and `thing.h` include the new headers and define `DrawObjFull` as `Character` and `Thing` as `Enemy`;
- each new struct lays its old struct over itself (include/old_names/). An old name that the new struct also uses is
  renamed there with `o_`, so the new meaning wins. A tool check makes sure every old name still sits at the same offset
  with the same type, for both games.

New code uses the new names only. Once no file uses an old name, include/old_names/ goes, and with it object.h and thing.h.

## Other shared types

| Type | Header | What it is |
|---|---|---|
| `EnemySet` | include/enemy.h | a place an enemy can appear, and what is remembered about it while it is not in the room (0x60 bytes, table `D_0071A030`) |
| `ThingDef`, `ThingKind` | include/enemy.h | an enemy type's variants and what each one loads |
| `RoomEnemyKinds`, `SceneEnemies`, `NpcModel` | include/enemy.h | what a room and a scenario load for their enemies and people |
| `Slot1468` | include/model.h | a loaded model, with its bones' matrices at 0x820 |
| `Ctrl` | include/ctrl.h | a controller's state, as a character reads it |
| `SoftKeyboard` | include/keyboard.h | the online lobby's on-screen keyboard: the text, the cursor, the kanji conversion and the USB keyboard's keys (`lpSKey`) |

## Function prototypes

Each function is declared once, in a header. Capcom's maths library (the fl* matrix and vector functions, square roots,
angles) is in include/vu0.h: a function that takes a matrix takes it first, as Capcom's own debug data shows, and takes it
as `void *`, because the game keeps matrices as f32[16], f32[4][4] or `Mat44`. A few files call a maths function with
extra arguments to match the original's registers; they keep their own declaration with a `match:` note and do not
include vu0.h.

## Numbers with names

| Header | What it names |
|---|---|
| include/enemy_types.h | the enemy types (`Enemy.kind`): `ENEMY_ZOMBIE`, `ENEMY_LICKER`, ...; Capcom's ID is `e` and the number in two digits (e00 the licker), from the motion file names |
| include/characters.h | the eight playable characters (a person's `character`): `CHARACTER_KEVIN` (0) to `CHARACTER_CINDY` (7), in the order of the game's name table |
| include/scenarios.h | the scenarios by the number the game loads them by (`Options.room`, the r%03d files): `SCENARIO_OUTBREAK` (1) ... `SCENARIO_END_OF_THE_ROAD` (6), from the game's pair table and name lists |
| include/item_ids.h | the items, weapons, herbs, medicine and ammunition by item id (`ItemSlot.unk6`): `ITEM_HANDGUN` (0x0), `ITEM_GREEN_HERB` (0x12C), ...; and the weapon kinds (`ItemInfo.unkF`): `WEAPON_HANDGUN` (1), ...; from the game's item label files and the scenarios' item tables |
