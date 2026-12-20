/* FILE 1 ONLY | engine > sound > enemy_sound_files_f1.c */
/* SUBMAIN.BIN holds the names used by the enemy sound loader in enemysnd.c. */
#include "common.h"
#include "enemy_sound_files.h"

char D_0035B248[] __attribute__((aligned(8))) = "e00_00_001.snp";
char D_0035B258[] __attribute__((aligned(8))) = "e01_00_00x.snp";
char D_0035B268[] __attribute__((aligned(8))) = "e01_01_00x.snp";
char D_0035B278[] __attribute__((aligned(8))) = "e01_02_00x.snp";
char D_0035B288[] __attribute__((aligned(8))) = "e01_03_00x.snp";
char D_0035B298[] __attribute__((aligned(8))) = "e01_04_00x.snp";
char D_0035B2A8[] __attribute__((aligned(8))) = "e01_05_00x.snp";
char D_0035B2B8[] __attribute__((aligned(8))) = "e02_01_059.snp";
char D_0035B2C8[] __attribute__((aligned(8))) = "e04_00_065.snp";
char D_0035B2D8[] __attribute__((aligned(8))) = "e05_00_067.snp";
char D_0035B2E8[] __attribute__((aligned(8))) = "e06_00_068.snp";
char D_0035B2F8[] __attribute__((aligned(8))) = "e07_00_069.snp";
char D_0035B308[] __attribute__((aligned(8))) = "e09_00_071.snp";
char D_0035B318[] __attribute__((aligned(8))) = "e10_00_072.snp";
char D_0035B328[] __attribute__((aligned(8))) = "e18_00_080.snp";
char D_0035B338[] __attribute__((aligned(8))) = "e19_00_081.snp";
char D_0035B348[] __attribute__((aligned(8))) = "e20_00_082.snp";
char D_0035B358[] __attribute__((aligned(8))) = "e22_00_084.snp";
char D_0035B368[] __attribute__((aligned(8))) = "e23_00_085.snp";
char D_0035B378[] __attribute__((aligned(8))) = "e26_00_088.snp";
char D_0035B388[] __attribute__((aligned(8))) = "e27_00_089.snp";
char D_0035B398[] __attribute__((aligned(8))) = "e27_01_090.snp";
char D_0035B3A8[] __attribute__((aligned(8))) = "e29_00_092.snp";
char D_0035B3B8[] __attribute__((aligned(8))) = "e29_01_093.snp";
char D_0035B3C8[] __attribute__((aligned(8))) = "e36_00_101.snp";
char D_0035B3D8[] __attribute__((aligned(8))) = "e43_00_106.snp";
char D_0035B3E8[] __attribute__((aligned(8))) = "e59_00_122.snp";

/* Indexed by sound type. The pairs at indices 2, 4 and 6 also have the labels
   gEnemyType3SoundFiles, gRatSoundFiles and gDogSoundFiles. The loader uses
   gEnemySoundFilesHigh[type] for types 58 and up, i.e. slot type - 50. */
EnemySoundFile gEnemySoundFiles[73] __attribute__((aligned(4))) = {
    /*  0 */ { NULL }, { D_0035B248 }, { D_0035B258 }, { D_0035B268 },
    /*  4 */ { D_0035B278 }, { D_0035B288 }, { D_0035B298 }, { D_0035B2A8 },
    /*  8 */ { D_0035B2B8 }, { D_0035B2B8 }, { D_0035B2B8 }, { D_0035B2B8 },
    /* 12 */ { D_0035B2B8 }, { D_0035B248 }, { D_0035B248 }, { D_0035B2C8 },
    /* 16 */ { D_0035B2C8 }, { D_0035B2D8 }, { D_0035B2E8 }, { D_0035B2F8 },
    /* 20 */ { D_0035B248 }, { D_0035B308 }, { D_0035B318 }, { D_0035B248 },
    /* 24 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 28 */ { D_0035B248 }, { D_0035B248 }, { D_0035B328 }, { D_0035B338 },
    /* 32 */ { D_0035B348 }, { D_0035B248 }, { D_0035B358 }, { D_0035B368 },
    /* 36 */ { D_0035B248 }, { D_0035B248 }, { D_0035B378 }, { D_0035B388 },
    /* 40 */ { D_0035B398 }, { D_0035B248 }, { D_0035B3A8 }, { D_0035B3B8 },
    /* 44 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 48 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B3C8 },
    /* 52 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 56 */ { D_0035B3D8 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 60 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 64 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 68 */ { D_0035B248 }, { D_0035B248 }, { D_0035B248 }, { D_0035B248 },
    /* 72 */ { D_0035B3E8 },
};
