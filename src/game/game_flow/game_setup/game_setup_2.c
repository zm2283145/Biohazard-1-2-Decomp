/* BOTH GAMES | game > game flow > game setup > game_setup_2.c */
/* Starting a game, loading and releasing models, messages. */

#include "common.h"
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

extern DrawObjFull D_00476DD0[8];   /* the players */
extern u32 D_0023BE14;              /* characters in the game */
extern s8 D_0023BB28;
extern u8 D_0048AEA4[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;

s32 get_session_mode_byte(void);
void func_005BA390(void);
s32 is_session_submode_1_or_2(void);
void func_001AB970(u16 scenario);
void load_scenario_common_sound_bank_slot1(u16 scenario);
void format_scenario_env_archive_desc(s32 scenario);
void format_movie_archive_desc(void);
void func_0034B100(void);
void func_00685280(void);
void initialize_claim_owner_arrays(void);

#ifdef VERSION_F2
void func_005BEBF0(void);
void func_00692AA0(void);
void func_0065FDB0(void);
extern u8 D_24AF3C[3];
#endif
extern u8 D_004700F0[];
extern u8 D_0038E774[];
void release_model_parts_keep_motion(void *m);

/* One slot of the model table at D_003B9490: the flag that says its model has parts loaded (at 0x80C). */
typedef struct {
    u8 pad0[0x80C];
    s32 loaded;
    u8 pad810[0x824 - 0x810];
} ModelSlot;
extern Npc D_003E8230[10];
extern ModelSlot D_003B9490[];
void release_model_alt_status_gate(void *model);
void release_auxiliary_actor_attachment_slot(u8 i);
void func_00651040(void);
void func_005BB110(s32 mode, s32 a);
void reconcile_state2_roster(void);
extern u8 D_00360000[];
extern u8 D_00360001[];
extern u8 D_00360002[];
extern char D_0070A1E0[];
extern char D_0070A210[];
extern u8 *D_0023BD50;
extern DrawObjFull *D_00360100[];
extern DrawObjFull *D_0023BE04;
extern u8 D_0048BF9E[];
extern u8 D_0048BFC2[];
extern u8 *D_00360104[];
extern u8 D_0048D990[];
extern u8 D_0048CD00[];
extern u8 D_0048C070[];
extern u8 D_0048D994[];
extern u8 D_0048CD04[];
extern u8 D_0048C074[];
void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 func_005C08C0(u8 *p);
void func_0064A530(DrawObjFull *o);
void Char_UpdateFace(DrawObjFull *o);
void release_npc_models_and_reload_range(s32 a);
void release_asset_key_range_from_pair_table(s32 a);
void release_model_and_node_ownership(void *m);
void flReleaseMotionSetHandle(u16 h);
void release_all_char_motion_families(void);
void zero_init_block_0x640(void *p);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void clear_four_large_callback_records(void);
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void);
void trim_model_part_arena_tail(void);
void modelcache_bulk_clear_by_flags(s32 flags, s32 a);
void texset_bulk_clear_by_flags(s32 flags, s32 a);
void group_table_free_all(void);
extern u8 D_0039A3D0[];
extern u8 D_0070E4D0[];
extern u8 D_0070E4D1[];
extern u8 D_0070E4D2[];
void func_00346AD0(DrawObjFull *o);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
extern s32 *D_0023BE88;

/* Sets up the players from the selection screen's table: their characters, costumes, and whether they are NPCs. */
void func_005BA5A0(void) {
    Options *opt = &D_00306590;
    GameState *g = &D_0048BF60;
    u8 *sel = D_002F88B0;
    DrawObjFull *o;
    s32 i;

    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
    }
    o = D_00476DD0;
    g->unkC6 = sel[1];
    opt->scenario = sel[3];
    for (i = 0; i < sel[4]; i++, o++) {
        o->unkB98 = sel[8 + i];
        o->costume = sel[0xC + i];
        o->unkBB4 = ((s16 *)sel)[8 + i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel[5]; i++, o++) {
        o->unkB98 = sel[0x18 + i];
        o->costume = sel[0x1A + i];
        o->unkBB4 = ((s16 *)sel)[0xE + i];
        o->isNpc = 1;
    }
    D_0023BE14 = sel[4] + sel[5];
    D_0048BF60.unkBF = D_0023BE14;
    g->unkBA = sel[2];
    D_0023BB28 = random_number(3) & 3;
}

/* Resets the record pools and the roster, and sets the session's actor flags. */
void reset_pools_initialize_roster_and_session_actor_flags_candidate(void) {
#ifdef VERSION_F2
    s32 i;

#endif
    func_005BA390();
#ifdef VERSION_F2
    func_005BEBF0();
    func_00692AA0();
    for (i = 2; i >= 0; i--) {
        D_24AF3C[i] = 0;
#else
    func_005BA5A0();
    func_00685280();
    D_0048BF60.unk36 = 1;
    D_0048AEA4[0] = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    initialize_claim_owner_arrays();
    is_session_submode_1_or_2();
#endif
}
#ifdef VERSION_F2
    (*(u8 *)0x4912D6) = 1;
    (*(u8 *)0x490104) = 0xFF;
    func_0065FDB0();
    (*(u16 *)0x3137BA) = (*(u8 *)0x308073);
}
#endif

/* Per-scenario set-up. */
void prepare_current_scenario_resource_subsystems_candidate(void) {
    func_001AB970(D_00306590.scenario);
    load_scenario_common_sound_bank_slot1(D_00306590.scenario);
    format_scenario_env_archive_desc(D_00306590.scenario);
    format_movie_archive_desc();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    func_0034B100();
    if (disabled_feature_query_zero(0x58) == 0) {
        load_single_mode_navigation_resource();
    }
}

