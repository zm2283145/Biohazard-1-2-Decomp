// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > rcom > copy in netdnas > rcom_extra_nsa_b3.c */
/* netdnas: adding two big numbers, and recording a block in a memory pool, from the RSA RCOM library (the bodies are
   the library's own). */

#define CMP_Add func_0071C840
#define CMP_realloc func_0071E3F8
#define CMP_reallocNoCopy func_0071E4F0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#endif

#include "rcom/bsafe.h"
#include "rcom/cmp.h"


// src: OPENBN ref/rcom-1.1.0 CMP_Add
/* dst = a + b: adds the longer operand and the shorter one word by word with the carry; a final
 * carry becomes a new word 1. The first reallocation does not keep the contents, the second one
 * (for the carry word) does. */
int CMP_Add(CMPInt *a, CMPInt *b, CMPInt *dst)
{
    int bigLen;
    unsigned long *bigV;
    int smallLen;
    unsigned long *smallV;
    unsigned long *out;
    unsigned long carry;
    int i;
    int rc;
    if (a->length >= b->length) {
        bigV = a->value;
        bigLen = a->length;
        smallV = b->value;
        smallLen = b->length;
    } else {
        bigV = b->value;
        bigLen = b->length;
        smallV = a->value;
        smallLen = a->length;
    }

    if (dst->allocated < bigLen) {
        rc = CMP_reallocNoCopy(bigLen + 1, dst);
        if (rc != 0)
            return rc;
    }

    out = dst->value;
    carry = 0;
    i = 0;
    while (i < smallLen) {
        unsigned long t = *smallV + *bigV;
        unsigned long s = t + carry;
        *out = s;
        if (t < *smallV || s < t)
            carry = 1;
        else
            carry = 0;
        i++;
        bigV++;
        smallV++;
        out++;
    }

    for (; i < bigLen; i++) {
        unsigned long v = *bigV + carry;
        *out = v;
        out++;
        carry = (v < *bigV);
        bigV++;
    }
    dst->length = i;

    if (carry == 0)
        return 0;

    i = i + 1;
    if (dst->allocated < i) {
        rc = CMP_realloc(i, dst);
        if (rc != 0)
            return rc;
    }
    dst->length = i;
    dst->value[bigLen] = 1;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptHelper (the same code; this copy takes the size before the block)
/* Records the block `data` of `size` bytes, with its destructor, in the pool; grows the table of entries by ten when it
   is full. 600 when the table cannot grow. */
int func_00724048(BsafeMemoryPool *pool, unsigned int size, void *data, BsafeDestructorFn destructor)
{
    if (pool->capacity < pool->count + 1) {
        unsigned int newCapacity = pool->count + 10;
        void *newBuf = T_malloc(newCapacity * sizeof(BsafePoolEntry));
        if (newBuf == 0)
            return 600;
        T_memcpy(newBuf, pool->entries, pool->count * sizeof(BsafePoolEntry));
        T_free(pool->entries);
        pool->entries = newBuf;
        pool->capacity = newCapacity;
    }
    pool->entries[pool->count].dataPtr = data;
    pool->entries[pool->count].size = size;
    {
        unsigned int cnt = pool->count;
        pool->entries[cnt].destructor = destructor;
        cnt++;
        pool->count = cnt;
    }
    return 0;
}
