/* BOTH GAMES | engine > models and animation > enemyload.c */
/* The enemy (and NPC) models, textures and motions: slots shared by every object of a kind and
   counted, loaded by the type's needs (reconcile_mode1_asset_caches) and released when nothing holds them. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"

extern s32 D_0023A0C4;      /* texture id base for the next loads */
extern u8 *D_0023BC7C;      /* the load buffer */
extern u8 *D_0023BC80;
extern Slot1468 *D_0023BC84;

void init_model_texture_cache(GameWork *w);

void texset_free_contained_handles(s16 *tex);
void load_model_textures(u8 group, u16 id, s16 *tex);
void release_assets_by_key_range(s32 first, s32 n);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);
void load_nbd_texture_bundle(const char *name, s16 *tex, s32 base, s32 a);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode);
extern char D_00238090[];   /* ".tm2" */
extern char D_00238138[];   /* "EM\\%s" */
extern char D_00238140[];   /* "NPC\\%s" */
static EnemyModel *modelcache_find_by_key(u8 group, u16 id);
void modelcache_decref_and_free(EnemyModel *m);
void release_model_parts_and_motion(Slot1468 *m);
void fill_cached_model_geometry(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group, Slot1468 *owner);
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 base, u32 flags, s32 load, Slot1468 *owner);
void load_character_stat_table(Slot1468 *m, void *model, s16 *tex);
void func_001B1D30(Slot1468 *m);
void load_room_object_table(Slot1468 *m, void *model, u8 mode);
void model_load_dispatch_by_id(s32 id, Slot1468 *m, void *motion);
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */
extern char D_00238148[];   /* "_N.AMO" */
void zero_init_block_0x640(u16 *anims);
void decode_roster_into_grid8(u16 *file, EnemyMotions *out, u32 size, s32 per, s32 base);
extern char D_00238150[];   /* "%se%02d_%03d.bin" */
extern char D_00238170[];   /* "..\\data\\rom\\motion\\enemy\\" */
void flCompact(void);
void set_current_asset_registry_key(s32 base);
void set_default_msg_attributes(void);
extern u8 D_0048C030[];
void reconcile_mode1_asset_caches(void);
extern ThingKind D_00357E60[];
extern s16 D_0023BB98;
extern Slot1468 D_0042A2C0[];
u8 *record_pool_reserve(s32 count, s32 owner);
void clear_model_part_span(u8 *buf);
void construct_room_descriptor_model(u8 kind, u8 slot, u8 n, u8 sub, s32 shared);

/* A 500-anim motion bank (an enemy type's extra motions). */
typedef struct {
    u8 count;
    u8 per;
    u8 unk2; /* 0x2: 2 once loaded */
    u8 unk3;
    u16 anims[500];
} EnemyMotions500; /* 0x3EC */

extern EnemyMotions D_0048FDB0[6];
extern EnemyMotions500 D_0048E620[6];
extern char *D_00358050[]; /* motion files by def unk2 */
extern char *D_00358110[]; /* extra motion files (< 50) */
void assign_enemy_motion_banks(s32 unused, u8 type, u8 variant);
extern Slot1468 D_003F3090[]; /* the NPCs' models */
void send_member_op3_aux(u8 held, u8 model);
void send_room_member_op(u8 slot, u8 model, u8 kind, u8 held);

