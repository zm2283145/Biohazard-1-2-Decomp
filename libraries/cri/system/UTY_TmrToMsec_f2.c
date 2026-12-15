// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > system > UTY_TmrToMsec_f2.c */
/* CRI utilities: timer ticks in milliseconds.
   From a matched decomp.me scratch (decomp.me/scratch/Ijdtu). */

typedef long int Sint64;

extern Sint64 utytmr_unit;      /* ticks in a second */

/* Turns timer ticks into milliseconds. */
// src: DECOMPME Ijdtu.c UTY_TmrToMsec
Sint64 UTY_TmrToMsec(Sint64 tmr) {
    return (tmr * 1000) / utytmr_unit;
}
