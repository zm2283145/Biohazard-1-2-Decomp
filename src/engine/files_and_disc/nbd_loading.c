/* BOTH GAMES | engine > files and disc > nbd_loading.c */
/* NBD bundles: a room's, a player character's or an NPC's textures and models packed in one file (names like
   R001xxyy.NBD, PL\\P00_00.NBD, NPC\\N00.NBD). Start with load_actor_nbd_textures_and_model. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"

s32 sprintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
typedef struct {
    s32 unk0;
    s32 tex;            /* 0x04: offset of the textures ({size, LZ data}...) */
    s32 unk8;
    s32 ntex;           /* 0x0C */
    s32 unk10;
    s32 model;          /* 0x14 */
    s32 unk18[3];
    s32 motion;         /* 0x24 */
    s32 unk28[7];
    s32 unk44;          /* 0x44: 0x1324 bytes for D_0023BCD0 */
    s32 unk48[3];
    s32 held;           /* 0x54: the held item's model */
    s32 unk58[10];
} NbdBundleHeader;

extern u8 *gOptionsWorkMemory[];        /* (Options.unk4C) work memory */
extern u8 *D_00306640[];        /* (Options) */
extern u8 *D_0023BCD0;
extern char gPlayerHpNbdFmt[];   /* "%sPL\\HP%02d.NBD" */
extern char gCommonFolder[];   /* "COMMON\\" */
extern char gNpcNbdFmt[];   /* "%sNPC\\N%02d.NBD" */
extern char gNpcNbdShortFmt[];   /* "%sNPC\\N%d.NBD" */
extern char gPlayerNbdFmt[];   /* "%sPL\\P%02d_%02d.NBD" */
extern char gPlayerExtraNbdFmt[];   /* "%sPL\\EP%02d_%02d.NBD" */
extern Slot1468 gCharacterModelSlots[];
extern u8 D_003BB520[][0x824];
void lz_decompress_halfwords(void *src, void *dst);
s32 register_texture_bytes(u32 tim, s32 id);
void set_current_asset_registry_key(s32 base);
void flCompact(void);
void flMemcpy(void *dst, void *src, s32 size);
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume);
void reserve_held_item_model_slot(DrawObjFull *obj, u8 kind);
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
void func_638C00(DrawObjFull *obj, u8 kind); /* the game overlay's initialize_or_restore_actor_slot_models */
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
extern char gNbdExtension[]; /* ".NBD" */
extern char gNbdNameFmt[]; /* "%s.NBD" */
extern char gNbdPathFmt[]; /* "%s%s.NBD" */
s32 get_current_asset_registry_key(void);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);
s32 read_room_file(const char *name, void *buf);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
char *strrchr(const char *s, s32 c);
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags);

/* The room's geometry (R%03d%02d%02d.NBD): its textures (files of the room's archive, ids
   0x1800 + 0x80 * the double buffer), model (D_004700F0) and its object model (D_0038E774,
   textures 0x2100 + 0x30 * the buffer). */
typedef struct {
    s32 unk0;
    s32 tex; /* 0x04: {count, count file ids} */
    s32 unk8[3];
    s32 model; /* 0x14 */
    s32 unk18[3];
    s32 motion; /* 0x24 */
    s32 unk28[3];
    s32 objModel; /* 0x34 */
    s32 unk38[3];
    s32 objMotion; /* 0x44 */
    s32 unk48[2];
} RoomNbdHeader;

extern char gRoomNbdNameFmt[]; /* "R%03d%02d%02d.NBD" */
extern u8 D_0023BE2C; /* the room texture buffer in use (0/1) */
extern u8 D_00470090[]; /* Room */
extern u8 D_0038E774[]; /* the object model's slot */
void flSetRenderState(s32 cmd, u32 arg);
u8 *record_pool_reserve(s32 count, s32 owner);
void load_room_nbd_bundle(u8 room, u8 a, u8 b);
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base);

char gRoomNbdNameFmt[32] = "R%03d%02d%02d.NBD";

char gPlayerHpNbdFmt[16] = "\045\163\120\114\134\110\120\045\060\062\144\056\116\102\104";

char gNpcNbdFmt[16] = "\045\163\116\120\103\134\116\045\060\062\144\056\116\102\104";

char gNpcNbdShortFmt[16] = "\045\163\116\120\103\134\116\045\144\056\116\102\104";

char gPlayerNbdFmt[32] = "\045\163\120\114\134\120\045\060\062\144\137\045\060\062\144\056\116\102\104";

