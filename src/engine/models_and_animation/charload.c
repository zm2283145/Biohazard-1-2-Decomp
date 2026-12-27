/* BOTH GAMES | engine > models and animation > charload.c */
/* Loading a character's model and textures: textures 0x1000 + 8 * kind (0x1100 for the high
   detail ones, unk54D == 1), models in gCharacterModelSlots[kind], what they hold in D_003BB520[kind]. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "object.h"
#include "model.h"

/* Where the scratch area for models starts in the work memory. */
#ifdef VERSION_F1_PAL
#define MODEL_WORK 0x3FF000
#else
#define MODEL_WORK 0x2FF000
#endif

void flSetRenderState(s32 cmd, u32 arg);
void set_current_asset_registry_key(s32 base);
void load_texture_list_file(u32 arg, s32 id);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);

extern u8 D_003BB520[][0x824];      /* per character: what they hold (byte 0: loaded) */
extern Slot1468 gCharacterModelSlots[];

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[4];
} Unk3559A0;

extern Unk3559A0 D_003559A0[];
extern s32 gAssetKeyBase;
void load_model_materials(Slot1468 *m, void *model, s16 *tex);
void func_001B1D30(Slot1468 *m);
void load_model_parts(Slot1468 *m, void *model, u8 mode);
void load_model_motion_by_id(s32 id, Slot1468 *m, void *motion);
char *build_texture_file_name(s32 id, u32 arg, s32 mode, s32 high);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern u8 *gTextureLoadBuffer;      /* the load buffer */
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */

/* The room's effects model (ef%02d, textures 0x2000) and its effect table (efdata%02d.bin). */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 *unk1C;          /* 0x1C: -> unk460 */
    s32 unk20;
    s32 unk24;
    u8 unk28[0x60 - 0x28];
    u8 data[0x400];     /* 0x60 */
    u8 unk460[4];
} EffectData;

extern EffectData D_00363950;
extern Slot1468 D_00389750;
extern Slot1468 D_0039A3D0;
extern char D_002382D0[];   /* "ef%02d" */
extern char D_002382E0[];   /* "data\\rom\\etc\\efdata%02d.bin" */
extern char D_00238300[];   /* "efdata%02d.bin" */
extern char D_00238218[];   /* "objS%02d" */
extern char D_002380A8[];
extern char D_002380B8[];
extern u16 gOptionsScenario[];        /* (Options) */
void *texset_find_by_key(u8 group, u16 id);
void build_model_from_nbd_header(Slot1468 *slot, u8 *file, u8 flags, s16 *tex);
extern u8 *gOptionsWorkMemory;
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags);
void load_room_object_model(u8 room);
extern u8 D_0023BE2C;           /* the room texture buffer in use (0/1) */
extern Slot1468 D_004700F0;     /* (Room + 0x60) */
extern u8 D_00470090[];         /* Room */
extern Slot1468 D_0038E774;
void load_room_nbd_bundle(u8 room, u8 a, u8 b);

/* The room's effects (e%03d%02d%02d.bin): {n1, n1 * 8 bytes} {n2, n2 * 12} {n3, n3 * 0x30} and
   the rest for RoomData_CopyThreeTables; the object model (D_0038E774) draws them. */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 unk1C[4];
    s32 n1;             /* 0x20 */
    s32 n3;             /* 0x24 */
    s32 n2;             /* 0x28 */
} RoomEffects;

