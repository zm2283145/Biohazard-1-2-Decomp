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

/* The US and PAL games of File 1 name their overlays by number, as File 2 does, and some of them are compressed. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
#define PACKED_OVERLAYS
#endif
#if defined(VERSION_F2) || defined(PACKED_OVERLAYS)
#define OVERLAYS_BY_NUMBER
extern const char D_0022A798[];    /* "BIN\\%d.DAT" */
#endif
#ifdef PACKED_OVERLAYS
void lz_decompress_halfwords(void *src, void *dst);
#endif

/* The overlays' numbers. LOW ones load at 0x540000, MID ones at 0x6C0000 and HIGH ones at 0x820000. */
#if defined(VERSION_F1_PAL)
#define OVL_GAME 5
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 6: case 7
#define OVL_MID_IN_GAME 8
#define CASE_OVL_HIGH case 3: case 4: case 9
#define OVL_NETDNAS 6
#define IS_PACKED(ovl) ((ovl) != 6 && (ovl) != 7 && (ovl) != 8)
#elif defined(VERSION_F1_US)
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 5
#define OVL_MID_IN_GAME 6
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 6
#define IS_PACKED(ovl) ((ovl) != 4 && (ovl) != 5 && (ovl) != 6)
#elif defined(VERSION_F2_PAL)   /* 10 on: the languages' overlays, in a slot of their own */
#define OVL_GAME 3
#define CASE_OVL_LOW case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 6
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 4
#elif defined(VERSION_F2)
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4: case 6
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 7: case 8: case 9
#define OVL_NETDNAS 4
#else
#define OVL_GAME 3
#define CASE_OVL_LOW case 1: case 2: case OVL_GAME
#define CASE_OVL_MID case 4
#define OVL_MID_IN_GAME 5
#define CASE_OVL_HIGH case 6: case 7: case 8
#define OVL_NETDNAS 4
#endif

extern const char *gOverlayPaths[];   /* overlay file names */
extern u32 gOverlayAddrs[];           /* where each is read to */
extern s8 gOverlayLow;              /* overlay at 0x540000, -1 none */
extern s8 gOverlayHigh;              /* overlay at 0x820000 */
extern s8 gOverlayMid;              /* overlay at 0x6C0000 */
#ifdef VERSION_F2_PAL
extern s8 gOverlayLanguage;         /* the language's overlay */
#endif
void apply_overlay_patch(s32 id);        /* apply the patches downloaded for overlay `id` */
extern u8 gLastNetOverlay[];     /* the network overlay last loaded (4 to 6), also the one to come back to */

s32 sprintf(char *dst, const char *fmt, ...);

#ifdef VERSION_F2
u32 gOverlayAddrs[12] = {
    0x00343000u, 0x00543000u, 0x00543000u, 0x00543000u, 0x006AF000u, 0x006AF000u,
    0x006AF000u, 0x007D2000u, 0x007D2000u, 0x007D2000u, 0x00000000u, 0x00000000u,
};

const char D_0022A798[] = "BIN\\%d.DAT";
#else
char D_00224280[24] = "PROG\\SUBMAIN.BIN";

char D_00224298[] = "PROG\\DEMO.BIN";

char D_002242A8[] = "PROG\\GAME.BIN";

char D_002242B8[] = "PROG\\NETWK.BIN";

char D_002242D0[32] = "PROG\\NETDNAS.BIN";

char D_002242F0[32] = "PROG\\NETHTTP.BIN";

char D_00224310[16] = "PROG\\EDITOR.BIN";

char D_00224320[16] = "PROG\\NETAQ.BIN";

char D_00224330[16] = "PROG\\SINGLE.BIN";

const char *gOverlayPaths[12] = {
    (const char *)D_00224280, (const char *)D_00224298, (const char *)D_002242A8, (const char *)D_002242B8,
    (const char *)D_002242D0, (const char *)D_002242F0, (const char *)D_00224310, (const char *)D_00224320,
    (const char *)D_00224330, NULL, NULL, NULL,
};

u32 gOverlayAddrs[12] = {
    0x00340000u, 0x00540000u, 0x00540000u, 0x00540000u, 0x006C0000u, 0x006C0000u,
    0x00820000u, 0x00820000u, 0x00820000u, 0x00000000u, 0x00000000u, 0x00000000u,
};
#endif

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
#ifdef OVERLAYS_BY_NUMBER
    char path[32];
#endif

    switch (ovl) {
    case 0:
        gOverlayLow = -1;
        gOverlayHigh = -1;
        gOverlayMid = -1;
        break;
#ifdef VERSION_F2_PAL
    case 1:
        gOptions.ovl82 = 0;
        gOverlayHigh = -1;
#endif
    CASE_OVL_LOW:
        slot = &gOverlayLow;
        if (ovl == gOverlayLow) {
            return;
        }
        if (ovl == 2) {
            gOverlayMid = -1;
        }
        break;
    CASE_OVL_MID:
        if (gOverlayLow != OVL_GAME && gOverlayLow != 1 && gOverlayLow != -1) {
            return;
        }
#ifdef VERSION_F2_PAL
        if (gOptions.unkF4 == 0) {
            return;
        }
#endif
        slot = &gOverlayMid;
        break;
    case OVL_MID_IN_GAME:
        if (gOverlayLow != OVL_GAME) {
            return;
        }
#ifdef VERSION_F2_PAL
        if (gOptions.unkF4 == 0) {
            return;
        }
#endif
        slot = &gOverlayMid;
        break;
    CASE_OVL_HIGH:
        slot = &gOverlayHigh;
        if (ovl == gOverlayHigh) {
            return;
        }
        break;
#ifdef VERSION_F2_PAL
    case 10: case 11: case 12: case 13: case 14:
        slot = &gOverlayLanguage;
        if (ovl == gOverlayLanguage) {
            return;
        }
        break;
#endif
    }
    buf = PS2_RAM(gOverlayAddrs[ovl]);
#ifdef OVERLAYS_BY_NUMBER
    sprintf(path, D_0022A798, ovl);
    if (read_whole_file_polled(path, buf) != 0) {
#else
    if (read_whole_file_polled(gOverlayPaths[ovl], buf) != 0) {
#endif
#ifdef PACKED_OVERLAYS
        if (IS_PACKED(ovl)) {
            lz_decompress_halfwords(buf, (void *)gOptions.workMemory);
            FlushCache(0);
            buf = (void *)gOptions.workMemory;
        }
#endif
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
    load_overlay(OVL_NETDNAS);
    gLastNetOverlay[0] = OVL_NETDNAS;
}

/* Loads overlay 5 (NETHTTP) and records it as the one to come back to.
   Both games. */
void load_overlay_5_and_record(void) {
    load_overlay(5);
    gLastNetOverlay[0] = 5;
}

s8 gOverlayLow = -1;
s8 gOverlayHigh = -1;
s8 gOverlayMid = -1;