/* Clears the texture, model and motion slots and gives each model slot its buffers in the work memory. */
/* match: the motion buffers are walked by a second pointer, set before the count: the original's registers. */
void init_model_texture_cache(GameWork *w) {
    s32 i;
    EnemyModel *ref;
    EnemyTex *info;
    Slot1468 *slot;
    u8 *buf;
    s32 j;
    u8 *mot;
    EnemyMotionSlot *b;

    memset(D_00321450, 0, sizeof(D_00321450));
    memset(D_00321390, 0, sizeof(D_00321390));
    ref = D_00321390;
    info = D_00321450;
    i = 0;
    D_0023BC84 = (Slot1468 *)w->unk14;
    slot = D_0023BC84;
    buf = (u8 *)(w->unk14 + 0x14680);
    do {
        memset(ref, 0, sizeof(EnemyModel));
        memset(slot, 0, sizeof(Slot1468));
        slot->unk0 = (u32 *)slot->unk820;
        slot->unk4 = (u32 *)slot->unkA20;
        slot->unk818 = slot->unkC20;
        slot->buf = buf;
        ref->index = i;
        buf += 0x1300;
        ref->model = slot;
        info->index = i;
        for (j = 0; j < 6; j++) {
            info->tex[j] = -1;
        }
        i++;
        ref++;
        slot++;
        info++;
    } while (i < 0x10);
    memset(D_00321350, 0, sizeof(D_00321350));
    mot = (u8 *)(w->unk14 + 0x27680);
    b = D_00321350;
    i = 0;
    do {
        b->buf = (EnemyMotions *)mot;
        memset(b->buf, 0, 0x1000);
        b->index = i;
        mot += 0x1000;
        i++;
        b++;
    } while (i < 4);
}

/* Texture slots. */

/* Returns the first unused slot of the 16 enemy texture sets, or NULL when all are in use. */
// src: PAL-SERVER 0x001CD470 GUESS (confidence: high)
static EnemyTex *texset_find_free_slot(s32 mode) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 16; i++, t++) {
        if (t->refs == 0) {
            return t;
        }
    }
    return NULL;
}

/* Drops one reference to an enemy texture set and frees its textures when none are left. */
// src: PAL-SERVER 0x001CD4C0 GUESS (confidence: high)
void texset_decref_and_free(EnemyTex *t) {
    if (--t->refs == 0) {
        t->group = 0;
        t->flags = 0;
        texset_free_contained_handles(t->tex);
    }
}

/* Finds the loaded enemy texture set with the given group and id. */
// src: PAL-SERVER 0x001CD500 GUESS (confidence: high)
static EnemyTex *texset_find_by_key(u8 group, u16 id) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 16; i++, t++) {
        if (t->group == group && t->refs != 0 && t->id == id) {
            return t;
        }
    }
    return NULL;
}

/* The texture slot of id (loaded when new): its index, -1 when all are taken. */
// src: PAL-SERVER 0x001CD570 GUESS (confidence: high)
s32 texset_alloc_or_incref(u8 group, u16 id, s32 mode) {
    EnemyTex *t;

    if ((t = texset_find_by_key(group, id)) != NULL) {
        t->flags = mode | (t->flags & ~mode);
        t->refs++;
        return t->index;
    }
    t = texset_find_free_slot(mode);
    if (t == NULL) {
        return -1;
    }
    t->id = id;
    t->refs = 1;
    t->flags = mode;
    t->group = group;
    load_model_textures(group, id & 0x7FFF, t->tex);
    return t->index;
}

/* Lets go of a texture slot for mode. */
// src: PAL-SERVER 0x001CD620 GUESS (confidence: high)
void texset_deref_with_flags(s32 mode, u8 group, u16 id) {
    EnemyTex *t = texset_find_by_key(group, id);

    if (t == NULL) {
        return;
    }
    if (mode == 1 && ((t->flags & 2) || (t->flags & 4))) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (mode == 4 && (t->flags & 2)) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (t->flags & 4) {
        t->refs = 1;
    }
    texset_decref_and_free(t);
}

/* Lets go of every texture slot of group (-1: all) for mode. */
// src: PAL-SERVER 0x001CD6F0 GUESS (confidence: high)
void texset_bulk_clear_by_flags(s32 mode, s32 group) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 16; i++, t++) {
        if (t->refs != 0 && (group == -1 || t->group == group)) {
            t->flags &= ~mode;
            if (t->flags == 0) {
                t->refs = 1;
                texset_decref_and_free(t);
            } else {
                t->refs--;
                if (t->refs == 0) {
                    t->refs = 1;
                }
            }
        }
    }
}

/* Releases the asset handles held by a texture set (up to six, ended by -1). */
// src: PAL-SERVER 0x001CD7C0 GUESS (confidence: high)
void texset_free_contained_handles(s16 *tex) {
    s32 i;

    for (i = 0; i < 6; tex++, i++) {
        if (*tex == -1) {
            return;
        }
        release_assets_by_key_range(*tex, 1);
    }
}

