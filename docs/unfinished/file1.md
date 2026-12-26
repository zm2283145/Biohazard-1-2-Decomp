# File 1: functions that are left

11 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_006C0BE0` | `game` 006C0BE0 | 89 | [draft](../../src/game/enemies/thanatos/thanatos_6.c#L735) | Compares where it stands with the door it is heading for, by Thanatos\_GetRoomFloorBand's number for a place in the room |
| `func_00663560` | `game` 00663560 | 125 | [draft](../../src/game/enemies/low_detail_zombie_f1.c#L58) | Debug tool for the crowd: unless the session is in submode 1 or 2, the held pad bits 4/8 and 1/2 move the chosen figure's place in D\_00710A80 by 10 along x and z, a press of 0x20 picks the next ... |
| `func_00605140` | `game` 00605140 | 211 | [targeting.c](../../src/game/enemies/targeting/targeting.c) | Called by Enemy\_ScoreTargetInView. Calls func\_00605490 |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/player_29.c#L36) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |
| `Char_UpdateFace` | `game` 005E9390 | 155 | [draft](../../src/game/player/player.c#L1209) | Its name says: Char UpdateFace |
| `Face_UpdateEyes` | `game` 005E9600 | 444 | [draft](../../src/game/player/player.c#L1023) | Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its motion and drifting (0xE58), within its limits |

## Game: rooms

Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `filter_collision_record_by_type_masks` | `game` 005E6050 | 97 | [draft](../../src/game/rooms/collision/collision.c#L191) | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags nor switched off (gCollGrids.unk40[0]), ... |

## Menus: inventory map and files

The inventory screen, the item box, the map, the file reader and item messages.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `store_position_record` | `game` 006B9A20 | 76 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L634) | Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with the same id is replaced, and when the table is full the oldest record is dropped to ... |
| `func_006AE0F0` | `game` 006AE0F0 | 159 | [draft](../../src/menus/inventory_map_and_files/files_and_map_13_f1.c#L307) | Fills player n's item cells of the item screen from the player's pockets: the first four and, for a player in state 6 who is not us, the extra ones after them, up to the player's item count ... |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `memcpy` | `main` 00107B50 | 44 | [libc_125660.c](../../libraries/open_source/newlib/libc_125660.c) | Its name says: memcpy |
| `Sofdec_latch_first_published_picture_baseline_with_B_reference_policy_candidate` | `main` 0016EF70 | 66 | [draft](../../libraries/cri/sofdec/sfmpv_scan5.c#L291) | Records the start offset of the video: the time code of the current picture less the stream's start time |

Made by `tools/todo.py`.
