/* BOTH GAMES | engine > files and disc > overlay_patch.c */
/* Patches for the overlays: a block of {overlay, address, bytes} records that is written over an
   overlay's code or data right after it loads. The block is checked against this executable's key. */
#include "sce.h"
#include "kernel.h"
#include "ps2mem.h"

typedef struct {
    char key[8];
    s32 count;
} OverlayPatchHeader;

typedef struct {
    char name[8];
    u8 pad8[0x14 - 8];
    s32 loaded;         /* 0x14 */
} PatchSet;

extern u8 gUpdatePatchWork[0x8000];    /* a OverlayPatchHeader, followed by `count` records */
extern char gPatchKey[];        /* the key patches for this executable carry */
extern char D_002F87F0[];        /* name of the patch set in use */
extern u8 gUpdatePatchInfo[];          /* a PatchSet */

/* A record: s32 overlay id, u32 address, s32 size, then size bytes (or, when the size's top bit is
   set, a pointer to them), padded to 4 bytes. */
typedef struct {
    s32 ovl;
    u32 addr;
    s32 size;
} PatchRec;

#ifdef VERSION_F2
char gPatchKey[] = "BIO-VOL2";
#else
char gPatchKey[] = "BIO-VOL1";
#endif

/* Copies the patch data for overlay id into place once the patch set is loaded.
   Both games. */
void apply_overlay_patch(s32 id) {
    u8 *p;
    s32 n;
    u8 *src;
    u8 *dst;
    s32 i;
    s32 j;
    s32 size;
    s32 ovl;
    PatchSet *set = (PatchSet *)gUpdatePatchInfo;
    OverlayPatchHeader *h;

    if (set->loaded == 0) {
        return;
    }
    p = gUpdatePatchWork;
    h = (OverlayPatchHeader *)p;
    n = h->count;
    p += sizeof(OverlayPatchHeader);
    if (strncmp(h->key, gPatchKey, 8) != 0) {
        return;
    }
    if (n != 0) {
        if (strncmp(D_002F87F0, set->name, 8) < 0) {
            strncpy(D_002F87F0, set->name, 8);
        }
    }
    for (i = 0; i < n; i++) {
#ifdef VERSION_F2_PAL
        ovl = *((s32 *)p)++;
        dst = PS2_RAM(*((u32 *)p)++);
        size = *((s32 *)p)++;
#else
        ovl = ((PatchRec *)p)->ovl;
        dst = PS2_RAM(((PatchRec *)p)->addr);
        size = ((PatchRec *)p)->size;
        p += sizeof(PatchRec);
#endif
        if (id == ovl) {
            if (size & 0x80000000) {
                src = *(u8 **)p;
                p += 4;
                for (j = 0; j < (size & 0x7FFFFFFF); j++) {
                    *dst++ = *src++;
                }
            } else {
                for (j = 0; j < size; j++) {
                    *dst++ = *p++;
                }
            }
        } else if (size & 0x80000000) {
            p += 4;
        } else {
            p += size;
        }
        p = (u8 *)((s32)(p + 3) / 4 * 4);   /* match: to the next 4 bytes; "& ~3" is shorter (tried) */
    }
    FlushCache(0);
}
