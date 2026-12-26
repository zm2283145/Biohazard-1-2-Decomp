#ifdef UPSTREAM_F2_PORT
# Headers

A header (a `.h` file) lists what a group of C files share: the shape of each record (a struct), the names given to
numbers, and the functions one file uses from another. It holds no steps of its own.

**The `.h` files directly in this folder** describe Outbreak itself: actors, enemies, items, rooms, the camera, menus. Start
with these. [docs/types.md](../docs/types.md) explains the actor records (everything that moves in a room), and
[docs/FIELDS.md](../docs/FIELDS.md) lists the main records field by field. A file whose name ends in `_decls.h` only lists
the functions of one C file of the same name, so other files can call them.

**The subfolders** belong to the library code the games were built with, one folder per library:

| Folder | Library |
|---|---|
| `enums/` | Not a library: the names of the game's numbers (enemy types, actions, items...), one header per kind. `tools/enums.py` makes them from `config/enums/`; [docs/VALUES.md](../docs/VALUES.md) lists the same names |
| `access/` | ACCESS: the records of the kana-to-kanji typing engine |
| `capcom/` | Capcom's own code, shared by several of its PS2 games |
| `cri/` | CRI: sound and video playback |
| `sdk/` | Sony's PlayStation 2 library |
| `libc/`, `newlib/` | The C library |
| `gcc/`, `libgcc/` | The compiler's own helpers |
| `http/` | Sony's web pages library (HTTP), and most of the key, cipher and certificate declarations of RSA's code |
| `nethttp/` | For the secure web program: SSL-C 2.1.0's headers and HTTP's |
| `ssl/`, `rcom/` | Secure connections and certificates |
| `netgui/`, `online/` | Network settings screens and online play |
| `old_names/` | Not a library: older names of the game's character and enemy structs, on the way out ([docs/types.md](../docs/types.md)) |
| `other/` | Everything else |

Both games use the same headers. Where File 2 differs, they say `#ifdef VERSION_F2`.

#else
# Headers

**The `.h` files directly in this folder** describe Outbreak itself: actors, enemies, items, rooms, the camera, menus. Start
with these.

**The subfolders** belong to the library code the games were built with, one folder per library:

| Folder | Library |
|---|---|
| `capcom/` | Capcom's own code, shared by several of its PS2 games |
| `cri/` | CRI: sound and video playback |
| `sdk/` | Sony's PlayStation 2 library |
| `libc/`, `newlib/` | The C library |
| `gcc/`, `libgcc/` | The compiler's own helpers |
| `http/` | Sony's web pages library (HTTP), and most of the key, cipher and certificate declarations of RSA's code |
| `nethttp/` | For the secure web program: SSL-C 2.1.0's headers and HTTP's |
| `ssl/`, `rcom/` | Secure connections and certificates |
| `netgui/`, `online/` | Network settings screens and online play |
| `old_names/` | Not a library: older names of the game's character and enemy structs, on the way out ([docs/types.md](../docs/types.md)) |
| `other/` | Everything else |

Both games use the same headers. Where File 2 differs, they say `#ifdef VERSION_F2`.

#endif
