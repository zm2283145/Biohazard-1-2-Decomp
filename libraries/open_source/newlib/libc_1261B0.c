// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > open source > newlib > libc_1261B0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_1261B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_004868D0 __sce_sema_id
#define D_00489BA0 __malloc_lock_owner
#define D_00489BA4 call_count

extern int D_00489BA0;

extern int D_00489BA4;

extern int D_004868D0;

extern int GetThreadId(void);

extern void WaitSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocLock
void Newlib_MallocLock(void) __asm__("__malloc_lock");

void Newlib_MallocLock(void)  {
    int self = GetThreadId();
    if (D_00489BA0 == self) {
        D_00489BA4++;
        return;
    }
    WaitSema(D_004868D0);
    D_00489BA0 = self;
    D_00489BA4++;
}

extern int D_00489BA4;

extern int D_00489BA0;

extern void SignalSema(int);

// src: SYPHON src/lib/libc/libc_1261B0.c Newlib_MallocUnlock
void Newlib_MallocUnlock(void) __asm__("__malloc_unlock");

void Newlib_MallocUnlock(void)  {
    if (--D_00489BA4 == 0) {
        D_00489BA0 = -1;
        SignalSema(D_004868D0);
    }
}

#ifdef VERSION_F2
unsigned int __tbl___malloc_lock_owner_f2_0[6] __asm__("__malloc_lock_owner") __attribute__((section(".data.__malloc_lock_owner"))) = {
    0xFFFFFFFFU, 0x00000000U, 0x49497350U, 0x6762696CU, 0x68706172U, 0x30303832U,
};
unsigned int __tbl___sce_sema_id_f2_1[2] __asm__("__sce_sema_id") __attribute__((section(".data.__sce_sema_id"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl___malloc_lock_owner_f1_0[6] __asm__("__malloc_lock_owner") __attribute__((section(".data.__malloc_lock_owner"))) = {
    0xFFFFFFFFU, 0x00000000U, 0x49497350U, 0x6762696CU, 0x68706172U, 0x30303832U,
};
unsigned int __tbl___sce_sema_id_f1_1[2] __asm__("__sce_sema_id") __attribute__((section(".data.__sce_sema_id"))) = {
    0x00000000U, 0x00000000U,
};
#endif
