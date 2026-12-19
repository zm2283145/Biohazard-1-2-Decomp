/* BOTH GAMES | engine > files and disc > overlays.c */
/* Code overlays: parts of the program (GAME, NETWK, NETDNAS, NETHTTP...) loaded into three fixed memory ranges when
   needed. load_overlay reads one, applies its patches and starts it; is_overlay_loaded says which are in. */
#include "cri.h"
#include "sce.h"
#include "ps2mem.h"
#include "ver.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"

typedef struct {
    u32 magic;          /* 0x00: "MWo3" */
    u32 id;             /* 0x04 */
    u32 load;           /* 0x08: where it runs (the header is part of the image) */
    u32 textSize;       /* 0x0C */
    u32 dataSize;       /* 0x10 */
    u32 bssSize;        /* 0x14 */
    u32 end;            /* 0x18: end of text and data */
    u32 sinitEnd;       /* 0x1C */
    char name[0x20];    /* 0x20 */
} OvlHeader;

void MWo3_Init(void *image, s32 size);   /* Metrowerks runtime: clears bss, runs static initialisers */

#ifdef VERSION_F2
extern const char D_0022A798[];    /* "BIN\\%d.DAT": File 2 names its overlays by number */
#endif

extern const char *gOverlayPaths[];   /* overlay file names */
extern u32 gOverlayAddrs[];           /* where each is read to */
extern s8 gOverlayLow;              /* overlay at 0x540000, -1 none */
extern s8 gOverlayHigh;              /* overlay at 0x820000 */
extern s8 gOverlayMid;              /* overlay at 0x6C0000 */
void apply_overlay_patch(s32 id);        /* apply the patches downloaded for overlay `id` */
extern u8 gLastNetOverlay[];     /* the network overlay last loaded (4 to 6), also the one to come back to */

s32 sprintf(char *dst, const char *fmt, ...);

/* Copy a loaded overlay to where it runs and start it.
   Both games. */
s32 load_mwo_image_and_init(OvlHeader *h) {
    s32 size;
    u32 load;

    if ((h->magic & 0xFFFFFF) != 0x6F574D) {   /* "MWo" */
        return 0;
    }
    load = h->load;
    size = h->end - load;
    if (size <= 0) {
        return 0;
    }
    memcpy(PS2_RAM(load), h, size);
    MWo3_Init(PS2_RAM(load), size);
    return 1;
}

/* Read a whole file from the disc into buf.
   Both games. */
s32 read_whole_file_polled(const char *name, void *buf) {
    char path[2048];
    ADXF adxf;

    strcpy(path, name);
    while ((adxf = ADXF_Open(path, NULL)) == NULL) {
    }
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    return 1;
}

/* Loads the program overlay with the given number into its slot (task.c lists the numbers). Number 0 is SUBMAIN: it
   also clears the slot records. NETDNAS (and File 2's INSDNAS) loads only while GAME doesn't cover its range, NETHTTP
   only with NETWK.
   Both games. */
void load_overlay(u32 ovl) {
    s8 *slot;
    void *buf;
    s32 ok;
#ifdef VERSION_F2
    char path[32];
#endif

    switch (ovl) {
    case 0:
        gOverlayLow = -1;
        gOverlayHigh = -1;
        gOverlayMid = -1;
        break;
    case 1:
    case 2:
    case 3:
        slot = &gOverlayLow;
        if (ovl == gOverlayLow) {
            return;
        }
        if (ovl == 2) {
            gOverlayMid = -1;
        }
        break;
    case 4:
#ifdef VERSION_F2
    case 6:
#endif
        if (gOverlayLow != 3 && gOverlayLow != 1 && gOverlayLow != -1) {
            return;
        }
        slot = &gOverlayMid;
        break;
    case 5:
        if (gOverlayLow != 3) {
            return;
        }
        slot = &gOverlayMid;
        break;
    case VER(6, 7):
    case VER(7, 8):
    case VER(8, 9):
        slot = &gOverlayHigh;
        if (ovl == gOverlayHigh) {
            return;
        }
        break;
    }
    buf = PS2_RAM(gOverlayAddrs[ovl]);
#ifdef VERSION_F2
    sprintf(path, D_0022A798, ovl);
#endif
    if (read_whole_file_polled(VER(gOverlayPaths[ovl], path), buf) != 0) {
        ok = load_mwo_image_and_init(buf);
        apply_overlay_patch(ovl + 1);
        if (ovl != 0 && ok == 1) {
            *slot = ovl;
        }
    }
}

/* Is overlay `id` loaded in range `slot` (0: 0x540000, 1: 0x820000, 2: the network overlay last loaded)?
   Both games. */
s32 is_overlay_loaded(s32 id, s32 slot) {
    switch (slot) {
    case 0:
        if (gOptions.ovl54 == id) {
            return 1;
        }
        break;
    case 1:
        if (gOptions.ovl82 == id) {
            return 1;
        }
        break;
    case 2:
        if (gLastNetOverlay[0] == id) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Loads overlay 4 (NETDNAS) and records it as the one to come back to.
   File 1 only. */
void load_netdnas_overlay(void) {
    load_overlay(4);
    gLastNetOverlay[0] = 4;
}

/* Loads overlay 5 (NETHTTP) and records it as the one to come back to.
   Both games. */
void load_overlay_5_and_record(void) {
    load_overlay(5);
    gLastNetOverlay[0] = 5;
}
