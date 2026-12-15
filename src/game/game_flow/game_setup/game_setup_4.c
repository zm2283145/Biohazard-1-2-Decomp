/* BOTH GAMES | game > game flow > game setup > game_setup_4.c */
/* The characters' models: D_0070E4D0's slots say which kind (and detail) each slot has. */

#define D_0023AE88_IS_ARRAY
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"

typedef struct {
    u8 room;            /* 0x00: the room (and its two sub-numbers) loaded */
    u8 sub1;
    u8 sub2;
    u8 unk3;
    struct {
        u8 kind;        /* 0xFF: none */
        u8 high;
    } slot[8];          /* 0x04 */
} LoadedChars;

typedef struct {
    u8 *buf;
    u8 pad[0x1468 - 4];
} SlotBufView;

extern LoadedChars D_0070E4D0;
extern Slot1468 D_0047F4D0[];
extern u8 D_003BB520[][0x824];
#ifdef VERSION_F2
extern u8 D_004A8180[][0x1F48];
#else
extern u8 D_004A8180[][0x1F44];
#endif
extern SlotBufView D_0047FCD8[];    /* D_0047F4D0[].buf (0x808) */

/* The room's geometry, when it isn't the one loaded. */
extern u8 D_004700F0[];

extern u8 D_0038E774[];

/* Character slot's model, let go. */
extern u8 D_0070E4D4[];         /* D_0070E4D0.slot */

extern DrawObjFull *D_0023BDF4;     /* the things in use */

void set_current_asset_registry_key(s32 base);
void destroy_model_nodes_and_parts(Slot1468 *m);
void release_active_model_record(u8 *held);
void release_char_motion_record(u8 *p);
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume);
void prepare_actor_main_model_record(DrawObjFull *obj, u8 kind, u8 costume);
void func_001D4E00(u8 kind);
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
void release_model_parts_keep_motion(void *m);
void load_room_geometry_files(u8 room, u8 a, u8 b);
void load_room_object_resources(u8 room, u8 a, u8 b);
void load_room_script_and_event_data(u8 room, u8 a, u8 b);
void load_room_nbd_bundle(u8 room, u8 a, u8 b);
void room_collision_load_adapter(u8 room, u8 a, u8 b);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void release_model_and_node_ownership(void *model);
void release_motion_store_pairs(void);
void func_005BB110(s32 a, s32 b);

/* Frees an actor slot's model nodes and its asset key range, hides the actor and clears its buffer. */
void release_actor_model_and_group(s32 slot, DrawObjFull *obj, s32 tex) {
    u8 **buf = &D_0047FCD8[slot].buf;

    if (*buf != NULL) {
        destroy_model_nodes_and_parts(&D_0047F4D0[slot]);
    }
    if (tex == 0x1100) {
        release_active_model_record(D_003BB520[slot]);
        release_assets_by_key_range(slot * 8 + 0x1100, 8);
    } else {
        release_assets_by_key_range(slot * 8 + 0x1000, 8);
    }
    obj->visible = 0;
    *buf = NULL;
}

/* Releases the motion record of one character kind. */
void release_character_resource_record_tail(s32 kind) {
    release_char_motion_record(D_004A8180[kind]);
}

/* Sets the asset key for an actor's slot, picks its texture list and prepares its main model. */
void initialize_actor_resource_bundle(s32 slot, DrawObjFull *obj) {
    set_current_asset_registry_key(slot * 8 + 0x1000);
    select_actor_texture_list(obj, obj->unkB98, obj->costume);
    prepare_actor_main_model_record(obj, obj->unkB98, obj->costume);
    initialize_or_restore_actor_slot_models(obj, obj->unkB98);
}

/* Prepares a character's resources unless the session flag is set. */
void conditionally_prepare_character_resource(DrawObjFull *obj) {
    if (D_0048BF60.unk28 == 0) {
        func_001D4E00(obj->unkB98);
    }
}