char gPlayerExtraNbdFmt[24] = "\045\163\120\114\134\105\120\045\060\062\144\137\045\060\062\144\056\116\102\104";

/* Loads a room's bundle: its textures into the next of the two key ranges, its model, and its object
   model if it has one.
   Both games. */
void load_room_nbd_bundle(u8 room, u8 a, u8 b) {
    s32 i;
    Slot1468 *m;
    Slot1468 *om;
    u8 *buf = (u8 *)gOptions.workMemory;
    u8 *packed;
    u8 *out;
    s32 *list;
    s32 n;
    s32 id;
    RoomNbdHeader hdr;
    char name[256];

    sprintf(name, gRoomNbdNameFmt, room, a, b);
    if (read_room_file(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    D_0023BE2C ^= 1;
    packed = (u8 *)(gOptions.workMemory + 0x180000);
    out = (u8 *)((s32)packed + 0xC0000);
    list = (s32 *)(buf + hdr.tex);
    n = *list++;
    id = (D_0023BE2C << 7) + 0x1800;
    for (i = 0; i < n; i++) {
        read_partition_file(gRoomArchive, *list++, packed);
        lz_decompress_halfwords(packed, out);
        register_texture_bytes((u32)out, id);
        id++;
    }
    flCompact();
    set_current_asset_registry_key((D_0023BE2C << 7) + 0x1800);
    m = (Slot1468 *)(D_00470090 + 0x60); /* the room's own model slot */
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    build_model_from_raw_sections(m, 2, buf + hdr.model, buf + hdr.motion, NULL);
    flCompact();
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
    if (hdr.objModel != 0) {
        set_current_asset_registry_key(D_0023BE2C * 0x30 + 0x2100);
        flSetRenderState(0x15, 0);
        flSetRenderState(1, 0);
        flSetRenderState(0x12, 0);
        flSetRenderState(0x62, 0);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 1);
        flSetRenderState(2, 0);
        om = (Slot1468 *)D_0038E774;
        om->buf = record_pool_reserve(0x400, 7);
        om->unk818 = NULL;
        build_model_from_raw_sections(om, 2, buf + hdr.objModel, buf + hdr.objMotion, NULL);
    }
}

/* A character's model file (the release: *.NBD in ROMDATA.AFS): its textures (LZ packed, ids
   0x1000 + 8 * kind, 0x1100 for the high detail), model, motion and what it holds.
   Both games. */
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj) {
    NbdBundleHeader hdr;
    char name[256];
    s32 i;
    u8 *buf;
    u8 *out;
    u8 *p;
    s32 id;
    s32 size;
    s32 n;
    u8 *held;
    s32 ntex;
    s32 tex;
    s32 cfg;
    s32 *motion;
    s32 *model;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = gOptionsWorkMemory[0];
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->character);
            break;
        default:
            n = obj->npcModel - 1;
            if (n < 10) {
                sprintf(name, gNpcNbdFmt, gCommonFolder, n);
            } else {
                sprintf(name, gNpcNbdShortFmt, gCommonFolder, n);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->character);
            break;
        case 0:
            sprintf(name, gPlayerNbdFmt, gCommonFolder, obj->character, obj->costume);
            break;
        default:
            sprintf(name, gPlayerExtraNbdFmt, gCommonFolder, obj->character, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    if (obj->form == 1) {
        id = slot * 8 + 0x1100;
    } else {
        id = slot * 8 + 0x1000;
    }
    set_current_asset_registry_key(id);
    tex = hdr.tex;
    ntex = hdr.ntex;
    if (tex == 0) {
        return;
    }
    p = buf + tex;
    /* match: the (u32) sums keep the original's add order */
    out = (u8 *)((u32)gOptionsWorkMemory[0] + 0x180000);
    for (i = 0; i < ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((u32)(p + 4) + size);
    }
    flCompact();
    /* match: the two offsets are tested and read through pointers, as the original does */
    model = &hdr.model;
    if (*model == 0) {
        return;
    }
    motion = &hdr.motion;
    if (*motion == 0) {
        return;
    }
    load_character_model(obj, obj->character, obj->costume);
    build_model_from_raw_sections(&gCharacterModelSlots[obj->kind], 2, buf + *model, buf + *motion, NULL);
    flCompact();
    func_638C00(obj, obj->character);
    if (obj->npcModel != 0) {
        return;
    }
    D_0023BCD0 = D_00306640[0];
    if (D_0023BCD0 != NULL) {
        cfg = hdr.unk44;
        if (cfg != 0) {
            p = D_0023BCD0 + obj->kind * 0x1324;
            flMemcpy(p, buf + cfg, 0x1324);
            ((Slot1468 *)obj->model)->unk1460 = p;
            ((Slot1468 *)obj->model)->unk1464 = p + 0x74;
        }
    }
    if (obj->form == 1 && hdr.held != 0) {
        reserve_held_item_model_slot(obj, obj->character);
        held = D_003BB520[obj->kind];
        if (*(s8 *)held == 1) {
            build_model_from_raw_sections((Slot1468 *)(held + 4), 2, buf + hdr.held, NULL, NULL);
        }
    }
}

