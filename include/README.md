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