extern RoomEffects D_0036397C;
extern Slot1468 *D_00363994;    /* (D_0036397C.model) */
extern u8 D_00363910[];
extern u8 D_003632F0[];
extern u8 D_00363310[];
extern u8 D_0037B9B0[];
extern char *D_0023A0F8[];
extern char D_00238230[];   /* "%sr%03d\\e%03d%02d%02d.bin" */
extern char D_00238250[];   /* "e%03d%02d%02d.bin" */
extern char D_00238270[];   /* "ROOM EFFECT OVER!! (num %d)" */
extern char D_00238290[];   /* "ROOM EFFECT OVER!! (size %x)" */
extern char D_002382B0[];   /* "    ARE U OK?" */
extern char D_002382C0[];   /* "   PUSH START" */
extern s16 D_0023BB98;          /* debug checks */
extern u32 gCtrl[];        /* (pad 1: buttons) */
s32 read_room_file(const char *name, void *buf);
void update_player_ctrls(void);
void set_background_colour(s32 a);
void printf_at_in_color(s32 x, s32 y, s32 color, s32 a, const char *fmt, ...);
void Frame_RunSystemFrames(s32 a);
void RoomData_CopyThreeTables(void *data, RoomEffects *fx, u8 *out);
#ifdef VERSION_F2
extern char D_00247560[];
#define D_00238230 D_00247560
extern char D_00247580[];
#define D_00238250 D_00247580
extern char D_002475C0[];
#define D_00238290 D_002475C0
extern char D_002475A0[];
#define D_00238270 D_002475A0
extern char D_002475E0[];
#define D_002382B0 D_002475E0
extern char D_002475F0[];
#define D_002382C0 D_002475F0
#endif

void load_room_effects(u8 room, u8 a, u8 b);
extern char D_002380C0[]; /* "%03d%02d%02d.bin" */
extern char D_002380E0[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\w%s" */
extern char D_00238100[]; /* "w%s" */
extern char D_00238110[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\g%s" */
extern char D_00238130[]; /* "g%s" */
extern u8 *D_003065FC[]; /* (Options) */
void initialize_and_relocate_collision_grid(u8 *walls);
void initialize_and_relocate_floor_grid_b(u8 *ground);
s32 load_room_collision_files(u8 room, u8 a, u8 b);

char D_002380C0[32] = "%03d%02d%02d.bin";

char D_002380E0[32] = {
    "\104\101\124\101\134\122\117\115\134\115\117\104\105\114\134\123\124\137\110\111"
    "\124\134\162\045\060\063\144\134\167\045\163"
};

char D_00238100[16] = "w%s";

char D_00238110[32] = {
    "\104\101\124\101\134\122\117\115\134\115\117\104\105\114\134\123\124\137\110\111"
    "\124\134\162\045\060\063\144\134\147\045\163"
};

char D_00238130[16] =
    "g%s\0\0\0\0\0"
    "EM\\%s";

#ifndef VERSION_F2
char D_00238218[] = "objS%02d";

char D_00238230[32] = {
    "\045\163\162\045\060\063\144\134\145\045\060\063\144\045\060\062\144\045\060\062"
    "\144\056\142\151\156"
};

char D_00238250[32] = "e%03d%02d%02d.bin";

char D_00238270[32] = "ROOM EFFECT OVER!! (num %d)";

char D_00238290[32] = "ROOM EFFECT OVER!! (size %x)";

char D_002382B0[16] = "    ARE U OK?";

char D_002382C0[16] = "   PUSH START";
#endif

char D_002382D0[16] = "ef%02d";

char D_002382E0[32] = {
    "\144\141\164\141\134\162\157\155\134\145\164\143\134\145\146\144\141\164\141\045"
    "\060\062\144\056\142\151\156"
};

char D_00238300[16] = "efdata%02d.bin";

char D_00238310[16] = "def%02d";

char D_00238320[32] = {
    "\144\141\164\141\134\162\157\155\134\145\164\143\134\144\145\146\144\141\164\045"
    "\060\062\144\056\142\151\156"
};

char D_00238340[16] = "defdat%02d.bin";

#ifdef VERSION_F2
char D_00247528[] = "objS%02d";

char D_00247540[16] = "\045\163\134\157\142\152\163\045\060\062\144\056\155\141\164";

char D_00247550[16] = "\144\141\164\141\134\162\157\155\134\164\145\170\134\151\164";

char D_00247560[32] = "%sr%03d\\e%03d%02d%02d.bin";

char D_00247580[32] = "e%03d%02d%02d.bin";

char D_002475A0[32] = "ROOM EFFECT OVER!! (num %d)";

char D_002475C0[32] = "ROOM EFFECT OVER!! (size %x)";

char D_002475E0[16] = "    ARE U OK?";

char D_002475F0[16] = "   PUSH START";

char D_002476E0[48] = {
    "\144\141\164\141\134\162\157\155\134\155\157\164\151\157\156\134\160\154\141\171"
    "\145\162\134\160\154\045\060\062\144\137\160\143\137\060\060\060\056\142\151\156"
};
#else
#endif

/* The render state models are loaded under.
   Both games. */
// src: PAL-SERVER 0x001CF360 GUESS (confidence: high)
void set_model_load_render_state(void) {
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0);
    flSetRenderState(2, 0);
}

/* The character's textures.
   Both games. */
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume) {
    u32 arg;

    if (obj->npcModel != 0) {
        arg = (obj->npcModel - 1) | 0x8000;
        if (obj->form == 1) {
            load_texture_list_file(kind, obj->kind * 8 + 0x1100);
            return;
        }
        load_texture_list_file(arg, obj->kind * 8 + 0x1000);
        return;
    }
    if (obj->form == 1) {
        load_texture_list_file(kind, obj->kind * 8 + 0x1100);
        return;
    }
    load_texture_list_file((costume << 16) | kind, obj->kind * 8 + 0x1000);
}

