// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-common -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttp_mem.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp_mem.c). Memory of the HTTP library: the xmalloc family (through
   replaceable function pointers), the user allocation hooks and the internal page pool. */

/* the donor headers' and sources' names for these */
#define calloc Libc_Calloc
#define pool_free lfree
#define pool_init lmalloc_init
#define pool_malloc lmalloc
#define pool_npages npages
#define pool_realloc lrealloc
#define pool_table ptes
#define pool_data base
#define pool_avail free_memory_size
#define pool_free_list frees
#define pool_head first_free
#define pool_lock memlock
#define pool_low min_free_memory_size
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"

extern void *(*sceHTTPLibMallocFunction)(size_t);

extern void *(*sceHTTPLibReallocFunction)(void *, size_t);

extern void (*sceHTTPLibFreeFunction)(void *);

unsigned int first_free __attribute__((aligned(8))) = 0xFFFFFFFF;

char D_0071A988[24] = "libhttp memory lock";

void *(*sceHTTPLibMallocFunction)(unsigned int size) = 0;

void *(*sceHTTPLibReallocFunction)(void *p, unsigned int size) = 0;

void (*sceHTTPLibFreeFunction)(void *p) = 0;

/* calloc through the replaceable malloc; fails on overflow of n * size. */
/* The allocator used by xmalloc and friends (NULL = libc), then the user
 * hooks and the caller address saved by the trampolines. */
// src: OPENBN src/http/scehttp_mem.c xcalloc
void *xcalloc(size_t n, size_t size) {
    size_t total = size * n;
    void *p;

    if ((size | n) > 0xffff) {
        if (n == 0) {
            return 0;
        }
        if (total / n != size) {
            return 0;
        }
    }
    if (sceHTTPLibMallocFunction) {
        p = (*sceHTTPLibMallocFunction)(total);
        if (p) {
            memset(p, 0, total);
        }
    } else {
        p = calloc(n, size);
    }
    return p;
}

struct PoolEntry {
    char type;
    char pad_01[3];
    unsigned int next;
    unsigned int prev;
    int count;
};

/* Head of a free piece in a split page; next and prev are offsets in the page. */
struct PoolChunk {
    int next;
    int prev;
};

extern struct PoolEntry *pool_table;

extern char *pool_data;

extern int pool_npages;

extern unsigned int pool_free_list[8];

/* first free block, -1 = pool not initialized */
extern unsigned int pool_head;

/* the pool's lock is a kernel semaphore here: WaitSema and SignalSema take its id */
extern int pool_lock;

extern unsigned int pool_avail;

extern unsigned int pool_low;

/* lowest pool_avail so far */
extern char D_0071A988[];

/* the semaphore's name, "httpLock" */
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

int CreateSema(struct SemaParam *param);

int WaitSema(int id);

int SignalSema(int id);

int pool_free(void *p);

/* Sets up the pool in the memory at mem; returns 0, or -1 if too small. */
// src: OPENBN src/http/scehttp_mem.c pool_init
int pool_init(unsigned int mem, int size) {
    char *aligned;
    int pad, pages, i, usable;
    struct SemaParam sema;

    aligned = (char *)((mem + 4095) & ~4095);
    pad = aligned - (char *)mem;
    pages = (size - pad) >> 12;
    i = (pages * 16 + 4095) >> 12;
    usable = pages - i;
    if (usable <= 0) {
        return -1;
    }
    pool_data = aligned + i * 4096;
    pool_npages = usable;
    pool_table = (struct PoolEntry *)aligned;
    memset(aligned, 0, pages * 16);
    pool_head = 0;
    pool_table->type = 2;
    pool_table->next = -1;
    pool_table->count = pool_npages;
    pool_table->prev = -1;
    for (i = 4; i < 12; i++) {
        pool_free_list[i - 4] = -1;
    }
    sema.option = (unsigned int)D_0071A988;
    sema.initCount = 1;
    pool_avail = pool_npages << 12;
    sema.maxCount = 1;
    pool_low = pool_npages << 12;
    pool_lock = CreateSema(&sema);
    return 0;
}

void *pool_malloc(size_t size);

void *pool_realloc(void *p, size_t size);

int pool_free(void *p);

/* Makes the library allocate from the pool at `pool` (no-op if pool is 0).
 * Returns 0, or -1 if the area is too small. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPInitMemory
int sceHTTPInitMemory(unsigned int pool, unsigned int size) {
    if (pool == 0) {
        return 0;
    }
    if (pool_init(pool, size)) {
        return -1;
    }
    sceHTTPLibMallocFunction = pool_malloc;
    sceHTTPLibReallocFunction = pool_realloc;
    sceHTTPLibFreeFunction = (void (*)(void *))pool_free;
    return 0;
}

/* Returns a piece of the smallest fitting size class, or a run of whole pages for sizes over 2048; 0 if none is
   free. */
