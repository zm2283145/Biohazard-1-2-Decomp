# What is left to do

**6 functions are unfinished: 3 in File 1 and 3 in File 2.** 6 of them have C to start from: a draft, or the other game's version. A function both games use counts once for each.

**The game's own code is open to everyone.** Pick anything below, open an issue that names it so that nobody does it
twice, and follow [Decompiling a function](DECOMPILING.md).

- **New to this?** Take a function of 40 instructions or fewer whose neighbours are done.
- **Stuck for a start?** Take one with a draft. It is often only a few instructions off.
- **Rather read than match?** Finished code needs people too: the *readable* column says how much of it a person
  can follow ([what it measures](CHECKS.md#the-readable-score)).

| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |
|---|---|---|---|---|---|
| Game: enemies | [2](unfinished/file1.md#game-enemies) | [1](unfinished/file2.md#game-enemies) | 3 | 2,755 | 30% |

Another 3 are in library code by Sony, CRI and others, at the end of each game's page: [File 1](unfinished/file1.md), [File 2](unfinished/file2.md). They matter less. Nobody needs them
to understand the game.

A shared function that both games build counts once under *Finished C*.

Over the whole game: 4,915 of the games' own 13,508 finished functions are readable (36.4%).

To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.

Made by `tools/todo.py`.
