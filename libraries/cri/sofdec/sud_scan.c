// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > sofdec > sud_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

void SUD_SetFmtTypeToBuf(char *dst, int *flags);


char D_00223190[8] = "<%06X>";

char D_00223198[8] = "01";

char D_002231A0[8] = "\n";

volatile unsigned int *D_00223200[4] = {
    (volatile unsigned int *)0x10000010, (volatile unsigned int *)0x10000810, (volatile unsigned int *)0x10001010,
    (volatile unsigned int *)0x10001810,
};

char D_00223180[16] = "<SUDPS_>";

volatile unsigned int *D_00223210[4] = {
    (volatile unsigned int *)0x10000000, (volatile unsigned int *)0x10000800, (volatile unsigned int *)0x10001000,
    (volatile unsigned int *)0x10001800,
};

// src: DW4 src/cri/sud.c SUD_MakePicUsrDat
void SUD_MakePicUsrDat(char *out, int unused, int *flags)  {
    char number[16];
    char *field;
    strncpy(out, D_00223180 /* "<SUDPS_>" */, 8);
    sprintf(number, D_00223190 /* "<%06X>" */, 5); /* Outbreak's SUD version */
    field = out + 16;
    strcat(out, number);
    strncpy(field, D_00223198 /* "02" */, 2);
    SUD_SetFmtTypeToBuf(field, flags);
    strcat(field, D_002231A0 /* "\n" */);
}

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

/* A hardware timer's last count and the time before it. */
typedef struct UtyTmr {
    long long base;
    short last;
} UtyTmr;
extern int D_00211F08;
extern int D_00258658;
extern long long utytmr_unit;
extern volatile unsigned int *D_00223200[];
extern volatile unsigned int *D_00223210[];
extern volatile UtyTmr D_00258660;
extern volatile UtyTmr D_00258670;
extern UtyTmr *volatile utytmr_main;
extern volatile int D_00258684;

/* Starts the library's timer on the given hardware channel (-1 for none): puts the channel in the mode the
   library counts with (the count restarts from zero then) and clears the two software counters. */
/* match: the timer words are volatile, which keeps the last two stores after the structure copy */
void UTY_InitTmr(int channel) {
    if (D_00211F08 != 0 && D_00258658 == channel) {
        return;
    }
    D_00211F08 = 1;
    D_00258658 = channel;
    if (channel == -1) {
        utytmr_unit = 1;
        return;
    }
    utytmr_unit = 0x8CA00;
    if ((*D_00223200[channel] & 0xC7) != 0x82) {
        *D_00223210[channel] = 0;
        *D_00223200[channel] = 0x82;
    }
    D_00258660.last = *D_00223210[channel];
    D_00258660.base = 0;
    D_00258670 = D_00258660;
    utytmr_main = &D_00258660;
    D_00258684 = 0;
}
