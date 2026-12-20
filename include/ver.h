#ifndef VER_H
#define VER_H

/* A value that differs between the two games in code both build: the first for File 1, the second for File 2 (a struct
   offset past 0xB98 in the actors, a motion id, ...). */
#ifdef VERSION_F2
#define VER(f1, f2) (f2)
#elif defined(VERSION_F1_PAL) && defined(PAL_ENEMY_VER)
/* A variant only the PAL rebuild tries (tools/us_gameplay.py): SLES_515.89 moves the
   File 1 enemy fields after 0xB1C by 0x18, so an offset into them moves too. */
#define VER(f1, f2) ((f1) > 0xB1C && (f1) < 0xD90 ? (f1) + 0x18 : (f1))
#else
#define VER(f1, f2) (f1)
#endif

#endif