// src: OPENBN src/http/scehttp_mem.c pool_malloc
void *pool_malloc(size_t size) {
    char *ret = 0;
    int *chunk = 0;
    unsigned int i, j;
    int k, shift;

    if (pool_head == -1) {
        return 0;
    }
    WaitSema(pool_lock);
    if (size > 2048) {
        k = (size + 4095) >> 12;
        size = k << 12;
        for (i = pool_head; i != -1; i = pool_table[i].next) {
            j = pool_table[i].count;
            if (k < j) {
                int n = i + j - k;

                ret = pool_data + (n << 12);
                pool_table[n].type = 1;
                pool_table[n].count = k;
                pool_table[i].count = j - k;
                pool_table[n - 1].type = 2;
                *(int *)(pool_data + ((n - 1) << 12)) = i;
                break;
            }
            if (j == k) {
                ret = pool_data + (i << 12);
                pool_table[i].type = 1;
                pool_table[i].count = j;
                j = pool_table[i].next;
                if (j != -1) {
                    pool_table[j].prev = pool_table[i].prev;
                }
                j = pool_table[i].prev;
                if (j == -1) {
                    pool_head = pool_table[i].next;
                } else {
                    pool_table[j].next = pool_table[i].next;
                }
                break;
            }
        }
        if (i == -1) {
            goto fail;
        }
        j = ((unsigned int)(ret - pool_data) >> 12) + k - 1;
        pool_table[j].type = 1;
    } else {
        for (shift = 4; shift < 12 && (1 << shift) < size; shift++) {
        }
        size = 1 << shift;
        k = pool_free_list[shift - 4];
        if (k != -1) {
            ret = pool_data + (k << 12) + pool_table[k].prev;
            pool_table[k].prev = *(int *)ret;
            if (*(int *)ret != -1) {
                ((int *)(pool_data + (k << 12) + *(int *)ret))[1] = -1;
            } else {
                pool_free_list[shift - 4] = pool_table[k].next;
            }
            pool_table[k].count--;
        } else {
            int n;

            i = pool_head;
            k = pool_table[i].count;
            if (k > 1) {
                pool_table[i].count = k - 1;
                n = i + k;
                pool_table[n - 2].type = 2;
                *(int *)(pool_data + ((n - 2) << 12)) = i;
                i = n - 1;
            } else {
                j = pool_table[i].next;
                if (j != -1) {
                    pool_table[j].prev = -1;
                }
                pool_head = pool_table[i].next;
            }
            ret = pool_data + (i << 12);
            pool_table[i].type = shift;
            pool_table[i].prev = size;
            pool_table[i].count = (1 << (12 - shift)) - 1;
            pool_free_list[shift - 4] = i;
            pool_table[i].next = -1;
            for (i = size; i < 4096; i += size) {
                chunk = (int *)(ret + i);
                chunk[0] = i + size;
                chunk[1] = i - size;
            }
            chunk[0] = -1;
            ((int *)(ret + size))[1] = -1;
        }
    }
    pool_avail -= size;
    if (pool_avail < pool_low) {
        pool_low = pool_avail;
    }
    SignalSema(pool_lock);
    return ret;

fail:
    SignalSema(pool_lock);
    return 0;
}

/* Grows by allocate-copy-free; a block that is big enough is kept. */
// src: OPENBN src/http/scehttp_mem.c pool_realloc
void *pool_realloc(void *p, size_t size) {
    unsigned int page;
    size_t old;
    void *q;

    if (p == 0) {
        return pool_malloc(size);
    }
    if (size == 0) {
        pool_free(p);
        return 0;
    }
    page = (unsigned int)((char *)p - pool_data) >> 12;
    if (page >= pool_npages) {
        return 0;
    }
    if (pool_table[page].type == 2) {
        return 0;
    }
    if (pool_table[page].type == 0) {
        return 0;
    }
    WaitSema(pool_lock);
    if (pool_table[page].type == 1) {
        old = pool_table[page].count << 12;
    } else {
        old = 1 << pool_table[page].type;
    }
    SignalSema(pool_lock);
    if (old >= size) {
        return p;
    }
    q = pool_malloc(size);
    if (q) {
        memcpy(q, p, old);
        pool_free(p);
    }
    return q;
}


/* Gives a piece or a run of pages back to the pool: a piece goes on its page's free list, and a page whose pieces
   are all free becomes a free page again; free pages join the free runs before and after them. Returns 0, or -1 if
   p is not an allocated block of the pool. */
