// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > scenario_load_f2.c */
/* File 2's Scenario_LoadAllResources (File 1's is in game_setup.c): loads what a scenario needs before it starts. */

#include "common.h"
#include "game_setup.h"
#include "object.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "gamedecl.h"

void func_005BEF00(void);
void Item_ReloadRoom(void);
void RoomObj_LoadPlacementsF2(void);
void load_cockpit_pictures(void);
void load_door_records_f2(void);
void clear_position_records_f2(void);
void request_voice_member(s32 slot, s32 n);
void set_background_colour(s32 n);
void load_weapon_sound_bank(DrawObjFull *o);
void load_character_voice_bank(DrawObjFull *o);

/* Loads everything a scenario needs before it starts: the players' voices, models and motions, the item and room
   placements, the scenario's enemy, route and message files, its door records and the players' voice members.
   File 2 only. */
void Scenario_LoadAllResources(void) {
    s32 i;
    s32 model;
    DrawObjFull *obj;

    gOptions.unk10[2] = 2;
    read_vblank_counter();
    set_background_colour(0);
    Loading_ShowStatusOnce();
    for (obj = gPlayers, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    Effects_LoadTextureLists();
    func_005BEF00();
    for (obj = gPlayers, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        load_weapon_sound_bank(obj);
        load_character_voice_bank(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    Item_ReloadRoom();
    RoomObj_LoadPlacementsF2();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_room_script();
    Script_RunRoomRoutine1();
    load_single_player_script();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary();
    load_scenario_rtp_route_buffer();
    load_scenario_enemy_placement_epp();
    release_assets_by_key_range(0x2600, 2);
    load_cockpit_pictures();
    flCompact();
    func_006BA8C0();
    load_door_records_f2();
    clear_position_records_f2();
    for (obj = gPlayers, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        model = obj->npcModel;
        if (model != 0) {
            if ((u16)model == 0x5B) {
                request_voice_member(i, 6);
            } else {
                request_voice_member(i, obj->character);
            }
        } else {
            request_voice_member(i, obj->character);
        }
    }
    request_voice_member(4, 8);
    read_vblank_counter();
    gOptions.unk10[2] = 0;
    gOptions.unk3E = 0;
}