/* Loads a model's textures (up to 7 from its list file; from the archive in the release). */
void load_model_textures(u8 group, u16 id, s16 *tex) {
    char dir[0x100];
    char path[0x100];
    char line[0x100];
    s32 size;
    s32 pos;
    s32 n;
    s32 base;
    char *s;
    char *list;
    char *p;
    char *q;

    *tex = -1;
    base = D_0023A0C4;
    list = build_texture_file_name(base, id, 0, 0);
    if (list == NULL) {
        return;
    }
    if (D_00306590.unk17 != 0) {
        p = strrchr(list, '\\');
        if (p != NULL) {
            p++;
        }
        if (*p == 'H') {
            q = p + 1;
        } else {
            q = p;
        }
        if (*q == 'E') {
            sprintf(path, D_00238138, p);
        } else {
            sprintf(path, D_00238140, p);
        }
        q = strrchr(path, '.');
        if (q != NULL) {
            *q = 0;
        }
        load_nbd_texture_bundle(path, tex, base, 0);
        return;
    }
    strcpy(dir, list);
    strrchr(dir, '\\')[1] = 0;
    s = (char *)D_0023BC80;
    size = gfx_decode_image_dispatch(list, s, 1, 0);
    if (size <= 0) {
        return;
    }
    pos = 0;
    n = 0;
    do {
        strcpy(path, dir);
        p = line;
        while (*s != '\n' && *s != 0) {
            pos++;
            *p = *s;
            s++;
            p++;
            if (pos >= size) {
                goto end;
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
            break;
        }
        q = strrchr(line, '/');
        if (q != NULL) {
            strcat(path, q + 1);
        } else {
            strcat(path, line);
        }
        strcat(path, D_00238090);
        *tex = load_texture_file_by_id(path, base, 4);
        n++;
        tex++;
    } while (n <= 6);
end:
    if (n < 7) {
        *tex = -1;
    }
}

/* Model slots. */

/* Lets go of a model slot for mode. */
// src: PAL-SERVER 0x001CDA90 GUESS (confidence: high)
void modelcache_deref_with_flags(s32 mode, s32 group, s32 id) {
    EnemyModel *m = modelcache_find_by_key(group, id);

    if (m == NULL) {
        return;
    }
    if (mode == 1 && ((m->flags & 2) || (m->flags & 4))) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    if (mode == 4 && (m->flags & 2)) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    m->refs = 1;
    modelcache_decref_and_free(m);
}

/* Returns the first unused slot of the 16 cached enemy models, or NULL when all are in use. */
// src: PAL-SERVER 0x001CDB60 GUESS (confidence: high)
static EnemyModel *modelcache_find_free_slot(s32 mode) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 16; i++, m++) {
        if (m->refs == 0) {
            return m;
        }
    }
    return NULL;
}

/* Drops one reference to a cached enemy model and releases its parts and motions when none are left. */
// src: PAL-SERVER 0x001CDBB0 GUESS (confidence: high)
void modelcache_decref_and_free(EnemyModel *m) {
    if (--m->refs == 0) {
        release_model_parts_and_motion(m->model);
        m->flags = 0;
        m->group = 0;
    }
}

/* Finds the cached enemy model with the given group and id. */
// src: PAL-SERVER 0x001CDC00 GUESS (confidence: high)
static EnemyModel *modelcache_find_by_key(u8 group, u16 id) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 16; i++, m++) {
        if (m->refs != 0 && m->group == group && m->id == id) {
            return m;
        }
    }
    return NULL;
}

/* Gives an object's model a copy of a slot's (only the parts with shared). */
// src: PAL-SERVER 0x001CDC70 GUESS (confidence: high)
void copy_model_state_buffer(Slot1468 *src, Slot1468 *dst, s32 shared) {
    if (shared == 0) {
        memcpy(dst->unk0, src->unk0, 0x200);
        if (src->unk81C == 0) {
            memcpy(dst->unk4, src->unk4, 0x200);
        }
        memcpy(dst->ids, src->ids, 0x800);
        memcpy(dst->unk818, src->unk818, 0x840);
    }
    memcpy(dst->buf, src->buf, 0x1300);
    dst->unk80C = src->unk80C;
    dst->unk810 = src->unk810;
    dst->nparts = src->nparts;
    dst->nids = src->nids;
    dst->nblocks = src->nblocks;
    dst->unk81C = src->unk81C;
    src->unk80C = 0;
}

