/* BOTH GAMES | engine > starting up > bootinit.c */
/* Boot, after the save-data check: reset the scene state, start the system tasks and load the
   textures the title needs. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "task.h"
#include "tim2.h"

/* Two columns of one table of {first texture, count} pairs, each read through its own symbol. */
typedef struct {
    s32 v;
    s32 pad;
} TexRange;
extern TexRange D_00218DA0[], D_00218DA4[];
extern s8 D_003065A7[];
extern u16 D_003065AA[];
void load_texture_list_file(u32 arg, s32 id);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);

void Loading_Request(void);
void flSetRenderState(s32 cmd, u32 arg);
void func_001B1360(void);
void func_001B13D0(void);
void select_font6_reset_text_workspace(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void load_common_sound_bank(void);
void update_fullscreen_overlay_level(Task *t);
void update_letterbox_bar_alpha(Task *t);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
typedef struct TexSlot TexSlot;

extern u8 D_003065D0[];     /* (Options) */
extern void *gLabelFile[];
extern void *D_00306654[];
extern char D_002381C0[];
extern char D_002381F0[];
extern u8 D_003065D1[];
extern u8 D_003065D2[];
extern u8 D_003065D3[];

/* Background colour presets (r, g, b). */
extern u8 D_00216850[][3];

extern u8 D_0030627C[];

/* Loaded textures: 256 slots of {texture, id, ...}. */
struct TexSlot {
    s32 tex;            /* texture handle */
    s32 id;
    s16 w, h;
    s16 bpp;
    s16 refs;
};

extern TexSlot D_00321590[0x100];
extern u8 D_0023BE2C;
extern s32 D_0023A0C4;          /* texture id base for the next loads */
s32 flReleaseTextureHandle(u32 tex);
s32 flReleasePaletteHandle(u32 pal);
void *memset(void *dst, s32 c, u32 n);
s32 Tex_CreateFromTim2(void *tim, u32 owner);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
u32 create_texture_from_bm_24bit(u8 *bmp, u32 flag);
extern u8 *D_003065DC[];    /* (Options) work memory */
extern s32 D_00218E60[3];   /* offsets in the file */
extern s32 D_00218E70[3];   /* texture ids */
extern s8 DP_end, DP_cnt, DP_r_no, DR_NO_0;

/* The DNAS check (in NETDNAS.BIN), run a step per frame during the logos: 1 nothing to check,
   2 passed, -1 failed, 0 still running. */
typedef struct {
    u8 unk0[0x14];
    s32 size;           /* 0x14: bytes to check (0: none) */
} DnasData;

extern DnasData gUpdatePatchInfo;
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];
s32 func_743F50(s8 *a, s8 *b, u8 *data, s32 size, s32 bufSize);
void func_001D9790(void);
void apply_overlay_patch(s32 a);
void *memcpy(void *dst, const void *src, u32 n);
void flCompact(void);
extern s32 D_00218E80[6];   /* offsets in the file */
extern s32 D_00218EA0[6];   /* texture ids */
extern char D_00238560[];   /* "data\rom\scene\pit_tex\select.tex" */
extern u32 D_00306650[];    /* (Options) the event list */
extern char D_00238190[];   /* "data\rom\scene\item_msg\evelist.dat" */
s32 func_0034A380(s32 a);
extern u8 *D_0023BC7C;      /* the load buffer */
extern u8 *D_0023BC80;

/* Texture file names, by texture id range (see build_texture_file_name); kind 0 is a texture (DATA\ROM\TEX\
   ... .TEX), 1 a model (DATA\ROM\MODEL\...). */
extern char *D_0023A0C8[2];

