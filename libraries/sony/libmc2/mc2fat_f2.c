// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > mc2fat_f2.c */
/* main: Sony and C runtime library code (mc2fat). */
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatReadFatData func_00182A70

int _sceMcFatReadFatData(int idx, int n, int *err);

/* Returns a cluster's FAT entry: the link to the next cluster. A free cluster (0x7FFFFFFF) is an error here. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetNextClust
int _sceMcFatGetNextClust(int idx, int n, int *err) {
    int v = _sceMcFatReadFatData(idx, n, err);
    if (v == 0x7FFFFFFF) *err = 0x81019002;
    return v;
}