/* Lets go of every model slot of group (-1: all) for mode. */
// src: PAL-SERVER 0x001CDD30 GUESS (confidence: high)
void modelcache_bulk_clear_by_flags(s32 mode, s32 group) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 16; i++, m++) {
        if (m->refs != 0 && (group == -1 || m->group == group)) {
            m->flags &= ~mode;
            if (m->flags == 0) {
                m->refs = 1;
                modelcache_decref_and_free(m);
            } else {
                m->refs--;
                if (m->refs == 0) {
                    m->refs = 1;
                }
            }
        }
    }
}

/* Loads model id with textures tex (or takes the slots that have them) for owner (NULL: just
   keep them loaded); flags 0x80000000 the scenario holds them, 0x40000000 (2), else the room;
   0x20000000 the _N variant. */
s32 load_enemy_model_and_textures(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared) {
    EnemyModel *m;
    EnemyTex *t;
    s16 *tex;
    s32 group = 0;
    s32 mode;
    s32 key;
    s32 load;
    s32 alt;
    u16 n;
    s32 i;

    if (D_0023A0C4 >= 0x1200 && D_0023A0C4 < 0x1400) {
        group = 1;
    }
    if (D_0023A0C4 >= 0x1400 && D_0023A0C4 < 0x1800) {
        group = 2;
    }
    if (group == 0) {
        return 0;
    }
    if (flags & 0x80000000) {
        mode = 4;
    } else if (flags & 0x40000000) {
        mode = 2;
    } else {
        mode = 1;
    }
    alt = (flags & 0x20000000) != 0;
    load = 0;
    n = alt << 15;
    key = id | n;
    m = modelcache_find_by_key(group, key);
    if (m != NULL) {
        m->flags = mode | (m->flags & ~mode);
        if (owner != NULL) {
            m->refs++;
        }
    } else {
        load = 2;
        if (mode == 4 && owner != NULL) {
            return 0;
        }
        m = modelcache_find_free_slot(mode);
        if (m == NULL) {
            return 0;
        }
        m->flags = mode;
        m->id = key;
        m->refs = 1;
        m->group = group;
    }
    if ((t = texset_find_by_key(group, texId | n)) == NULL) {
        load++;
        i = texset_alloc_or_incref(group, texId | n, mode);
        if (i == -1) {
            return 0;
        }
        tex = D_00321450[i].tex;
    } else {
        t->flags = mode | (t->flags & ~mode);
        if (owner != NULL) {
            t->refs++;
        }
        tex = t->tex;
    }
    if (group == 1) {
        alt = 0;
    }
    fill_cached_model_geometry(id, m->model, tex, flags & 0x1FFFFFFF, load | (alt << 7), shared, group, owner);
    if (owner != NULL) {
        copy_model_state_buffer(m->model, owner, alt);
    }
    return 1;
}

/* The same, held by the scenario when it is for no object. */
void mark_null_model_acquisition(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared, s32 unused) {
    if (owner == NULL) {
        flags |= 0x80000000;
    }
    load_enemy_model_and_textures(owner, id, texId, flags, shared);
}

/* Loads a model (load & 0x7F >= 2: its mesh, then its skeleton when for an object; 0x80: the _N
   variant, without one). */
/* match: opt_propagation off for this function (it keeps the path and the model name in the original's registers); `alt` is
   declared before `base`, and q is set in an if/else. */