extern char D_00320A50[];   /* the name */
extern char D_00237F50[];   /* "%s%s%02d" */
extern char D_00237F60[];   /* "%s%s%03d" */
extern char D_00237F70[];   /* ".TEX" */
extern char D_00237F78[];   /* "%s%s%02d_%02d" */
extern char D_00237F88[];   /* "%s%s%03d_%02d" */
extern char D_00237FA0[];   /* "%sST\R%03d\R%03d%02d%02d" */
extern char D_00237FC0[];   /* "%sST\R%03d\E%03d%02d%02d" */
extern char D_00237FE0[];   /* "%sEFFECT\ef%02d" */
extern char D_00237FF0[];   /* "%sEFFECT\def%02d" */
extern char D_00238008[];   /* "NPC\LOW\N" */
extern char D_00238018[];   /* "NPC\N" */
extern char D_00238020[];   /* "PL\LOW\P" */
extern char D_00238030[];   /* "PL\P" */
extern char D_00238038[];   /* "PL\EP" */
extern char D_00238040[];   /* "PL\HIGH\HP" */
extern char D_00238050[];   /* "PL\HP" */
extern char D_00238058[];   /* "NPC\HIGH\HN" */
extern char D_00238068[];   /* "NPC\HN" */
extern char *D_0023A080[1];
extern char *D_0023A084[1];
extern char *D_0023A088[1];
extern char *D_0023A08C[1];
extern char *D_0023A090[1];
extern char *D_0023A094[1];
extern char *D_0023A098[1];
extern char *D_0023A09C[1];
extern char *D_0023A0A0[1];
extern char *D_0023A0A4[1];
extern char *D_0023A0A8[1];
extern char *D_0023A0AC[1];
extern char *D_0023A0B0[1];
extern char *D_0023A0B4[1];
extern char *D_0023A0B8[1];
extern char *D_0023A0BC[1];
extern char *D_0023A0C0[1];
extern char *D_002187F0[];
extern char *D_00218A30[];
extern char *D_00218AB0[];
extern char *D_00218D20[];
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];
extern char D_00238070[];   /* "MOVIE64.TM2" */
extern char D_00238080[];   /* "MOVIE128.TM2" */
extern char D_00238090[];   /* ".tm2" */

/* Default render state: fog from 500 to 10000 etc. With keep set only the last few. */
void init_cached_render_mode(s32 keep) {
    f32 fogNear;
    f32 fogFar;
    s32 n = 10000;

    fogNear = 500.0f;
    fogFar = n;
    Loading_Request();
    if (keep == 0) {
        flSetRenderState(0xE, 0);
        flSetRenderState(1, 0x200);
        flSetRenderState(0x15, 2);
        flSetRenderState(0x12, 0);
        flSetRenderState(0xF, 0x80FFFFFF);
        flSetRenderState(0x10, *(u32 *)&fogNear);
        flSetRenderState(0x11, *(u32 *)&fogFar);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 0);
        flSetRenderState(0x62, 0);
        flSetRenderState(2, 0);
        flSetRenderState(0, 0);
    }
    D_003065D2[0] = 0;
    D_003065D0[0] = 4;
    D_003065D1[0] = 5;
    D_003065D3[0] = 0xFF;
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x63, 0x10000);
}

/* Takes background colour preset i, keeps it, and sets the render state's clear colour to it at full alpha. */
void set_palette_entry_opaque(s32 i) {
    u8 *c = D_00216850[i];

    D_0030627C[0] = c[0];
    D_0030627C[1] = c[1];
    D_0030627C[2] = c[2];
    flSetRenderState(0x14, (D_0030627C[0] << 16) | 0xFF000000 | (D_0030627C[1] << 8) | D_0030627C[2]);
}

/* Decompresses 16-bit LZ data: a flag word per 16 items, set = copy (offset 11 bits, length
   5 bits or the next word; offset 0 = run of zeros), clear = literal. */
// src: PAL-SERVER 0x001A79B0 GUESS (confidence: high)
/* Unpacks a stream of 16-bit words: flag bits choose between copying a word, repeating earlier output at an
   offset, or writing zeros; a zero offset with a zero count ends it. */
void lz_decompress_halfwords(u16 *src, u16 *dst) {
    s32 flags = 0;
    s32 bit = 0;
    u32 n;
    u32 off;
    u16 *from;

    for (;;) {
        if (bit == 0) {
            flags = *(s16 *)src++;
            bit = 0x8000;
        }
        if (flags & bit) {
            off = *src++;
            n = off >> 11;
            if (n != 0) {
                off &= 0x7FF;
            } else {
                n = *src++;
            }
            if (off == 0) {
                if (n == 0) {
                    return;
                }
                do {
                    *dst++ = 0;
                    n--;
                } while (n != 0);
            } else {
                from = dst - off;
                do {
                    n--;
                    *dst++ = *from++;
                } while (n != 0);
            }
        } else {
            *dst++ = *src++;
        }
        bit >>= 1;
    }
}

