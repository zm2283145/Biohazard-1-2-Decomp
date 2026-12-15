/* FILE 2 ONLY | game > game flow > room change > room_change_4_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#ifdef NON_MATCHING
extern GameState D_0048BF60;
extern u8 D_0048AEB0[];
void clear_resident_text_queue_work_only(void);
void zero_scene_auxiliary_sixteen_record_pool(void);
s32 start_float_overlay_rise(s16 frames, u32 color);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
s32 func_1BB080(void);
void set_palette_entry_opaque(s32 a);
void pause_ADXT_channel(s32 n);
void flSndAllStop(void);
void func_1B90E0(void);
void func_1B82A0(s32 a);
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void);
void func_006ABD70(u8 room, s32 a, s32 b, s32 c);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void func_00345480(void);
void flCompact(void);
s32 start_float_overlay_fall(s16 frames, u32 color);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void AdxDelete__Fv(void);
void func_006ABBA0(void);
void select_font6_reset_text_workspace(void);

/* REWRITE | 111 words off (140 vs 128) | confidence high | next: the original tests the phase with a jump table and gives case 5 and 6 the same increment as two separate stores.
   Eight-phase room change: fade out and start the sound level ramps, wait for the fade, stop sound and tear down the old room, switch to the
   destination room, reload the scene, finish loading, then fade back in and return to normal play. */
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0(void) {
    switch (*(s8 *)0x4912A1) {
    case 0:
        clear_resident_text_queue_work_only();
        zero_scene_auxiliary_sixteen_record_pool();
        start_float_overlay_rise(0x20, 0xFF000000);
        D_0048BF60.step++;
        configure_stream_channel_level_ramp(0, 0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 0xA);
    case 1:
        if (func_1BB080() != 0) {
            set_palette_entry_opaque(0);
            D_0048BF60.step++;
            *(s8 *)0x3137B2 = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(0);
        flSndAllStop();
        func_1B90E0();
        func_1B82A0(0);
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        *(u16 *)0x3137BA = *(u16 *)0x3137C0;
        *(u16 *)0x3137BC = *(u16 *)0x3137C2;
        *(s16 *)0x3137BE = D_0048AEB0[*(u16 *)0x3137C2];
        D_0048BF60.step++;
        break;
    case 3:
        func_006ABD70(*(u16 *)0x3137BC, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
        D_0048BF60.step++;
        break;
    case 4:
        finalize_room_loading_and_recreate_actor_resource_instances_candidate();
        func_00345480();
        flCompact();
        D_0048BF60.step++;
        *(s8 *)0x3137B2 = 0;
        break;
    case 5:
        D_0048BF60.step++;
    case 6:
        D_0048BF60.step++;
        break;
    case 7:
        func_1B82A0(1);
        start_float_overlay_fall(0x78, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        *(s8 *)0x3137B8 = 0;
        AdxDelete__Fv();
        func_006ABBA0();
        select_font6_reset_text_workspace();
        break;
    }
}
#endif
