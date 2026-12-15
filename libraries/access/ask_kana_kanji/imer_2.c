/* BOTH GAMES | libraries > access > ask kana kanji > imer_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the pool of memory cells its lists are made of.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imer.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "capcom/types_4.h"

#define first_init_5 D_0023B7B0
#define free_univ D_0023C180        /* the first free cell */

#define CELL_SIZE 0x18

typedef struct BS BS;
typedef struct KH KH;
typedef struct KL KL;

struct KL {
    BS *bs;         /* 0x00 */
    u16 pri;        /* 0x04 */
    KH *kh;         /* 0x08 */
    KL *next;       /* 0x0C */
};

extern u8 mem[72000];
extern void *free_univ;
extern int first_init_5;

/* Links the pool's 3000 cells into the list of free ones. */
// src: MH1 0x002479D0
void init_univmem(void) {
    u8 *p;

    free_univ = mem;
    for (p = mem; p < mem + sizeof(mem) - CELL_SIZE; p += CELL_SIZE) {
        *(u8 **)p = p + CELL_SIZE;
    }
    *(u8 **)p = 0;
    first_init_5 = 0;
}

/* Takes a cell from the pool; 0 when none is left. */
// src: MH1 0x00247A90
void *alloc_mem(void) {
    void *r;

    r = free_univ;
    if (r == 0) {
        return 0;
    }
    free_univ = *(void **)r;
    return r;
}

/* Gives a cell back to the pool. */
// src: MH1 0x00247AC0
void free_mem(void *p) {
    if (p != 0) {
        *(void **)p = free_univ;
        free_univ = p;
    }
}

/* Returns a cell for an entry of a candidate list by clause, or 0 when the memory is used up. */
// src: MH1 0x00247BA0
KL *alloc_klmem(void) {
    void *r;

    r = alloc_mem();
    if (r != 0) {
        return r;
    }
    return 0;
}

/* Frees a list of candidate lists by clause (not the candidates). */
// src: MH1 0x00247D30
void free_klmemlist(KL *l) {
    KL *n;

    while (l != 0) {
        n = l->next;
        free_mem(l);
        l = n;
    }
}
