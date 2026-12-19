/* BOTH GAMES | engine > pictures and textures > vram_slots.c */
/* GS memory slots for textures: the address-ordered slot list and choosing textures to evict.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/vram_slots.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define VramSlot_Insert flPS2ChainVramWork
#define gTexRecs flTexture
#define gVramSlotHead flVramList

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/mem_util.h"
#define VRAM_END 0x4000     /* GS memory, 256-byte blocks */

/* VramSlot_Insert: graphics memory slot, insert.
   Links slot into the slot list after pos (at the head when pos is NULL).
   Both games. */
// src: MH2 0x0017EAA0
// src: MH1 0x0018B550
void VramSlot_Insert(VramSlot *pos, VramSlot *slot) {
    VramSlot *next = NULL;

    if (pos != NULL) {
        next = pos->next;
        pos->next = slot;
    } else if (gVramSlotHead == NULL) {
        gVramSlotHead = slot;
    } else {
        next = gVramSlotHead;
        gVramSlotHead = slot;
    }
    slot->prev = pos;
    slot->next = next;
    if (next != NULL) {
        next->prev = slot;
    }
}

/*
 * The slot from which texRec can take GS memory by evicting the textures
 * there that are not among the handleCount handles (pass 0: only textures
 * drawn on demand, TEX_MODE_DEFERRED or TEX_MODE_ON_DEMAND; pass 1: any).
 * The slot must start at an address aligned for texRec. Returns NULL when
 * there are no slots, 1 when texRec fits after the last one, -1 when
 * nothing can be evicted. Each goto leaves the checks, loops included,
 * for the next slot.
 * Both games.
 */
// src: MH2 0x0017F040
VramSlot *VramSlot_FindVictim(TexRec *texRec, u32 *handles, s32 handleCount) {
    VramSlot *runSlot;
    VramSlot *first;
    s32 pass = 0;
    s32 i;
    VramSlot *slot;
    VramSlot *last;
    u32 alignedAddr;
    u32 handle;

    for (;;) {
        slot = gVramSlotHead;
        if (slot == NULL) {
            return NULL;
        }
        do {
            if (pass == 0 && slot->mode != TEX_MODE_DEFERRED && slot->mode != TEX_MODE_ON_DEMAND) {
                goto next;
            }
            for (i = 0; i < handleCount; i++) {
                handle = handles[i];
                if (TEX_HANDLE_TEX(handle) != 0 && &gTexRecs[TEX_HANDLE_TEX(handle) - 1] == slot->tex) {
                    goto next;
                }
                if (TEX_HANDLE_PAL(handle) != 0 && &gPalRecs[TEX_HANDLE_PAL(handle) - 1] == slot->tex) {
                    goto next;
                }
            }
            alignedAddr = ~(texRec->align - 1) & (slot->addr + (texRec->align - 1));
            if (slot->addr != alignedAddr) {
                goto next;
            }
            runSlot = slot->next;
            if (runSlot == NULL) {
                if (VRAM_END - alignedAddr < texRec->blocks) {
                    goto next;
                }
                return slot;
            }
            first = slot;
            while (runSlot->addr - alignedAddr < texRec->blocks) {
                slot = runSlot;
                if (pass == 0 && runSlot->mode != TEX_MODE_DEFERRED && runSlot->mode != TEX_MODE_ON_DEMAND) {
                    goto next;
                }
                for (i = 0; i < handleCount; i++) {
                    handle = handles[i];
                    if (TEX_HANDLE_TEX(handle) != 0 && &gTexRecs[TEX_HANDLE_TEX(handle) - 1] == runSlot->tex) {
                        goto next;
                    }
                    if (TEX_HANDLE_PAL(handle) != 0 && &gPalRecs[TEX_HANDLE_PAL(handle) - 1] == runSlot->tex) {
                        goto next;
                    }
                }
                runSlot = runSlot->next;
                if (runSlot == NULL) {
                    if (VRAM_END - alignedAddr < texRec->blocks) {
                        goto next;
                    }
                    return first;
                }
            }
            return first;
        next:
            last = slot;
            slot = slot->next;
        } while (slot != NULL);
        if (VRAM_END - (last->addr + last->blocks) >= texRec->blocks) {
            return (VramSlot *)1;
        }
        if (pass != 0) {
            break;
        }
        pass++;
    }
    return (VramSlot *)-1;
}
