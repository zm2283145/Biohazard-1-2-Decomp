// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM
/* BOTH GAMES | libraries > sony > libkernl > libkernl_2.c */
/* From Shin Megami Tensei III's decomp (Megami-Decomps/smt3-decomp, used with the owner's permission): src/smt3/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define _sceSDC _sceIDC
#include "sdk/common_12.h"
#include "sdk/newlib_stat_2.h"
#include "sdk/sdk_libgcc_3.h"
#include "sdk/ps2asm_3.h"
#include "sdk/sif_rpc_3.h"
#include "sdk/ps2asm_3.h"

extern s32 DIntr(void);

extern s32 EIntr(void);

extern void _sceSDC(void *start, void *end);

// src: SMT3 src/smt3/sdk/libkernl.c SyncDCache
void SyncDCache(void *start, void *end) __asm__("InvalidDCache");

void SyncDCache(void *start, void *end)  {
    u32 status;

    EE_READ_STATUS(status);
    status &= EE_STATUS_EIE;
    if (status != 0) {
        DIntr();
    }
    _sceSDC(EE_ADDR_PTR(EE_ADDR(start) & ~63U),
             EE_ADDR_PTR(EE_ADDR(end) & ~63U));
    if (status != 0) {
        EIntr();
    }
}

extern void _sceIDC(void *start, void *end);

void InvalidDCache(void *start, void *end);

#undef TTY_CALLBACK_WORD
#include "sdk/sifDmaTransfer.h"
#include "sdk/sdk_libkernl_3.h"

extern s32 DIntr(void);

extern s32 EIntr(void);

#include "sdk/sdk_rpc_client_layout.h"
#include "sdk/sdk_libkernl_fs_iob.h"

s32 DIntr(void);

s32 EIntr(void);

#include "sdk/sdk_kernel_startup_entries.h"
#include "sdk/sdk_kernel_alarm_entries.h"
#include "sdk/sdk_kernel_tlb_entry.h"
