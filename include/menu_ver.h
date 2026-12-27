#ifndef MENU_VER_H
#define MENU_VER_H

/* The US and PAL builds of File 1 (VERSION_F1_US, VERSION_F1_PAL) have 0x20 more bytes in an item cell of the in-game
   menu (InvCell, stride 0xB8 there), between its flags and 0x74. The menu state holds 81 cells (4 players' 12
   pockets, the picked cell and 32 storage slots), so every member from 0x3038 on is 0xA20 further on. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define INVCELL_EXTRA 0x20
#else
#define INVCELL_EXTRA 0
#endif

/* An offset of the menu state from 0x3038 on, as the build has it, for the files that view the menu state with their
   own padding. */
#define MENU_AT(o) ((o) + 81 * INVCELL_EXTRA)

/* A room's message block (D_0023BFC4 holds four). The US and PAL builds of File 1 keep 0x400 more text in each. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define MSGBLOCK_SIZE 0x1484
#else
#define MSGBLOCK_SIZE 0x1084
#endif

/* A screen position (or other constant) that the US build of File 1 changed, mostly to fit English text. The US
   build of File 2 (VERSION_F2_US) has the same values. */
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
#define JP_US(jp, us) (us)
#else
#define JP_US(jp, us) (jp)
#endif

/* A constant that both the US and PAL builds of File 1 changed the same way. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define JP_WEST(jp, west) (west)
#else
#define JP_WEST(jp, west) (jp)
#endif

/* A constant that only PAL File 1 changed. */
#ifdef VERSION_F1_PAL
#define JP_PAL_F1(jp, pal) (pal)
#else
#define JP_PAL_F1(jp, pal) (jp)
#endif

/* A constant that each File 1 build has its own value of. */
#if defined(VERSION_F1_US)
#define JP_US_PAL_F1(jp, us, pal) (us)
#elif defined(VERSION_F1_PAL)
#define JP_US_PAL_F1(jp, us, pal) (pal)
#else
#define JP_US_PAL_F1(jp, us, pal) (jp)
#endif

/* A constant that both the US and PAL builds of File 2 changed the same way. */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define JP_WEST_F2(jp, west) (west)
#else
#define JP_WEST_F2(jp, west) (jp)
#endif

/* A constant that only PAL File 2 changed. */
#ifdef VERSION_F2_PAL
#define JP_PAL_F2(jp, pal) (pal)
#else
#define JP_PAL_F2(jp, pal) (jp)
#endif

/* A constant that each File 2 build has its own value of. */
#if defined(VERSION_F2_US)
#define JP_US_PAL_F2(jp, us, pal) (us)
#elif defined(VERSION_F2_PAL)
#define JP_US_PAL_F2(jp, us, pal) (pal)
#else
#define JP_US_PAL_F2(jp, us, pal) (jp)
#endif

/* The menus' confirm and back buttons in the pressed mask. Japan confirms with 0x20 and goes back with 0x10. The US
   build confirms with 0x10 and goes back with 0x20; the PAL build of File 1 also confirms with 0x10 but goes back
   with 0x200, and so do the US and PAL builds of File 2, whose menus tools/region_objects.py builds with
   MENU_BUTTONS_WEST. */
#if defined(VERSION_F1_PAL) || defined(MENU_BUTTONS_WEST)
#define PAD_OK 0x10
#define PAD_BACK 0x200
#elif defined(VERSION_F1_US)
#define PAD_OK 0x10
#define PAD_BACK 0x20
#else
#define PAD_OK 0x20
#define PAD_BACK 0x10
#endif

/* The button Japan reads at 0x200. The US and PAL builds of File 2 read it at 0x20, where their back button
   used to be. */
#if defined(MENU_BUTTONS_WEST)
#define PAD_THIRD 0x20
#else
#define PAD_THIRD 0x200
#endif

#endif
