/* BOTH GAMES | game > game flow > game setup > model_loading.c */
/* Loading and releasing the models of the characters, the NPCs, the enemies and the room. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "vu0.h"
#include "enemy.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "src/game/game_flow/room_change/game_phases.h"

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
extern Slot1468 gCharacterModelSlots[];
extern u8 D_003BB520[][0x824];

#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif

extern SlotBufView D_0047FCD8[];    /* gCharacterModelSlots[].buf (0x808) */

/* The room's geometry, when it isn't the one loaded. */
extern u8 D_004700F0[];

extern u8 D_0038E774[];

/* Character slot's model, let go. */
extern u8 D_0070E4D4[];         /* D_0070E4D0.slot */

extern DrawObjFull *gEnemyList;     /* the things in use */
void set_current_asset_registry_key(s32 base);
void destroy_model_nodes_and_parts(Slot1468 *m);
void release_active_model_record(u8 *held);
void release_char_motion_record(u8 *p);
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume);
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume);
void load_character_motion_set_if_empty(u8 kind);
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
void release_model_parts_keep_motion(void *m);
void load_room_texture_list(u8 room, u8 a, u8 b);
void load_room_objects(u8 room, u8 a, u8 b);
void load_room_effects(u8 room, u8 a, u8 b);
void load_room_nbd_bundle(u8 room, u8 a, u8 b);
void room_collision_load_adapter(u8 room, u8 a, u8 b);
void release_model_and_node_ownership(void *model);
void release_motion_store_pairs(void);
void func_005BB110(s32 a, s32 b);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *o);
void func_001D50F0(u8 slot, u8 model, u8 a);
void load_slot_character_model(u8 slot, u8 model, u8 a, u8 b);

/* Frees the model nodes of a character slot and its range of assets, hides the character and clears its model
   buffer.
   Both games. */
void CharModel_ReleaseSlotAssets(s32 slot, DrawObjFull *obj, s32 tex) {
    u8 **buf = &D_0047FCD8[slot].buf;

    if (*buf != NULL) {
        destroy_model_nodes_and_parts(&gCharacterModelSlots[slot]);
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

/* Releases the motion set of one character.
   Both games. */
void CharModel_ReleaseMotionSet(s32 kind) {
    release_char_motion_record(gCharacterMotionSets[kind]);
}

/* Loads a character's model into its slot: sets the asset key, picks the texture list and prepares the model.
   Both games. */
void CharModel_LoadSlot(s32 slot, DrawObjFull *obj) {
    set_current_asset_registry_key(slot * 8 + 0x1000);
    select_actor_texture_list(obj, obj->character, obj->costume);
    load_character_model(obj, obj->character, obj->costume);
    initialize_or_restore_actor_slot_models(obj, obj->character);
}

/* Loads a character's motion set unless a message is up.
   Both games. */
void CharModel_LoadMotionsUnlessMsg(DrawObjFull *obj) {
    if (gGame.unk28 == 0) {
        load_character_motion_set_if_empty(obj->character);
    }
}

/* Makes sure a character slot holds the model of the character it is asked for: keeps it when the character and
   detail match, otherwise releases the slot and loads the model again.
   Both games. */
void CharModel_EnsureSlot(s32 slot, DrawObjFull *obj) {
    LoadedChars *p;
    s32 shared;
    u8 *kind;
    s32 i;
    s32 tex;

    p = &D_0070E4D0;
    shared = 0;
    for (i = 0; i < 8; i++) {
        if (p->slot[i].kind == obj->character) {
            shared = 1;
            break;
        }
    }
    kind = (u8 *)((slot << 1) + (s32)p + 4);
    if (*kind != 0xFF) {
        if (*kind != obj->character || p->slot[slot].high != obj->form) {
            if (p->slot[slot].high == 1) {
                tex = 0x1100;
            } else {
                tex = 0x1000;
            }
            CharModel_ReleaseSlotAssets(slot, obj, tex);
            CharModel_ReleaseMotionSet(*kind);
            flCompact();
        } else {
            initialize_or_restore_actor_slot_models(obj, obj->character);
            return;
        }
    }
    if (gOptions.useArchives == 0) {
        CharModel_LoadSlot(slot, obj);
        if (shared == 0) {
            CharModel_LoadMotionsUnlessMsg(obj);
        }
    } else {
        load_actor_nbd_textures_and_model(slot, obj);
        if (shared == 0) {
            CharModel_LoadMotionsUnlessMsg(obj);
        }
    }
    *kind = obj->character;
    p->slot[slot].high = obj->form;
    flCompact();
}

/* Frees the old models and loads the room's textures, objects, effects and collision when the loaded room, or its
   two sub-numbers, differ from the requested ones.
   Both games. */
void Room_LoadResourcesIfChanged(u8 room, u8 a, u8 b) {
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
        if (gOptions.useArchives == 0) {
            load_room_texture_list(room, a, b);
            flCompact();
            load_room_objects(room, a, b);
            flCompact();
            load_room_effects(room, a, b);
            flCompact();
        } else {
            load_room_nbd_bundle(room, a, b);
            load_room_effects(room, a, b);
            flCompact();
        }
        room_collision_load_adapter(room, a, b);
    }
}

#ifdef NON_MATCHING /* 9 words: the inner 'no detail' test fuses into one branch and one add has its operands swapped */
/* Releases the model and the motion set held in a character slot and marks the slot empty.
   Both games. */
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj) {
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
            CharModel_ReleaseSlotAssets(slot, obj, t);
            kind = (u8 *)(o + (s32)base) + 4;
            CharModel_ReleaseMotionSet(*kind);
            *kind = 0xFF;
            *high = 0xFF;
        } else {
            return;
        }
    }
}
#endif

/* Releases the model of every enemy in the enemy list (only when called with 1 and 1 or -1), then the motion store.
   Both games. */
void Room_ReleaseEnemyModels(s32 a, s32 b) {
    DrawObjFull *o = gEnemyList;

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

/* Releases the enemy models, then calls func_005BB110 with range 4 when `a` is 0 and 1 otherwise; what the two
   ranges are is not known.
   Both games. */
void Room_ReleaseModelsForChange(s32 a) {
    Room_ReleaseEnemyModels(1, -1);
    if (a == 0) {
        func_005BB110(4, 1);
    } else {
        func_005BB110(1, 1);
    }
}

/* Loads the model of an NPC slot (its slot, model and two options) between two memory compactions.
   Both games. */
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b) {
    flCompact();
    func_001D50F0(slot, model, a);
    load_slot_character_model(slot, model, a, b);
    flCompact();
}

/* Passes our player's pending request (mode unk37, argument unk35) to the interaction update unless a message is
   being played: when unk64 is set it is replaced by argument 0 with mode 1; the mode is cleared afterwards.
   Both games. */
void Player_RunPendingInteraction(void) {
    DrawObjFull *p;

    if (gGame.unk2B != 0 && gGame.state != GAME_PHASE_PLAY_MESSAGE) {
        p = &gPlayers[gGame.playerNo];
        if (gGame.unk64 != 0) {
            gGame.unk35 = 0;
            gGame.unk37 = 1;
        }
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(gGame.unk37, gGame.unk35, p);
        gGame.unk37 = 0;
    }
}