/* Texture ids 0x2100-0x23FF are per player (0x30 each) and map to 0x1800 + 0x80 per player. */
static s32 normalize_asset_key_range(s32 id) {
    if (id >= 0x2100 && id < 0x2400) {
        id -= D_0023BE2C * 0x30 + 0x2100;
        id += (D_0023BE2C << 7) + 0x1800;
    }
    return id;
}

/* The loaded texture with this id, or NULL. */
// src: PAL-SERVER 0x001CBCB0 GUESS (confidence: high)
/* Returns the texture handle cached under this id, or 0 when none is loaded. */
s32 rescache_lookup_current(s32 id) {
    TexSlot *t;
    s32 i;

    id = normalize_asset_key_range(id);
    t = D_00321590;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* The loaded texture numbered n from the texture base, or 0. */
s32 find_asset_handle_at_offset(s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    id = n + normalize_asset_key_range(D_0023A0C4);
    t = D_00321590;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* The loaded texture of entry n (< 6) of a model's texture list, or 0. */
// src: PAL-SERVER 0x001CBD20 GUESS (confidence: high)
/* Returns the cached texture handle for entry n (0 to 5) of an id array, or 0 when the entry is -1 or not loaded. */
s32 rescache_lookup_by_index_array(s16 *tex, s32 n) {
    TexSlot *t;
    s32 i;
    s32 id;

    if (n > 5) {
        return 0;
    }
    id = tex[n];
    if (id == -1) {
        return 0;
    }
    t = D_00321590;
    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            return t->tex;
        }
    }
    return 0;
}

/* A free slot. */
// src: PAL-SERVER 0x001CB4E0 GUESS (confidence: high)
/* Returns the first unused slot of the 256-slot texture cache, or NULL when it is full. */
static TexSlot *rescache_find_free_slot(void) {
    TexSlot *t = D_00321590;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex == 0) {
            return t;
        }
    }
    return NULL;
}

/* Frees a texture handle's texture and palette. */
// src: PAL-SERVER 0x001CB490 GUESS (confidence: high)
/* Releases the texture (low half) and palette (high half) of a combined handle. */
void resource_release_low_high_handles(s32 handle) {
    s32 tex = handle & 0xFFFF;
    u32 pal;

    if (tex != 0) {
        flReleaseTextureHandle(tex);
    }
    pal = (u32)(handle & 0xFFFF0000) >> 16;
    if (pal != 0) {
        flReleasePaletteHandle(pal);
    }
}

/* Drops a reference; frees the texture with the last. */
// src: PAL-SERVER 0x001CB530 GUESS (confidence: high)
/* Drops one reference to a cached texture and, at zero, releases it and clears its slot. */
void rescache_decref_and_free(TexSlot *t) {
    if (t->tex != 0) {
        t->refs--;
        if (t->refs <= 0) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, sizeof(TexSlot));
        }
    }
}

/* Frees every texture slot but the first, and forgets the texture id base. */
void func_001CFC50(void) {
    TexSlot *t = D_00321590;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex != 0) {
            resource_release_low_high_handles(t->tex);
        }
        memset(t, 0, 0x10);
    }
    D_0023A0C4 = -1;
}

/* The loaded texture with this id, with one more reference; NULL when it isn't loaded. */
// src: PAL-SERVER 0x001CB590 GUESS (confidence: high)
/* Finds the cached texture with this id and takes another reference to it; NULL when it is not loaded. */
static TexSlot *rescache_find_by_id_incref(s32 id) {
    TexSlot *t = D_00321590;
    s32 i;

    for (i = 0; i < 256; i++, t++) {
        if (t->tex != 0 && t->id == id) {
            t->refs++;
            return t;
        }
    }
    return NULL;
}

/* Loads the TIM2 picture at addr as texture id. */
// src: PAL-SERVER 0x001CB5F0 GUESS (confidence: high)
/* Creates a texture from a TIM2 picture in memory, records its id and size in a free cache slot and returns the
   slot; NULL when the cache is full or the load fails. */
