# What is left to do

**1,147 functions are unfinished: 219 in File 1 and 928 in File 2.** 253 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

**The game's own code is open to everyone.** Pick anything below, open an issue that names it so that nobody does it
twice, and follow [Decompiling a function](DECOMPILING.md).

- **New to this?** Take a function of 40 instructions or fewer whose neighbours are done.
- **Stuck for a start?** Take one with a draft. It is often only a few instructions off.
- **Rather read than match?** Finished code needs people too: the *readable* column says how much of it a person
  can follow ([what it measures](CHECKS.md#the-readable-score)).

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: camera | [2](unfinished/file1.md#game-camera) | [1](unfinished/file2.md#game-camera) | 3 | 13 | 38% |
| Game: combat | [5](unfinished/file1.md#game-combat) | [7](unfinished/file2.md#game-combat) | 7 | 22 | 45% |
| Game: effects | [3](unfinished/file1.md#game-effects) | [10](unfinished/file2.md#game-effects) | 4 | 117 | 23% |
| Game: enemies | [35](unfinished/file1.md#game-enemies) | [171](unfinished/file2.md#game-enemies) | 32 | 2,250 | 35% |
| Game: game flow | [13](unfinished/file1.md#game-game-flow) | [25](unfinished/file2.md#game-game-flow) | 13 | 207 | 25% |
| Game: items | [10](unfinished/file1.md#game-items) | [19](unfinished/file2.md#game-items) | 6 | 243 | 32% |
| Game: not sorted yet | [40](unfinished/file1.md#game-not-sorted-yet) | [159](unfinished/file2.md#game-not-sorted-yet) | 45 | 900 | 23% |
| Game: other characters | [1](unfinished/file1.md#game-other-characters) | [14](unfinished/file2.md#game-other-characters) | 4 | 229 | 23% |
| Game: player | [51](unfinished/file1.md#game-player) | [330](unfinished/file2.md#game-player) | 65 | 1,445 | 15% |
| Game: rooms | [15](unfinished/file1.md#game-rooms) | [46](unfinished/file2.md#game-rooms) | 29 | 274 | 18% |
| Game: scripts | [3](unfinished/file1.md#game-scripts) | [44](unfinished/file2.md#game-scripts) | 9 | 504 | 23% |
| Game: sound | 0 | [14](unfinished/file2.md#game-sound) | 0 | 43 | 9% |
| Game: talk | [1](unfinished/file1.md#game-talk) | [9](unfinished/file2.md#game-talk) | 3 | 149 | 28% |
| Game: weapons | 0 | [3](unfinished/file2.md#game-weapons) | 0 | 21 | 5% |
| Engine: not sorted yet | [1](unfinished/file1.md#engine-not-sorted-yet) | [1](unfinished/file2.md#engine-not-sorted-yet) | 0 | 200 | 16% |
| Menus: collection | 0 | [1](unfinished/file2.md#menus-collection) | 1 | 281 | 14% |
| Menus: in game | 0 | [4](unfinished/file2.md#menus-in-game) | 0 | 5 | 0% |
| Menus: inventory map and files | [27](unfinished/file1.md#menus-inventory-map-and-files) | [42](unfinished/file2.md#menus-inventory-map-and-files) | 25 | 224 | 25% |
| Menus: title screen | [1](unfinished/file1.md#menus-title-screen) | [1](unfinished/file2.md#menus-title-screen) | 0 | 189 | 16% |
| Online: game session | [1](unfinished/file1.md#online-game-session) | [1](unfinished/file2.md#online-game-session) | 0 | 81 | 28% |
| Online: game session, keeping players in step | [2](unfinished/file1.md#online-game-session-keeping-players-in-step) | [12](unfinished/file2.md#online-game-session-keeping-players-in-step) | 2 | 52 | 27% |
| Online: lobby | [1](unfinished/file1.md#online-lobby) | [1](unfinished/file2.md#online-lobby) | 0 | 0 | n/a |
| Offline mode | [1](unfinished/file1.md#offline-mode) | [1](unfinished/file2.md#offline-mode) | 0 | 58 | 29% |

Another 18 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 4,739 of the games' own 12,313 finished functions are readable (38.5%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
