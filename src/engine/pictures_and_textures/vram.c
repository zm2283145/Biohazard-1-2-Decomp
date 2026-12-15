/* BOTH GAMES | engine > pictures and textures > vram.c */
/* GS memory allocation: the stack of fixed blocks and the list of textures now in VRAM. */
#include "system.h"

/* Takes the first unused video memory record, or NULL when all 0x200 are in use. */
// src: MH1 0x0018B450
TexEntry *flPS2PullVramWork(void) {
    s32 i;

    for (i = 0; i < 512; i++) {
        if (flVramControl[i].addr == 0) {
            D_0023BA68++;
            return &flVramControl[i];
        }
    }
    return NULL;
}

/* Unlinks a video memory record from the list and frees it. */
// src: MH1 0x0018B4C0
void flPS2PushVramWork(TexEntry *e) {
    TexEntry *prev = e->prev;
    TexEntry *next = e->next;

    if (prev != NULL) {
        prev->next = next;
    } else if (next != NULL) {
        flVramList = next;
    } else {
        flVramList = NULL;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (e->tex != NULL) {
        e->tex->inVram = 0;
        e->tex->owner = 4;
    }
    flMemset(e, 0, sizeof(TexEntry));
    D_0023BA68--;
}

/* The VRAM allocation holding texture t, if it's in VRAM. */
// src: MH1 0x0018B5A0
TexEntry *flPS2SearchVramList(FlTexture *t) {
    TexEntry *e;

    for (e = flVramList; e != NULL; e = e->next) {
        if (e->tex == t) {
            return e;
        }
    }
    return NULL;
}

/* Takes texture t out of VRAM. */
// src: MH1 0x0018B870
s32 flPS2DeleteVramList(FlTexture *t) {
    TexEntry *e = flPS2SearchVramList(t);

    if (e != NULL) {
        flPS2PushVramWork(e);
    }
    return 1;
}

/* Frees every video memory record. */
// src: MH1 0x0018B820
s32 flPS2DeleteAllVramList(void) {
    while (flVramList != NULL) {
        flPS2PushVramWork(flVramList);
    }
    return 1;
}

/* Reserves a block of video memory of the given size and returns its address, or 0 when none is left. */
u32 Vram_AllocBlock(u32 size) {
    s32 i;
    u32 blocks;
    VramBlock *b;

    if (D_0023BA60 >= 6) {
        return 0;
    }
    flPS2DeleteAllVramList();
    blocks = (((size + 0xFF) >> 8) + 0x1F) & ~0x1F;
    for (b = D_0027E2C0, i = 0; i < 6; b++, i++) {
        if (b->used == 0) {
            break;
        }
    }
    b->used = 1;
    b->addr = flPs2State.vramNext;
    b->size = blocks;
    D_0023BA60++;
    flPs2State.vramNext += blocks;
    return b->addr;
}

/* Frees the block at addr: blocks are a stack, so the allocator goes back to it.
   @bug: the search runs over 0x200 entries of the 6-entry table and only index 6 counts as "not found", so an
   address with no match clears memory past the table; and the signed halfword read never matches an address
   with bit 15 set. */
void release_vram_block(u32 addr) {
    s32 i;
    VramBlock *b;

    for (b = D_0027E2C0, i = 0; i < 512; b++, i++) {
        if (*(s16 *)&b->addr == (u16)addr) {
            break;
        }
    }
    if (i != 6) {
        flPS2DeleteAllVramList();
        flMemset(b, 0, sizeof(VramBlock));
        D_0023BA60--;
        flPs2State.vramNext = (u16)addr;
    }
}