/* The held item's model (only for characters whose kind has one).
   Both games. */
// src: PAL-SERVER 0x001CF570 GUESS (confidence: medium)
void reserve_held_item_model_slot(DrawObjFull *obj, u8 kind) {
    Slot1468 *m;

    D_003BB520[obj->kind][0] = 0;
    /* match: reading unkC through an s32 view of the entry; the member access compiles differently. */
    if (((s32 *)&D_003559A0[kind])[3] != 0) {
        flSetRenderState(0x15, 2);
        flSetRenderState(1, 0x800);
        flSetRenderState(0x12, 0x8000);
        flSetRenderState(0x62, 1);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 1);
        flSetRenderState(2, 0);
        flSetRenderState(0, 0);
        D_003BB520[obj->kind][0] = 1;
        m = (Slot1468 *)&D_003BB520[obj->kind][4];
        m->buf = record_pool_reserve(0x20, 1);
        m->unk818 = NULL;
    }
}

/* The character's model.
   Both games. */
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume) {
    s32 n;
    Slot1468 *m;
    s32 high = obj->form;
    u32 arg = kind;

    if (gOptions.useArchives == 0) {
        if (obj->npcModel != 0) {
            n = 0;
            if (high == 1) {
                set_current_asset_registry_key(obj->kind * 8 + 0x1100);
            } else {
                set_current_asset_registry_key(obj->kind * 8 + 0x1000);
                arg = (obj->npcModel - 1) | 0x8000;
            }
        } else {
            n = 0;
            if (high == 1) {
                set_current_asset_registry_key(obj->kind * 8 + 0x1100);
            } else {
                set_current_asset_registry_key(obj->kind * 8 + 0x1000);
            }
        }
    }
    set_model_load_render_state();
    if (high == 1) {
        n++;
    }
    n |= kind << 16;
    m = &gCharacterModelSlots[obj->kind];
    m->buf = record_pool_reserve(0x20, n);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name((costume << 16) | arg, -1, m, ((high & 7) << 29) | 2);
        if (high == 1) {
            reserve_held_item_model_slot(obj, kind);
        }
    }
}

/* Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the
   model up (1), the .AHI file its motion (2). The sum of what was loaded.
   Both games. */
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags) {
    char path[0x100];
    s32 loaded = 0;
    char *name;
    u8 *buf;
    char *file;

    if (id == -1) {
        id = gAssetKeyBase;
        if (id == -1) {
            return 0;
        }
    }
    name = build_texture_file_name(id, arg, 1, (flags >> 29) & 7);
    if (name == NULL) {
        return 0;
    }
    if (strlen(name) == 0) {
        return 0;
    }
    strcpy(path, name);
    strcat(path, D_00238098);
    buf = gTextureLoadBuffer;
    file = path;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        load_model_materials(m, buf, 0);
        func_001B1D30(m);
        load_model_parts(m, buf, flags);
        loaded = 1;
    }
    strcpy(path, name);
    strcat(path, D_002380A0);
    buf = gTextureLoadBuffer;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        m->unk81C = 0;
        load_model_motion_by_id(id, m, buf);
        loaded += 2;
    }
    return loaded;
}

