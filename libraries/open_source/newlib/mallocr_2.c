// cc: ee-gcc2.96 -O2 -G0 -DKH1_EN_TARGET -fdata-sections
/* BOTH GAMES | libraries > open source > newlib > mallocr_2.c */
/* From Kingdom Hearts' decomp (ShayVD/kh1-decomp, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libc/mallocr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define D_0046A9D0 __malloc_av_
#define D_0046ADE0 __malloc_top_pad
#define D_0046ADE8 __malloc_sbrk_base
#define D_0046ADF0 __malloc_max_sbrked_mem
#define D_0046ADF8 __malloc_max_total_mem
#define D_0046AE00 __malloc_current_mallinfo
#include "libc/reent_3.h"
#define INTERNAL_SIZE_T size_t
#define Void_t void
#define RARG struct _reent *reent_ptr,

void *_sbrk_r(struct _reent *, int);

void _free_r(struct _reent *, void *);

#define MORECORE(size) _sbrk_r(reent_ptr, (size))
#define MORECORE_FAILURE (-1)
#define malloc_getpagesize (4096)
#define fREe(p) _free_r(reent_ptr, p)

extern struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;  
    INTERNAL_SIZE_T size;       
    struct malloc_chunk *fd;    
    struct malloc_chunk *bk;
};

typedef struct malloc_chunk *mchunkptr;

#define SIZE_SZ (sizeof(INTERNAL_SIZE_T))
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MINSIZE (sizeof(struct malloc_chunk))
#define chunk2mem(p) ((Void_t *) ((char *) (p) + 2 * SIZE_SZ))
#define PREV_INUSE 0x1
#define IS_MMAPPED 0x2
#define SIZE_BITS (PREV_INUSE | IS_MMAPPED)
#define chunk_at_offset(p, s) ((mchunkptr) (((char *) (p)) + (s)))
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define set_head(p, s) ((p)->size = (s))
#define NAV 128 /* number of bins */

typedef struct malloc_chunk *mbinptr;

extern mbinptr D_0046A9D0[NAV * 2 + 2];

extern unsigned long D_0046ADE0;

extern char *D_0046ADE8;

extern unsigned long D_0046ADF0;

extern unsigned long D_0046ADF8;

extern struct mallinfo {
    int arena;     
    int ordblks;   
    int smblks;    
    int hblks;     
    int hblkhd;    
    int usmblks;   
    int fsmblks;   
    int uordblks;  
    int fordblks;  
    int keepcost;  
};

extern struct mallinfo D_0046AE00;

#define av_ D_0046A9D0
#define top_pad D_0046ADE0
#define sbrk_base D_0046ADE8
#define max_sbrked_mem D_0046ADF0
#define max_total_mem D_0046ADF8
#define current_mallinfo D_0046AE00
#define sbrked_mem current_mallinfo.arena
#define bin_at(i) ((mbinptr) ((char *) &(av_[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)            /* The topmost chunk */
#define initial_top ((mchunkptr) (bin_at(0)))

unsigned long __malloc_max_sbrked_mem = 0;

unsigned long __malloc_max_total_mem = 0;

char *__malloc_sbrk_base = (char *)0xffffffff;

struct mallinfo __malloc_current_mallinfo = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

// src: KH1 src/sdk/libc/mallocr.c malloc_extend_top
void malloc_extend_top(RARG INTERNAL_SIZE_T nb)  {
    char *brk;                      /* return value from sbrk */
    INTERNAL_SIZE_T front_misalign; /* unusable bytes at front of sbrked space */
    INTERNAL_SIZE_T correction;     /* bytes for 2nd sbrk call */
    char *new_brk;                  /* return of 2nd sbrk call */
    INTERNAL_SIZE_T top_size;       /* new size of top chunk */

    mchunkptr old_top = top; /* Record state of old top */
    INTERNAL_SIZE_T old_top_size = chunksize(old_top);
    char *old_end = (char *) (chunk_at_offset(old_top, old_top_size));

    /* Pad request with top_pad plus minimal overhead */

    INTERNAL_SIZE_T sbrk_size = nb + top_pad + MINSIZE;
    unsigned long pagesz = malloc_getpagesize;

    /* If not the first time through, round to preserve page boundary */
    /* Otherwise, we need to correct to a page size below anyway. */
    /* (We also correct below if an intervening foreign sbrk call.) */

    if (sbrk_base != (char *) (-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *) (MORECORE(sbrk_size));

    /* Fail if sbrk failed or if a foreign sbrk call killed our space */
    if (brk == (char *) (MORECORE_FAILURE) || (brk < old_end && old_top != initial_top))
        return;

    sbrked_mem += sbrk_size;

    if (brk == old_end) { /* can just add bytes to current top */
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    } else {
        if (sbrk_base == (char *) (-1)) /* First time through. Record base */
            sbrk_base = brk;
        else /* Someone else called sbrk().  Count those bytes as sbrked_mem. */
            sbrked_mem += brk - (char *) old_end;

        /* Guarantee alignment of first new chunk made from this space */
        front_misalign = (unsigned long) chunk2mem(brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT) - front_misalign;
            brk += correction;
        } else
            correction = 0;

        /* Guarantee the next brk will be at a page boundary */
        correction += pagesz - ((unsigned long) (brk + sbrk_size) & (pagesz - 1));

        /* Allocate correction */
        new_brk = (char *) (MORECORE(correction));
        if (new_brk == (char *) (MORECORE_FAILURE))
            return;

        sbrked_mem += correction;

        top = (mchunkptr) brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);

        if (old_top != initial_top) {
            /* There must have been an intervening foreign sbrk call. */
            /* A double fence post is necessary to prevent consolidation */

            /* If not enough space to do this, then user did something very wrong */
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE); /* will force null return from malloc */
                return;
            }

            /* Also keep size a multiple of MALLOC_ALIGNMENT */
            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            /* If possible, release the rest. */
            if (old_top_size >= MINSIZE)
                fREe(chunk2mem(old_top));
        }
    }

    if ((unsigned long) sbrked_mem > (unsigned long) max_sbrked_mem)
        max_sbrked_mem = sbrked_mem;
    if ((unsigned long) (sbrked_mem) > (unsigned long) max_total_mem)
        max_total_mem = sbrked_mem;
}

void _free_r(RARG Void_t *mem);