/* Character slot's model, reloaded when it holds another kind (or detail). */
void ensure_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj) {
    LoadedChars *p;
    s32 shared;
    u8 *kind;
    s32 i;
    s32 tex;

    p = &D_0070E4D0;
    shared = 0;
    for (i = 0; i < 8; i++) {
        if (p->slot[i].kind == obj->unkB98) {
            shared = 1;
            break;
        }
    }
    kind = (u8 *)((slot << 1) + (s32)p + 4);
    if (*kind != 0xFF) {
        if (*kind != obj->unkB98 || p->slot[slot].high != obj->unk54D) {
            if (p->slot[slot].high == 1) {
                tex = 0x1100;
            } else {
                tex = 0x1000;
            }
            release_actor_model_and_group(slot, obj, tex);
            release_character_resource_record_tail(*kind);
            flCompact();
        } else {
            initialize_or_restore_actor_slot_models(obj, obj->unkB98);
            return;
        }
    }
    if (D_00306590.unk17 == 0) {
        initialize_actor_resource_bundle(slot, obj);
        if (shared == 0) {
            conditionally_prepare_character_resource(obj);
        }
    } else {
        load_actor_nbd_textures_and_model(slot, obj);
        if (shared == 0) {
            conditionally_prepare_character_resource(obj);
        }
    }
    *kind = obj->unkB98;
    p->slot[slot].high = obj->unk54D;
    flCompact();
}

/* Loads the room's models, objects, script and events when the loaded room, or its two sub-ids, differs from the
   requested one. */
void ensure_room_resources_for_cache_key(u8 room, u8 a, u8 b) {
    LoadedChars *p;

    p = &D_0070E4D0;
    if (D_0070E4D0.room != room || p->sub1 != a || p->sub2 != b) {
        release_model_parts_keep_motion(D_004700F0);
        release_model_parts_keep_motion(D_0038E774);
        release_assets_by_key_range(0x1800, 0x800);
        flCompact();
        p->room = room;
        p->sub1 = a;
        p->sub2 = b;
        if (D_00306590.unk17 == 0) {
            load_room_geometry_files(room, a, b);
            flCompact();
            load_room_object_resources(room, a, b);
            flCompact();
            load_room_script_and_event_data(room, a, b);
            flCompact();
        } else {
            load_room_nbd_bundle(room, a, b);
            load_room_script_and_event_data(room, a, b);
            flCompact();
        }
        room_collision_load_adapter(room, a, b);
    }
}
#ifdef NON_MATCHING /* 9 words: the inner 'no detail' test fuses into one branch and one add has its operands swapped */
/* Releases the model and resource record held in an actor slot and marks the slot empty. */
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj) {
    u8 *base = (u8 *)&D_0070E4D0;
    u8 *high;
    s32 o = slot * 2;
    u8 *kind;
    s32 t;

    if (D_0070E4D4[o] != 0xFF) {
        high = &(o + base)[5];
        if (*high != 0xFF) {
            if (*high == 1) {
                t = 0x1100;
            } else {
                t = 0x1000;
            }
            release_actor_model_and_group(slot, obj, t);
            kind = (u8 *)(o + (s32)base) + 4;
            release_character_resource_record_tail(*kind);
            *kind = 0xFF;
            *high = 0xFF;
        } else {
            return;
        }
    }
}
#endif

/* With a 1 and b 1 or -1, release_model_and_node_ownership for every thing's model; then release_motion_store_pairs between two
   func_00687E90. */
void conditionally_release_linked_actor(s32 a, s32 b) {
    DrawObjFull *o = D_0023BDF4;

    if (a == 1 && (b == 1 || b == -1)) {
        for (; o != NULL; o = o->next) {
            if (o->model != NULL) {
                release_model_and_node_ownership(o->model);
            }
        }
    }
    func_00687E90();
    release_motion_store_pairs();
    func_00687E90();
}

/* conditionally_release_linked_actor (1, -1), then func_005BB110 with 4 (a 0) or 1. */
void release_linked_scene_models_and_select_primary_resource_range_candidate(s32 a) {
    conditionally_release_linked_actor(1, -1);
    if (a == 0) {
        func_005BB110(4, 1);
    } else {
        func_005BB110(1, 1);
    }
}
