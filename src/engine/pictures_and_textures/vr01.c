/* BOTH GAMES | engine > pictures and textures > vr01.c */
/* Capcom's flPS2 VRAM list: inserting textures and finding space (flPS2AddVramList, flPS2RewriteVramList,
   flPS2SearchVramSpace). The record list and its stack of blocks are in vram.c, the eviction choice in vram_slots.c.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/vr01.c. */
#include "system.h"

/* vram.c's definition takes no arguments.
   match: the calls below pass the record table and its size (0x200) anyway, as the original does; without the two
   arguments the compiled calls are shorter and the function no longer matches. */
TexEntry *flPS2PullVramWork();
void flPS2PushVramWork(TexEntry *w);
void flPS2ChainVramWork(TexEntry *after, TexEntry *w);

/* flPS2AddVramList: Capcom's PS2 hardware code, add graphics memory list.
   Adds a texture's video memory record to the list after the given record.
   Both games. */
// src: MH1 0x0018B5F0
s32 flPS2AddVramList(TexEntry *after, FlTexture *t) {
    TexEntry *w;
    s16 addr;

    if (after == NULL) {
        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        addr = flPs2State.vramNext;
    } else {
        s32 a;

        if ((w = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(after, w);
        a = t->align - 1;
        addr = ~a & (a + (after->addr + after->size));
    }
    t->vram = addr;
    t->inVram = 1;
    w->tex = t;
    w->flags = t->flags;
    w->owner = t->owner;
    w->addr = addr;
    w->size = t->blocks;
    w->align = t->align;
    return 1;
}

/* Rewrites a video memory record for a texture, taking a new one when none is given.
   Both games. */
// src: MH1 0x0018B6F0
s32 flPS2RewriteVramList(TexEntry *at, FlTexture *t) {
    if (at == NULL) {
        if ((at = flPS2PullVramWork(flVramControl, 0x200)) == NULL) {
            return 0;
        }
        flPS2ChainVramWork(NULL, at);
        at->addr = flPs2State.vramNext;
    } else {
        if (at->next != NULL) {
            while (at->next->addr - at->addr < t->blocks) {
                flPS2PushVramWork(at->next);
                if (at->next == NULL) {
                    break;
                }
            }
        }
    }
    if (at->tex != NULL) {
        at->tex->inVram = 0;
        at->tex->owner = 4;
    }
    t->vram = at->addr;
    t->inVram = 1;
    at->tex = t;
    at->flags = t->flags;
    at->owner = t->owner;
    at->size = t->blocks;
    at->align = t->align;
    return 1;
}

/* flPS2SearchVramSpace: Capcom's PS2 hardware code, search graphics memory space.
   Searches the video memory list for a gap of len blocks at the given alignment. Returns the record the gap follows,
   NULL when the list is empty or the gap is before its first record, or -1 when there is none.
   Both games. */
// src: MH1 0x0018BA00
TexEntry *flPS2SearchVramSpace(u32 len, s32 align) {
    TexEntry *p = flVramList;
    TexEntry *next;
    u32 aligned;
    s32 end;

    if (p == NULL) {
        return NULL;
    }
    if (p->addr != flPs2State.vramNext) {
        if (!((u32)(p->addr - flPs2State.vramNext) < len)) {
            return NULL;
        }
    }
    for (;;) {
        end = p->addr + p->size;
        next = p->next;
        aligned = ~(align - 1) & (end + (align - 1));
        if (next == NULL) {
            if (end >= 0x4000) {
                return (TexEntry *)-1;
            }
            if (aligned + len >= 0x4000) {
                return (TexEntry *)-1;
            }
            return p;
        }
        if (aligned < next->addr) {
            if (!((u32)(next->addr - aligned) < len)) {
                return p;
            }
        }
        p = next;
    }
}