/* Releases the room's model, the object model and assets 0x1800 to 0x1FFF. */
void release_two_scene_models_and_resource_range_candidate(void) {
    release_model_parts_keep_motion(D_004700F0);
    release_model_parts_keep_motion(D_0038E774);
    release_assets_by_key_range(0x1800, 0x800);
}

/* Releases the models of the ten NPCs (and the held model of those that hold one), then the assets of the 0x1600
   range, and reloads the room's NPC range (4 normally, 1 when told so); finishes by updating the roster and
   compacting memory. */
void release_npc_models_and_reload_range(s32 keepOne) {
    Npc *npc = D_003E8230;
    s32 i;
    ModelSlot *slot;

    for (i = 0; i < 10; i++, npc++) {
        if (npc->model != 0) {
            release_model_alt_status_gate(npc->model);
        }
        if (npc->unk54D == 1) {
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
    reconcile_state2_roster();
    flCompact();
}

/* Releases the models and textures (and for modes 2 and 4 the motion groups) that mode 1, 4 or 2 covers, then
   compacts memory. */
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
        group_table_free_all();
    }
    flCompact();
}

/* In the special mode, releases three scene models and their assets and resets three ids to 0xFF. */
void release_special_mode_scene_models_and_reset_three_ids_candidate(void) {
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

/* dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate (not in C yet): the rest of the players' motion events, by layer 1's motion. */

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/game_setup_f2.c. */
/* Motion events of one character's own motions (layer 1's, then layer 0's). */
void MotionEvents_005BB880(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 0, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x7C, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x76, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x32, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(0x8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x12D:
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 0, 0x78, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x8, o, 0, speed);
        break;
    }
}

/* Runs the transition routine on each of the eight actor records that are active. */
void apply_376cf0_to_eight_active_transition_actor_records_candidate(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                func_00346AD0(p);
            }
        }
    }
}

/* Finishes the head turn and the face of every visible player and NPC. */
void apply_pose_work_to_visible_transition_actor_sets_candidate(void) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0 && p->visible != 0) {
                func_0064A530(p);
                Char_UpdateFace(p);
            }
        }
    }
    p = D_0023BE04;
    while (p != NULL) {
        if (p->active == 0 || p->visible == 0) {
            p = p->next;
        } else {
            func_0064A530(p);
            Char_UpdateFace(p);
            p = p->next;
        }
    }
}

/* Releases the characters' models and motions and clears the room's pools and effects before another scene is
   loaded. */
/* match: the motion handle is held in an s32 local so the call argument is masked as in the original. */
void func_005BC690(void) {
    s32 i;
    u8 *p;
    s32 h;

    release_npc_models_and_reload_range(0);
    release_asset_key_range_from_pair_table(0x10);
    p = D_00360104[0];
    for (i = 0; i < 16; i++, p += 0x11A0) {
        if (FIELD(p, s32, 0x878) != 0) {
            release_model_and_node_ownership(p + 0x70);
            h = FIELD(p, u16, 0x1170);
            if (h != 0) {
                flReleaseMotionSetHandle(h);
            }
        }
    }
    release_all_char_motion_families();
    zero_init_block_0x640(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    zero_init_block_0x640(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    zero_init_block_0x640(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    func_00651040();
    func_00687E90();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006AC300();
    func_006200C0();
    func_00543580();
    clear_four_large_callback_records();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    trim_model_part_arena_tail();
    flCompact();
}

/* Loads the scenario's dm event file for the current part (loose or from the archive), ends it with -1 and reads it.
   Returns 1 when it cannot be loaded. */
/* match: one local holds both the file size and the load result (kept in s0 across the calls). */
s32 func_005BCD80(void) {
    char name[0x80];
    s32 n;

    if (D_0023BB98 != 1) {
        D_0023BD50 = D_00306590.unk68 + 0x40000;
        memset(name, 0, 0x80);
        if (D_00306590.unk17 == 0) {
            sprintf(name, D_0070A1E0, D_00306590.scenario, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = flFileLength(name);
            if (gfx_decode_image_dispatch(name, D_0023BD50, 1, n) == 0) {
                return 1;
            }
        } else {
            sprintf(name, D_0070A210, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = read_room_file(name, D_0023BD50);
            if (n == 0) {
                return 1;
            }
        }
        *(s32 *)(D_0023BD50 + n) = -1;
    }
    return func_005C08C0(D_0023BD50);
}

/* The offset of record idx in the table of 0x20 length-prefixed records. */
s32 *func_005C0C00(s32 idx) {
    s32 *p = D_0023BE88;
    s32 i;

    for (i = 0; i < 32; i++) {
        s32 n = *p++;

        if (i == idx) {
            return p;
        }
        if (n != 0) {
            p += n / 4;
        }
    }
    return 0;
}

/* Everyone has seen the message to its end (offline: we have). */
s32 func_005C0C60(void) {
    s32 i;
    s32 cnt;
    s32 mask;
    s32 n;

    if (is_idle() == 1) {
        if (D_0048BF9E[0] != 0) {
            return 1;
        }
    } else {
        mask = D_0048BF9E[0];
        n = D_0048BFC2[0];
        cnt = 0;
        for (i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cnt++;
            }
        }
        if (cnt == n) {
            return 1;
        }
    }
    return 0;
}

/* Empty function. */
void func_005C0E10(void) {
}