/* The first 48 bytes of an NBD file's header, as load_nbd_bundle_by_name reads them. */
typedef struct {
    s32 unk0;
    s32 tex;
    s32 unk8;
    s32 ntex;
    s32 unk10;
    s32 model;
    s32 unk18[3];
    s32 motion;
    s32 unk28[2];       /* 0x30 bytes: the size its loader copies */
} NbdHeadShort;

#pragma push
#pragma optimization_level 4 /* match: level 4 (level 3 keeps the header's addresses in registers) */
// src: PAL-SERVER 0x001A1750 GUESS (confidence: medium)
/* Loads the NBD bundle NAME.NBD (from the room archive with flag 0x10000, else from COMMON\ in ROMDATA.AFS), or with
   no name the bundle of entry id, then takes in its textures and model.
   match: the no-name path ends in a goto over the named path. The original's id test jumps straight to the named
   path and its no-name path jumps over it; with the two paths as if/else the name is tested a second time.
   Both games. */
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags) {
    NbdHeadShort hdr;
    char path[256];
    u8 *buf;
    u8 *out;
    u8 *p;
    char *s;
    s32 size;
    s32 n;
    s32 i;
    s32 ntex;

    buf = gOptionsWorkMemory[0];
    if (name != NULL) {
        if (id == -1) {
            return;
        }
    } else {
        n = id;
        id = get_current_asset_registry_key();
        if (id == -1) {
            return;
        }
        s = build_texture_file_name(id, n, 0, 0);
        if (s == NULL) {
            return;
        }
        if (strlen(s) == 0) {
            return;
        }
        s = strrchr(s, '\\');
        if (s == NULL) {
            return;
        }
        strcpy(path, s + 1);
        s = strrchr(path, '.');
        if (s != NULL) {
            *s = 0;
        }
        strcat(path, gNbdExtension);
        path[0x10] = 0;
        if (read_room_file(path, buf) <= 0) {
            return;
        }
        goto loaded;
    }
    if (flags & 0x10000) {
        sprintf(path, gNbdNameFmt, name);
        n = read_room_file(path, buf);
    } else {
        sprintf(path, gNbdPathFmt, gCommonFolder, name);
        n = read_default_archive_member(path, buf);
    }
    if (n <= 0) {
        return;
    }
loaded:
    memcpy(&hdr, buf, 0x30);
    set_current_asset_registry_key(id);
    ntex = hdr.ntex;
    if (hdr.tex == 0) {
        return;
    }
    p = buf + hdr.tex;
    out = (u8 *)((u32)gOptionsWorkMemory[0] + 0x180000);
    for (i = 0; i < ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((u32)(p + 4) + size);
    }
    flCompact();
    if (hdr.model != 0 && hdr.motion != 0) {
        build_model_from_raw_sections(m, flags & 0x7FFFFFFF, buf + hdr.model, buf + hdr.motion, NULL);
        flCompact();
    }
}
#pragma pop

