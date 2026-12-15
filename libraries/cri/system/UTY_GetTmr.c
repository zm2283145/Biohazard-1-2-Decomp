// cc: ee-gcc2.96 -O2 -G0 -g3
/* BOTH GAMES | libraries > cri > system > UTY_GetTmr.c */
/* CRI's utilities (UTY): reading the timer.
   From a matched decomp.me scratch (decomp.me/scratch/3taxY). The variable names are the scratch's; each asm label
   gives the name the symbol lists have for that address. (The lists call the pointer at 0x00258680 utytmr_main; the
   scratch calls it utytmr_ptr and gives utytmr_main to the timer it points to.) */

typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;
typedef long Sint64;

typedef struct {
    Sint64 current;
    Uint16 count;
} Timer;

extern Sint32 utytmr_ch __asm__("D_00258658");
extern volatile Uint32 utytmr_lock __asm__("D_00258684");
extern volatile Timer utytmr_main __asm__("D_00258660");
extern volatile Timer utytmr_sub __asm__("D_00258670");
extern volatile Timer *volatile utytmr_ptr __asm__("utytmr_main");
extern volatile Uint32 *utytmr_t_count[] __asm__("D_00223210");

/* The timer's count extended to 64 bits: each time the 16-bit hardware count has wrapped, 0x10000 is added. A call that
   interrupts another works on a copy of the timer, so neither spoils the other's count. 0 when no timer is in use. */
// src: DECOMPME 3taxY.c UTY_GetTmr
Sint64 UTY_GetTmr(void) {
    Sint64 tmr;
    Uint16 count;

    if (utytmr_ch == -1) {
        return 0;
    }

    tmr = 0;
    utytmr_lock++;
    if (utytmr_lock == 1) {
        utytmr_sub = utytmr_main;
        utytmr_ptr = &utytmr_sub;
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        if (count < utytmr_main.count) {
            utytmr_main.current += 0x10000;
        }
        utytmr_main.count = count;
        tmr = count + utytmr_main.current;
        utytmr_ptr = &utytmr_main;
    } else {
        count = *utytmr_t_count[utytmr_ch] & 0xFFFF;
        tmr = count + utytmr_ptr->current;
        if (count < utytmr_ptr->count) {
            tmr += 0x10000;
        }
    }
    utytmr_lock--;
    return tmr;
}
