# Follow one enemy

This page follows the giant moth in the first Outbreak, from the room loading to the moth dying. Every other enemy goes
through the same steps, so after reading it you know where to look for any of them.

Find any function named here with `python tools/where.py <name>`. Names starting with `func_` are functions nobody has
named yet; many of the long names are old guesses that will be replaced by short ones.

## The short version

| When | What happens | Function |
|---|---|---|
| The room loads | The game makes a "thing" for each enemy in the room | `instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate` |
| Every frame | The game runs each enemy's own function | `func_006897A0` calls `Moth_Update` |
| First frame | The moth finds its wall | `Moth_Init` |
| Until it sees you | It waits on the wall | `Moth_Idle` |
| It sees you, or gets bored | It drops off the wall and flies | `Moth_LeaveWall` |
| In the air | It picks what to do next | `Moth_ChooseAction` |
| You hit it | It flinches or dies | `func_005CC280`, then `Moth_Hurt` |
| It is dead | It falls, then is hidden | `func_005CB470`, then `Moth_Hide` |
| Every frame, last | It is drawn | `walk_actor_list_tail_to_head` |

## 1. The room loads

The game calls everything that can live in a room a *thing*: [include/thing.h](../include/thing.h) describes it. All enemies
are things.

`finalize_room_loading_and_recreate_actor_resource_instances_candidate` runs when a room has loaded. It calls the function
that places the enemies, in [placement.c](../src/game/enemies/placement/placement.c). That function goes through the room's list of enemies, and
for each one:

1. `Thing_Alloc` takes a free thing and adds it to the list of enemies (`D_0023BDF4` is the first one).
2. `t->kind` becomes the enemy's type. The moth is type 9.
3. `t->update` becomes the enemy's own function. Two tables give it: `D_006D7040` turns the type into a row, and
   `D_006D7110` holds the function in that row. For type 9 it is `Moth_Update`.
4. `Thing_SetUpFromSet` copies in its health, place and direction.

C for this function exists but does not match the original yet, so the game is still built from the original's assembly there.

## 2. Every frame

`service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate`, in
[room_change_2.c](../src/game/game_flow/room_change/room_change_2.c), is one frame of the game: the room's script, the players, then the enemies, then the
camera and the rest. The enemies' turn is `func_006897A0`. It goes through the list and calls each one's `t->update`.

## 3. The moth's own function

Everything from here to the end is in one file, [moth_f1.c](../src/game/enemies/giant_moth/moth_f1.c).

`Moth_Update` does the same things each frame: remember where the moth was, check whether it was hit, run its current
action, move it, and keep it inside the walls.

Four numbers hold what the moth is doing. Enemies all work this way:

| Field | Meaning |
|---|---|
| `t->act[0]` | The action: 0 starting, 1 moving, 2 attacking, 3 hurt, 4 gone |
| `t->act[1]` | The step of that action |
| `t->act[2]` | Where it is in that step; most steps start with `case 0` (begin) and go on to `case 1` (carry on) |
| `t->act[3]` | Set to 0 with the others; the moth does not use it |

So `D_006D8B60[t->act[0]](t)` in `Moth_Update` means "run the function of the current action".

## 4. Waiting, then flying

- **`Moth_Init`** (action 0) runs once. It looks for a wall ahead and puts the moth on it. If the room's record says the moth
  is already dead, it goes straight to action 4, hidden.
- **`Moth_Idle`** (action 1, step 0) plays the resting animation and counts down. It leaves when `Thing_PickTarget` finds
  someone, or when its random waiting time runs out.
- **`Moth_LeaveWall`** (step 1) drops it sideways, turns it round, and sets `t->unkBA3` to 1: in the air.
- **`func_005C9A80`** and **`func_005C9FC0`** (steps 2 and 3) are the flying. Nobody has decompiled them yet.
- **`Moth_ChooseAction`** decides what comes next. With nobody near it keeps flying. With someone in reach it starts action 2,
  the attack, unless they are in a state it should leave alone.

## 5. You hit it

1. Each frame the game clears last frame's hits and lists everything that can be hit
   ([not_sorted_yet_18.c](../src/game/not_sorted_yet/not_sorted_yet_18.c)).
2. When your shot or swing touches the moth, the game stores the hit on it: `t->unk13F` becomes non-zero and
   `t->attacker` says who did it.
3. On its next turn `Moth_Update` sees `unk13F` and calls `func_005CC280`, which takes the damage off its health. That
   function is not decompiled yet.
4. If it lives, `Moth_ChooseHurtStep` picks how it flinches: weak, medium or strong, on the wall or in the air.
5. If it dies, `Moth_ChooseDeathStep` picks step 7 (on the wall) or step 6 (in the air).

## 6. It dies

`Moth_DieOnWall` (action 3, step 7) lets go of the wall and hands over to step 6, `func_005CB470`, which drops the moth
until it is gone and then starts action 4. `Moth_Hide` makes it invisible and takes it out of play.

## 7. It is drawn

After all the updates, `walk_actor_list_tail_to_head` in [placement_5_f1.c](../src/game/enemies/placement/placement_5_f1.c) goes through the same list and draws
every enemy that is active, visible and in view.

## Where to go next

- The [list of enemies](../src/game/enemies) shows every one we have found.
- `python -I tools/map.py` makes a page you can click through: open `build/map.html`.
- Five of the moth's functions have no C yet, and one has C that does not match yet. [DECOMPILING.md](DECOMPILING.md) shows how
  to do one.