/* Sets a model up from its data (and its motion, when there is one).
   Both games. */
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex) {
    load_model_materials(m, model, tex);
    func_001B1D30(m);
    load_model_parts(m, model, mode);
    if (motion == NULL) {
        return 1;
    }
    load_model_motion_by_id(gAssetKeyBase, m, motion);
    return 3;
}

#ifdef VERSION_F2
extern u8 D_4AD501[];       /* per set (0x1F48 bytes apart): filled */

extern u8 gCharacterMotionSets[];     /* the motion sets, 0x1F48 bytes each */

extern char D_002476E0[];

void decode_motion_file_20_groups(u16 *file, void *set, s32 size, s32 a);

/* Loads kind's motion set file into its place unless it is already filled.
   File 2 only. */
void load_character_motion_set_if_empty(u8 kind) {
    char name[0x80];
    u8 *buf;
    s32 size;

    if (D_4AD501[kind * 0x1F48] == 0) {
        buf = (u8 *)gOptions.workMemory;
        sprintf(name, D_002476E0, kind);
        size = gfx_decode_image_dispatch(name, buf, 0x20001, 0);
        decode_motion_file_20_groups((u16 *)buf, &gCharacterMotionSets[kind * 0x1F48], size, 0);
    }
}
#else
/* Left empty in the release.
   File 1 only. */
void load_character_motion_set_if_empty(u8 kind) {
}
#endif

/* Loads the scenario's effects model (ef%02d) and data file (efdata%02d.bin) into the effects slot (key 0x2000).
   Both games. */
// src: PAL-SERVER 0x001D0040 GUESS (confidence: high)
void load_scenario_effects(void) {
    char name[0x20];
    void *p;
    u8 *buf;
    s32 n;

    set_current_asset_registry_key(0x2000);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0x62, 1);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 0);
    flSetRenderState(2, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0, 0);
    p = &D_00389750;
    D_00389750.buf = record_pool_reserve(0x400, 4);
    D_00389750.unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(gOptions.scenario, -1, p, 2);
    } else {
        memset(name, 0, 0x20);
        sprintf(name, D_002382D0, gOptions.scenario);
        load_nbd_bundle_by_name(name, p, 0x2000, 0x10002);
    }
    p = &D_00363950;
    D_00363950.unk20 = 0;
    D_00363950.unk24 = 0;
    D_00363950.model = &D_00389750;
    buf = (u8 *)(gOptions.workMemory + MODEL_WORK);
    memset(name, 0, 0x20);
    sprintf(name, D_002382E0, gOptions.scenario);
    if (gOptions.useArchives != 0) {
        sprintf(name, D_00238300, gOptions.scenario);
    }
    n = gfx_decode_image_dispatch(name, buf, 0x10001, 0);
    if (n != 0) {
        memcpy(D_00363950.data, buf, n);
        ((EffectData *)p)->unk1C = D_00363950.unk460;
    }
}

void load_slot_small_model(u8 *t, u8 slot, u16 id);
/* Sets up the render states and loads the small model for a slot into the model at t + 0x70.
   Both games. */
void load_slot_small_model(u8 *t, u8 slot, u16 id) {
    Slot1468 *m;
    s32 i = slot;

    set_current_asset_registry_key(0x3000 + i * 8);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0x62, 0);
    flSetRenderState(0xC, 1);
    flSetRenderState(0x66, 0);
    flSetRenderState(2, 0);
    flSetRenderState(0, 0);
    m = (Slot1468 *)(t + 0x70);
    m->buf = record_pool_reserve(8, 0xB);
    m->blocks = (u32 *)(t + 0x890);
    m->unk818 = t + 0x910;
    /* match: the first branch takes slot and the second i; this keeps t in the original's saved register. */
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(slot, -1, m, 3);
    } else {
        load_nbd_bundle_by_name(NULL, m, i, 3);
    }
}