TexSlot *rescache_alloc_load_variantA(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = Tex_CreateFromTim2((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* The same as rescache_alloc_load_variantA with create_texture_from_bm_24bit making the texture. */
TexSlot *rescache_alloc_load_variantB(s32 id, u32 addr) {
    PixFormat fmt;
    s32 ok;
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = create_texture_from_bm_24bit((void *)addr, 4);
    if ((ok = t->tex) != 0) {
        if (flRetrieveTextureInfo(&fmt, ok & 0xFFFF) == 1) {
            t->id = id;
            t->w = fmt.width;
            t->h = fmt.height;
            t->bpp = fmt.bpp;
            t->refs = 1;
        }
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* Loads the textures shared by the demo screens (texture 0) unless they're loaded. */
#ifdef VERSION_F2
extern char D_00247810[];     /* "data\\rom\\scene\\pit_tex\\demo_com.tex" */

/* File 2 loads only the archive's last entry. */
void load_demo_common_texture(void) {
    char name[0x100];
    u32 out;
    u32 buf;
    u32 *e;
    s32 i;

    if (rescache_lookup_current(0) == 0) {
        buf = (u32)D_003065DC[0];
        out = buf + 0x100000;
        strcpy(name, D_00247810);
        if (gfx_decode_image_dispatch(name, (u8 *)buf, 1, 0) != 0) {
            e = (u32 *)buf + 2;
            for (i = 0; i < ((s32 *)buf)[1] - 1; i++) {
                e += 2;
            }
            lz_decompress_halfwords((u16 *)(buf + e[0]), (u16 *)out);
            rescache_alloc_load_variantA(0, out);
        }
    }
}
#else
/* Loads the common demo texture file (data\rom\scene\pit_tex\demo_com.tex) unless it is already loaded. */
void load_demo_common_texture(void) {
    char name[0x100];
    u32 out;
    u32 buf;

    if (rescache_lookup_current(0) == 0) {
        buf = (u32)D_003065DC[0];
        out = buf + 0x100000;
        strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
        if (gfx_decode_image_dispatch(name, D_003065DC[0], 1, 0) != 0) {
            lz_decompress_halfwords((u16 *)buf, (u16 *)out);
            rescache_alloc_load_variantA(0, out + 0x1E2740);
        }
    }
}
#endif

/* System start after the save check. */
void start_system_after_save_check(void) {
    func_001B1360();
    func_001B13D0();
    set_palette_entry_opaque(0);
    init_cached_render_mode(0);
    Tsk_Execute(update_letterbox_bar_alpha, 0xA);
    Tsk_Execute(update_fullscreen_overlay_level, 0xB);
    D_00306590.unk0 = 0;
    load_common_sound_bank();
    load_demo_common_texture();
    select_font6_reset_text_workspace();
}

/* The demo screens' shared textures: three pictures in demo_com.tex. */
void load_demo_shared_textures(void) {
    char name[0x100];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)D_003065DC[0];
    out = buf + 0x100000;
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
    if (gfx_decode_image_dispatch(name, D_003065DC[0], 1, 0) != 0) {
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < 3; i++) {
            rescache_alloc_load_variantA(D_00218E70[i], out + D_00218E60[i]);
        }
    }
}

/* Resets the step counters of the DNAS data loading. */
// src: MH1 0x0028CAC0
void PatchLoadinDNAS_Init(void) {
    DR_NO_0 = 0;
    DP_r_no = 0;
    DP_cnt = 0;
    DP_end = 0;
}

/* Runs one step of loading the DNAS data block and returns the status once it has finished. */
s32 func_001D99C0(void) {
    s32 r;
    DnasData *f = &gUpdatePatchInfo;

    if (DP_end != 0) {
        return (s8)(s32)DP_end;
    }
    switch (DR_NO_0) {
    case 0:
        if (f->size == 0) {
            DP_end = 1;
            break;
        }
        DR_NO_0++;
        DP_r_no = 0;
        DP_cnt = 0;
        memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
    case 1:
        DR_NO_0++;
        break;
    case 2:
        DR_NO_0++;
    case 3:
        r = func_743F50(&DP_r_no, &DP_cnt, gUpdatePatchWork, f->size, 0x8000);
        if (r > 0) {
            apply_overlay_patch(0);
            DR_NO_0 = 0;
            DP_end = 2;
            DP_r_no = 0;
            DP_cnt = 0;
        } else if (r < 0) {
            func_001D9790();
            DR_NO_0 = 0;
            DP_end = -1;
            DP_r_no = 0;
            DP_cnt = 0;
        }
        break;
    }
    return DP_end;
}

/* Releases textures first..first+n-1. */
void release_assets_by_key_range(s32 first, s32 n) {
    TexSlot *t;
    s32 i, j;
    s32 id;

    for (i = 0; i < n; i++) {
        id = first + i;
        for (j = 0, t = D_00321590; j < 256; j++, t++) {
            if (t->tex != 0 && t->id == id) {
                rescache_decref_and_free(t);
                break;
            }
        }
    }
}

/* Releases the cached texture slot (1..255) holding handle. */
void rescache2_release_by_handle(s32 handle) {
    TexSlot *t = D_00321590;
    s32 i;

    for (i = 1, t++; i < 256; i++, t++) {
        if (t->tex == handle) {
            resource_release_low_high_handles(t->tex);
            memset(t, 0, 0x10);
            break;
        }
    }
}

/* Releases the textures of entry n of the table at D_00218DA0. */
void release_asset_key_range_from_pair_table(s32 n) {
    release_assets_by_key_range(D_00218DA0[n].v, D_00218DA4[n].v);
}

/* The logos' textures. */
void release_common_ui_keys(void) {
    release_assets_by_key_range(1, 3);
    flCompact();
}

/* Boot task end. */
void func_001BB200(void) {
    release_common_ui_keys();
}

/* The title's textures (six pictures in demo_com.tex), their handles to tex[]. */
void load_demo_common_textures(s32 *tex) {
    char name[0x100];
    u32 out;
    u32 buf;
    s32 i;

    buf = (u32)D_003065DC[0];
    out = buf + 0x100000;
    strcpy(name, "data\\rom\\scene\\pit_tex\\demo_com.tex");
    if (gfx_decode_image_dispatch(name, (void *)buf, 1, 0) != 0) {
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < 6; i++) {
            rescache_alloc_load_variantA(D_00218EA0[i], out + D_00218E80[i]);
            *tex++ = rescache_lookup_current(D_00218EA0[i]);
        }
    }
}

/* Releases the common interface assets registered under keys 1 to 6 (1 to 15 in File 2) and compacts memory. */
void release_common_ui_keys_1_to_6(void) {
#ifdef VERSION_F2
    release_assets_by_key_range(1, 0xF);
#else
    release_assets_by_key_range(1, 6);
#endif
    flCompact();
}

/* Frees the n textures loaded from select.tex. */
// src: PAL-SERVER 0x001D1610 GUESS (confidence: medium)
void free_channel_slots_4200_and_flush(s32 n) {
    release_assets_by_key_range(0x4200, n);
    flCompact();
}

/* Sets the base key that new assets are registered under. */
void set_current_asset_registry_key(s32 base) {
    D_0023A0C4 = base;
}

/* Loads select.tex (LZ packed) and registers n of its pictures, at the given offsets, as
   textures 0x4200 + i; their handles go to tex. */
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n) {
    u32 out;
    u32 buf;
    s32 i;

    set_current_asset_registry_key(0x4200);
    buf = (u32)D_003065DC[0];
    out = buf + 0x100000;
    if (gfx_decode_image_dispatch(D_00238560, (void *)buf, 1, 0) != 0) {
        lz_decompress_halfwords((u16 *)buf, (u16 *)out);
        for (i = 0; i < n; i++) {
            rescache_alloc_load_variantA(i + 0x4200, out + *offsets);
            *tex = rescache_lookup_current(i + 0x4200);
            offsets++;
            tex++;
        }
    }
}

/* Loads the event list to addr. */
s32 load_item_message_event_list(u32 addr) {
    D_00306650[0] = addr;
    return gfx_decode_image_dispatch(D_00238190, (void *)addr, 1, 0);
}

/* Loads the two boot files into buf and keeps the address. */
void load_special_item_message_table(void *buf) {
    D_00306654[0] = buf;
    gfx_decode_image_dispatch(D_002381C0, buf, 1, 0);
}

/* Loads the item message text file into buf and remembers where it is. */
void load_item_message_text_table(void *buf) {
    gLabelFile[0] = buf;
    gfx_decode_image_dispatch(D_002381F0, buf, 1, 0);
}

/* A movie texture (w x h, from SUBMAIN's func_0034A380) as texture id. */
// src: PAL-SERVER 0x001CB750 GUESS (confidence: high)
TexSlot *rescache_alloc_load_type4(s32 id, s32 w, s32 h) {
    TexSlot *t = rescache_find_free_slot();

    if (t == NULL) {
        return NULL;
    }
    t->tex = func_0034A380(0);
    if (t->tex != 0) {
        t->id = id;
        t->w = w;
        t->h = h;
        t->bpp = 4;
        t->refs = 1;
        return t;
    }
    rescache_decref_and_free(t);
    return NULL;
}

/* Loads a texture file as texture id (-1: the current base id) and returns its handle; when
   it's loaded already it only gets another reference. mode (low 16 bits): 0 a TIM2 file, 1 the
   same LZ packed (with 0x10000 in mode), 2 a TIM2 already in memory (name is its address), 3
   and 4 a file whose id is its word 2 (these return the id). */
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode) {
    TexSlot *t;
    s32 *hdr;

    if (mode < 3) {
        if (id == -1) {
            id = D_0023A0C4;
            if (id == -1) {
                return 0;
            }
        }
        if ((t = rescache_find_by_id_incref(id)) != NULL) {
            return t->tex;
        }
    }
    switch (mode & 0xFFFF) {
    case 0:
        if (gfx_decode_image_dispatch(name, D_0023BC7C, mode, 0) > 0) {
            t = rescache_alloc_load_variantA(id, (u32)D_0023BC7C);
        }
        break;
    case 1:
        if (mode & 0x10000) {
            if (gfx_decode_image_dispatch(name, D_0023BC7C + 0x100000, mode, 0) <= 0) {
                break;
            }
            lz_decompress_halfwords((u16 *)(D_0023BC7C + 0x100000), (u16 *)D_0023BC7C);
        } else if (gfx_decode_image_dispatch(name, D_0023BC7C, mode, 0) <= 0) {
            break;
        }
        t = rescache_alloc_load_variantA(id, (u32)D_0023BC7C);
        break;
    case 2:
        t = rescache_alloc_load_variantA(id, (u32)name);
        break;
    case 3:
        t = NULL;
        if (gfx_decode_image_dispatch(name, D_0023BC7C, mode, 0) > 0) {
            hdr = (s32 *)D_0023BC7C + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)D_0023BC7C);
            }
        }
        break;
    case 4:
        if (gfx_decode_image_dispatch(name, D_0023BC7C, mode, 0) > 0) {
            hdr = (s32 *)D_0023BC7C + 2;
            if ((t = rescache_find_by_id_incref(*hdr)) == NULL) {
                t = rescache_alloc_load_variantA(*hdr, (u32)D_0023BC7C);
            }
        }
        break;
    }
    if (t == NULL) {
        return 0;
    }
    if (mode > 2) {
        return t->id;
    }
    return t->tex;
}

