// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > game_setup_11_f2.c */
/* Starting a game, loading and releasing models, messages. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"

void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BEF00(void);
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void Item_ReloadRoom(void);
void func_00688BC0(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
void func_1D8EC0(void);
void func_006BAD50(void);
void func_006C9550(void);
void func_1B9C10(s32 slot, s32 n);
void set_palette_entry_opaque(s32 n);
void load_costume_asset_31b0(DrawObjFull *o);
void load_stage_asset_variant(DrawObjFull *o);

extern u32 D_0023BE14;
void read_vblank_counter(void);

void func_006BA8C0(void);

extern DrawObjFull D_00476DD0[];
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056AB70(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);

/* Loads everything a scenario room needs: character assets and voices, the scenario records, messages, routes and enemy
   placements. */
void func_005BA9D0(void) {
    s32 i;
    s32 model;
    DrawObjFull *obj;

    D_00306590.unk10[2] = 2;
    read_vblank_counter();
    set_palette_entry_opaque(0);
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    compact_resource_heap_around_two_resource_setup_stages_candidate();
    func_005BEF00();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        load_costume_asset_31b0(obj);
        load_stage_asset_variant(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    Item_ReloadRoom();
    func_00688BC0();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    Script_RunRoomRoutine1();
    load_single_mode_navigation_resource();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary();
    load_scenario_rtp_route_buffer();
    load_scenario_enemy_placement_epp();
    release_assets_by_key_range(0x2600, 2);
    func_1D8EC0();
    flCompact();
    func_006BA8C0();
    func_006BAD50();
    func_006C9550();
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        model = obj->unkBB4;
        if (model != 0) {
            if ((u16)model == 0x5B) {
                func_1B9C10(i, 6);
            } else {
                func_1B9C10(i, obj->unkB98);
            }
        } else {
            func_1B9C10(i, obj->unkB98);
        }
    }
    func_1B9C10(4, 8);
    read_vblank_counter();
    D_00306590.unk10[2] = 0;
    D_00306590.unk3E = 0;
}

/* Plays the footsteps, sounds and effects of the motions 0x65 to 0x68 and 0x12C. */
void emit_motion212_specific_frame_events_set(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(46, o, 0, 0, speed);
        func_0056AB70(86, o, 0, 0, speed);
        func_0056AB70(126, o, 0, 0, speed);
        MotEvent_Effect(46, o, 6, 129, 0, speed);
        MotEvent_Effect(86, o, 6, 130, 0, speed);
        MotEvent_Effect(126, o, 6, 129, 0, speed);
        break;
    case 0x66:
        func_0056AB70(22, o, 0, 0, speed);
        func_0056AB70(78, o, 0, 0, speed);
        func_0056AB70(132, o, 0, 0, speed);
        func_0056AB70(180, o, 0, 0, speed);
        MotEvent_Effect(22, o, 6, 65, 0, speed);
        MotEvent_Effect(78, o, 6, 66, 0, speed);
        MotEvent_Effect(132, o, 6, 65, 0, speed);
        MotEvent_Effect(180, o, 6, 66, 0, speed);
        break;
    case 0x67:
        func_0056AB70(28, o, 1, 0, speed);
        func_0056AB70(52, o, 1, 0, speed);
        MotEvent_Sound(58, o, 2, 8, speed);
        MotEvent_Effect(28, o, 6, 129, 0, speed);
        MotEvent_Effect(52, o, 6, 130, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(24, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        MotEvent_Sound(14, o, 0, 16, speed);
        func_0056AB70(12, o, 0, 0, speed);
        func_0056AB70(38, o, 0, 0, speed);
        func_0056AB70(48, o, 0, 0, speed);
        break;
    }
}
