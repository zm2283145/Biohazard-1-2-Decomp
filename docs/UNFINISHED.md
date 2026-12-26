# What is left to do

**195 functions are unfinished: 63 in File 1 and 132 in File 2.** 93 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

**The game's own code is open to everyone.** Pick anything below, open an issue that names it so that nobody does it
twice, and follow [Decompiling a function](DECOMPILING.md).

- **New to this?** Take a function of 40 instructions or fewer whose neighbours are done.
- **Stuck for a start?** Take one with a draft. It is often only a few instructions off.
- **Rather read than match?** Finished code needs people too: the *readable* column says how much of it a person
  can follow ([what it measures](CHECKS.md#the-readable-score)).

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: effects | 0 | [3](unfinished/file2.md#game-effects) | 0 | 141 | 23% |
| Game: enemies | [6](unfinished/file1.md#game-enemies) | [21](unfinished/file2.md#game-enemies) | 10 | 2,719 | 30% |
| Game: game flow | [3](unfinished/file1.md#game-game-flow) | [8](unfinished/file2.md#game-game-flow) | 3 | 240 | 23% |
| Game: items | 0 | [4](unfinished/file2.md#game-items) | 1 | 267 | 30% |
| Game: not sorted yet | [13](unfinished/file1.md#game-not-sorted-yet) | [24](unfinished/file2.md#game-not-sorted-yet) | 15 | 946 | 23% |
| Game: other characters | 0 | [2](unfinished/file2.md#game-other-characters) | 1 | 244 | 23% |
| Game: player | [19](unfinished/file1.md#game-player) | [28](unfinished/file2.md#game-player) | 28 | 1,603 | 16% |
| Game: rooms | [5](unfinished/file1.md#game-rooms) | [13](unfinished/file2.md#game-rooms) | 8 | 414 | 17% |
| Game: scripts | [2](unfinished/file1.md#game-scripts) | [3](unfinished/file2.md#game-scripts) | 5 | 513 | 23% |
| Game: sound | 0 | [2](unfinished/file2.md#game-sound) | 0 | 46 | 9% |
| Game: talk | 0 | [1](unfinished/file2.md#game-talk) | 1 | 164 | 28% |
| Game: weapons | 0 | [1](unfinished/file2.md#game-weapons) | 0 | 34 | 15% |
| Menus: inventory map and files | [12](unfinished/file1.md#menus-inventory-map-and-files) | [14](unfinished/file2.md#menus-inventory-map-and-files) | 16 | 265 | 24% |
| Online: game session, keeping players in step | [1](unfinished/file1.md#online-game-session-keeping-players-in-step) | [1](unfinished/file2.md#online-game-session-keeping-players-in-step) | 2 | 54 | 26% |

Another 9 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 4,873 of the games' own 13,324 finished functions are readable (36.6%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