/* Builds the file name of a numbered asset (kind and prefix given) in a shared text buffer and returns it. */
char *build_numbered_asset_name(s32 kind, s32 n, const char *prefix) {
    if (n < 100) {
        sprintf(D_00320A50, D_00237F50, D_0023A0C8[kind], prefix, n);
    } else {
        sprintf(D_00320A50, D_00237F60, D_0023A0C8[kind], prefix, n);
    }
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* Builds the file name of a numbered asset with a sub-index; bit 15 of the number selects a variant. */
char *build_numbered_asset_name_sub(s32 kind, s32 n, s32 sub, const char *prefix) {
    if (n & 0x8000) {
        if ((n & ~0x8000) < 100) {
            sprintf(D_00320A50, D_00237F50, D_0023A0C8[kind], prefix, n & 0x7FFF);
        } else {
            sprintf(D_00320A50, D_00237F60, D_0023A0C8[kind], prefix, n & 0x7FFF);
        }
    } else if (n < 100) {
        sprintf(D_00320A50, D_00237F78, D_0023A0C8[kind], prefix, n, sub);
    } else {
        sprintf(D_00320A50, D_00237F88, D_0023A0C8[kind], prefix, n, sub);
    }
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* The room's own textures. */
char *load_room_textures(s32 kind) {
    sprintf(D_00320A50, D_00237FA0, D_0023A0C8[kind], D_00306590.scenario, D_00306590.scenario, D_00306590.unk1C,
            D_00306590.unk1E);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* Builds the file name for a room and a 16-bit number split into its two bytes. */
char *build_room_asset_name(s32 room, u32 n, s32 kind) {
    sprintf(D_00320A50, D_00237FC0, D_0023A0C8[kind], room, room, (n >> 8) & 0xFF, n & 0xFF);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* Builds the file name of asset n of the given kind in a shared text buffer and returns it. */
char *func_001D0880(s32 n, s32 kind) {
    sprintf(D_00320A50, D_00237FE0, D_0023A0C8[kind], n);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* Builds the file name of asset n of the given kind, with another format, in a shared text buffer and returns it. */
char *func_001D08F0(s32 n, s32 kind) {
    sprintf(D_00320A50, D_00237FF0, D_0023A0C8[kind], n);
    if (kind == 0) {
        strcat(D_00320A50, D_00237F70);
    }
    return D_00320A50;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The file name for texture id (kind 0) or model (kind 1); arg is the id's argument (low 16
   bits a number, high 16 bits a sub-number). */
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt) {
    u32 sub = (arg & 0xFFFF0000) >> 16;

    if (id >= 0x100 && id < 0xFF0) {
        if (kind == 0) {
            return D_0023A09C[arg & 0xFFFF];
        }
        return D_0023A0C0[arg & 0xFFFF];
    }
    if (id >= 0x1000 && id < 0x1100) {
        if (arg & 0x8000) {
            if (kind == 0) {
                return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238008);
            }
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238018);
        }
        if (kind == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238020);
        }
        if (alt == 0) {
            return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238030);
        }
        return build_numbered_asset_name_sub(kind, arg & 0xFFFF, sub, D_00238038);
    }
    if (id >= 0x1100 && id < 0x1200) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238040);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238050);
    }
    if (id >= 0x1200 && id < 0x1300) {
        if (kind == 0) {
            return D_002187F0[arg & 0xFFFF];
        }
        return D_00218AB0[arg & 0xFFFF];
    }
    if (id >= 0x1300 && id < 0x1400) {
        if (kind == 0) {
            return D_00218A30[arg & 0xFFFF];
        }
        return D_00218D20[arg & 0xFFFF];
    }
    if (id >= 0x1400 && id < 0x1600) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238008);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238018);
    }
    if (id >= 0x1600 && id < 0x1800) {
        if (kind == 0) {
            return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238058);
        }
        return build_numbered_asset_name(kind, arg & 0xFFFF, D_00238068);
    }
    if (id >= 0x1800 && id < 0x2000) {
        return load_room_textures(kind);
    }
    if (id >= 0x2100 && id < 0x2400) {
        return build_room_asset_name(sub, arg & 0xFFFF, kind);
    }
    if (id >= 0x2000 && id < 0x2100) {
        return func_001D0880(arg & 0xFFFF, kind);
    }
    if (id >= 0x2400 && id < 0x2500) {
        return func_001D08F0(arg & 0xFFFF, kind);
    }
    if (id >= 0x2A00 && id < 0x3000) {
        if (kind == 0) {
            switch (sub) {
            case 0:
                return D_0023A080[arg & 0xFFFF];
            case 1:
                return D_0023A080[arg & 0xFFFF];
            case 2:
                return D_0023A084[arg & 0xFFFF];
            case 24:
                return D_0023A088[arg & 0xFFFF];
            case 26:
                return D_0023A08C[arg & 0xFFFF];
            case 28:
                return D_0023A090[arg & 0xFFFF];
            case 35:
                return D_0023A094[arg & 0xFFFF];
            case 41:
                return D_0023A098[arg & 0xFFFF];
            default:
                return D_0023A088[arg & 0xFFFF];
            }
        }
        switch (sub) {
        case 0:
            return D_0023A0A4[arg & 0xFFFF];
        case 1:
            return D_0023A0A4[arg & 0xFFFF];
        case 2:
            return D_0023A0A8[arg & 0xFFFF];
        case 24:
            return D_0023A0AC[arg & 0xFFFF];
        case 26:
            return D_0023A0B0[arg & 0xFFFF];
        case 28:
            return D_0023A0B4[arg & 0xFFFF];
        case 35:
            return D_0023A0B8[arg & 0xFFFF];
        case 41:
            return D_0023A0BC[arg & 0xFFFF];
        default:
            return D_0023A0AC[arg & 0xFFFF];
        }
    }
    if (id >= 0x3000 && id < 0x3100) {
        if (kind == 0) {
            return D_00320F50[arg & 0xFFFF];
        }
        return D_00320B50[arg & 0xFFFF];
    }
    if (id >= 0x2500 && id < 0x2510) {
        return D_0023A0A0[arg & 0xFFFF];
    }
    return NULL;
}

