// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > copy in netdnas > pagealloc.c */
/* netdnas: the page allocator under the library's heap (the same code as INSDNAS.BIN's): malloc_pages and map_pages of
   phkmalloc, FreeBSD's malloc.c. */
#include "http/types_5.h"

#define NULL 0

#ifdef VERSION_F2
/* File 2's symbol lists name this routine D_<File 1 address>. */
#define func_006C8A18 D_006C8A18
#endif

typedef struct PageSpan {
    struct PageSpan *next; /* 0x00 */
    struct PageSpan *prev; /* 0x04 */
    u32 addr;              /* 0x08 */
    s32 unkC;              /* 0x0C */
    u32 pages;             /* 0x10: the span's size, in bytes despite the name */
} PageSpan;

extern u32 D_0078BB04;      /* end of the arena */
extern u32 D_0078BB08;      /* top of the used part */
extern s32 D_0078BB0C;      /* bytes in a page */
extern s32 D_0078BB10;      /* log2 of a page */
extern u32 D_0078BB14;      /* a page less one */
extern s32 D_0078BB20;
extern u32 D_0078BB24;
extern s32 D_0078BB28;
extern u32 *D_0078BB2C;     /* one state word per page */
extern u32 D_0078BB30;      /* pages the state table covers */
extern PageSpan *D_0078BB38; /* free spans */
extern s32 D_0078BB64;      /* fill new pages */
extern PageSpan *D_0078BB68;
extern s32 D_0078BB7C;      /* bytes allocated */
extern u32 D_0078BB80;      /* pages allocated */
extern s32 D_0078BB84;      /* most bytes allocated */
extern u32 D_0078BB88;      /* most pages allocated */

void *memset(void *dst, s32 c, u32 n);
void func_006C8A18(PageSpan *span);

/* Takes `pages` pages from the top of the arena; 0 if it or the state table is full. */
u32 func_006C7B70(u32 pages) {
    u32 old = D_0078BB08;
    u32 top = old + (pages << D_0078BB10);

    if (top > D_0078BB04) {
        return 0;
    }
    D_0078BB08 = top;
    D_0078BB28 = ((top + D_0078BB20) >> D_0078BB10) - D_0078BB24 - 1;
    return ((top + D_0078BB20) >> D_0078BB10) - D_0078BB24 < D_0078BB30 ? old : 0;
}

/* Hands out whole pages for `size` bytes: the first free span big enough, else new pages from the arena. */
u32 func_006C7BE8(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    size = (size + D_0078BB14) & ~D_0078BB14;
    for (span = D_0078BB38;; span = span->next) {
        if (span == NULL) {
            goto searched;
        }
        if (span->pages >= size) {
            break;
        }
    }
    addr = span->addr;
    if (span->pages == size) {
        if (span->next != NULL) {
            span->next->prev = span->prev;
        }
        span->prev->next = span->next;
        used = span;
    } else {
        /* match: a loop note between the two stores keeps the second scheduling pass from moving the address
           addition above the size store */
        do {
            span->pages -= size;
        } while (0);
        span->addr = addr + size;
    }
searched:
    size >>= D_0078BB10;
    if (addr == 0) {
        addr = func_006C7B70(size);
        if (addr == 0) {
            goto done;
        }
    }
    index = ((addr + D_0078BB20) >> D_0078BB10) - D_0078BB24;
    D_0078BB2C[index] = 2;
    for (i = 1; i < size; i++) {
        D_0078BB2C[index + i] = 3;
    }
    if (D_0078BB64 != 0) {
        memset((void *)addr, 0xD0, size << D_0078BB10);
    }
    D_0078BB80 += size;
    if (D_0078BB80 > D_0078BB88) {
        D_0078BB88 = D_0078BB80;
        D_0078BB84 = D_0078BB80 * D_0078BB0C;
    }
    D_0078BB7C += size * D_0078BB0C;
done:
    if (used != NULL) {
        if (D_0078BB68 == NULL) {
            D_0078BB68 = used;
        } else {
            func_006C8A18(used);
        }
    }
    return addr;
}
