/* FILE 2 ONLY | engine > sound > enemy_sound_files_f2.c */
/* SUBMAIN.BIN holds the names used by the enemy sound loader in enemysnd.c. */
#include "common.h"
#include "enemy_sound_files.h"

char D_0035EFA8[] __attribute__((aligned(8))) = "e00_00_001.snp";
char D_0035EFB8[] __attribute__((aligned(8))) = "e01_00_00x.snp";
char D_0035EFC8[] __attribute__((aligned(8))) = "e01_01_00x.snp";
char D_0035EFD8[] __attribute__((aligned(8))) = "e01_02_00x.snp";
char D_0035EFE8[] __attribute__((aligned(8))) = "e01_03_00x.snp";
char D_0035EFF8[] __attribute__((aligned(8))) = "e01_04_00x.snp";
char D_0035F008[] __attribute__((aligned(8))) = "e01_05_00x.snp";
char D_0035F018[] __attribute__((aligned(8))) = "e02_00_058.snp";
char D_0035F028[] __attribute__((aligned(8))) = "e02_01_059.snp";
char D_0035F038[] __attribute__((aligned(8))) = "e02_02_060.snp";
char D_0035F048[] __attribute__((aligned(8))) = "e02_04_062.snp";
char D_0035F058[] __attribute__((aligned(8))) = "e04_00_065.snp";
char D_0035F068[] __attribute__((aligned(8))) = "e05_00_067.snp";
char D_0035F078[] __attribute__((aligned(8))) = "e06_00_068.snp";
char D_0035F088[] __attribute__((aligned(8))) = "e07_00_069.snp";
char D_0035F098[] __attribute__((aligned(8))) = "e09_00_071.snp";
char D_0035F0A8[] __attribute__((aligned(8))) = "e10_00_072.snp";
char D_0035F0B8[] __attribute__((aligned(8))) = "e12_00_074.snp";
char D_0035F0C8[] __attribute__((aligned(8))) = "e13_00_075.snp";
char D_0035F0D8[] __attribute__((aligned(8))) = "e16_00_078.snp";
char D_0035F0E8[] __attribute__((aligned(8))) = "e18_00_080.snp";
char D_0035F0F8[] __attribute__((aligned(8))) = "e19_00_081.snp";
char D_0035F108[] __attribute__((aligned(8))) = "e20_00_082.snp";
char D_0035F118[] __attribute__((aligned(8))) = "e22_00_084.snp";
char D_0035F128[] __attribute__((aligned(8))) = "e23_00_085.snp";
char D_0035F138[] __attribute__((aligned(8))) = "e26_00_088.snp";
char D_0035F148[] __attribute__((aligned(8))) = "e27_00_089.snp";
char D_0035F158[] __attribute__((aligned(8))) = "e27_01_090.snp";
char D_0035F168[] __attribute__((aligned(8))) = "e29_00_092.snp";
char D_0035F178[] __attribute__((aligned(8))) = "e29_01_093.snp";
char D_0035F188[] __attribute__((aligned(8))) = "e32_00_097.snp";
char D_0035F198[] __attribute__((aligned(8))) = "e33_00_098.snp";
char D_0035F1A8[] __attribute__((aligned(8))) = "e34_00_099.snp";
char D_0035F1B8[] __attribute__((aligned(8))) = "e35_00_100.snp";
char D_0035F1C8[] __attribute__((aligned(8))) = "e36_00_101.snp";
char D_0035F1D8[] __attribute__((aligned(8))) = "e41_00_104.snp";
char D_0035F1E8[] __attribute__((aligned(8))) = "e43_00_106.snp";
char D_0035F1F8[] __attribute__((aligned(8))) = "e44_00_107.snp";
char D_0035F208[] __attribute__((aligned(8))) = "e45_00_108.snp";
char D_0035F218[] __attribute__((aligned(8))) = "e48_00_111.snp";
char D_0035F228[] __attribute__((aligned(8))) = "e49_00_112.snp";
char D_0035F238[] __attribute__((aligned(8))) = "e51_00_114.snp";
char D_0035F248[] __attribute__((aligned(8))) = "e54_00_117.snp";
char D_0035F258[] __attribute__((aligned(8))) = "e57_00_120.snp";
char D_0035F268[] __attribute__((aligned(8))) = "e59_00_122.snp";
char D_0035F278[] __attribute__((aligned(8))) = "e64_00_127.snp";

/* Indexed by sound type. The pairs at indices 2, 4 and 6 also have the labels
   gEnemyType3SoundFiles, gRatSoundFiles and gDogSoundFiles. The loader uses
   gEnemySoundFilesHigh[type] for types 58 and up, i.e. slot type - 50. */
EnemySoundFile gEnemySoundFiles[78] __attribute__((aligned(4))) = {
    /*  0 */ { NULL }, { D_0035EFA8 }, { D_0035EFB8 }, { D_0035EFC8 },
    /*  4 */ { D_0035EFD8 }, { D_0035EFE8 }, { D_0035EFF8 }, { D_0035F008 },
    /*  8 */ { D_0035F018 }, { D_0035F028 }, { D_0035F038 }, { D_0035F028 },
    /* 12 */ { D_0035F048 }, { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F058 },
    /* 16 */ { D_0035F058 }, { D_0035F068 }, { D_0035F078 }, { D_0035F088 },
    /* 20 */ { D_0035EFA8 }, { D_0035F098 }, { D_0035F0A8 }, { D_0035EFA8 },
    /* 24 */ { D_0035F0B8 }, { D_0035F0C8 }, { D_0035EFA8 }, { D_0035EFA8 },
    /* 28 */ { D_0035F0D8 }, { D_0035EFA8 }, { D_0035F0E8 }, { D_0035F0F8 },
    /* 32 */ { D_0035F108 }, { D_0035EFA8 }, { D_0035F118 }, { D_0035F128 },
    /* 36 */ { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F138 }, { D_0035F148 },
    /* 40 */ { D_0035F158 }, { D_0035EFA8 }, { D_0035F168 }, { D_0035F178 },
    /* 44 */ { D_0035EFA8 }, { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F188 },
    /* 48 */ { D_0035F198 }, { D_0035F1A8 }, { D_0035F1B8 }, { D_0035F1C8 },
    /* 52 */ { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F1D8 }, { D_0035EFA8 },
    /* 56 */ { D_0035F1E8 }, { D_0035F1F8 }, { D_0035F208 }, { D_0035EFA8 },
    /* 60 */ { D_0035EFA8 }, { D_0035F218 }, { D_0035F228 }, { D_0035EFA8 },
    /* 64 */ { D_0035F238 }, { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F248 },
    /* 68 */ { D_0035EFA8 }, { D_0035EFA8 }, { D_0035F258 }, { D_0035EFA8 },
    /* 72 */ { D_0035F268 }, { D_0035EFA8 }, { D_0035EFA8 }, { D_0035EFA8 },
    /* 76 */ { D_0035EFA8 }, { D_0035F278 },
};