/* Loads the room's object textures (asset key 0x2A00) when the game reads loose files, not archives.
   Both games. */
// src: PAL-SERVER 0x001D1640 GUESS (confidence: medium)
void load_room_object_textures(u16 room) {
    if (gOptions.useArchives == 0) {
        load_texture_list_file(room << 16, 0x2A00);
    }
}

/* The room's object model (objS%02d, textures 0x2A00).
   File 1 only. */
void load_room_object_model(u8 room) {
    char name[0x100];
    Slot1468 *m;

    set_current_asset_registry_key(0x2A00);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0x20);
    flSetRenderState(2, 0);
    m = &D_0039A3D0;
    m->buf = record_pool_reserve(0x240, 8);
    m->unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(room << 16, -1, m, 3);
        return;
    }
    sprintf(name, D_00238218, room);
    load_nbd_bundle_by_name(name, m, 0x2A00, 0x10003);
}

/* Loads the room's texture list from loose files into buffer a or b; load_room_objects loads the rest.
   Both games. */
void load_room_texture_list(u8 room, u8 a, u8 b) {
    u8 old;

    if (gOptions.useArchives == 0) {
        old = D_0023BE2C;
        D_0023BE2C = old ^ 1;
        load_texture_list_file((room << 16) | (a << 8) | b, (D_0023BE2C << 7) + 0x1800);
    }
}

#pragma push
#pragma opt_propagation off
/* Loads the models and textures of a room's objects, or the saved ones when the session flag is set.
   Both games. */
void load_room_objects(u8 room, u8 a, u8 b) {
    s32 i;
    Slot1468 *m;

    if (gOptions.useArchives != 0) {
        load_room_nbd_bundle(gOptions.scenario, gOptions.room, gOptions.roomVariant);
        return;
    }
    set_current_asset_registry_key((D_0023BE2C << 7) + 0x1800);
    m = &D_004700F0;
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    load_model_by_file_name((room << 16) | (a << 8) | b, -1, m, 2);
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
/* Reads the room's effects file (e%03d%02d%02d.bin) into a RoomEffects block; prints "ROOM EFFECT OVER!!" when it is
   too big (File 1: more than 0x8000 bytes, File 2: 0x5000).
   Both games.
   match: two optimiser switches for this function (the original needs both): with propagation on, the compiler
   writes &D_0036397C's members absolutely (the original keeps the block's address in s4); with loop invariants on, it
   moves the START mask out of the wait loop into a saved register (the original tests it with andi). The model
   pointer is stored twice, once by its absolute address and once through e, as the original does.
   Both games. */
void load_room_effects(u8 room, u8 a, u8 b) {
    char name[272];
    RoomEffects *e;
    u8 *p;
    s32 n1;
    s32 n3;
    u32 size;
    Slot1468 *m;

    set_current_asset_registry_key(D_0023BE2C * 0x30 + 0x2100);
    flSetRenderState(0x15, 0);
    flSetRenderState(1, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0x62, 0);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(2, 0);
    m = &D_0038E774;
    if (gOptions.useArchives == 0) {
        m->buf = record_pool_reserve(0x400, 7);
        m->unk818 = NULL;
        load_model_by_file_name((room << 16) | (a << 8) | b, -1, m, 2);
    }
    D_0036397C.model = &D_0038E774;
    e = &D_0036397C;
    e->model = &D_0038E774;
    p = (u8 *)(gOptions.workMemory + 0x200000);
    e->n1 = 0;
    e->n3 = 0;
    e->n2 = 0;
    memset(name, 0, 0x100);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238230, D_0023A0F8[0], gOptions.scenario, gOptions.scenario,
            gOptions.room, gOptions.roomVariant);
        size = gfx_decode_image_dispatch(name, p, 1, 0);
    } else {
        sprintf(name, D_00238250, gOptions.scenario, gOptions.room, gOptions.roomVariant);
        size = read_room_file(name, p);
    }
    if (size == 0) {
        return;
    }
    n1 = *(s32 *)p;
    p += 4;
    memcpy(D_00363910, p, n1 * 8);
    p += (n1 * 8) & ~3;
    e->n2 = *(s32 *)p;
    p += 4;
    memcpy(D_003632F0, p, e->n2 * 12);
    p += (e->n2 * 12) & ~3;
    n3 = *(s32 *)p;
    p += 4;
    if (D_0023BB98 != 0) {
        if (n3 > 0x20 || size > VER(0x8000, 0x5000)) {
            while (!(gCtrl[0] & 0x8000)) {
                update_player_ctrls();
                set_background_colour(1);
                if (n3 > 0x20) {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238270, n3);
                } else {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238290, size);
                }
                printf_at_in_color(0xD, 0xB, 2, -1, D_002382B0);
                printf_at_in_color(0xD, 0xD, 2, -1, D_002382C0);
                Frame_RunSystemFrames(1);
            }
        }
        set_background_colour(VER(0, 0xC));
    }
    memcpy(D_00363310, p, n3 * 0x30);
    p += (n3 * 0x30) & ~3;
    RoomData_CopyThreeTables(p, e, D_0037B9B0);
    e->n1 = n1;
    e->n3 = n3;
}
#pragma pop

