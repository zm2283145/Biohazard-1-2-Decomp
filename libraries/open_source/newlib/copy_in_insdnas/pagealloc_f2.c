// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > copy in insdnas > pagealloc_f2.c */
/* INSDNAS.BIN (File 2): the page allocator under the installer's heap. */
#include "http/types_5.h"

#define NULL 0

typedef struct PageSpan {
    struct PageSpan *next; /* 0x00 */
    struct PageSpan *prev; /* 0x04 */
    u32 addr;              /* 0x08 */
    s32 unkC;              /* 0x0C */
    u32 pages;             /* 0x10 */
} PageSpan;

extern u32 D_006E0A84;      /* end of the arena */
extern u32 D_006E0A88;      /* top of the used part */
extern s32 D_006E0A8C;      /* bytes in a page */
extern s32 D_006E0A90;      /* log2 of a page */
extern u32 D_006E0A94;      /* a page less one */
extern s32 D_006E0AA0;
extern u32 D_006E0AA4;
extern s32 D_006E0AA8;
extern u32 *D_006E0AAC;     /* one state word per page */
extern u32 D_006E0AB0;      /* pages the state table covers */
extern PageSpan *D_006E0AB8; /* free spans */
extern s32 D_006E0AE4;      /* fill new pages */
extern PageSpan *D_006E0AE8;
extern s32 D_006E0AFC;      /* bytes allocated */
extern u32 D_006E0B00;      /* pages allocated */
extern s32 D_006E0B04;      /* most bytes allocated */
extern u32 D_006E0B08;      /* most pages allocated */

void *memset(void *dst, s32 c, u32 n);
void func_006B01C8(PageSpan *span);

/* Takes `pages` pages from the top of the arena; 0 if it or the state table is full. */
u32 func_006AF320(u32 pages) {
    u32 old = D_006E0A88;
    u32 top = old + (pages << D_006E0A90);

    if (top > D_006E0A84) {
        return 0;
    }
    D_006E0A88 = top;
    D_006E0AA8 = ((top + D_006E0AA0) >> D_006E0A90) - D_006E0AA4 - 1;
    return ((top + D_006E0AA0) >> D_006E0A90) - D_006E0AA4 < D_006E0AB0 ? old : 0;
}

/* Hands out whole pages for `size` bytes: the first free span big enough, else new pages from the arena. */
u32 func_006AF398(u32 size) {
    PageSpan *span;
    PageSpan *used = NULL;
    u32 addr = 0;
    u32 index;
    u32 i;

    size = (size + D_006E0A94) & ~D_006E0A94;
    /* match: the goto out of the search; with the found case inside a plain loop, the two stores below change
       places, or the loop itself differs when they are held by the do-while. */
    for (span = D_006E0AB8;; span = span->next) {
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
           addition above the page-count store */
        do {
            span->pages -= size;
        } while (0);
        span->addr = addr + size;
    }
searched:
    size >>= D_006E0A90;
    if (addr == 0) {
        addr = func_006AF320(size);
        if (addr == 0) {
            goto done;
        }
    }
    index = ((addr + D_006E0AA0) >> D_006E0A90) - D_006E0AA4;
    D_006E0AAC[index] = 2;
    for (i = 1; i < size; i++) {
        D_006E0AAC[index + i] = 3;
    }
    if (D_006E0AE4 != 0) {
        memset((void *)addr, 0xD0, size << D_006E0A90);
    }
    D_006E0B00 += size;
    if (D_006E0B00 > D_006E0B08) {
        D_006E0B08 = D_006E0B00;
        D_006E0B04 = D_006E0B00 * D_006E0A8C;
    }
    D_006E0AFC += size * D_006E0A8C;
done:
    if (used != NULL) {
        if (D_006E0AE8 == NULL) {
            D_006E0AE8 = used;
        } else {
            func_006B01C8(used);
        }
    }
    return addr;
}

#ifdef NON_MATCHING
/* func_006AF5A8: 11 words differ, the header size computation takes other registers. The match also needs
   -fno-strict-aliasing on this file, which keeps the free and total counts in memory in the loop that uses up the
   header's own blocks. */
/* One page cut into blocks of one size. */
typedef struct Slab {
    struct Slab *next; /* 0x00 */
    u32 addr;          /* 0x04 */
    u16 size;          /* 0x08: bytes in a block */
    u16 shift;         /* 0x0A: log2 of it */
    u16 left;          /* 0x0C: free blocks */
    u16 total;         /* 0x0E */
    u32 map[1];        /* 0x10: one bit per free block */
} Slab;

void *func_006AF928(u32 size);

/* Takes a page and makes it a slab of 1 << shift byte blocks, at the head of its size's list (the list heads are
   the first entries of the page state table). */
static inline s32 slab_new(u32 shift) {
    u32 page;
    s32 size;
    s32 head;
    u32 count;
    u32 n;
    s32 i;
    Slab *slab;

    page = func_006AF398(D_006E0A8C);
    if (page == 0) {
        return 0;
    }
    size = 1 << shift;
    D_006E0AFC -= D_006E0A8C;
    n = (u32)D_006E0A8C >> shift;
    head = ((n + 31) >> 5) * 4 + 16;
    if (head * 2 < size) {
        slab = func_006AF928(head);
        if (slab == NULL) {
            func_006B01C8((PageSpan *)page);
            return 0;
        }
    } else {
        slab = (Slab *)page;
    }
    slab->shift = shift;
    slab->size = 1 << shift;
    slab->addr = page;
    n = D_006E0A8C;
    n >>= shift;
    slab->total = n;
    slab->left = n;
    count = (u16)n;
    for (i = 0; count - i >= 32; i += 32) {
        slab->map[i / 32U] = 0xFFFFFFFF;
    }
    for (; i < (s32)count; i++) {
        slab->map[i / 32U] |= 1 << (i % 32U);
    }
    if ((u32)slab == slab->addr) {
        for (i = 0; (s32)head > 0; i++) {
            slab->map[i / 32U] &= ~(1 << (i % 32U));
            head -= 1 << shift;
            slab->left--;
            slab->total--;
        }
    }
    D_006E0AAC[((page + D_006E0AA0) >> D_006E0A90) - D_006E0AA4] = (u32)slab;
    slab->next = (Slab *)D_006E0AAC[shift];
    D_006E0AAC[shift] = (u32)slab;
    return 1;
}

/* Hands out a block of the smallest power of two that holds size bytes, 16 at least. */
u32 func_006AF5A8(u32 size) {
    u32 shift;
    u32 n;
    u32 bit;
    u32 *map;
    Slab *slab;

    if (size < 16) {
        size = 16;
    }
    size--;
    shift = 1;
    for (size >>= 1; size != 0; size >>= 1) {
        shift++;
    }
    if (D_006E0AAC[shift] == 0 && !slab_new(shift)) {
        return 0;
    }
    slab = (Slab *)D_006E0AAC[shift];
    for (map = slab->map; *map == 0; map++) {
    }
    n = 0;
    for (bit = 1; !(*map & bit); bit <<= 1) {
        n++;
    }
    *map ^= bit;
    if (--slab->left == 0) {
        D_006E0AAC[shift] = (u32)slab->next;
        slab->next = NULL;
    }
    n += (map - slab->map) * 32;
    n <<= slab->shift;
    if (D_006E0AE4 != 0) {
        memset((void *)(slab->addr + n), 0xD0, slab->size);
    }
    D_006E0AFC += slab->size;
    return slab->addr + n;
}
#endif
