/* BOTH GAMES | engine > starting up > roomdata.c */
/* The room's data (.rdt): up to 32 parts {offset, size}, each copied where its handler wants it
   and handed to it. */
#include "common.h"
#include "options.h"

void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 read_room_file(const char *name, void *buf);
void flMemcpy(void *dst, const void *src, s32 n);
char D_00238590[] = "%s/r%03d%02d%02d.rdt";   /* "%s/r%03d%02d%02d.rdt" */
char D_002385A8[] = "data/rdt";   /* "data/rdt" */
char D_002385C0[] = "r%03d%02d%02d.rdt";   /* "r%03d%02d%02d.rdt" */

typedef struct {
    void (*fn)();       /* 0x0 */
    s32 part;           /* 0x4: (99: none) */
    s32 slot;           /* 0x8: where it is copied, 0 or 1 (99: not) */
    s32 call;           /* 0xC: 0 fn(copy 0, size), 1 fn(copy 1), 2 fn(copy 0, copy 1), 99 fn(), 999 end */
} RoomPart;

extern RoomPart D_00218F20[];
void load_relocate_dispatch_room_sections(void);
#ifdef VERSION_F2_PAL
char *localize_file_name(char *name);   /* adds the language to a file name */
#define LOCALIZED(name) localize_file_name(name)
#else
#define LOCALIZED(name) (name)
#endif
#ifdef VERSION_F1_PAL
extern char *gLanguageBinSuffixes[];   /* (scenario.c) */
#endif
char D_00238728[] = "%s/dm%03d.bin"; /* "%s/dm%03d.bin" */
char D_00238738[] = "data/edit/eve"; /* "data/edit/eve" */
char D_00238748[] = "dm%03d.bin"; /* "dm%03d.bin" */
s32 sprintf(char *s, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 size);

/* Reads the current room's RDT file into its buffer and records its size.
   Both games. */
void read_room_rdt(void) {
    char name[0x100];
    Options *o = &gOptions;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238590, D_002385A8, o->scenario, o->room, o->roomVariant);
        o->rdtSize = gfx_decode_image_dispatch(name, o->unk60, 1, 0);
    } else {
        sprintf(name, D_002385C0, o->scenario, o->room, o->roomVariant);
        o->rdtSize = read_room_file(name, o->unk60);
    }
}

#ifdef VERSION_F2_PAL
#define COPY1 copy[1]
#else
#define COPY1 (*copy1)
#endif

/* Loads the room's RDT file, turns its section offsets into pointers and runs each section's loader.
   Both games. */
void load_relocate_dispatch_room_sections(void) {
    u8 *copy[2];
    s32 size[2];
    Options *o = &gOptions;
    u32 *e;
    u32 *parts;
    RoomPart *p;
    u32 i;
#ifndef VERSION_F2_PAL
    u8 **copy1;
#endif
    s32 *size1;

    memset(gOptions.unk60, 0, 0x300000);
    read_room_rdt();
    for (i = 0, e = (u32 *)gOptions.unk60; i < 32; i++, e += 2) {
        e[0] = (u32)(gOptions.unk60 + e[0]);
    }
    parts = (u32 *)o->unk60;
    p = D_00218F20;
    size1 = &size[1];
#ifndef VERSION_F2_PAL
    copy1 = &copy[1];
#endif
    size[0] = 0;
    copy[0] = (u8 *)((u32)gOptions.unk60 + 0x180000);
    copy[0] = (u8 *)(((u32)copy[0] + 3) & ~3);
    *size1 = 0;
    for (; p->call != 999; p++) {
        if (p->part != 99 && p->slot != 99) {
            e = &parts[p->part * 2];
            if (e[0] != 0 && e[1] != 0) {
                if (p->slot == 1) {
                    COPY1 = copy[0] + size[0];
                    COPY1 = (u8 *)(((u32)COPY1 + 3) & ~3);
                }
                flMemcpy(copy[p->slot], (void *)e[0], e[1]);
                size[p->slot] = e[1];
            } else {
                size[p->slot] = 0;
            }
        }
        if (p->fn != NULL) {
            switch (p->call) {
            case 99:
                p->fn();
                break;
            case 0:
                if (size[0] != 0) {
                    p->fn(copy[0], size[0]);
                }
                break;
            case 1:
                if (*size1 != 0) {
                    p->fn(COPY1);
                }
                break;
            case 2:
                if (size[0] != 0 && *size1 != 0) {
                    p->fn(copy[0], COPY1);
                }
                break;
            }
        }
    }
}

/* Load the room's dm file (mode 0: to Options.speech, 1: to unk6C + 0x10000); a missing one
   leaves a zero word.
   Both games. */
void load_scenario_dm_event_file(s32 mode) {
    char name[0x80];
    Options *o = &gOptions;
    s32 *buf;
    s32 size;

    if (mode != 0) {
        buf = (s32 *)((s32)gOptions.unk6C + 0x10000);
    } else {
        buf = (s32 *)gOptions.speech;
    }
    if (gOptions.useArchives == 0) {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238728, o->scenario, gLanguageBinSuffixes[o->unk3D]);
#else
        sprintf(name, D_00238728, D_00238738, o->scenario);
#endif
        size = gfx_decode_image_dispatch(LOCALIZED(name), buf, 1, 0);
    } else {
#ifdef VERSION_F1_PAL
        sprintf(name, D_00238748, o->scenario, gLanguageBinSuffixes[o->unk3D]);
#else
        sprintf(name, D_00238748, o->scenario);
#endif
        size = read_room_file(LOCALIZED(name), buf);
    }
    if (size <= 0) {
        *buf = 0;
    }
}
