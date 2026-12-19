#ifndef RESULT_WORK_H
#define RESULT_WORK_H

#include "common.h"

/* The work of the results screen, the save notice and the error picture (0x540 bytes, in the script buffer;
   game flow > room change > results.c and results_f2.c). Its layout differs between the two games:
   File 1 has ResultWork, File 2 ResultSceneWork. Each file that uses it declares the variable gResultWork itself. */

/* File 2 plays its results as a scene: a mode, a step and the pictures' texture slots. */
typedef struct {
    u8 mode;                /* 0x000: 1 runs the step handlers, 2 draws the note */
    u8 step;                /* 0x001 */
    u8 pad02[0xA];
    s32 tex[16];            /* 0x00C: the resource slots of the pictures (resources 0x2600 up) */
    u8 *eventText;          /* 0x04C: the first text file, one text per page */
    u8 pad50[0x90 - 0x50];
    s32 unk90;              /* 0x090 */
    u8 pad94[0xB4 - 0x94];
    u8 *noteText;           /* 0x0B4: the second text file, 0x100 bytes a note */
    u8 padB8[0x214 - 0xB8];
    s32 noteIndex;          /* 0x214: the note that is drawn */
    char noteLine[0x100];   /* 0x218: the decoded note */
} ResultSceneWork;

/* File 1's results screen. */
typedef struct {
    u8 pad00[0xC];
    s32 tex[6];             /* 0x00C: resources 0x2600 to 0x2605 */
    u8 pad24[0x4C - 0x24];
    u8 *eventText;          /* 0x04C: evelist.dat (the list of events), */
    char line[0x40];        /* 0x050: the line decoded last */
    u8 *itemText;           /* 0x090: spitem.dat (the special items) */
    u8 pad94[0xB4 - 0x94];
    u8 *noteText;           /* 0x0B4: and newfact.dat, one after the other */
    s32 count;              /* 0x0B8: the entries of the list */
    s32 first;              /* 0x0BC: the first entry shown */
    s32 items[67];          /* 0x0C0 */
    s32 page;               /* 0x1CC: the page; also the row of the picture table */
    u8 pad1D0[0x31C - 0x1D0];
    u16 cursorFrame;        /* 0x31C: counts 0 to 0x1F, a step per sprite drawn */
    u8 pad31E[2];
    char lineA[0x40];       /* 0x320: two lines of text */
    char lineB[0x40];       /* 0x360 */
    u8 pad3A0[0x525 - 0x3A0];
    u8 entryBits;           /* 0x525: a bit per entry */
    s8 entryCount;          /* 0x526: how many entries count */
    u8 pad527[0x530 - 0x527];
    s32 entryState[3];      /* 0x530: per entry (2: does not count) */
    u8 pad53C[4];
} ResultWork;

#endif
