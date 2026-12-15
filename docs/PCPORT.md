# PC port

A native PC build compiles the C in `src/` directly, alongside the PS2 build.

Rules for C written here, so it works in both builds:
- Refer to game data through its symbols (`extern char gDiscPrefix[];`), never through a hard-coded address.
  The PC build turns the user's data into linkable assembly and gives every symbol a native address.
- Keep structs as the game lays them out (the PC build is 32-bit, so pointers stay 4 bytes).
- Code that only makes sense on one side goes under `#ifdef PLATFORM_PC`.