#pragma push
#pragma opt_propagation off
void fill_cached_model_geometry(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group, Slot1468 *owner) {
    char name[0x100];
    char *path;
    char *p;
    char *q;
    u8 *buf;
    s32 alt = (load & 0x80) != 0;
    s32 base = D_0023A0C4;

    path = build_texture_file_name(base, id, 1, 0);
    if (path == NULL) {
        return;
    }
    if (D_00306590.unk17 != 0) {
        p = strrchr(path, '\\');
        if (p != NULL) {
            p++;
        }
        if (*p == 'H') {
            q = p + 1;
        } else {
            q = p;
        }
        if (*q == 'E') {
            sprintf(name, D_00238138, p);
        } else {
            sprintf(name, D_00238140, p);
        }
        if (alt != 1) {
            m->unk81C = shared;
        }
        load_nbd_model_sections(name, m, tex, base, flags, load, owner);
        return;
    }
    if ((load & 0x7F) < 2) {
        if (owner == NULL) {
            return;
        }
    } else {
        strcpy(name, path);
        if (alt == 0) {
            strcat(name, D_00238098);
        } else {
            strcat(name, D_00238148);
        }
        buf = D_0023BC7C;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            load_character_stat_table(m, buf, tex);
            func_001B1D30(m);
            load_room_object_table(m, buf, flags);
        }
    }
    if (owner != NULL && alt != 1) {
        strcpy(name, path);
        strcat(name, D_002380A0);
        buf = D_0023BC7C;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            m->unk81C = shared;
            model_load_dispatch_by_id(base, m, buf);
        }
    }
}
#pragma pop

/* Whether two models share a part group. */
// src: PAL-SERVER 0x001CE360 GUESS (confidence: high)
static s32 actors_share_common_element(Slot1468 *a, Slot1468 *b) {
    u32 *p;
    u32 *q;
    s32 na;
    s32 nb;
    s32 i;
    s32 j;
    u32 *qs;

    p = (u32 *)a->buf;
    if (p == NULL) {
        return 0;
    }
    na = a->nparts;
    if (na <= 0) {
        return 0;
    }
    qs = (u32 *)b->buf;
    if (qs == NULL) {
        return 0;
    }
    nb = b->nparts;
    if (nb <= 0) {
        return 0;
    }
    for (i = 0; i < na; i++, p += 0x98 / 4) {
        if (*p != 0) {
            for (q = qs, j = 0; j < nb; j++, q += 0x98 / 4) {
                if (*q != 0 && *p == *q) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Whether a scenario model shares part groups with m. */
// src: PAL-SERVER 0x001CE420 GUESS (confidence: high)
s32 roster_id_present_in_any_group(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = D_00321390, i = 0; i < 16; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && actors_share_common_element(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* The same test as roster_id_present_in_any_group, a second copy in the original. */
s32 member_list_intersects_active_group_dup(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = D_00321390, i = 0; i < 16; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && actors_share_common_element(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Motion buffers. */
// src: PAL-SERVER 0x001CE4B0 GUESS (confidence: high)
void group_slot_free_by_ids(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            zero_init_block_0x640(s->buf->anims);
            memset(s->buf->anims, 0, sizeof(s->buf->anims));
            s->used = 0;
            s->unkA = 0;
            return;
        }
    }
}

/* Frees every enemy motion slot in use (there are four). */
// src: PAL-SERVER 0x001CE550 GUESS (confidence: high)
void group_table_free_all(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0) {
            group_slot_free_by_ids(s->type, s->kind);
        }
    }
}

/* Returns the first unused enemy motion slot, or NULL when all four are in use. */
// src: PAL-SERVER 0x001CE5B0 GUESS (confidence: high)
static EnemyMotionSlot *group_slot_find_empty(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used == 0) {
            return s;
        }
    }
    return NULL;
}

/* Finds the loaded enemy motion slot with the given type and kind. */
// src: PAL-SERVER 0x001CE600 GUESS (confidence: high)
static EnemyMotionSlot *group_slot_find_by_id_pair(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            return s;
        }
    }
    return NULL;
}

/* Finds the loaded enemy motion slot with the given type, whatever its kind. */
// src: PAL-SERVER 0x001CE670 GUESS (confidence: high)
static EnemyMotionSlot *group_slot_find_by_id(u16 type, s32 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->type == type) {
            return s;
        }
    }
    return NULL;
}