// src: OPENBN src/http/scehttp_mem.c pool_free
int pool_free(void *p) {
    unsigned int i, next, prev, link, j, head;
    size_t size = 0;
    char *page;
    int shift, old, off, merged, count, cnt;

    i = (unsigned int)((char *)p - pool_data) >> 12;
    if (i >= pool_npages) {
        return -1;
    }
    if (pool_table[i].type == 2) {
        return -1;
    }
    if (pool_table[i].type == 0) {
        return -1;
    }
    WaitSema(pool_lock);
    shift = pool_table[i].type;
    if (shift != 1) {
        size = 1 << shift;
        page = pool_data + (i << 12);
        old = pool_table[i].prev;
        off = (char *)p - page;
        pool_table[i].prev = off;
        pool_table[i].count++;
        if (old == -1) {
            pool_table[i].next = pool_free_list[shift - 4];
            pool_free_list[shift - 4] = i;
        } else {
            ((struct PoolChunk *)(page + old))->prev = off;
        }
        ((struct PoolChunk *)(page + off))->next = old;
        ((struct PoolChunk *)(page + off))->prev = -1;
        if ((pool_table[i].count << shift) == 4096) {
            link = pool_table[i].next;
            if (i == pool_free_list[shift - 4]) {
                pool_free_list[shift - 4] = link;
            } else {
                j = pool_free_list[shift - 4];
                while (j != -1 && pool_table[j].next != i) {
                    j = pool_table[j].next;
                }
                if (j == -1) {
                    SignalSema(pool_lock);
                    return -1;
                }
                pool_table[j].next = link;
            }
            pool_table[i].type = 2;
            pool_table[i].count = 1;
        }
    } else {
        pool_table[i].type = 2;
    }
    if (pool_table[i].type == 2) {
        count = pool_table[i].count;
        if (size == 0) {
            size = count << 12;
        }
        merged = 0;
        if (i + count < pool_npages && pool_table[i + count].type == 2) {
            pool_table[i].next = pool_table[i + count].next;
            pool_table[i].prev = pool_table[i + count].prev;
            next = pool_table[i].next;
            prev = pool_table[i].prev;
            if (next != -1) {
                pool_table[next].prev = i;
            }
            if (prev == -1) {
                pool_head = i;
            } else {
                pool_table[prev].next = i;
            }
            cnt = pool_table[i + count].count;
            pool_table[i].count += cnt;
            merged = 1;
        }
        if (i != 0 && (pool_table[i - 1].type == 2 || pool_table[i - 1].type == 0)) {
            head = *(int *)(pool_data + ((i - 1) << 12));
            if (merged) {
                next = pool_table[i].next;
                prev = pool_table[i].prev;
                if (next != -1) {
                    pool_table[next].prev = prev;
                }
                if (prev == -1) {
                    pool_head = next;
                } else {
                    pool_table[prev].next = next;
                }
            }
            count = pool_table[i].count;
            pool_table[head].count += count;
            i = head;
            merged = 1;
        }
        count = pool_table[i].count;
        pool_table[i + count - 1].type = 2;
        *(int *)(pool_data + ((i + count - 1) << 12)) = i;
        if (!merged) {
            pool_table[i].next = pool_head;
            pool_table[i].prev = -1;
            if (pool_head != -1) {
                pool_table[pool_head].prev = i;
            }
            pool_head = i;
        }
    }
    pool_avail += size;
    SignalSema(pool_lock);
    return 0;
}

/* Reports the pool's free bytes and their lowest value; -1 unless the library allocates from its own pool. */
// src: OPENBN src/http/scehttp_mem.c sceHTTPGetMemoryStatus
int sceHTTPGetMemoryStatus(unsigned int *out_free, unsigned int *out_min) {
    if (sceHTTPLibMallocFunction != pool_malloc) {
        return -1;
    }
    if (out_free == 0 || out_min == 0) {
        return -1;
    }
    WaitSema(pool_lock);
    *out_free = pool_avail;
    *out_min = pool_low;
    SignalSema(pool_lock);
    return 0;
}

/* The application's allocators run with its own global pointer: the hooks save the caller's, switch, call and
   switch back. */

extern void *(*raw_malloc)(size_t);

extern void *(*raw_realloc)(void *, size_t);

extern void *(*raw_free)(void *);

extern void *raw_malloc_gp;

extern void *raw_realloc_gp;

extern void *raw_free_gp;

extern void *last_mfunc_ra;

void *cooked_malloc(size_t size) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_malloc_gp);
    p = raw_malloc(size);
    SET_GP(gp);
    return p;
}

void *cooked_realloc(void *old, size_t size) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_realloc_gp);
    p = raw_realloc(old, size);
    SET_GP(gp);
    return p;
}

void *cooked_free(void *old) {
    void *gp;
    void *p;

    GET_GP(gp);
    last_mfunc_ra = __builtin_return_address(0);
    SET_GP(raw_free_gp);
    p = raw_free(old);
    SET_GP(gp);
    return p;
}

void sceHTTPSetMallocFunction(void *(*fn)(size_t)) {
    raw_malloc = fn;
    GET_GP(raw_malloc_gp);
    sceHTTPLibMallocFunction = cooked_malloc;
}

void sceHTTPSetReallocFunction(void *(*fn)(void *, size_t)) {
    raw_realloc = fn;
    GET_GP(raw_realloc_gp);
    sceHTTPLibReallocFunction = cooked_realloc;
}

void sceHTTPSetFreeFunction(void *(*fn)(void *)) {
    raw_free = fn;
    GET_GP(raw_free_gp);
    sceHTTPLibFreeFunction = (void (*)(void *))cooked_free;
}
