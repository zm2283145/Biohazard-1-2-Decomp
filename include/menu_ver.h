#ifndef MENU_VER_H
#define MENU_VER_H

/* The US build of File 1 (VERSION_F1_US) has 0x20 more bytes in an item cell of the in-game menu (InvCell, stride
   0xB8 there), between its flags and 0x74. The menu state holds 81 cells (4 players' 12 pockets, the picked cell and
   32 storage slots), so every member from 0x3038 on is 0xA20 further on. */
#ifdef VERSION_F1_US
#define INVCELL_US 0x20
#else
#define INVCELL_US 0
#endif

/* An offset of the menu state from 0x3038 on, as the build has it, for the files that view the menu state with their
   own padding. */
#define MENU_US(o) ((o) + 81 * INVCELL_US)

#endif