/* Movie textures: 0x40 for MOVIE64.TM2, 0x80 for MOVIE128.TM2, else -1. */
// src: PAL-SERVER 0x001CCB10 GUESS (confidence: high)
s32 classify_asset_extension(const char *path) {
    char name[0x100];

    strcpy(name, strrchr(path, '\\') + 1);
    strupr(name);
    if (strcmp(name, D_00238070) == 0) {
        return 0x40;
    }
    if (strcmp(name, D_00238080) == 0) {
        return 0x80;
    }
    return -1;
}

/* Loads the textures a list file names (one per line, from build_texture_file_name(id, arg)) as ids
   id, id + 1, ...; movie textures become placeholders. */
void load_texture_list_file(u32 arg, s32 id) {
    char dir[0x100];
    char path[0x100];
    char line[0x100];
    s32 size;
    s32 pos;
    char *s;
    char *list;
    char *q;
    s32 c;
    char *p;
    s32 movie;

    if (id == -1) {
        id = D_0023A0C4;
        if (id == -1) {
            return;
        }
    }
    list = build_texture_file_name(id, arg, 0, 0);
    if (list != NULL && strlen(list) != 0) {
        strcpy(dir, list);
        strrchr(dir, '\\')[1] = 0;
        s = (char *)D_0023BC80;
        size = gfx_decode_image_dispatch(list, s, 1, 0);
        pos = 0;
        if (size != 0) {
            for (;;) {
                strcpy(path, dir);
                p = line;
                while ((c = *s) != '\n' && c != 0) {
                    pos++;
                    *p = c;
                    s++;
                    p++;
                    if (pos >= size) {
                        return;
                    }
                }
                *p = 0;
                s++;
                pos++;
                q = strrchr(line, '.');
                if (q == NULL) {
                    q = strrchr(line, ',');
                    if (q != NULL) {
                        *q = 0;
                    }
                } else {
                    *q = 0;
                }
                if (strlen(line) == 0) {
                    return;
                }
                q = strrchr(line, '/');
                if (q != NULL) {
                    strcat(path, q + 1);
                } else {
                    strcat(path, line);
                }
                strcat(path, D_00238090);
                movie = classify_asset_extension(path);
                if (movie < 0) {
                    load_texture_file_by_id(path, id, 1);
                } else {
                    rescache_alloc_load_type4(0xFF0, movie, movie);
                }
                id++;
            }
        }
    }
}

