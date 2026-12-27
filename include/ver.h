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

/* A File 1 offset into an enemy as the build has it: SLES_515.89 moves the enemy fields after 0xB1C by 0x18, as the
   Enemy struct does. For File 1 code that writes the offset as a number; ENM_VER for code both games build. */
#ifdef VERSION_F1_PAL
#define ENM(o) ((o) > 0xB1C && (o) < 0xD90 ? (o) + 0x18 : (o))
#else
#define ENM(o) (o)
#endif
/* The size of an enemy (Enemy, one of gEnemyPool's 50): SLES_515.89's is File 2's. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
#define ENEMY_SIZE 0xDB0
#else
#define ENEMY_SIZE 0xD90
#endif
#ifdef VERSION_F2
#define ENM_VER(f1, f2) (f2)
#else
#define ENM_VER(f1, f2) ENM(f1)
#endif

/* A label the two games keep at different addresses, for code both build. Unlike a number in VER(), a label
   relocates, so the regional builds can follow it. */
#ifdef VERSION_F2
#define VER_LABEL(f1, f2) (f2)
#else
#define VER_LABEL(f1, f2) (f1)
#endif

/* The error picture's resource key. SLES_515.89 loads it under 0x2600. */
#ifdef VERSION_F1_PAL
#define ERROR_PICTURE 0x2600
#else
#define ERROR_PICTURE 0x4000
#endif

/* A File 1 offset into a character (Character, Npc) as the build has it. SLES_515.89 (VERSION_F1_PAL) uses File 2's
   layout there: 0x18 more after 0xB1C, and 8 fewer again from 0xBE8 (person_fields.h, PAL_CHARACTER). */
#if defined(VERSION_F1_PAL)
#define CHR(o) ((o) <= 0xB1C ? (o) : (o) < 0xBE8 ? (o) + 0x18 : (o) + 0x10)
#else
#define CHR(o) (o)
#endif

/* An offset into the work memory (gOptions.workMemory) past the heap: the model work at 0x2FF000, the message actors
   at 0x31F000. SLES_515.89 keeps them 0x100000 further on. */
#ifdef VERSION_F1_PAL
#define WORK(o) ((o) + 0x100000)
#else
#define WORK(o) (o)
#endif

/* The size of a character (Character, one of gPlayers' eight): SLES_515.89's lies between the two games'. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
#define NPC_SIZE 0x1180
#else
#define NPC_SIZE 0x1170
#endif
#ifdef VERSION_F2
#define CHARACTER_SIZE 0x1100
#elif defined(VERSION_F1_PAL)
#define CHARACTER_SIZE 0x10F0
#else
#define CHARACTER_SIZE 0x10E0
#endif

/* A character offset that File 1 and File 2 put in different places: f2 in File 2, else CHR(f1). */
#ifdef VERSION_F2
#define CHR_VER(f1, f2) (f2)
#else
#define CHR_VER(f1, f2) CHR(f1)
#endif

#endif
