// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > system > func_0017E728_f2.c */
/* CRI Sofdec timer: a running total.
   From a matched decomp.me scratch (decomp.me/scratch/aSe2o). */
#define UTY_AddTsum func_0017E728

typedef int Sint32;
typedef long int Sint64;

typedef struct {
    Sint64 current;
    Sint64 min;
    Sint64 max;
    Sint32 count;
} SftmrTsum;

/* Adds a time to the total, counts it, and keeps it when it is the shortest or longest so far. */
// src: DECOMPME aSe2o.c UTY_AddTsum
void UTY_AddTsum(SftmrTsum* tsum, Sint64 delta) {
    tsum->current += delta;
    tsum->min = (delta < tsum->min) ? delta : tsum->min;
    tsum->max = (delta > tsum->max) ? delta : tsum->max;
    tsum->count++;
}