/* A copy of type's motions. */
// src: PAL-SERVER 0x001CE6D0 GUESS (confidence: medium)
s32 group_roster_update_by_id(EnemyMotions *dst, u16 type, s32 kind, u16 a) {
    EnemyMotionSlot *s = group_slot_find_by_id(type, kind);

    if (s == NULL) {
        return 0;
    }
    memcpy(dst, s->buf, sizeof(EnemyMotions));
    s->unkA = a;
    return 1;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Loads type's motion file kind into a free buffer. */
void load_enemy_motion_variant(u16 type, s16 sub, u8 kind) {
    EnemyMotionSlot *s;
    char name[0x100];
    s32 size;

    s = group_slot_find_by_id_pair(type, kind);
    if (s != NULL) {
        return;
    }
    s = group_slot_find_empty();
    if (s == NULL) {
        return;
    }
    sprintf(name, D_00238150, D_00238170, type, kind);
    size = gfx_decode_image_dispatch(name + 3, D_0023BC80, 1, 0);
    if (size > 0) {
        decode_roster_into_grid8((u16 *)D_0023BC80, s->buf, size, 200, 0);
        s->used = 1;
        s->sub = sub;
        s->type = type;
        s->kind = kind;
    }
}

/* Whether a motion handle is in a buffer. */
// src: PAL-SERVER 0x001CE810 GUESS (confidence: high)
s32 member_id_present_in_any_group_roster(u16 anim) {
    EnemyMotionSlot *s;
    EnemyMotions *b;
    s32 i;
    s32 j;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && (b = s->buf) != NULL) {
            for (j = 0; j < 1600; j++) {
                if (b->anims[j] != 0 && b->anims[j] == anim) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* What the scenario holds now: model kinds, texture kinds and motion buffers {type, kind}. */
// src: PAL-SERVER 0x001CE890 GUESS (confidence: high)
void collect_state1_entity_ids(u16 *models, u16 *texs, u16 *motions) {
    EnemyModel *m = D_00321390;
    EnemyTex *t = D_00321450;
    EnemyMotionSlot *s = D_00321350;
    s32 i;

    for (i = 0; i < 16; i++, m++, t++) {
        if (m->refs != 0 && m->group == 1 && (m->flags & 4)) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 1 && (m->flags & 4)) {
            *texs++ = t->id;
        }
        if (i < 4) {
            if (s->used != 0) {
                motions[0] = s->type;
                motions[1] = s->kind;
                motions += 2;
            }
            s++;
        }
    }
}

/* The model and texture ids of the entries in group 2. */
void collect_state2_entity_ids(u16 *models, u16 *texs) {
    EnemyModel *m = D_00321390;
    EnemyTex *t = D_00321450;
    s32 i;

    for (i = 0; i < 16; i++, m++, t++) {
        if (m->refs != 0 && m->group == 2) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 2) {
            *texs++ = t->id;
        }
    }
}

/* Loads what the room's enemy groups need for the scenario and lets go of what they no longer
   do. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void reconcile_mode1_asset_caches(void) {
    u16 models[0x10];
    u16 texs[0x10];
    u16 motions[4][2];
    ThingDef *defs;
    ThingDef *d;
    s32 g;
    s32 i;
    s32 j;
    s32 k;
    u16 type;
    u16 sub;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    memset(motions, 0xFF, sizeof(motions));
    collect_state1_entity_ids(models, texs, (u16 *)motions);
    if (D_0048BF60.unk28 != 1) {
        for (g = 0; g < 2; g++) {
            if (D_0048AC10.type[g] == 0xFFFF) {
                continue;
            }
            for (i = 0; i < 32; i++) {
                k = D_0048A810.kinds[g][i];
                if (k == -1) {
                    continue;
                }
                d = &D_00357500[D_0048AC10.type[g]].defs[k];
                for (j = 0; j < 16; j++) {
                    if (d->model == models[j]) {
                        models[j] = 0xFFFF;
                        break;
                    }
                }
                for (j = 0; j < 16; j++) {
                    if (d->tex == texs[j]) {
                        texs[j] = 0xFFFF;
                        break;
                    }
                }
            }
        }
        for (g = 0; g < 2; g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            for (i = 0; i < 32; i++) {
                k = D_0048A810.models[g][i];
                if (k == -1) {
                    continue;
                }
                for (j = 0; j < 4; j++) {
                    if (type == motions[j][0] && (u16)k == motions[j][1]) {
                        motions[j][0] = 0xFFFF;
                        motions[j][1] = 0xFFFF;
                        break;
                    }
                }
            }
        }
    }
    for (j = 0; j < 16; j++) {
        if (models[j] != 0xFFFF) {
            modelcache_deref_with_flags(4, 1, models[j]);
        }
        if (texs[j] != 0xFFFF) {
            texset_deref_with_flags(4, 1, texs[j]);
        }
    }
    for (j = 0; j < 4; j++) {
        if (motions[j][0] != 0xFFFF) {
            group_slot_free_by_ids(motions[j][0], motions[j][1]);
            D_0048C030[motions[j][0]] = 0xFF;
        }
    }
    flCompact();
    if (D_0048BF60.unk28 != 1) {
        set_current_asset_registry_key(0x1200);
        set_default_msg_attributes();
        for (g = 0; g < 2; g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            defs = D_00357500[type].defs;
            for (i = 0; i < 32; i++) {
                k = D_0048A810.kinds[g][i];
                if (k != -1) {
                    d = &defs[k];
                    load_enemy_model_and_textures(NULL, d->model, d->tex, 0x80000002, d->shared);
                }
            }
        }
        for (g = 0; g < 2; g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            sub = D_0048AC10.sub[g];
            for (i = 0; i < 32; i++) {
                k = D_0048A810.models[g][i];
                if (k != -1) {
                    load_enemy_motion_variant(type, sub, k);
                }
            }
        }
        flCompact();
    }
}
#endif

/* Releases the models and texture sets that neither the area's characters nor the room itself
   need. */
void reconcile_state2_roster(void) {
    u16 models[0x10];
    u16 texs[0x10];
    u16 *tex;
    u8 *texEntry;
    s32 i;
    s32 j;
    s32 model;
    s32 key;
    NpcModel *m;
    u16 keep;
    u16 more;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    collect_state2_entity_ids(models, texs);
    for (i = 0, m = D_0048A010[D_00306590.unk22]; i < 4; i++) {
        keep = m->model;
        more = m->unk2;
        m++;
        if (keep == 0xFFFF && more == 0) {
            continue;
        }
        if (keep != 0xFFFF) {
            for (j = 0; j < 16; j++) {
                if (keep == models[j]) {
                    models[j] = 0xFFFF;
                }
                if (keep == texs[j]) {
                    texs[j] = 0xFFFF;
                }
            }
        }
    }
    for (i = 0; i < 16; i++) {
        model = models[i];
        if (model != 0xFFFF) {
            modelcache_deref_with_flags(4, 2, model);
        }
        tex = &texs[i];
        key = *tex;
        if (key != 0xFFFF) {
            texEntry = (u8 *)texset_find_by_key(2, key);
            if (texEntry != NULL) {
                *texEntry = 1;
            }
            texset_deref_with_flags(4, 2, *tex);
        }
    }
}

/* The scenario's NPC models (texture ids 0x1400..). */
// src: PAL-SERVER 0x001CEF80 GUESS (confidence: medium)
void broadcast_state2_members(void) {
    NpcModel *m;
    s32 i;
    u16 id;
    u16 b;

    set_current_asset_registry_key(0x1400);
    set_default_msg_attributes();
    for (i = 0, m = D_0048A010[D_00306590.unk1C]; i < 4; i++) {
        id = m->model;
        b = m->unk2;
        m++;
        if (id == 0xFFFF && b == 0) {
            continue;
        }
        if (id != 0xFFFF) {
            mark_null_model_acquisition(NULL, id, id, 3, 0, -1);
        }
    }
}

/* A model of enemy type n (kind 0) or NPC type n (kind 1, D_00357E60), variant sub, into slot
   (textures from 0x1200/0x1300 + slot * 4); shared models (D_0023BB98 not 1) get 0x80000000. */
void construct_room_descriptor_model(u8 kind, u8 slot, u8 n, u8 sub, s32 shared) {
    ThingDef *list;
    Slot1468 *m;
    u32 flags;

    flags = 0;
    if (D_0023BB98 != 1 && shared != 0) {
        flags = 0x80000000;
    }
    switch (kind) {
    default:
        list = D_00357500[n].defs;
        set_current_asset_registry_key(slot * 4 + 0x1200);
        break;
    case 1:
        list = D_00357E60[n].defs;
        set_current_asset_registry_key(slot * 4 + 0x1300);
        flags |= 0x20000000;
        break;
    }
    set_default_msg_attributes();
    m = &D_0042A2C0[slot];
    m->buf = record_pool_reserve(0x20, 9);
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (load_enemy_model_and_textures(m, list[sub].model, list[sub].tex, flags | 2, list[sub].shared) == 0) {
        clear_model_part_span(m->buf);
        m->buf = NULL;
    }
}

/* Decodes a motion roster file in the 500-entry layout and marks it as state 2. */
// src: PAL-SERVER 0x001D0A10 GUESS (confidence: medium)
void decode_roster_grid8_state2(u16 *file, EnemyMotions500 *out, s32 size) {
    decode_roster_into_grid8(file, (EnemyMotions *)out, size, 500, 0);
    out->unk2 = 2;
}

/* Enemy type's motions into a free bank (copied from a loaded slot, or read), and its extra
   motions. */
/* match: the local declaration order was found by search; group_roster_update_by_id takes its last argument as u16 and
   decode_roster_into_grid8 its size as u32. */
void assign_enemy_motion_banks(s32 unused, u8 type, u8 variant) {
    s32 size;
    u8 *bank = &D_0048C030[type];
    s32 i;
    s32 k;
    u8 *buf;
    EnemyMotions *m;
    ThingDef *defs;

    if (*bank != 0xFF) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (D_0048FDB0[i].per == 0) {
            break;
        }
    }
    if (i == 6) {
        return;
    }
    *bank = i;
    defs = D_00357500[type].defs;
    m = &D_0048FDB0[i];
    if (group_roster_update_by_id(m, type, variant, i) != 1) {
        buf = (u8 *)D_00306590.unk4C;
        decode_roster_into_grid8((u16 *)buf, m,
                                 gfx_decode_image_dispatch(D_00358050[defs[variant].unk2], buf, 0x20001, 0), 200, 0);
    }
    buf = (u8 *)D_00306590.unk4C;
    k = defs[variant].unk2;
#ifdef VERSION_F2
    if (k < 27) {
#else
    if (k < 50) {
#endif
        size = gfx_decode_image_dispatch(D_00358110[k], buf, 1, 0);
        if (size > 0) {
            decode_roster_grid8_state2((u16 *)buf, &D_0048E620[i], size);
        }
    }
}

/* NPC slot's model (textures 0x1400 + slot * 8; 0x1600 for kind 1, which also gets its held
   item). */
/* A record pool owner: the model number above the owner kind. */
static inline s32 owner_with_model(s32 owner, u8 model) {
    return owner | (model << 16);
}

/* Loads an NPC's model into its slot and starts its animation; kind 1 also gets the held item. */
// src: PAL-SERVER 0x001CF7C0 GUESS (confidence: medium)
void send_room_member_op(u8 slot, u8 model, u8 kind, u8 held) {
    Slot1468 *m;
    s32 t;

    if (kind == 1) {
        set_current_asset_registry_key(slot * 8 + 0x1600);
    } else {
        set_current_asset_registry_key(slot * 8 + 0x1400);
    }
    set_default_msg_attributes();
    t = 2;
    if (kind == 1) {
        t++;
    }
    t = owner_with_model(t, model);
    m = &D_003F3090[slot];
    m->buf = record_pool_reserve(0x20, t);
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (kind != 1) {
        held = 0xFF;
    }
    mark_null_model_acquisition(m, model, model, 3, 0, (s8)held);
    if (kind == 1) {
        send_member_op3_aux(held, model);
    }
}