/* The room's hit data (w%03d%02d%02d.bin walls, g... ground); 1 and 2 say which loaded. */
/* The model slot of what a character holds. */
typedef struct {
    u8 ready;           /* 0x000 */
    u8 unk1[3];
    Slot1468 slot;      /* 0x004 */
    u8 unk146C[0x2090 - 0x146C];
} HeldModel;

typedef struct {
    u8 unk0[0xC];
    s32 packets;        /* 0x0C: nonzero when the held model has something to draw */
    u8 unk10[4];
} HeldEntry;

extern u8 D_003B9490[][0x824];      /* per character: what they hold (byte 0: loaded) */
extern HeldEntry D_00355A40[];      /* (SUBMAIN.BIN) */

/* Load the model of what a character holds into that character's slot.
   Both games. */
void load_held_item_model(u8 held, u8 model) {
    Slot1468 *dst;
    u8 *slot = D_003B9490[held];
    HeldEntry *entry;

    entry = &D_00355A40[model];
    slot[0] = 0;
    if (entry->packets != 0) {
        flSetRenderState(0x15, 2);
        flSetRenderState(1, 0x800);
        flSetRenderState(0x12, 0x8000);
        flSetRenderState(0x62, 1);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 1);
        flSetRenderState(2, 0);
        flSetRenderState(0, 0);
        slot[0] = 1;
        dst = (Slot1468 *)(slot + 4);
        dst->buf = record_pool_reserve(0x20, 3);
        dst->unk818 = NULL;
        load_held_item_model_file(model, -1, dst, 3);
    }
}

s32 load_room_collision_files(u8 room, u8 a, u8 b) {
    char id[256];
    char name[256];
    u8 *walls;
    s32 r;
    u32 off;
    u8 *floor;
    s32 n;

    sprintf(id, D_002380C0, room, a, b);
    r = 0;
    off = 0;
    walls = D_003065FC[0];
    /* match: each pair of branches ends in one shared block, reached by goto from the other. */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002380E0, room, id);
        n = gfx_decode_image_dispatch(name, walls, 1, 0);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
            goto set_up_walls;
        }
    } else {
        sprintf(name, D_00238100, id);
        n = read_room_file(name, walls);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
        set_up_walls:
            initialize_and_relocate_collision_grid(walls);
            r = 1;
        }
    }
    floor = walls + off;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238110, room, id);
        n = gfx_decode_image_dispatch(name, floor, 1, 0);
        if (n > 0) {
            goto set_up_floor;
        }
    } else {
        sprintf(name, D_00238130, id);
        n = read_room_file(name, floor);
        if (n > 0) {
        set_up_floor:
            initialize_and_relocate_floor_grid_b(floor);
            r += 2;
        }
    }
    return r;
}

/* Loads a room's paired data files (collision data).
   Both games. */
