#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_sound_files.h */
#ifndef ENEMY_SOUND_FILES_H
#define ENEMY_SOUND_FILES_H

/* SUBMAIN.BIN. One word per sound type, with two choices each for types 2, 3 and 4. */
typedef struct {
    char *name;
} EnemySoundFile;

extern EnemySoundFile gEnemySoundFiles[];

#endif

#else
#ifndef ENEMY_SOUND_FILES_H
#define ENEMY_SOUND_FILES_H

/* SUBMAIN.BIN. One word per sound type, with two choices each for types 2, 3 and 4. */
typedef struct {
    char *name;
} EnemySoundFile;

extern EnemySoundFile gEnemySoundFiles[];

#endif

#endif