/* The head of a COMMON\\*.NBD picture bundle. */
typedef struct {
    s32 unk0;
    s32 off; /* 0x04: the first picture */
    s32 unk8;
    s32 n; /* 0x0C: how many pictures */
    s32 unk10[8];
} NbdTexHeader;

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* The pictures of COMMON\name.NBD as textures from base; ids gets their ids (up to 7, -1
   ends).
   Both games. */
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base) {
    NbdTexHeader hdr;
    char path[256];
    u8 *buf;
    s16 *out;
    s32 i;
    s32 size;
    u8 *tim;
    u8 *p;

    /* match: ids is walked through a copy and base is reused for the picture count, as the original's
       registers are */
    out = ids;
    ids[0] = -1;
    if (base == -1) {
        return;
    }
    buf = (u8 *)gOptions.workMemory;
    sprintf(path, gNbdPathFmt, gCommonFolder, name);
    if (read_default_archive_member(path, buf) > 0) {
        memcpy(&hdr, buf, 0x30);
        set_current_asset_registry_key(base);
        base = hdr.n;
        if (hdr.off == 0) {
            return;
        }
        p = buf + hdr.off;
        tim = (u8 *)(gOptions.workMemory + 0x180000);
        for (i = 0; i < base; i++) {
            s32 *id = (s32 *)(tim + 8);

            size = *(s32 *)p;
            lz_decompress_halfwords(p + 4, tim);
            if (register_texture_bytes((u32)tim, *id) != 0) {
                *out = *id;
            }
            out++;
            p = (u8 *)((u32)(p + 4) + size);
        }
        if (i < 7) {
            *out = -1;
        }
        flCompact();
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* A model from COMMON\name.NBD (textures from id): its parts unless flags & 0x7F < 2, its motion
   when asked (and not flags & 0x80).
   Both games. */
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 id, s32 mode, u32 flags, s32 motion) {
    s32 hdr[12];        /* match: the header as words ([5] the model, [9] the motion); as NbdHeadShort three
                           stack offsets differ (tried) */
    char path[256];
    u8 *buf;

    if (id == -1) {
        return;
    }
    buf = (u8 *)gOptions.workMemory;
    sprintf(path, gNbdPathFmt, gCommonFolder, name);
    if (read_default_archive_member(path, buf) <= 0) {
        return;
    }
    memcpy(hdr, buf, 0x30);
    set_current_asset_registry_key(id);
    if ((s32)(flags & 0x7F) < 2) {
        if (motion == 0) {
            return;
        }
    } else {
        if (hdr[5] == 0) {
            return;
        }
        build_model_from_raw_sections(m, mode, buf + hdr[5], NULL, tex);
        flCompact();
    }
    if (motion != 0 && !(flags & 0x80) && hdr[9] != 0) {
        load_model_motion_by_id(id, m, buf + hdr[9]);
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Sets up the model of an NBD file already in memory (no motion).
   Both games. */
void build_model_from_nbd_header(Slot1468 *m, void *buf, u8 mode, s16 *tex) {
    u8 *data;
    NbdBundleHeader hdr;

    if (m == NULL) {
        return;
    }
    data = buf;
    memcpy(&hdr, data, sizeof(hdr));
    if (hdr.model == 0 || hdr.motion == 0) {
        return;
    }
    build_model_from_raw_sections(m, mode, data + hdr.model, NULL, tex);
    flCompact();
}
#pragma pop

#ifdef VERSION_F2
void func_001AA1F0(s32 file, DrawObjFull *obj) {
    NbdBundleHeader hdr;
    char name[256];
    s32 i;
    u8 *buf;
    u8 *out;
    u8 *p;
    s32 id;
    s32 size;
    s32 n;
    s32 ntex;
    s32 tex;
    s32 *motion;
    s32 *model;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = gOptionsWorkMemory[0];
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->unk30);
            break;
        default:
            n = obj->npcModel - 1;
            if (n < 10) {
                sprintf(name, gNpcNbdFmt, gCommonFolder, n);
            } else {
                sprintf(name, gNpcNbdShortFmt, gCommonFolder, n);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->unk30);
            break;
        case 0:
            sprintf(name, gPlayerNbdFmt, gCommonFolder, obj->unk30, obj->costume);
            break;
        default:
            sprintf(name, gPlayerExtraNbdFmt, gCommonFolder, obj->unk30, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    id = get_current_asset_registry_key();
    tex = hdr.tex;
    ntex = hdr.ntex;
    if (tex != 0) {
        p = buf + tex;
        out = (u8 *)((u32)gOptionsWorkMemory[0] + 0x180000);
        for (i = 0; i < ntex; i++) {
            size = *(s32 *)p;
            lz_decompress_halfwords(p + 4, out);
            register_texture_bytes((u32)out, id);
            id++;
            p = (u8 *)((u32)(p + 4) + size);
        }
        flCompact();
        model = &hdr.model;
        if (*model != 0) {
            motion = &hdr.motion;
            if (*motion != 0) {
                load_character_model(obj, obj->unk30, obj->costume);
                build_model_from_raw_sections(&gCharacterModelSlots[obj->kind], 2, buf + *model, buf + *motion, NULL);
            }
        }
    }
    flCompact();
}
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gCommonFolder[16] = "\103\117\115\115\117\116\134";

char gNbdExtension[8] = ".NBD";

char gNbdNameFmt[8] = "%s.NBD";

char gNbdPathFmt[] = "%s%s.NBD";
