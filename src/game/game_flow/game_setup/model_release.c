/* BOTH GAMES | game > game flow > game setup > model_release.c */
/* Giving back memory when a room is left: the room's models, the NPC models and the model and texture caches. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"

/* One slot of the model table at D_003B9490: the flag that says its model has parts loaded (at 0x80C). */
typedef struct {
    u8 pad0[0x80C];
    s32 loaded;
    u8 pad810[0x824 - 0x810];
} ModelSlot;

extern u8 D_004700F0[];
extern u8 D_0038E774[];
void release_model_parts_keep_motion(void *m);
extern Npc gNpcPool[10];
extern ModelSlot D_003B9490[];
void release_model_alt_status_gate(void *model);
void release_auxiliary_actor_attachment_slot(u8 i);
void release_unused_npc_models(void);
void modelcache_bulk_clear_by_flags(s32 flags, s32 a);
void texset_bulk_clear_by_flags(s32 flags, s32 a);
void release_all_enemy_motion_slots(void);
extern u8 D_0039A3D0[];
extern u8 D_0070E4D0[];
extern u8 D_0070E4D1[];
extern u8 D_0070E4D2[];

/* Releases the room's model and the object model, then assets 0x1800 to 0x1FFF.
   Both games. */
void Room_ReleaseModels(void) {
    release_model_parts_keep_motion(D_004700F0);
    release_model_parts_keep_motion(D_0038E774);
    release_assets_by_key_range(0x1800, 0x800);
}

/* Releases the models of the 10 NPCs (and the models the held ones carry), assets 0x1600 to 0x17FF and the model
   caches (4 modes, or 1 when told so), then compacts memory.
   Both games. */
void Npcs_ReleaseModels(s32 keepOne) {
    Npc *npc = gNpcPool;
    s32 i;
    ModelSlot *slot;

    for (i = 0; i < 10; i++, npc++) {
        if (npc->model != 0) {
            release_model_alt_status_gate(npc->model);
        }
        if (npc->form == 1) {
            if (npc->held != 0xFF && npc->active != 0) {
                slot = &D_003B9490[npc->held];
                if (slot->loaded != 0) {
                    release_model_parts_keep_motion((u8 *)slot + 4);
                    release_auxiliary_actor_attachment_slot(npc->held);
                }
            }
        }
    }
    release_assets_by_key_range(0x1600, 0x200);
    func_00651040();
    if (keepOne == 0) {
        func_005BB110(4, 2);
    } else {
        func_005BB110(1, 2);
    }
    release_unused_npc_models();
    flCompact();
}

/* Releases the models and textures that mode 1, 4 or 2 covers (and for 4 and 2 the enemy motions), then compacts
   memory.
   Both games. */
void func_005BB110(s32 mode, s32 a) {
    u8 flags;

    switch (mode) {
    case 1:
        flags = 1;
        break;
    case 4:
        flags = 5;
        break;
    case 2:
        flags = 7;
        break;
    default:
        return;
    }
    modelcache_bulk_clear_by_flags(flags, a);
    texset_bulk_clear_by_flags(flags, a);
    if (mode == 4 || mode == 2) {
        release_all_enemy_motion_slots();
    }
    flCompact();
}

/* In mode 1 releases three models and assets 0x1800 to 0x1FFF and sets three ids to 0xFF; does nothing in other
   modes.
   Both games. */
void Room_ReleaseSpecialModels(void) {
    if (D_0023BB98 == 1) {
        release_model_parts_keep_motion(D_004700F0);
        release_model_parts_keep_motion(D_0038E774);
        release_model_parts_keep_motion(D_0039A3D0);
        release_assets_by_key_range(0x1800, 0x800);
        flCompact();
        D_0070E4D2[0] = 0xFF;
        D_0070E4D1[0] = 0xFF;
        D_0070E4D0[0] = 0xFF;
    }
}