/* The room's textures (only with loose files; the release has them in its models). */
void load_selection_texture_list_key_2000(void) {
    if (D_00306590.unk17 == 0) {
        load_texture_list_file(D_00306590.scenario, 0x2000);
    }
}

/* Loads the current scenario's texture list under key 0x2400 when no skip flag is set. */
void load_selection_texture_list_key_2400(void) {
    if (D_003065A7[0] == 0) {
        load_texture_list_file(D_003065AA[0], 0x2400);
    }
}

/* Loads texture list 0 under key 0x2500. */
void load_default_texture_list_at_key_2500(void) {
    load_texture_list_file(0, 0x2500);
}

/* Loads texture list n under key 0x3000 plus n times 8 when no skip flag is set. */
void load_cutscene_texture_list_key_3000(u8 n) {
    if (D_003065A7[0] == 0) {
        load_texture_list_file(n, n * 8 + 0x3000);
    }
}

/* Registers the TIM2 picture at tim as texture id (-1: the current base), or adds a reference
   when it is loaded. */
s32 register_texture_bytes(u32 tim, s32 id) {
    TexSlot *t;

    if (id == -1) {
        id = D_0023A0C4;
        if (id == -1) {
            return 0;
        }
    }
    if ((t = rescache_find_by_id_incref(id)) != NULL) {
        return t->tex;
    }
    t = rescache_alloc_load_variantA(id, tim);
    return t->tex;
}

/* Returns the base key that new assets are registered under. */
s32 get_current_asset_registry_key(void) {
    return D_0023A0C4;
}
