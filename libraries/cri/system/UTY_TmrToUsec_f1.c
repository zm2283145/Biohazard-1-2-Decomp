// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > system > UTY_TmrToUsec_f1.c */
/* CRI utilities: timer ticks in microseconds.
   From a matched decomp.me scratch (decomp.me/scratch/XLklB). */

typedef long int Sint64;

extern Sint64 utytmr_unit;      /* ticks in a second */

/* Turns timer ticks into microseconds. */
// src: DECOMPME XLklB.c UTY_TmrToUsec
Sint64 UTY_TmrToUsec(Sint64 tmr) {
    return (tmr * 1000000) / utytmr_unit;
}