void room_collision_load_adapter(u8 room, u8 a, u8 b) {
    load_room_collision_files(room, a, b);
}/* Loads the model of a held item, its textures already cached for the room's enemies or NPCs;
   1 when it was built. */
/* Both games. */
s32 load_held_item_model_file(s32 model, s32 kind, Slot1468 *slot, s32 flags) {
    char path[0x100];
    char *file;
    u8 *texSet;
    u8 *buf;
    s32 group;
    s32 loaded;

    loaded = 0;
    if (kind == -1) {
        kind = gAssetKeyBase;
        if (kind == -1) {
            return 0;
        }
    }
    file = build_texture_file_name(kind, model, 1, 0);
    if (file == NULL) {
        return 0;
    }
    sprintf(path, D_002380A8, file + 0xF);
    strcat(path, D_002380B8);
    buf = gTextureLoadBuffer;
    if (gfx_decode_image_dispatch(path, buf, 1, 0) > 0) {
        group = 0;
        if (kind >= 0x1200 && kind < 0x1400) {
            group = 1;
        }
        if (kind >= 0x1400 && kind < 0x1800) {
            group = 2;
        }
        if (group != 0) {
            texSet = texset_find_by_key(group, model);
            if (texSet != NULL) {
                build_model_from_nbd_header(slot, buf, flags, (s16 *)(texSet + 2));
                loaded = 1;
            }
        }
    }
    return loaded;
}

/* Sets up the screen that lists the files: its model and picture in the work area after the frame's
   buffers.
   Both games. */
void load_file_list_screen_model(void) {
    char model[0x20];
    char picture[0x20];
    EffectData *screen;
    Slot1468 *slot;
    s32 language;

    set_current_asset_registry_key(0x2400);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0x62, 1);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 0);
    flSetRenderState(2, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0, 0);
    memset(model, 0, sizeof(model));
    language = gOptionsScenario[0];
    sprintf(model, D_00238310, language);
    sprintf(picture, D_00238320, language);
    slot = (Slot1468 *)(gOptions.workMemory + MODEL_WORK);
    slot->buf = record_pool_reserve(0x200, 0xA);
    slot->unk818 = NULL;
    screen = (EffectData *)(gOptions.workMemory + MODEL_WORK + 0x2000);
    screen->model = slot;
    screen->unk20 = 0;
    screen->unk24 = 0;
    screen->unk1C = (u8 *)(gOptions.workMemory + MODEL_WORK + 0x2100);
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(gOptionsScenario[0], -1, slot, 2);
    } else {
        load_nbd_bundle_by_name(model, slot, 0x2400, 0x10002);
        sprintf(picture, D_00238340, language);
    }
    gfx_decode_image_dispatch(picture, screen->unk1C, 0x10001, 0);
    screen->unk1C = (u8 *)(gOptions.workMemory + MODEL_WORK + 0x2500);
}



#ifdef VERSION_F2
extern Slot1468 D_39B740;
extern char D_00247528[];
extern char D_00247540[];
extern char D_00247550[];
extern u8 *gOptionsWorkMemory;          /* the load buffer (Options) */
void load_model_picture_sets(u8 *data);

/* Loads model n (by number, or by name when the named files are in use) into its slot, then its picture file.
   File 2 only. */
void load_object_model_with_pictures(u8 n) {
    char path[0x100];
    Slot1468 *m;
    u8 *load;

    set_current_asset_registry_key(0x2A00);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0x20);
    flSetRenderState(2, 0);
    m = &D_39B740;
    D_39B740.buf = record_pool_reserve(0x240, 8);
    D_39B740.unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(n << 16, -1, m, 2);
    } else {
        sprintf(path, D_00247528, n);
        load_nbd_bundle_by_name(path, m, 0x2A00, 0x10002);
    }
    load = (u8 *)gOptions.workMemory;
    sprintf(path, D_00247540, D_00247550, n);
    if (gfx_decode_image_dispatch(path, load, 1, 0) > 0) {
        load_model_picture_sets(load);
    }
}
#endif
