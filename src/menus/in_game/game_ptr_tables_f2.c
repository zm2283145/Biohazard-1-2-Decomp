/* FILE 2 ONLY | menus > in game > game_ptr_tables_f2.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f2.h"

u32 D_00715BA0[4] = {
    (u32)Eff_StepSpinShrinkFade, (u32)Effect_UpdateSpinParticle, (u32)func_00547C30, 0x00000000U,
};

u32 D_00715C60[4] = {
    (u32)func_00548800, (u32)func_00548A30, (u32)func_00548B10, 0x00000000U,
};

u32 D_007173F0[4] = {
    (u32)func_00550EC0, (u32)func_00551050, (u32)func_005510E0, (u32)func_005511A0,
};

u32 D_006D5680[4] = {
    (u32)init_model_bound_effect, (u32)func_005549B0,
    (u32)advance_joint_effect_samples_and_enter_release_phase_on_nonzero_completion,
    (u32)release_room_gated_effect_resources,
};

u32 D_00717830[16] = {
    (u32)func_005596B0, (u32)func_00559740, (u32)func_005598F0, (u32)func_00559A70, (u32)f2_func_00559BF0,
    (u32)f2_func_00559DB0, (u32)func_00559F30, (u32)func_0055A110, (u32)func_0055A470, (u32)func_0055AA30,
    (u32)func_0055AD20, (u32)func_0055AF60, (u32)func_0055B000, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00717900[8] = {
    (u32)func_0055B2F0, (u32)func_0055B390, (u32)func_0055B680, (u32)func_0055B390, (u32)func_0055B780,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007179C0[8] = {
    0x00000010U, 0x03100310U, 0x0055FC60U, (u32)func_0055FCE0, (u32)func_0055FD20, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_00717C20[20] = {
    (u32)func_00561A30, (u32)func_00561C30, (u32)func_00561D50, (u32)func_00561E90, (u32)func_005620F0,
    0x00000000U, 0x00561EE0U, (u32)f2_func_00561F90, (u32)func_00562040, 0x00000000U, 0x00562110U,
    (u32)func_00562250, (u32)func_005622F0, 0x00000000U, 0x0EA61770U, 0xE8900006U, 0x0006F15AU, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D5C30[4] = {
    (u32)func_00567520, (u32)func_006900C0, (u32)func_00567520, (u32)func_00567520,
};

u32 D_006D61E0[4] = {
    (u32)D_00718210, (u32)D_00755AF0, (u32)D_00718250, (u32)D_00718290,
};

u32 D_007186C0[8] = {
    (u32)func_0058B7E0, (u32)func_0058B9D0, (u32)func_0058C570, (u32)func_0058CFA0, (u32)func_0058D130,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007186E0[8] = {
    (u32)func_0058BA50, (u32)func_0058BB30, (u32)func_0058BCD0, (u32)func_0058BD70, (u32)func_0058BF60,
    (u32)func_0058C260, (u32)func_0058C310, (u32)func_0058C3C0,
};

u32 D_00718700[6] = {
    0x0058C590U, (u32)func_0058C710, (u32)func_0058C850, (u32)func_0058C9F0, (u32)func_0058CCC0,
    0x00000000U,
};

u32 D_006D66F0[44] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    (u32)dispatch_scenario_task_by_session_owner, 0x00000000U, 0x00000000U, 0x00000000U, (u32)func_00710E20,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)func_006FA230, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, (u32)func_00714760, (u32)func_006FD2F0, (u32)func_006FD2F0,
    (u32)func_006FD2F0, 0x00000000U, 0x00000000U, (u32)func_00559620, (u32)func_00713EC0, 0x00000000U,
    (u32)func_00713EC0, (u32)func_00713EC0, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)dispatch_guest_callback_category, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D67A0[4] = {
    (u32)func_0058E210, (u32)func_0058E220, (u32)func_0058E230, (u32)func_0058E240,
};

u32 D_00718810[4] = {
    (u32)func_0058E6A0, (u32)Job_StepPromptWait, (u32)admit_flag68_timer_callback, (u32)func_0058F690,
};

u32 D_00718820[4] = {
    (u32)func_0058F830, (u32)func_0058FA30, (u32)func_0058FD90, (u32)func_00590440,
};

u32 D_006D67D0[12] = {
    (u32)func_005905F0, (u32)func_005905F0, (u32)func_005905F0, (u32)func_005905F0, (u32)func_005905F0,
    (u32)set_flag60_for_record_owner, (u32)func_005905F0, (u32)func_005905F0, (u32)func_005905F0,
    (u32)func_005905F0, (u32)func_0058FD90, (u32)func_005905F0,
};

u32 D_007188F0[8] = {
    (u32)initialize_actor_request_task, (u32)func_0058FEA0, (u32)func_0058FF80, (u32)func_00590010,
    (u32)wait_request_completion, (u32)func_005901D0, 0x00000000U, 0x00000000U,
};

u32 D_00718980[4] = {
    (u32)D_00718910, (u32)D_00718910, (u32)D_00718910, (u32)D_00718910,
};

u32 D_00718A40[4] = {
    (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0,
};

u32 f2_D_00718B00[4] = {
    (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90,
};

u32 D_00718BC0[4] = {
    (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50,
};

u32 D_00718C80[4] = {
    (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10,
};

u32 D_00718D40[4] = {
    (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0,
};

u32 D_006D6D00[16] = {
    (u32)func_005979B0, (u32)func_00598990, (u32)func_00599220,
    (u32)collision_proxy_set_policy_selected_flag,
    (u32)collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate,
    (u32)func_0059A800, (u32)collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate,
    (u32)func_0059B180, (u32)collision_proxy_set_auxiliary_work_bit_for_class_zero_selector_zero_candidate,
    (u32)play_proxy_center_sound, (u32)func_0059BBC0,
    (u32)collision_proxy_set_or_clear_auxiliary_bit_and_optionally_deactivate_candidate, (u32)func_0059BC20,
    (u32)func_0059BC30, 0x00000000U, 0x00000000U,
};

u32 D_006D6D40[8] = {
    (u32)func_00567390, (u32)collision_proxy_publish_room_grid_contact_after_facing_admission_candidate,
    (u32)func_0059BF30, (u32)func_0059BFC0, (u32)DoorZone_TouchPrompt,
    (u32)collision_proxy_mark_kind_zero_scene_slot_and_actor_transition_flag_candidate, (u32)func_0059C0B0,
    0x00000000U,
};

u32 D_007190A0[8] = {
    0x00000090U, 0x000A000AU, 0x00000090U, 0x00090009U, 0x00000090U, 0x003C003CU, 0x00000090U, 0x003B003BU,
};

u32 D_00719FB0[4] = {
    (u32)D_00719F30, (u32)D_00719F70, (u32)D_00719F30, (u32)D_00719F30,
};

u32 f2_D_0071A060[4] = {
    (u32)D_00719FC0, (u32)f2_D_0071A010, (u32)D_00719FC0, (u32)D_00719FC0,
};

u32 D_0071A090[4] = {
    (u32)D_0071A070, (u32)D_0071A080, (u32)D_0071A070, (u32)D_0071A070,
};

u32 D_0071A1E0[8] = {
    0x005B8520U, (u32)func_005B85D0, (u32)func_005B85D0, (u32)func_005B8710, (u32)func_005B88A0,
    (u32)func_005B88A0, (u32)func_005B8B20, (u32)func_005B8C80,
};

u32 D_0071A200[4] = {
    0x005B9310U, 0x005B9310U, (u32)func_005B9400, (u32)func_005B9640,
};

u32 D_0071A340[4] = {
    0x00000000U, 0x00000000U, 0x41700000U, 0x00000000U,
};

u32 D_0071A790[24] = {
    0x00000000U, 0x00000000U, 0x42100000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x41A00000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41900000U, 0x00000000U,
    0x00000000U, 0x40400000U, 0x00000000U, 0x00000000U, 0xC0E00000U, 0x00000000U, 0x00000000U, 0x40800000U,
};

u32 D_0071A980[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071ABB0[12] = {
    (u32)D_0071AA90, (u32)D_0071AAB0, (u32)D_0071AAD0, (u32)D_0071AAF0, (u32)D_0071AB10, (u32)D_0071AB30,
    (u32)D_0071AB50, (u32)D_0071AB70, (u32)D_0071AB90, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8B30[8] = {
    (u32)func_005C6CD0,
    (u32)start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u32)func_005C6DD0, (u32)func_005C7120, (u32)func_005C79B0, (u32)func_005C35C0,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u32)func_005C8220,
};

u32 D_0071AD00[40] = {
    0x01000102U, 0x0C010103U, 0x040D0003U, 0x01050E00U, 0x000000FFU, 0x00000000U, 0x01010203U, 0x05000204U,
    0x03060104U, 0x0000FF01U, 0x04010305U, 0x0E020006U, 0x00FF1010U, 0x00000000U, 0x03010306U, 0x05010004U,
    0x00FF0002U, 0x00000000U, 0x0300020CU, 0x1000030FU, 0x04140002U, 0x0000FF00U, 0x01001011U, 0x13000112U,
    0x00FF0002U, 0x00000000U, 0x01001D1EU, 0x2000011FU, 0x02270103U, 0x0000FF00U, 0x10113738U, 0x41101039U,
    0x00FF1012U, 0x00000000U, 0x00013B3DU, 0x3E01003CU, 0x00FF1010U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071ADA0[40] = {
    0x00249850U, (u32)D_0071AD00, (u32)D_0071AD18, 0x00249858U, (u32)D_0071AD28, (u32)D_0071AD38,
    (u32)D_0071AD48, 0x00249860U, 0x00249868U, 0x00249870U, 0x00249878U, (u32)D_0071AD58, 0x00249880U,
    0x00249888U, 0x00249890U, 0x00249898U, 0x002498A0U, (u32)D_0071AD68, 0x002498A8U, 0x002498B0U,
    0x002498B8U, 0x002498C0U, 0x002498C8U, 0x002498D0U, 0x002498D4U, 0x002498D8U, 0x002498E0U, 0x002498E8U,
    (u32)D_0071AD78, 0x002498F0U, 0x002498F8U, 0x00249900U, 0x00249908U, (u32)D_0071AD88, 0x00249910U,
    0x00249918U, 0x00249920U, 0x00249928U, 0x00000000U, 0x00000000U,
};

u32 D_0071AE60[12] = {
    0x00249930U, (u32)D_0071AE40, 0x00249938U, 0x00249940U, 0x00249948U, 0x00249950U, 0x00249958U,
    0x00249960U, 0x00249968U, 0x00249970U, 0x00249978U, 0x00000000U,
};

u32 D_0071AEB0[16] = {
    0x00249980U, 0x00249988U, 0x00249990U, 0x00249998U, 0x002499A0U, 0x002499A8U, (u32)D_0071AE90,
    0x002499B0U, (u32)D_0071AEA0, 0x002499B8U, 0x002499C0U, 0x002499C8U, 0x002499D0U, 0x002499D8U,
    0x00000000U, 0x00000000U,
};

u32 D_0071AF70[30] = {
    0x002499E0U, 0x002499E8U, (u32)D_0071AEF0, 0x002499F0U, 0x002499F8U, (u32)D_0071AF00, 0x00249A00U,
    0x00249A08U, (u32)D_0071AF10, 0x00249A10U, 0x00249A18U, 0x00249A20U, 0x00249A28U, (u32)D_0071AF28,
    0x00249A30U, (u32)D_0071AF40, 0x00249A38U, 0x00249A40U, 0x00249A48U, 0x00249A50U, (u32)D_0071AF58,
    0x00249A58U, 0x00249A60U, 0x00249A68U, 0x00249A70U, 0x00249A78U, 0x00249A80U, 0x00249A88U, 0x00000000U,
    0x00000000U,
};

u32 D_0071B690[72] = {
    0x00000039U, 0x002E0020U, 0x00200020U, 0x0000003AU, 0x01710020U, 0x00200020U, 0x0000003BU, 0x002E0240U,
    0x00200020U, 0x0000003CU, 0x01710240U, 0x00200020U, 0x0000003DU, 0x002E0040U, 0x00200200U, 0x0000003EU,
    0x01710040U, 0x00200200U, 0x0000003FU, 0x004E0020U, 0x01230240U, 0x00000031U, 0x002E0020U, 0x00200020U,
    0x00000032U, 0x01710020U, 0x00200020U, 0x00000033U, 0x002E0240U, 0x00200020U, 0x00000034U, 0x01710240U,
    0x00200020U, 0x00000035U, 0x004E0020U, 0x00610020U, 0x00000035U, 0x00AF0020U, 0x00610020U, 0x00000035U,
    0x01100020U, 0x00610020U, 0x01000035U, 0x004E0240U, 0x00610020U, 0x01000035U, 0x00AF0240U, 0x00610020U,
    0x01000035U, 0x01100240U, 0x00610020U, 0x00000037U, 0x002E0040U, 0x00200200U, 0x00000038U, 0x01710040U,
    0x00200200U, 0x0000006AU, 0x00150018U, 0x00200050U, 0x0000006BU, 0x00150218U, 0x00200050U, 0x0000006CU,
    0x00150068U, 0x002001B0U, 0x00000076U, 0x00400065U, 0x0010004EU, 0x00000076U, 0x00400169U, 0x0010004EU,
};

u32 D_0071C3E0[8] = {
    (u32)func_005D4860, (u32)func_005D4E30, (u32)func_005D6D30, (u32)func_005D79A0, (u32)func_005D7BF0,
    (u32)dispatch_step_5D7DE0, 0x00000000U, 0x00000000U,
};

u32 D_0071C400[20] = {
    (u32)func_005D4F40, (u32)func_005D50A0, (u32)func_005D5220, (u32)func_005D52A0, (u32)func_005D5340,
    (u32)func_005D5510, (u32)func_005D5590, (u32)func_005D5770, (u32)func_005D5890, (u32)func_005D5920,
    (u32)func_005D5DC0, (u32)f2_func_005D6060, (u32)func_005D6240, (u32)func_005D6320, (u32)func_005D6450,
    (u32)func_005D6720, (u32)func_005D67B0, (u32)func_005D6840, (u32)func_005D6BB0, 0x00000000U,
};

u32 D_0071C450[8] = {
    (u32)func_005D6DD0, (u32)func_005D6F60, (u32)func_005D7060, (u32)func_005D7170, (u32)Thing_RunDash,
    (u32)func_005D7540, (u32)Thing_RunStrike, (u32)func_005D7900,
};

u32 D_0071C470[8] = {
    (u32)hold_actor_hidden_until_scene_ready, (u32)func_005D7F70, (u32)func_005D80E0, (u32)func_005D8370,
    (u32)func_005D8620, (u32)func_005D89C0, (u32)func_005D8BC0, 0x00000000U,
};

u32 D_0071C490[4] = {
    0x4627F800U, 0x00000000U, 0x45548000U, 0x00000000U,
};

u32 D_0071C4B0[48] = {
    0x44638000U, 0x00000000U, 0x44C94000U, 0x4591A000U, 0x00000000U, 0x44D20000U, 0x00000000U, 0x41A00000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00320000U, 0xFFFFFF01U, 0x00000000U, 0x42700000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U,
};

u32 D_006DC3C0[4] = {
    0x00000010U, 0x00F600F6U, 0x00000010U, 0x00F400F4U,
};

u32 D_006DC420[4] = {
    0x00000020U, 0x012C012CU, 0x00000020U, 0x012D012DU,
};

u32 D_0071E390[16] = {
    0x00640000U, 0xFFFFFF00U, 0x42480000U, 0x42A00000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_0071E310,
    (u32)D_0071E350,
};

u32 D_0071E3D0[40] = {
    (u32)D_0071E390, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42C80000U, 0x0000000EU, 0x00000000U, 0xC2700000U, 0x00000000U, 0x43160000U, 0x00000004U, 0x00000000U,
    0xC2700000U, 0x00000000U, 0x43160000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x0000000EU, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x43480000U,
};

u32 D_0071ED30[296] = {
    (u32)func_00620210, (u32)actor_action_one_primary_states_01_02_priorities,
    (u32)actor_action_one_primary_states_01_02_priorities, (u32)actor_action_one_primary_state03_priorities,
    (u32)actor_action_one_primary_states_04_05_priorities,
    (u32)actor_action_one_primary_states_04_05_priorities, (u32)actor_action_one_primary_state06_priorities,
    (u32)actor_action_one_primary_states_07_08_priorities,
    (u32)actor_action_one_primary_states_07_08_priorities, (u32)func_00620E30,
    (u32)actor_action_one_primary_states_0a_0b, (u32)actor_action_one_primary_states_0a_0b,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)actor_action_one_primary_states_0f_10_34_priorities,
    (u32)actor_action_one_primary_states_0f_10_34_priorities, (u32)route_actor_by_stick, (u32)func_006A3F90,
    (u32)func_00620160, (u32)func_00620160, (u32)func_006210D0, (u32)func_006212A0, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)actor_action_one_primary_state1a_phase_gated_transition,
    (u32)func_00620110, (u32)func_00620110, (u32)actor_action_one_primary_state1d_to_1e_input_transition,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620120, (u32)func_00620120,
    (u32)func_00620110, (u32)func_006227C0, (u32)func_00620120, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)f2_func_006214C0,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620120, (u32)func_00620110, (u32)func_00620120,
    (u32)func_00620110, (u32)func_00620110, (u32)actor_action_one_primary_states_0f_10_34_priorities,
    (u32)func_00620110, (u32)func_00621630, (u32)func_00620110, (u32)func_00620120, (u32)func_006213F0,
    (u32)synthesize_f78_bit20_for_action_b2_and_probe_contact_transition_candidate, (u32)func_00620110,
    (u32)func_00604CA0, (u32)func_00620110, (u32)publish_action_cancel_marker,
    (u32)publish_action_cancel_marker, (u32)publish_action_cancel_marker, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620160, (u32)func_00620110, (u32)func_00620110, (u32)func_006217B0, (u32)func_006219E0,
    (u32)func_006219E0, (u32)f2_func_00621BA0, (u32)func_00621D50, (u32)func_00621D50, (u32)func_00621F30,
    (u32)func_006220F0, (u32)func_006220F0, (u32)func_006222E0, (u32)func_00622430, (u32)func_00622430,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00622570,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00604B00, (u32)func_00604B80, (u32)func_00620160, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00601D60, (u32)func_00601D70, (u32)func_00601D80, (u32)func_00601E60,
    (u32)func_00601E70, (u32)func_00601E80, (u32)func_00601EA0, (u32)func_00601EA0, (u32)func_00601EA0,
    (u32)preempt_actor_category_zero_control, (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate,
    (u32)preempt_actor_control_chain_or_select, (u32)preempt_actor_control_chain_or_select,
    (u32)preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate,
    (u32)preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (u32)preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate, (u32)func_00602590,
    (u32)func_006025A0, (u32)init_actor_frame_counts, (u32)func_00602600, (u32)func_00602610,
    (u32)func_00602810, (u32)func_00602860, (u32)func_0055BEF0, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_006028B0, (u32)func_006028C0, (u32)func_00602910, (u32)func_00602920,
    (u32)func_00602970, (u32)func_00602980, (u32)func_00602990, (u32)func_00602990,
    (u32)handle_zone_action_phase, (u32)handle_zone_action_phase, (u32)func_00602AC0, (u32)func_00602AC0,
    (u32)func_00602AC0, (u32)func_00602AC0, (u32)func_00620110, (u32)func_00620110, (u32)func_00602AD0,
    (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0,
    (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00620110,
    (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0,
    (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0,
    (u32)func_00620120, (u32)func_00603C10, (u32)func_00603ED0, (u32)func_00604230, (u32)func_00604240,
    (u32)func_00604250, (u32)func_00620110, (u32)func_00604720, (u32)func_00602AD0, (u32)func_006049E0,
    (u32)func_00604AC0, (u32)func_00604B40, (u32)func_00620110, (u32)check_virus_gauge_full,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window,
    (u32)func_0055BA30, (u32)func_0055BA40, (u32)func_0055BA50, (u32)func_0055BA60, (u32)func_0055BA70,
    (u32)func_0055BB50, (u32)func_0055BB60, (u32)func_0055BCA0, (u32)func_0055BCB0, (u32)func_0055BCC0,
    (u32)func_0055BED0, (u32)func_0055BEE0, (u32)func_00620110, (u32)func_00620110,
    (u32)consume_control_requests_then_choose_d0_d1_or_primary_three_state14, (u32)func_00620110,
    (u32)func_00620110, (u32)func_005582B0, (u32)func_00558300, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)tick_actor_cdd_metric_and_enter_d8,
    (u32)tick_actor_cdd_metric_and_enter_d9, (u32)func_0054D870, (u32)func_0054D880, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00602AD0, (u32)func_006025B0, (u32)func_0054D890, (u32)func_00601E90,
    (u32)func_006DEF60, 0x00000000U, 0x00000000U, 0x00140001U, 0xFF1CFF11U, 0x00000000U, 0xC1200000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00140001U, 0xFF1CFF10U, 0x00000000U, 0xC1200000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x41200000U, 0x41F00000U,
    0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x41F00000U, 0x00000013U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x41200000U, 0x42200000U,
    0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x42200000U, 0x00000013U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_0071F6F0[14] = {
    (u32)run_reaction_motion_steps, (u32)func_0062D0A0, (u32)func_0062D180, (u32)func_0062D320,
    (u32)func_0062D410, 0x00000000U, (u32)func_0062D590, (u32)func_0062D730, (u32)func_0062D980,
    0x00000000U, 0x0EA61770U, 0xE8900006U, 0x0006F15AU, 0x00000000U,
};

u32 D_0071F920[4] = {
    (u32)D_0071F900, (u32)D_0071F900, (u32)D_0071F910, 0x00000000U,
};

u32 D_006DEC90[16] = {
    (u32)func_00640860, (u32)func_006200B0, (u32)func_00554C20, (u32)func_00567840, (u32)func_00640860,
    (u32)func_00567D90, (u32)func_00640860, (u32)func_00640860, (u32)func_00640860, (u32)func_00640860,
    (u32)func_00640860, (u32)func_00640860, (u32)func_00640860, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071FFB0[20] = {
    0x0064D600U, (u32)Char_StepAim, (u32)Char_StepFire, (u32)func_0064E5B0, (u32)Char_StepUseItem,
    (u32)Char_StepAimTurnNeg, (u32)Char_StepAimTurnPos, (u32)Char_StepShotEnd, (u32)Char_StepAimMotion,
    (u32)Char_StepAimBlend, (u32)Char_StepAimAtTarget, (u32)func_006502D0, (u32)Char_StepBurstFire,
    (u32)func_00650B80, (u32)func_0064E5B0, (u32)func_00651290, (u32)func_00651290,
    (u32)actor_action_two_state11, (u32)func_006502D0, (u32)func_006516C0,
};

u32 f2_D_00720000[36] = {
    (u32)func_006516C0, (u32)func_00652080, 0x006408A0U, 0x006408A0U, 0x006408A0U, 0x006408A0U, 0x006408A0U,
    0x006408A0U, 0x006408A0U, 0x006408A0U, (u32)func_0060CF10,
    (u32)actor_action_two_state15_descriptor_hold, (u32)func_0060D400, (u32)func_0060D7E0,
    (u32)actor_action_two_state18_frame16, (u32)actor_action_two_state19_short, (u32)f2_func_0060DD80,
    (u32)actor_action_two_state1b, 0x006408A0U, 0x006408A0U, (u32)func_0060CF10,
    (u32)actor_action_two_state15_descriptor_hold, (u32)func_0060D400, (u32)func_0060D7E0,
    (u32)actor_action_two_state18_frame16, (u32)actor_action_two_state19_short, (u32)func_0060E340,
    (u32)actor_action_two_state1b, 0x006408A0U, 0x006408A0U, (u32)func_00651A50, 0x006408A0U, 0x006408A0U,
    0x006408A0U, 0x006408A0U, 0x00000000U,
};

u32 D_00720090[4] = {
    (u32)func_006537A0, (u32)func_006538F0, (u32)func_00653900, (u32)func_00653E60,
};

u32 D_00720110[8] = {
    (u32)func_006544C0, (u32)func_00654900, (u32)func_00656420, (u32)func_00656FE0, (u32)func_00657680,
    (u32)func_00658000, 0x00000000U, 0x00000000U,
};

u32 f2_D_00720130[16] = {
    (u32)func_00654A80, (u32)func_00654B50, (u32)func_00654D70, (u32)func_00654FD0, (u32)func_00655070,
    (u32)func_00655440, (u32)func_00655440, (u32)func_006555E0, (u32)func_00655A30, (u32)func_00655D20,
    (u32)func_00655F50, (u32)func_00656080, (u32)func_00656080, (u32)func_006561C0, (u32)func_006562A0,
    0x00000000U,
};

u32 D_00720170[8] = {
    (u32)func_00656530, (u32)f2_func_006567C0, (u32)func_00654FD0, (u32)func_00656BF0,
    (u32)f2_func_00656CA0, (u32)func_00656E00, (u32)func_00656EC0, 0x00000000U,
};

u32 D_00720190[8] = {
    (u32)func_00657120, (u32)func_006571B0, (u32)func_00657410, (u32)func_006574B0, (u32)f2_func_00657550,
    (u32)func_006571B0, (u32)func_006575E0, 0x00000000U,
};

u32 D_007201B0[8] = {
    (u32)func_006577B0, (u32)f2_func_006578A0, (u32)func_00657A80, (u32)func_00657BE0, (u32)func_00657D70,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007201D0[12] = {
    (u32)func_006580D0, (u32)func_006582F0, (u32)func_00658550, (u32)func_006586C0, (u32)func_00658700,
    0x00000000U, 0x05DC07D0U, 0xF8300006U, 0x0006FA24U, 0x00000000U, 0x44F3C000U, 0x45098000U,
};

u32 D_00720210[28] = {
    0x43480000U, 0x43480000U, 0x43C80000U, 0x44160000U, 0x442F0000U, 0x44898000U, 0x00000000U, 0x00000000U,
    0xC0A00000U, 0x00000000U, (u32)func_00658B00, (u32)func_00658B50, (u32)func_00658BA0, 0x00000000U,
    (u32)func_00658CF0, (u32)func_00658DD0, (u32)func_00658F80, 0x00000000U, (u32)func_006595B0,
    (u32)func_006597A0, (u32)func_00659990, 0x00000000U, 0x3F99999AU, 0x40000000U, 0x3F800000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_00720940[4] = {
    (u32)D_00720840, (u32)D_00720880, (u32)D_007208C0, (u32)D_00720900,
};

u32 D_007209F0[4] = {
    (u32)D_00720950, (u32)D_00720980, (u32)f2_D_007209B0, 0x00000000U,
};

u32 D_00720A40[4] = {
    (u32)D_00720A00, (u32)D_00720A10, (u32)D_00720A20, (u32)D_00720A30,
};

u32 D_00720CC0[12] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, (u32)D_00720C20, (u32)D_00720C70,
};

u32 D_00720CF0[4] = {
    (u32)D_00720CC0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007211B0[4] = {
    (u32)D_00721030, (u32)D_00721070, (u32)D_007210B0, (u32)D_007210F0,
};

u32 D_007211C0[4] = {
    (u32)D_00721130, (u32)D_00721170, 0x00000000U, 0x00000000U,
};

u32 D_00721230[4] = {
    (u32)D_007211D0, (u32)D_007211F0, (u32)D_00721210, 0x00000000U,
};

u32 D_00724130[4] = {
    (u32)D_007240C0, 0x007240C0U, 0x007240C0U, 0x007240C0U,
};

u32 D_00725430[16] = {
    0x0004000AU, 0x00080006U, 0x00040012U, 0x00040004U, 0x000A0008U, 0x00060004U, 0x00120004U, 0x00040004U,
    0x00080006U, 0x0004000AU, 0x00040004U, 0x00040012U, 0x00060004U, 0x000A0008U, 0x00040004U, 0x00120004U,
};

u32 D_007254F0[16] = {
    0x00010004U, 0x00050006U, 0x00070000U, 0x0001000FU, 0x00000007U, 0x00040005U, 0x00060001U, 0x000F0001U,
    0x000F0006U, 0x00070004U, 0x00050001U, 0x00000001U, 0x00010005U, 0x00060007U, 0x0004000FU, 0x00010000U,
};

u32 D_006E3850[4] = {
    (u32)D_00725430, (u32)D_00725470, (u32)D_007254B0, (u32)D_007254F0,
};

u32 D_006E3870[432] = {
    (u32)func_0066C200, (u32)Scr_LoopStart, (u32)func_0066C270, (u32)Scr_Skip, (u32)Scr_Sleep,
    (u32)func_0066C340, (u32)func_0066C200, (u32)f2_func_0066C3E0, (u32)Scr_IfEventFlag, (u32)func_0066C200,
    (u32)func_0066C520, (u32)Scr_FlagOp, (u32)Scr_SetFlag, (u32)Scr_NextRoutineAndYield, (u32)func_0066C200,
    (u32)func_0066C200, (u32)Scr_CameraOn, (u32)Scr_CameraOff, (u32)Scr_AllCamerasOn,
    (u32)script_op_sequence_parameter_adapter, (u32)script_op_condition_sequence_state_four,
    (u32)Scr_ReleaseCamera, (u32)func_0066C950, (u32)Scr_IfCamera, (u32)func_0066CA50, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066CAD0, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066CAF0,
    (u32)func_0066CB10, (u32)Scr_AllLightsOn, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066CB70, (u32)func_0066CB90, (u32)func_0066CBB0,
    (u32)func_0066CBD0, (u32)Scr_IfItemTaken, (u32)f2_func_0066CC60, (u32)Scr_IfItemCount,
    (u32)func_0066CDF0, (u32)func_0066CE20, (u32)func_0066CF40, (u32)func_0066D090, (u32)func_0066D180,
    (u32)func_0066D2C0, (u32)func_0066D420, (u32)func_0066D4F0, (u32)func_0066D590, (u32)Scr_FlagWordSet,
    (u32)Scr_FlagWordClear, (u32)Scr_FlagWordSetTold, (u32)Scr_FlagWordClearTold, (u32)func_0066D6F0,
    (u32)Scr_SetOption, (u32)script_op_three_argument_message_adapter,
    (u32)script_op_condition_predicate_nonzero, (u32)script_op_condition_predicate_equals_one,
    (u32)func_0066D8C0, (u32)func_0065C570, (u32)script_op_set_type_one_packed_parameter,
    (u32)func_0066DAC0, (u32)script_op_condition_halfword_mask, (u32)func_0066DB80, (u32)func_0066C200,
    (u32)script_op_set_type_zero_two_word6c, (u32)script_op_set_type_one_halfword86, (u32)func_0065C830,
    (u32)func_0065C8F0, (u32)func_0065C9A0, (u32)Scr_SetExamine, (u32)Scr_ResetExamine,
    (u32)script_op_restart_type_five_byte_parameter_candidate, (u32)script_op_enable_type_three_four_odd,
    (u32)script_op_disable_type_three_four_odd, (u32)func_0066E210, (u32)func_0065CD90, (u32)func_0065CDF0,
    (u32)func_0065CE50, (u32)func_0065CED0, (u32)Scr_SetDoorLock, (u32)func_0066E470, (u32)f2_func_0066E500,
    (u32)Scr_MessageF2, (u32)script_op_select_paired_control_action, (u32)func_0066E6D0,
    (u32)script_op_store_global_byte_4b9d17, (u32)func_0066C200, (u32)func_0066E730, (u32)func_0066E770,
    (u32)func_0066E800, (u32)func_0066E940, (u32)script_op_raise_global_request_4bae30, (u32)func_0066E9B0,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)Scr_PlayMusic,
    (u32)script_op_call_1ae190_zero, (u32)func_0065D640, (u32)func_0066EC20,
    (u32)script_op_create_callback_task_5d93f0, (u32)func_0066EB50, (u32)func_0066EB80, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)script_op_set_record32_flag1, (u32)script_op_clear_record32_flag1,
    (u32)script_op_object_create_default_adapter, (u32)script_op_object_release_and_notify,
    (u32)script_op_object_action_adapter_6844c0, (u32)func_0066F2A0, (u32)func_0066F2C0,
    (u32)script_op_insert_object_halfword_pair, (u32)script_op_remove_object_pairs_all_rows,
    (u32)script_op_remove_object_pairs_row, (u32)Scr_PlaceNpc, (u32)script_op_object_position_adapter,
    (u32)script_op_object_flags_40000000, (u32)script_op_object_flags_40000008,
    (u32)script_op_object_flags_select_high_bit, (u32)func_0066EF40, (u32)func_0066EF90, (u32)func_0066C200,
    (u32)script_op_create_callback_task_5d8850, (u32)script_op_store_global_word_49f784, (u32)func_0066C200,
    (u32)script_op_create_resource_callback_task_6b7000, (u32)script_op_create_linked_task_type_five,
    (u32)func_0066F780, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)script_op_set_global_mask_bit_4b9d0c,
    (u32)script_op_clear_global_mask_bit_4b9d0c, (u32)script_op_set_global_mask_all,
    (u32)script_op_clear_global_mask_all, (u32)Scr_SetEnemyGroupGone,
    (u32)script_op_clear_extended_flag_bit, (u32)func_0066FA80, (u32)func_0066FAA0,
    (u32)script_op_set_scaled_parameters, (u32)func_0066FC30, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066FC50,
    (u32)func_0066FC90, (u32)func_0066FCD0, (u32)func_0066FD10, (u32)script_op_adjust_actor_matrix,
    (u32)Scr_SetActorState, (u32)func_0066C200, (u32)script_op_condition_strided_halfword,
    (u32)func_0066FFF0, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_006700C0, (u32)func_006700E0,
    (u32)func_00670100, (u32)func_006701C0, (u32)script_op_set_grid_object_pos, (u32)func_00670380,
    (u32)f2_func_00670410, (u32)func_006704A0, (u32)func_00670530, (u32)func_006705C0, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)Scr_StartEvent, (u32)Scr_SetupEvent, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)script_op_condition_flag_bank_4b9a80, (u32)Scr_Else, (u32)func_006709C0, (u32)Scr_IfFlagB,
    (u32)Scr_SetFlagByZone, (u32)script_op_store_session_counter,
    (u32)script_op_condition_consume_session_counter, (u32)Scr_IfKindInGame, (u32)func_00670F30,
    (u32)Scr_IfFlagAB, (u32)script_op_condition_alternate_flag_transition_pair, (u32)Scr_IfDifficulty,
    (u32)script_op_condition_byte_index_flag_bank, (u32)func_00671410, (u32)f2_func_00671430,
    (u32)func_00671450, (u32)script_op_set_linked_actor_halfword66,
    (u32)script_op_set_strided_halfword_bank, (u32)script_op_clear_strided_halfword_bank,
    (u32)func_0065FF50, (u32)func_00671690, (u32)func_006716B0, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_00671710, (u32)script_op_enable_records_matching_words,
    (u32)script_op_duplicate_byte_adapter_63f370, (u32)func_00671810,
    (u32)script_op_enable_typed_linked_records, (u32)script_op_disable_typed_linked_records,
    (u32)func_00671BD0, (u32)script_op_set_type_four_word68, (u32)func_00671D00, (u32)func_00671D60,
    (u32)script_op_set_global_byte_4bae89_bit1, (u32)func_00671DE0, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)Scr_SetVar, (u32)script_op_add_counter_four,
    (u32)script_op_subtract_counter_four, (u32)script_op_condition_counter_four_unsigned_compare,
    (u32)Scr_ClearVars, (u32)func_006720D0, (u32)func_00672100, (u32)func_00672150, (u32)func_00672180,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)Scr_TimerOn, (u32)Scr_TimerOff,
    (u32)script_op_change_global_byte, (u32)func_00672240, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)script_op_set_type_five_indexed_halfword, (u32)func_006723F0,
    (u32)script_op_halfword_adapter_570120, (u32)ScriptOp_DrawTickTimer, (u32)func_00660F70,
    (u32)script_op_random_filtered_type_five, (u32)script_op_restart_type_five_with_byte6e,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)script_op_store_banked_halfword_4ba420, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)Scr_IfPlayerInRoom, (u32)Scr_IfAllPlayersInRoom,
    (u32)func_00672E50, (u32)func_00672F50, (u32)func_0066C200, (u32)Scr_IfOurKind, (u32)Scr_IfPlayerTestF2,
    (u32)Scr_SetFlagWhenInZone, (u32)func_00673670, (u32)func_006736A0, (u32)func_00673770,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_00673870, (u32)func_0066C200, (u32)func_0066C200, (u32)script_op_arm_type35_records,
    (u32)func_00673A60, (u32)script_op_clear_flag, (u32)func_00673B40, (u32)Scr_SetFlagWhenEnemiesInZone,
    (u32)script_op_update_matching_scene_record_transform, (u32)func_0066C200, (u32)func_00673B70,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)f2_func_00673DB0, (u32)func_00673EA0, (u32)func_00673ED0, (u32)func_00673FC0,
    (u32)script_op_resource_two_halfword_adapter, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_00674190, (u32)func_006741B0, (u32)f2_func_00674260, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)script_op_condition_session_mode_zero, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_00674360, (u32)func_00674380, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
    (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200, (u32)func_0066C200,
};

u32 D_00726E30[4] = {
    (u32)func_00689F20, (u32)func_00689F20, (u32)func_00689F20, (u32)func_00689F20,
};

u32 D_00728B00[12] = {
    (u32)D_00728780, (u32)D_007287D0, (u32)D_00728820, (u32)D_00728870, (u32)D_007288C0, (u32)D_00728910,
    (u32)D_00728960, (u32)D_007289B0, (u32)D_00728A00, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728E20[12] = {
    (u32)D_00728B30, (u32)D_00728B80, (u32)D_00728BD0, (u32)D_00728C20, (u32)D_00728C70, (u32)D_00728CC0,
    (u32)D_00728D10, (u32)D_00728D60, (u32)D_00728DB0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007293E0[12] = {
    0x41600000U, 0x41D00000U, 0x41400000U, 0x41C00000U, 0x41F00000U, 0x42200000U, 0x00249E40U,
    (u32)D_007293E0, 0x00249E48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7C30[8] = {
    (u32)D_0071A9D0, (u32)D_00718990, (u32)D_00718A50, (u32)D_00718B10, (u32)D_00718BD0, (u32)D_0071ABE0,
    (u32)D_00718C90, (u32)D_00718D50,
};

u32 D_006E7C50[8] = {
    (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071ABB0,
    (u32)D_0071ABB0, (u32)D_0071ABB0,
};

u32 D_006E7C70[8] = {
    (u32)D_0071A870, (u32)D_00718980, (u32)D_00718A40, (u32)f2_D_00718B00, (u32)D_00718BC0, (u32)D_0071AA80,
    (u32)D_00718C80, (u32)D_00718D40,
};

u32 D_0072FE90[28] = {
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FDE0, (u32)D_0072FDE0, 0x00000000U, 0x00000000U,
    (u32)D_0072FE60, (u32)D_0072FE50, (u32)D_0072FDF0, (u32)D_0072FE40, (u32)D_0072FE00, (u32)D_0072FE20,
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FE90, 0x00249F40U, 0x00249F48U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U,
};

u32 D_007308B0[16] = {
    (u32)D_00730750, 0x0000000AU, (u32)D_00730780, 0x0000000AU, (u32)D_007307B0, 0x0000000AU,
    (u32)D_007307E0, 0x00000008U, (u32)D_00730800, 0x0000000AU, (u32)D_00730830, 0x0000000AU,
    (u32)D_00730860, 0x0000000AU, (u32)D_00730890, 0x00000008U,
};

u32 D_00730A10[16] = {
    (u32)D_007308F0, 0x00000006U, (u32)D_00730910, 0x00000008U, (u32)D_00730930, 0x00000008U,
    (u32)D_00730950, 0x00000008U, (u32)D_00730970, 0x00000008U, (u32)D_00730990, 0x0000000AU,
    (u32)D_007309C0, 0x0000000AU, (u32)D_007309F0, 0x00000006U,
};

u32 D_006EFA60[16] = {
    0x00000000U, (u32)D_007308B0, 0x00000000U, 0x00000000U, (u32)D_00730A10, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_007327A0[12] = {
    (u32)D_00732720, 0x00000004U, (u32)D_00732740, 0x00000004U, (u32)D_00732760, 0x00000004U, 0x00000000U,
    0x00000000U, (u32)D_00732780, 0x00000004U, 0x00000000U, 0x00000000U,
};

u32 D_0073C500[8] = {
    (u32)D_0073C4B0, (u32)D_0073C4C0, (u32)D_0073C4D0, (u32)D_0073C4E0, (u32)D_0073C4F0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073E250[4] = {
    (u32)D_0073E220, (u32)D_0073E230, (u32)D_0073E240, 0x00000000U,
};

u32 D_0073E340[24] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0024A090U, 0x0024A098U, (u32)D_0073E340,
    0x0024A0A0U, 0x0024A0A8U, 0x00000000U, 0x04050403U, 0x06080603U, 0x000000FFU, 0x00000000U, 0x19181718U,
    0x1B1C1B18U, 0x00FF1B1EU, 0x00000000U, 0x19181718U, 0x1B1E1B18U, 0x000000FFU, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0073E430[12] = {
    (u32)D_0073E3E0, (u32)D_0073E3F8, 0x0024A0E8U, (u32)D_0073E408, (u32)D_0073E418, 0x0024A0F0U,
    0x3A363836U, 0x37363A39U, 0x000000FFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0073E460[4] = {
    0x00000000U, 0x0024A0E0U, (u32)D_0073E430, 0x0024A100U,
};

u32 D_0073E4B0[16] = {
    (u32)D_0073E470, 0x0024A108U, 0x0024A110U, (u32)D_0073E480, (u32)D_0073E490, 0x00000000U, 0x1F201E20U,
    0x271E1D1EU, 0x00FF1F1EU, 0x00000000U, (u32)D_0073E4C8, 0x0024A118U, 0x0024A120U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073E4F0[12] = {
    0x00000000U, (u32)D_0073E4B0, (u32)D_0073E4D8, 0x0024A130U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x0C070907U, 0x0A070B07U, 0x000000FFU, 0x00000000U,
};

u32 D_0073E590[16] = {
    (u32)D_0073E570, (u32)D_0073E580, 0x0024A170U, 0x0024A178U, 0x0024A180U, 0x00000000U, 0x00000000U,
    0x00000000U, (u32)D_0073E590, 0x00000000U, 0x00000000U, 0x0024A188U, 0x0024A198U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006FD570[44] = {
    (u32)D_00766B20, 0x0024A0B0U, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_0073E4F0, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E520, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E550, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E5A8, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E3A0,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E5B8, (u32)D_0073E460,
    (u32)D_00766B20, (u32)D_00766B20,
};

u32 D_0073E780[4] = {
    (u32)func_006B2F00, (u32)func_006B2F30, (u32)func_006B3010, 0x00000000U,
};

u32 D_0073F160[4] = {
    (u32)func_006B4D50, (u32)func_006B4F70, (u32)func_006B5120, (u32)f2_func_006B5330,
};

u32 D_0073F170[8] = {
    (u32)initialize_actor_6d75d0_variant_three, (u32)initialize_actor_6d75d0_variant_three,
    (u32)func_006B4F30, (u32)func_006B4F40, (u32)initialize_actor_6d75d0_variant_three, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073F190[8] = {
    (u32)func_006B5390, (u32)func_006B5390, (u32)func_006B4FE0, (u32)func_006B50A0, (u32)func_006B5390,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0073F1B0[8] = {
    (u32)func_006B5390, (u32)func_006B5390, 0x006B5150U, 0x006B5150U, (u32)func_006B5390, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073F1D0[24] = {
    (u32)func_006B5390, (u32)func_006B5390, 0x006B5360U, 0x006B5360U, (u32)func_006B5390, 0x00000000U,
    0x00000000U, 0x00000000U, 0x001E0000U, 0xFFFFFF00U, 0x00000000U, 0x41F00000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073F290[16] = {
    0x00000000U, 0x42960000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, (u32)D_0073F230, (u32)D_0073F260, (u32)D_0073F290, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_00740980[36] = {
    0x01440200U, 0x00580058U, 0x00000000U, 0x00100010U, 0xFFFFFF00U, 0x80FFFFFFU, 0x00000700U, 0x00000000U,
    0x00000000U, 0x01460202U, 0x00540054U, 0x00000000U, 0x00400040U, 0xFFFFFF00U, 0x19B0A199U, 0x00000802U,
    0x00030000U, 0x00000000U, 0x0150020CU, 0x000A000AU, 0x00000000U, 0x00200020U, 0xFFFFFF00U, 0x80FFFFFFU,
    0x00000203U, 0x01030000U, 0x00000000U, 0x01440200U, 0x00580058U, 0x00000000U, 0x00100010U, 0xFFFFFF00U,
    0x80FFFFFFU, 0x00000700U, 0x00000000U, 0x00000000U,
};

u32 D_006FFEB0[8] = {
    (u32)func_005C6CD0,
    (u32)start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u32)func_005C6DD0, (u32)func_005C7120, (u32)func_005C79B0, (u32)func_005C35C0,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate, 0x00000000U,
};

u32 D_0074CAF0[56] = {
    (u32)D_0074C9F0, (u32)D_0074CA30, (u32)D_0074CA70, (u32)D_0074CAB0, 0x00000000U, 0x42480000U,
    0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42480000U, 0x00000002U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x42200000U, 0x00000012U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x42480000U, 0x0000000EU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42480000U,
    0x00000002U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41F00000U, 0x00000014U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x42340000U, 0x00000011U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0074CC00[4] = {
    (u32)D_0074CBD0, (u32)D_0074CBE0, (u32)D_0074CBF0, 0x00000000U,
};

u32 D_00708490[864] = {
    (u32)func_0066C200, 0x00000000U, (u32)Scr_LoopStart, 0x00000000U, (u32)func_0066C270, 0x00000000U,
    (u32)Scr_Skip, 0x00000000U, (u32)Scr_Sleep, 0x00000000U, (u32)func_0066C340, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)f2_func_0066C3E0, 0x00000000U, (u32)Scr_IfEventFlag, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C520, 0x00000000U, (u32)script_op_route_global,
    0x00010001U, (u32)script_op_route_second_context, 0x00010001U, (u32)Scr_NextRoutineAndYield,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)Scr_CameraOn,
    0x00010101U, (u32)Scr_CameraOff, 0x00010101U, (u32)Scr_AllCamerasOn, 0x00010101U,
    (u32)script_op_sequence_parameter_adapter, 0x00010101U, (u32)script_op_condition_sequence_state_four,
    0x00010101U, (u32)Scr_ReleaseCamera, 0x00010101U, (u32)func_0066C950, 0x00010101U, (u32)Scr_IfCamera,
    0x00010001U, (u32)func_0066CA50, 0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066CAD0,
    0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066CAF0,
    0x00010101U, (u32)func_0066CB10, 0x00010101U, (u32)Scr_AllLightsOn, 0x00010101U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066CB70, 0x00010101U, (u32)func_0066CB90, 0x00010101U, (u32)func_0066CBB0,
    0x00010101U, (u32)func_0066CBD0, 0x00010101U, (u32)Scr_IfItemTaken, 0x00010101U, (u32)f2_func_0066CC60,
    0x00010101U, (u32)Scr_IfItemCount, 0x00010101U, (u32)func_0066CDF0, 0x00010101U, (u32)func_0066CE20,
    0x00010101U, (u32)func_0066CF40, 0x00010101U, (u32)func_0066D090, 0x00010101U, (u32)func_0066D180,
    0x00010101U, (u32)func_0066D2C0, 0x00010101U, (u32)func_0066D420, 0x00010101U, (u32)func_0066D4F0,
    0x00010101U, (u32)func_0066D590, 0x00010101U, (u32)Scr_FlagWordSet, 0x00000100U, (u32)Scr_FlagWordClear,
    0x00000100U, (u32)Scr_FlagWordSetTold, 0x00000100U, (u32)Scr_FlagWordClearTold, 0x00000100U,
    (u32)func_0066D6F0, 0x00000100U, (u32)Scr_SetOption, 0x00010101U,
    (u32)script_op_three_argument_message_adapter, 0x00010101U, (u32)script_op_condition_predicate_nonzero,
    0x00010101U, (u32)script_op_condition_predicate_equals_one, 0x00010101U, (u32)func_0066D8C0,
    0x00010101U, (u32)func_0065C570, 0x00010101U, (u32)script_op_set_type_one_packed_parameter, 0x00010101U,
    (u32)func_0066DAC0, 0x00000100U, (u32)script_op_condition_halfword_mask, 0x00000100U,
    (u32)func_0066DB80, 0x00000100U, (u32)func_0066C200, 0x00000000U, (u32)func_006CDA90, 0x00000100U,
    (u32)script_op_set_type_one_halfword86, 0x00010101U, (u32)func_006CDC00, 0x00000100U,
    (u32)func_006CDD80, 0x00000100U, (u32)script_op_set_zone_value, 0x00000100U, (u32)Scr_SetExamine,
    0x00010101U, (u32)Scr_ResetExamine, 0x00010101U,
    (u32)script_op_restart_type_five_byte_parameter_candidate, 0x00010101U, (u32)func_006CDFF0, 0x00000100U,
    (u32)script_op_disarm_switch_zones_b, 0x00000100U, (u32)func_006CE2C0, 0x00000100U,
    (u32)script_op_arm_zones_1, 0x00000100U, (u32)script_op_disarm_zones_1, 0x00000100U,
    (u32)script_op_arm_zones_0_2, 0x00000100U, (u32)script_op_disarm_zones_0_2, 0x00000100U,
    (u32)Scr_SetDoorLock, 0x00010101U, (u32)func_0066E470, 0x00000100U, (u32)f2_func_0066E500, 0x00000100U,
    (u32)Scr_MessageF2, 0x00000100U, (u32)script_op_select_paired_control_action, 0x00000100U,
    (u32)func_0066E6D0, 0x00000100U, (u32)script_op_store_global_byte_4b9d17, 0x00000100U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066E730, 0x00000100U, (u32)func_0066E770, 0x00000100U,
    (u32)func_0066E800, 0x00000100U, (u32)func_0066E940, 0x00000100U,
    (u32)script_op_raise_global_request_4bae30, 0x00000100U, (u32)func_0066E9B0, 0x00010101U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)Scr_PlayMusic, 0x00010101U, (u32)script_op_call_1ae190_zero, 0x00010101U, (u32)func_0065D640,
    0x00010101U, (u32)func_0066EC20, 0x00010101U, (u32)script_op_create_callback_task_5d93f0, 0x00010101U,
    (u32)func_0066EB50, 0x00000100U, (u32)func_0066EB80, 0x00000100U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_set_record32_flag1, 0x00010101U, (u32)script_op_clear_record32_flag1, 0x00010101U,
    (u32)script_op_object_create_default_adapter, 0x00010101U, (u32)script_op_object_release_and_notify,
    0x00010101U, (u32)script_op_object_action_adapter_6844c0, 0x00010101U, (u32)func_0066F2A0, 0x00010101U,
    (u32)func_0066F2C0, 0x00010101U, (u32)script_op_insert_object_halfword_pair, 0x00010101U,
    (u32)script_op_remove_object_pairs_all_rows, 0x00010101U, (u32)script_op_remove_object_pairs_row,
    0x00010101U, (u32)Scr_PlaceNpc, 0x00010101U, (u32)script_op_object_position_adapter, 0x00010101U,
    (u32)script_op_object_flags_40000000, 0x00010101U, (u32)script_op_object_flags_40000008, 0x00010101U,
    (u32)script_op_object_flags_select_high_bit, 0x00010101U, (u32)func_0066EF40, 0x00010101U,
    (u32)func_0066EF90, 0x00010101U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_create_callback_task_5d8850, 0x00010101U, (u32)script_op_store_global_word_49f784,
    0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)script_op_create_resource_callback_task_6b7000,
    0x00010101U, (u32)script_op_create_linked_task_type_five, 0x00010101U,
    (u32)script_op_start_actor_callback, 0x00010001U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_set_global_mask_bit_4b9d0c, 0x00010101U, (u32)script_op_clear_global_mask_bit_4b9d0c,
    0x00010101U, (u32)script_op_set_global_mask_all, 0x00010101U, (u32)script_op_clear_global_mask_all,
    0x00010101U, (u32)Scr_SetEnemyGroupGone, 0x00010101U, (u32)script_op_clear_extended_flag_bit,
    0x00010101U, (u32)func_0066FA80, 0x00010101U, (u32)func_0066FAA0, 0x00010101U,
    (u32)script_op_set_scaled_parameters, 0x00010101U, (u32)func_0066FC30, 0x00010101U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066FC50,
    0x00010101U, (u32)func_0066FC90, 0x00010101U, (u32)func_0066FCD0, 0x00010101U, (u32)func_0066FD10,
    0x00010101U, (u32)script_op_adjust_actor_matrix, 0x00010101U, (u32)Scr_SetActorState, 0x00010101U,
    (u32)func_0066C200, 0x00000000U, (u32)script_op_condition_strided_halfword, 0x00010101U,
    (u32)func_0066FFF0, 0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_006700C0, 0x00010101U,
    (u32)func_006700E0, 0x00010101U, (u32)func_00670100, 0x00010101U, (u32)func_006701C0, 0x00010101U,
    (u32)script_op_set_grid_object_pos, 0x00010101U, (u32)func_00670380, 0x00010101U, (u32)f2_func_00670410,
    0x00010101U, (u32)func_006704A0, 0x00010101U, (u32)func_00670530, 0x00010101U, (u32)func_006705C0,
    0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)Scr_StartEvent, 0x00010001U, (u32)Scr_SetupEvent, 0x00010001U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)script_op_e3_condition_first_context, 0x00000000U,
    (u32)Scr_Else, 0x00000000U, (u32)func_006709C0, 0x00000000U, (u32)Scr_IfFlagB, 0x00000000U,
    (u32)Scr_SetFlagByZone, 0x00010001U, (u32)script_op_store_session_counter, 0x00000000U,
    (u32)script_op_condition_consume_session_counter, 0x00000000U, (u32)Scr_IfKindInGame, 0x00000000U,
    (u32)func_00670F30, 0x00000000U, (u32)Scr_IfFlagAB, 0x00000000U, (u32)script_op_ed_condition_first_flag,
    0x00000000U, (u32)Scr_IfDifficulty, 0x00000000U, (u32)script_op_ef_condition_second_context,
    0x00000000U, (u32)script_op_f0_clear_room_mask_byte, 0x00000100U, (u32)script_op_f1_set_room_mask_byte,
    0x00000100U, (u32)func_00671450, 0x00000100U, (u32)script_op_f3_set_scene_half_66, 0x00000100U,
    (u32)script_op_set_strided_halfword_bank, 0x00000100U, (u32)script_op_clear_strided_halfword_bank,
    0x00000100U, (u32)script_op_f6_activate_category_d_scene, 0x00000100U, (u32)func_00671690, 0x00010101U,
    (u32)func_006D8C10, 0x00000100U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_00671710, 0x00010001U,
    (u32)script_op_enable_records_matching_words, 0x00010101U, (u32)script_op_duplicate_byte_adapter_63f370,
    0x00010101U, (u32)func_00671810, 0x00010101U, (u32)func_006CEB20, 0x00000100U, (u32)func_006CEDB0,
    0x00000100U, (u32)func_00671BD0, 0x00000000U, (u32)script_op_set_type_four_word68, 0x00010101U,
    (u32)func_00671D00, 0x00010101U, (u32)func_00671D60, 0x00010001U,
    (u32)script_op_set_global_byte_4bae89_bit1, 0x00010101U, (u32)func_00671DE0, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)Scr_SetVar, 0x00000100U, (u32)script_op_add_counter_four,
    0x00000100U, (u32)script_op_subtract_counter_four, 0x00000100U,
    (u32)script_op_condition_counter_four_unsigned_compare, 0x00000100U, (u32)Scr_ClearVars, 0x00000100U,
    (u32)func_006720D0, 0x00000100U, (u32)func_00672100, 0x00000100U, (u32)func_00672150, 0x00000100U,
    (u32)func_00672180, 0x00000100U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)Scr_TimerOn, 0x00010101U,
    (u32)Scr_TimerOff, 0x00010101U, (u32)script_op_change_global_byte, 0x00010101U, (u32)func_00672240,
    0x00010101U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)script_op_set_type_five_indexed_halfword, 0x00010101U, (u32)func_006723F0,
    0x00010101U, (u32)script_op_halfword_adapter_570120, 0x00010101U, (u32)ScriptOp_DrawTickTimer,
    0x00010101U, (u32)func_00660F70, 0x00010101U, (u32)script_op_random_filtered_type_five, 0x00010101U,
    (u32)script_op_restart_type_five_with_byte6e, 0x00010101U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_store_banked_halfword_4ba420, 0x00010101U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)Scr_IfPlayerInRoom, 0x00000100U,
    (u32)Scr_IfAllPlayersInRoom, 0x00000100U, (u32)func_00672E50, 0x00000100U, (u32)func_00672F50,
    0x00000100U, (u32)func_0066C200, 0x00000000U, (u32)Scr_IfOurKind, 0x00000100U, (u32)Scr_IfPlayerTestF2,
    0x00000000U, (u32)Scr_SetFlagWhenInZone, 0x00010101U, (u32)func_00673670, 0x00000100U,
    (u32)func_006736A0, 0x00000100U, (u32)func_00673770, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_00673870, 0x00010101U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)script_op_arm_type35_records, 0x00010101U, (u32)func_00673A60,
    0x00010101U, (u32)script_op_clear_flag, 0x00010101U, (u32)func_00673B40, 0x00010101U,
    (u32)Scr_SetFlagWhenEnemiesInZone, 0x00010101U, (u32)script_op_update_matching_scene_record_transform,
    0x00010101U, (u32)func_0066C200, 0x00010101U, (u32)func_00673B70, 0x00010101U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)f2_func_00673DB0, 0x00010100U, (u32)func_00673EA0,
    0x00010100U, (u32)func_00673ED0, 0x00010101U, (u32)func_00673FC0, 0x00010100U,
    (u32)script_op_resource_two_halfword_adapter, 0x00010100U, (u32)script_op_give_slot_partner_item,
    0x00010100U, (u32)script_op_give_partner_item, 0x00010100U, (u32)func_00674190, 0x00010100U,
    (u32)func_006741B0, 0x00010100U, (u32)f2_func_00674260, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_condition_session_mode_zero, 0x00000100U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_00674360, 0x00000100U,
    (u32)func_00674380, 0x00000100U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200, 0x00000000U,
    (u32)script_op_1a0_select_single_resource, 0x00010101U, (u32)func_006D91C0, 0x00010101U,
    (u32)script_op_warp_partner_to_room, 0x00010101U, (u32)script_op_set_partner_action, 0x00010101U,
    (u32)script_op_1a4_set_active_single_actor, 0x00010101U, (u32)func_006D9610, 0x00000000U,
    (u32)func_006D9680, 0x00000000U, (u32)func_006D9760, 0x00000000U, (u32)func_006D97F0, 0x00000000U,
    (u32)func_006D9870, 0x00010101U, (u32)script_op_1aa_condition_single_actor, 0x00000000U,
    (u32)script_op_1ab_deactivate_selected_single, 0x00010000U, (u32)script_op_condition_flag_bank,
    0x00000000U, (u32)func_006D9C00, 0x00000000U, (u32)func_0066C200, 0x00000000U, (u32)func_0066C200,
    0x00000000U,
};

u32 D_0074DA60[8] = {
    (u32)func_006DA2B0, (u32)func_006D0360, (u32)func_006D12F0, (u32)func_006D3320, (u32)func_006DD9A0,
    (u32)func_006DB4C0, (u32)func_006DC4F0, (u32)func_006D5890,
};

u32 D_00709230[4] = {
    (u32)func_006DA660, (u32)func_006DAF40, (u32)func_006D0A80, (u32)func_006DB080,
};

u32 D_0074DA90[4] = {
    (u32)func_006DB550, (u32)func_006DB550, (u32)func_006DB550, 0x00000000U,
};

u32 D_0074DAA0[4] = {
    (u32)func_006DC560, (u32)func_006DC9D0, (u32)func_006DCF50, 0x00000000U,
};

u32 D_00709250[8] = {
    (u32)func_006D1360, (u32)func_006D1360, (u32)func_006D1530, (u32)func_006DD160, (u32)func_006D1880,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074DAD0[4] = {
    (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370,
};

u32 D_0074DE40[24] = {
    (u32)func_006DF220, (u32)func_006DF670, (u32)func_006DF8C0, (u32)func_006DFFC0, (u32)func_006E0340,
    (u32)func_006E07A0, (u32)func_006E09D0, (u32)func_006E0C20, (u32)func_006E1080, (u32)func_006E1230,
    (u32)func_006E14B0, (u32)func_006E1880, (u32)func_006E3600, (u32)func_006E3900, (u32)func_006E3B50,
    (u32)func_006E4050, (u32)func_006E4290, (u32)func_006E4390, (u32)func_006E4480, (u32)func_006E4500,
    (u32)func_006E46F0, (u32)func_006E4B50, (u32)func_006E4F50, (u32)func_006E5030,
};

u32 D_0074DFF0[12] = {
    0x000A0009U, 0x000A000BU, 0x000D000CU, 0x00080007U, 0x00090009U, 0x000C0009U, 0x00070005U, 0x00080007U,
    0x000A0008U, 0x00050003U, 0x00060005U, 0x00080006U,
};

u32 D_0074E570[4] = {
    (u32)D_0074E4D0, (u32)D_0074E500, (u32)D_0074E520, (u32)D_0074E550,
};

u32 D_0074EC50[24] = {
    (u32)func_006F3080, (u32)func_006F3200, (u32)func_006F3350, (u32)func_006F34A0, (u32)func_006F3600,
    (u32)func_006F3760, (u32)func_006F38F0, (u32)func_006F3A70, (u32)func_006F3B10, (u32)func_006F4130,
    (u32)func_006F42C0, (u32)func_006F4440, (u32)func_006F45C0, (u32)func_006F4B70, (u32)func_006F4D40,
    (u32)func_006F5500, (u32)func_006F55A0, 0x00000000U, 0x00000000U, 0x00000000U, 0xC2400000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0074ECB0[8] = {
    (u32)func_006F5A60, (u32)func_006F5B10, (u32)func_006F5B10, (u32)func_006F5C50, (u32)func_006F5DE0,
    (u32)func_006F5DE0, (u32)func_006F6060, (u32)func_006F61C0,
};

u32 D_0074ECD0[4] = {
    (u32)func_006F6850, (u32)func_006F6850, (u32)func_006F6940, (u32)func_006F6B80,
};

u32 D_0074EE20[20] = {
    (u32)func_006FA250, (u32)func_006FA960, (u32)func_006FABB0, (u32)func_006FADD0, (u32)func_006FB020,
    (u32)func_006FB080, (u32)func_006FB410, (u32)func_006FB7B0, (u32)func_006FB9F0, (u32)func_006FBAE0,
    (u32)func_006FBEC0, (u32)dispatch_actor_pose_request_task, (u32)func_006FC2D0, (u32)func_006FC910,
    (u32)func_006FCB30, (u32)func_006FCCF0, (u32)func_006FCEC0, (u32)func_006FCFF0, (u32)func_006FD0D0,
    (u32)func_006FD260,
};

u32 D_006D5E70[4] = {
    (u32)func_006FC0C0, (u32)func_006FC0F0, (u32)func_005719B0, (u32)func_006FC230,
};

u32 D_0074F040[12] = {
    0x01010004U, 0x00050100U, 0x01000B02U, 0xFF020009U, 0x00000000U, 0x00000000U, 0x0E01000FU, 0x000D0100U,
    0x0000FF02U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074F0B0[40] = {
    0x00000E10U, 0x0024A428U, (u32)D_0074EFC0, 0x00000E10U, 0x0024A42CU, (u32)D_0074EFD0, 0x00000E10U,
    0x0024A430U, (u32)D_0074EFE0, 0x00000E10U, 0x0024A434U, (u32)D_0074F000, 0x00000E10U, 0x0024A438U,
    (u32)D_0074F018, 0x00000A8CU, 0x0024A43CU, (u32)D_0074F028, 0x00000A8CU, 0x0024A440U, (u32)D_0074F040,
    0x00000A8CU, 0x0024A444U, (u32)D_0074F058, 0x00000A8CU, 0x0024A448U, (u32)D_0074F070, 0x00000A8CU,
    0x0024A44CU, (u32)D_0074F090, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0901000AU,
    0x00100200U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F1D0[20] = {
    0x0D02000BU, 0x00090300U, 0x02001B02U, 0x01010007U, 0x00FF0300U, 0x00000000U, 0x14010004U, 0x00010100U,
    0x03000502U, 0x000000FFU, 0x0B01000CU, 0x000D0100U, 0x02000302U, 0x000000FFU, 0x06010007U, 0x00150100U,
    0x01001401U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F220[44] = {
    0x00000E10U, 0x0024A450U, (u32)D_0074F138, 0x00000E10U, 0x0024A454U, (u32)D_0074F150, 0x00000E10U,
    0x0024A458U, (u32)D_0074F168, 0x00000E10U, 0x0024A45CU, (u32)D_0074F180, 0x00000E10U, 0x0024A460U,
    (u32)D_0074F198, 0x00000A8CU, 0x0024A464U, (u32)D_0074F1B0, 0x00000A8CU, 0x0024A468U, (u32)D_0074F1D0,
    0x00000A8CU, 0x0024A46CU, (u32)D_0074F1E8, 0x00000A8CU, 0x0024A470U, (u32)D_0074F1F8, 0x00000A8CU,
    0x0024A474U, (u32)D_0074F208, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0D01000EU,
    0x00140200U, 0x01000401U, 0x000000FFU, 0x0B01000CU, 0x00070200U, 0x01000601U, 0x000000FFU, 0x00000000U,
    0x00000000U,
};

u32 D_0074F2F0[16] = {
    0x06020005U, 0x00040200U, 0x01000901U, 0x14010015U, 0x00FF0100U, 0x00000000U, 0x0901000AU, 0x000B0200U,
    0x0000FF01U, 0x00000000U, 0x0E01000FU, 0x00100100U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F330[12] = {
    0x01010004U, 0x00050200U, 0x02001403U, 0x0D02000BU, 0x00090300U, 0x0000FF02U, 0x0E01000FU, 0x000D0100U,
    0x0000FF02U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074F3A0[40] = {
    0x00000A8CU, 0x0024A478U, (u32)D_0074F2A8, 0x00000A8CU, 0x0024A47CU, (u32)D_0074F2B8, 0x00000A8CU,
    0x0024A480U, (u32)D_0074F2D0, 0x00000A8CU, 0x0024A484U, (u32)D_0074F2F0, 0x00000A8CU, 0x0024A488U,
    (u32)D_0074F308, 0x00000A8CU, 0x0024A48CU, (u32)D_0074F318, 0x00000A8CU, 0x0024A490U, (u32)D_0074F330,
    0x00000A8CU, 0x0024A494U, (u32)D_0074F348, 0x00000A8CU, 0x0024A498U, (u32)D_0074F360, 0x00000A8CU,
    0x0024A49CU, (u32)D_0074F380, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0901000AU,
    0x00100200U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F610[8] = {
    0x04010005U, 0x00090100U, 0x01001501U, 0x07010014U, 0x001B0300U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F6B0[8] = {
    0x0D02000BU, 0x00090300U, 0x01001402U, 0x1B020004U, 0x00010100U, 0x01000701U, 0x000000FFU, 0x00000000U,
};

u32 D_0074F6F0[36] = {
    0x00000708U, 0x0024A4C8U, (u32)D_0074F5B0, 0x00000708U, 0x0024A4CCU, (u32)D_0074F5D0, 0x00000708U,
    0x0024A4D0U, (u32)D_0074F5F0, 0x00000708U, 0x0024A4D4U, (u32)D_0074F610, 0x00000708U, 0x0024A4D8U,
    (u32)D_0074F630, 0x00000708U, 0x0024A4DCU, (u32)D_0074F650, 0x00000708U, 0x0024A4E0U, (u32)D_0074F670,
    0x00000708U, 0x0024A4E4U, (u32)D_0074F690, 0x00000708U, 0x0024A4E8U, (u32)D_0074F6B0, 0x00000708U,
    0x0024A4ECU, (u32)D_0074F6D0, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074F780[8] = {
    0x0901000AU, 0x00100200U, 0x01000B01U, 0x06010007U, 0x001B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F7C0[8] = {
    0x1B030007U, 0x00060100U, 0x01001401U, 0x10020004U, 0x000B0100U, 0x0000FF02U, 0x00000000U, 0x00000000U,
};

u32 D_0074F860[8] = {
    0x05020004U, 0x00010300U, 0x01001401U, 0x1B030007U, 0x00060100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F8A0[8] = {
    0x06010007U, 0x001B0100U, 0x01001501U, 0x0F010014U, 0x000E0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F8C0[36] = {
    0x00000708U, 0x0024A4F0U, (u32)D_0074F780, 0x00000708U, 0x0024A4F4U, (u32)D_0074F7A0, 0x00000708U,
    0x0024A4F8U, (u32)D_0074F7C0, 0x00000708U, 0x0024A4FCU, (u32)D_0074F7E0, 0x00000708U, 0x0024A500U,
    (u32)D_0074F800, 0x00000708U, 0x0024A504U, (u32)D_0074F820, 0x00000708U, 0x0024A508U, (u32)D_0074F840,
    0x00000708U, 0x0024A50CU, (u32)D_0074F860, 0x00000708U, 0x0024A510U, (u32)D_0074F880, 0x00000708U,
    0x0024A514U, (u32)D_0074F8A0, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074F970[8] = {
    0x0B01000CU, 0x00070200U, 0x01000601U, 0x0A01001BU, 0x00090100U, 0x0000FF02U, 0x00000000U, 0x00000000U,
};

u32 D_0074F9B0[8] = {
    0x09030005U, 0x00040100U, 0x01001501U, 0x07010014U, 0x001B0300U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FA50[8] = {
    0x0D02000BU, 0x00090300U, 0x01001402U, 0x1B020004U, 0x00010100U, 0x01000703U, 0x000000FFU, 0x00000000U,
};

u32 D_0074FA90[36] = {
    0x00000384U, 0x0024A518U, (u32)D_0074F950, 0x00000384U, 0x0024A51CU, (u32)D_0074F970, 0x00000384U,
    0x0024A520U, (u32)D_0074F990, 0x00000384U, 0x0024A524U, (u32)D_0074F9B0, 0x00000384U, 0x0024A528U,
    (u32)D_0074F9D0, 0x00000384U, 0x0024A52CU, (u32)D_0074F9F0, 0x00000384U, 0x0024A530U, (u32)D_0074FA10,
    0x00000384U, 0x0024A534U, (u32)D_0074FA30, 0x00000384U, 0x0024A538U, (u32)D_0074FA50, 0x00000384U,
    0x0024A53CU, (u32)D_0074FA70, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074FB20[8] = {
    0x0901000AU, 0x00100100U, 0x02000B01U, 0x06010007U, 0x001B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FB60[8] = {
    0x06010007U, 0x001B0100U, 0x01001401U, 0x10020004U, 0x000B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FB80[8] = {
    0x05020009U, 0x000B0100U, 0x03000D03U, 0x1503000EU, 0x00140100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FCF0[4] = {
    (u32)D_0074F0B0, (u32)D_0074F220, (u32)D_0074F0B0, (u32)D_0074F220,
};

u32 D_0074FD00[4] = {
    (u32)D_0074F3A0, (u32)D_0074F520, (u32)D_0074F3A0, (u32)D_0074F520,
};

u32 D_0074FD10[4] = {
    (u32)D_0074F6F0, (u32)D_0074F8C0, (u32)D_0074F6F0, (u32)D_0074F8C0,
};

u32 D_0074FD20[4] = {
    (u32)D_0074FA90, (u32)D_0074FC60, (u32)D_0074FA90, (u32)D_0074FC60,
};

u32 D_0074FD30[4] = {
    (u32)D_0074FCF0, (u32)D_0074FD00, (u32)D_0074FD10, (u32)D_0074FD20,
};

u32 D_0074FDA0[4] = {
    (u32)func_006FD380, (u32)func_006FD400, (u32)func_006FD540, (u32)func_006FD630,
};

u32 D_0074FEB0[4] = {
    (u32)D_0074FE20, (u32)D_0074FE50, (u32)D_0074FE80, 0x00000000U,
};

u32 D_0074FF30[12] = {
    (u32)func_006FE170, (u32)func_006FE890, (u32)func_006FF230, (u32)func_00701A70, (u32)func_00701BC0,
    (u32)func_006FF070, (u32)func_006FF6E0, (u32)func_00700190, (u32)func_00701870, (u32)func_006FE870,
    (u32)func_007027C0, (u32)func_006FE5E0,
};

u32 D_0074FF60[4] = {
    (u32)func_006FE8B0, (u32)func_006FEC20, (u32)func_006FEDF0, 0x00000000U,
};

u32 D_0074FF70[4] = {
    (u32)func_006FF110, (u32)func_006FF110, (u32)func_006FF110, 0x00000000U,
};

u32 D_0074FF80[4] = {
    (u32)func_006FF7F0, (u32)func_006FFD50, (u32)func_007000E0, 0x00000000U,
};

u32 D_0074FF90[8] = {
    (u32)func_006FF250, (u32)func_006FF250, (u32)func_006FF250, (u32)func_006FF250, (u32)func_006FF250,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074FFB0[8] = {
    (u32)func_007001B0, (u32)func_007002D0, (u32)func_00700430, (u32)func_00700B80, (u32)func_007002D0,
    (u32)func_00700D00, (u32)func_00701450, 0x00000000U,
};

u32 D_0074FFD0[4] = {
    (u32)func_00701AC0, (u32)func_00701AC0, (u32)func_00701AC0, (u32)func_00701AC0,
};

u32 D_00750110[12] = {
    (u32)func_00703ED0, (u32)func_007046C0, (u32)func_00705060, (u32)func_00707EC0, (u32)func_00708010,
    (u32)func_00704EA0, (u32)func_00705610, (u32)func_00705F50, (u32)func_00707A70, (u32)func_007046A0,
    (u32)func_00708DA0, (u32)func_007043D0,
};

u32 D_00750140[4] = {
    (u32)func_007046E0, (u32)func_00704A70, (u32)func_00704C20, 0x00000000U,
};

u32 D_00750150[4] = {
    (u32)func_00704F40, (u32)func_00704F40, (u32)func_00704F40, 0x00000000U,
};

u32 D_00750160[4] = {
    (u32)func_007056D0, (u32)func_00705BD0, (u32)func_00705BD0, 0x00000000U,
};

u32 D_00750170[8] = {
    (u32)func_00705080, (u32)func_00705080, (u32)func_00705080, (u32)func_00705080, (u32)func_00705080,
    (u32)func_00705370, 0x00000000U, 0x00000000U,
};

u32 D_00750190[8] = {
    (u32)func_00706010, (u32)func_00706140, (u32)func_007062D0, (u32)func_00706A10, (u32)func_00706140,
    (u32)func_00706EC0, (u32)func_00707600, 0x00000000U,
};

u32 D_007501B0[4] = {
    (u32)func_00707F10, (u32)func_00707F10, (u32)func_00707F10, (u32)func_00707F10,
};

u32 D_007502E0[8] = {
    (u32)func_00709660, (u32)func_00709800, (u32)func_00709870, (u32)func_00709BF0, (u32)func_00709C00,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00750340[8] = {
    (u32)func_0070A140, (u32)func_0070A270, (u32)func_0070A2C0, (u32)func_0070A9D0, (u32)func_0070AB70,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007507D0[8] = {
    (u32)func_0070B660, (u32)func_0070B920, (u32)func_0070C740, (u32)func_0070D200, (u32)func_0070D230,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007507F0[12] = {
    (u32)func_0070BA50, (u32)func_0070BB10, (u32)func_0070BCC0, (u32)func_0070BD50, (u32)func_0070BF10,
    (u32)func_0070C080, (u32)func_0070C2B0, (u32)func_0070C3B0, (u32)func_0070C5C0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_00750820[4] = {
    0x0070C7D0U, (u32)func_0070C880, (u32)func_0070CA10, (u32)func_0070CD70,
};

u32 D_00750830[4] = {
    0x0070D2D0U, (u32)func_0070D540, (u32)func_0070D670, 0x00000000U,
};

u32 D_00750AF0[16] = {
    (u32)func_00710EB0, (u32)func_00711040, (u32)func_007111F0, (u32)func_00711470, (u32)func_007119D0,
    (u32)func_00711C30, (u32)func_00711E10, (u32)func_007120D0, (u32)func_007120E0, (u32)func_00712780,
    (u32)func_00712790, (u32)func_00712A00, (u32)func_00712B50, (u32)func_00712C60, 0x00000000U,
    0x00000000U,
};

u32 D_00750F80[8] = {
    (u32)func_00713EE0, (u32)func_00714160, (u32)func_00714410, (u32)func_007144D0, (u32)func_00714650,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00750FA0[4] = {
    (u32)func_00714200, (u32)func_00714230,
    (u32)finish_pose_request_clear_two_session_flags_and_recycle_candidate, (u32)func_00714370,
};

u32 D_00751090[8] = {
    (u32)func_007147F0, (u32)func_00714800, (u32)func_00714B80, (u32)func_00714C40, (u32)func_00714DE0,
    (u32)func_00714FC0, 0x00000000U, 0x00000000U,
};

u32 D_007510B0[8] = {
    (u32)func_007147F0, (u32)func_007147F0, (u32)func_007147F0, (u32)func_007147F0, (u32)func_007147F0,
    (u32)func_007147F0, 0x00000000U, 0x00000000U,
};

u32 D_00751280[8] = {
    0x0054F9D0U, 0x0054FA44U, 0x0054FAC8U, 0x0054FB70U, 0x0054FAC8U, 0x0054FB70U, 0x0054FC18U, 0x0054F9D0U,
};

u32 D_007512C0[56] = {
    0x00554CECU, 0x00554CFCU, 0x00554D14U, 0x00554D24U, 0x00554D34U, 0x00554D44U, 0x00554D5CU, 0x00554D74U,
    0x00554D8CU, 0x00554DA4U, 0x00554DBCU, 0x00554DCCU, 0x00554DDCU, 0x00554DECU, 0x00554DFCU, 0x00554E0CU,
    0x00554E1CU, 0x00554E2CU, 0x00554E3CU, 0x00554E4CU, 0x00554E5CU, 0x00554E6CU, 0x00554E7CU, 0x00554E8CU,
    0x00554E9CU, 0x00554EACU, 0x00554EBCU, 0x00554ECCU, 0x00554EDCU, 0x00554EECU, 0x00554EFCU, 0x00554F0CU,
    0x00554F1CU, 0x00554F2CU, 0x00554F3CU, 0x00554F4CU, 0x00554F5CU, 0x00554F6CU, 0x00554F7CU, 0x00554F8CU,
    0x00554F9CU, 0x00554FACU, 0x00554FBCU, 0x00554FCCU, 0x00554FDCU, 0x00554FECU, 0x00554FFCU, 0x0055500CU,
    0x0055501CU, 0x0055502CU, 0x0055503CU, 0x0055504CU, 0x0055505CU, 0x0055506CU, 0x0055507CU, 0x00000000U,
};

u32 D_007513C0[8] = {
    0x005587B4U, 0x005587E4U, 0x00558840U, 0x0055893CU, 0x00558960U, 0x005589ACU, 0x005589D0U, 0x00000000U,
};

u32 D_007513E0[12] = {
    0x0055A4F8U, 0x0055A674U, 0x0055A80CU, 0x0055A878U, 0x0055A8E4U, 0x0055A918U, 0x0055A980U, 0x0055AA0CU,
    0x0055AA04U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751480[12] = {
    0x00564244U, 0x00564270U, 0x0056429CU, 0x005642C8U, 0x00564358U, 0x005643E8U, 0x00564478U, 0x005644A4U,
    0x005644D0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751530[24] = {
    0x00567E24U, 0x00567E34U, 0x00567E44U, 0x00567E54U, 0x00567E64U, 0x00567E74U, 0x00567E84U, 0x00567E94U,
    0x00567EA4U, 0x00567EB4U, 0x00567EC4U, 0x00567ED4U, 0x00567EE4U, 0x00567EF4U, 0x00567F04U, 0x00567F14U,
    0x00567F74U, 0x00567F24U, 0x00567F34U, 0x00567F44U, 0x00567F54U, 0x00567F74U, 0x00567F64U, 0x00000000U,
};

u32 D_007515C0[12] = {
    0x0056B1C8U, 0x0056B2F8U, 0x0056B458U, 0x0056B34CU, 0x0056B360U, 0x0056B3A4U, 0x0056B318U, 0x0056B44CU,
    0x0056B41CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751610[12] = {
    0x0057A954U, 0x0057AFE8U, 0x0057A994U, 0x0057AA4CU, 0x0057AB1CU, 0x0057ABB4U, 0x0057AC74U, 0x0057AD0CU,
    0x0057ADD8U, 0x0057AEBCU, 0x00000000U, 0x00000000U,
};

u32 D_00751640[8] = {
    0x0057F564U, 0x0057F5F0U, 0x0057F618U, 0x0057F670U, 0x0057F82CU, 0x0057F868U, 0x00000000U, 0x00000000U,
};

u32 D_00751680[8] = {
    0x00584A80U, 0x00584AA8U, 0x00584AF8U, 0x00584B50U, 0x00584BACU, 0x00584BF4U, 0x00000000U, 0x00000000U,
};

u32 D_007516A0[8] = {
    0x00584E88U, 0x00584EA4U, 0x00584ED4U, 0x00584EF0U, 0x00584F20U, 0x00584F44U, 0x00000000U, 0x00000000U,
};

u32 D_00751770[8] = {
    0x00589C5CU, 0x00589CECU, 0x00589D7CU, 0x00589E44U, 0x00589F04U, 0x00589FC4U, 0x00589FD8U, 0x0058A068U,
};

u32 D_007517B0[8] = {
    0x0058B3F0U, 0x0058B420U, 0x0058B5DCU, 0x0058B5DCU, 0x0058B408U, 0x0058B3F0U, 0x0058B438U, 0x0058B438U,
};

u32 D_007517D0[8] = {
    0x0058BF98U, 0x0058C034U, 0x0058C0C0U, 0x0058C158U, 0x0058C188U, 0x0058C220U, 0x00000000U, 0x00000000U,
};

u32 D_007517F0[4] = {
    0x0058CD1CU, 0x0058CD80U, 0x0058CE50U, 0x0058CE9CU,
};

u32 D_00751830[12] = {
    0x0058E32CU, 0x0058E364U, 0x0058E3B0U, 0x0058E440U, 0x0058E470U, 0x0058E4B8U, 0x0058E570U, 0x0058E5FCU,
    0x0058E63CU, 0x0058E5BCU, 0x00000000U, 0x00000000U,
};

u32 D_00751860[8] = {
    0x0058E734U, 0x0058E76CU, 0x0058E7E4U, 0x0058E878U, 0x0058E980U, 0x0058E964U, 0x0058E924U, 0x00000000U,
};

u32 D_007518C0[8] = {
    0x0058FA84U, 0x0058FC00U, 0x0058FB34U, 0x0058FC44U, 0x0058FC8CU, 0x0058FCA8U, 0x0058FCB8U, 0x00000000U,
};

u32 D_00751A00[8] = {
    0x005930E8U, 0x005930F0U, 0x005931CCU, 0x00593224U, 0x00593258U, 0x00593284U, 0x005932A0U, 0x005932E0U,
};

u32 D_00751B60[16] = {
    0x005976B0U, 0x0059771CU, 0x00597768U, 0x005977F0U, 0x00597800U, 0x00597810U, 0x00597820U, 0x00597848U,
    0x005978E0U, 0x00597904U, 0x005978E8U, 0x00597900U, 0x00597900U, 0x00597900U, 0x00000000U, 0x00000000U,
};

u32 D_00751BA0[12] = {
    0x00598AECU, 0x00598B48U, 0x00598BA4U, 0x00598C04U, 0x00598BA4U, 0x00598C04U, 0x00598CA8U, 0x00598AF0U,
    0x00598B1CU, 0x00598C64U, 0x00000000U, 0x00000000U,
};

u32 D_00751BD0[12] = {
    0x00598ECCU, 0x00598DA4U, 0x00598DC0U, 0x00598DF4U, 0x00598E28U, 0x00598E44U, 0x00598E78U, 0x00598EC4U,
    0x00598EC4U, 0x00598EACU, 0x00000000U, 0x00000000U,
};

u32 D_00751C00[12] = {
    0x0059D368U, 0x0059D378U, 0x0059D388U, 0x0059D398U, 0x0059D3A8U, 0x0059D3B8U, 0x0059D3C8U, 0x0059D3D8U,
    0x0059D3E8U, 0x0059D3F8U, 0x0059D408U, 0x0059D418U,
};

u32 D_00751C30[8] = {
    0x005A09E4U, 0x005A0CA4U, 0x005A0D64U, 0x005A0F84U, 0x005A10F4U, 0x005A1188U, 0x00000000U, 0x00000000U,
};

u32 D_00751CD0[8] = {
    0x005AB448U, 0x005AB498U, 0x005AB4E8U, 0x005AB538U, 0x005AB588U, 0x005AB5D8U, 0x00000000U, 0x00000000U,
};

u32 D_00751CF0[8] = {
    0x005AB3E4U, 0x005AB3E4U, 0x005AB3F0U, 0x005AB3F0U, 0x005AB3FCU, 0x005AB3FCU, 0x00000000U, 0x00000000U,
};

u32 D_00751D10[8] = {
    0x005AB804U, 0x005AB854U, 0x005AB8A4U, 0x005AB8F4U, 0x005AB944U, 0x005AB994U, 0x005AB9E4U, 0x005ABA34U,
};

u32 D_00751D30[8] = {
    0x005AB794U, 0x005AB794U, 0x005AB7A0U, 0x005AB7A0U, 0x005AB7ACU, 0x005AB7ACU, 0x005AB7B8U, 0x005AB7B8U,
};

u32 D_00751D50[16] = {
    0x005AF0D4U, 0x005AED74U, 0x005AED9CU, 0x005AEDE0U, 0x005AEDF8U, 0x005AEE20U, 0x005AEEB0U, 0x005AEED4U,
    0x005AEEE4U, 0x005AF0D4U, 0x005AEFA8U, 0x005AF0B4U, 0x005AEFBCU, 0x005AEF74U, 0x005AEE20U, 0x00000000U,
};

u32 D_00751D90[16] = {
    0x005AF388U, 0x005AF394U, 0x005AF39CU, 0x005AF3A4U, 0x005AF460U, 0x005AF374U, 0x005AF3DCU, 0x005AF3C0U,
    0x005AF470U, 0x005AF470U, 0x005AF470U, 0x005AF470U, 0x005AF468U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751DD0[8] = {
    0x005B2D6CU, 0x005B2F30U, 0x005B30F0U, 0x005B3140U, 0x005B32A8U, 0x005B33ECU, 0x005B32A8U, 0x00000000U,
};

u32 D_00751FA0[12] = {
    0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U,
    0x005C56F8U, 0x005C56F8U, 0x005C56F8U, 0x005C56F8U,
};

u32 D_00751FD0[8] = {
    0x005C7F8CU, 0x005C7FD8U, 0x005C7FF4U, 0x005C806CU, 0x005C80ECU, 0x005C81BCU, 0x00000000U, 0x00000000U,
};

u32 D_00752100[8] = {
    0x005CBE90U, 0x005CBEB0U, 0x005CBED0U, 0x005CBEF0U, 0x005CBF10U, 0x005CBF30U, 0x00000000U, 0x00000000U,
};

u32 D_00752120[8] = {
    0x005CC064U, 0x005CC078U, 0x005CC08CU, 0x005CC0A0U, 0x005CC0B4U, 0x005CC0C8U, 0x00000000U, 0x00000000U,
};

u32 D_007521C0[8] = {
    0x005CC640U, 0x005CC64CU, 0x005CC65CU, 0x005CC66CU, 0x005CC674U, 0x005CC684U, 0x005CC694U, 0x00000000U,
};

u32 D_007521E0[8] = {
    0x005CC5B0U, 0x005CC5C0U, 0x005CC5CCU, 0x005CC5D8U, 0x005CC5E0U, 0x005CC5ECU, 0x005CC5F8U, 0x00000000U,
};

u32 D_007523C0[8] = {
    0x005CF410U, 0x005CF458U, 0x005CF48CU, 0x005CF504U, 0x005CF53CU, 0x005CF56CU, 0x005CF578U, 0x005CF588U,
};

u32 D_007523E0[8] = {
    0x005CF688U, 0x005CF700U, 0x005CF768U, 0x005CF7DCU, 0x005CF880U, 0x005CF930U, 0x00000000U, 0x00000000U,
};

u32 D_00752470[20] = {
    0x005D0058U, 0x005D0178U, 0x005D01A0U, 0x005D01C8U, 0x005D01ECU, 0x005D0238U, 0x005D0298U, 0x005D02E0U,
    0x005D0324U, 0x005D0390U, 0x005D03DCU, 0x005D0408U, 0x005D0450U, 0x005D0490U, 0x005D0500U, 0x005D0564U,
    0x005D05D0U, 0x005D0618U, 0x00000000U, 0x00000000U,
};

u32 D_007524C0[24] = {
    0x005D06E0U, 0x005D07D4U, 0x005D07FCU, 0x005D0824U, 0x005D0880U, 0x005D08CCU, 0x005D0930U, 0x005D0978U,
    0x005D09BCU, 0x005D0A20U, 0x005D0A88U, 0x005D0ACCU, 0x005D0B14U, 0x005D0B74U, 0x005D0BA0U, 0x005D0BE8U,
    0x005D0C28U, 0x005D0C98U, 0x005D0CFCU, 0x005D0D68U, 0x005D0DB0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007525F0[8] = {
    0x005D2120U, 0x005D21B8U, 0x005D21DCU, 0x005D2234U, 0x005D2288U, 0x005D2304U, 0x00643325U, 0x00000000U,
};

u32 D_00752610[12] = {
    0x005D2914U, 0x005D291CU, 0x005D2924U, 0x005D292CU, 0x005D2934U, 0x005D293CU, 0x005D2954U, 0x005D2960U,
    0x005D296CU, 0x005D2978U, 0x005D2984U, 0x005D2990U,
};

u32 D_00752680[12] = {
    0x005D37D4U, 0x005D3830U, 0x005D3848U, 0x005D3878U, 0x005D38B4U, 0x005D3900U, 0x005D3944U, 0x005D3988U,
    0x005D39E4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007526B0[12] = {
    0x005D3A5CU, 0x005D3AE8U, 0x005D3B00U, 0x005D3B24U, 0x005D3B2CU, 0x005D3B4CU, 0x005D3B98U, 0x005D3BE8U,
    0x005D3C2CU, 0x005D3C88U, 0x00000000U, 0x00000000U,
};

u32 D_00752740[12] = {
    0x005D3DC0U, 0x005D3DF4U, 0x005D3E64U, 0x005D3E98U, 0x005D3EC4U, 0x005D3FC4U, 0x005D3FF8U, 0x005D4078U,
    0x005D40D0U, 0x005D4258U, 0x00000000U, 0x00000000U,
};

u32 D_00752770[8] = {
    0x005D6E10U, 0x005D6E3CU, 0x005D6E08U, 0x005D6E3CU, 0x005D6E6CU, 0x005D6F10U, 0x00000000U, 0x00000000U,
};

u32 D_00752790[8] = {
    0x005D8668U, 0x005D8758U, 0x005D8860U, 0x005D88A0U, 0x005D89A0U, 0x005D893CU, 0x005D898CU, 0x00000000U,
};

u32 D_00752800[12] = {
    0x005DBF70U, 0x005DBFACU, 0x005DC26CU, 0x005DC278U, 0x005DC2B0U, 0x005DC2D4U, 0x005DC38CU, 0x005DC38CU,
    0x005DC38CU, 0x005DC38CU, 0x005DC31CU, 0x005DC338U,
};

u32 D_00752830[8] = {
    0x005DD104U, 0x005DD1E0U, 0x005DD24CU, 0x005DD2F8U, 0x005DD2F8U, 0x005DD37CU, 0x00000000U, 0x00000000U,
};

u32 D_00752870[16] = {
    0x005DFD94U, 0x005DFDC8U, 0x005DFE08U, 0x005DFE78U, 0x005DFEC4U, 0x005DFF18U, 0x005DFFE8U, 0x005E0070U,
    0x005E010CU, 0x005E01F8U, 0x005E0274U, 0x005E0290U, 0x005E02E8U, 0x005E0340U, 0x005E040CU, 0x005E0438U,
};

u32 D_007528F0[8] = {
    0x005E4B28U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U,
};

u32 D_00752910[12] = {
    0x005E836CU, 0x005E86ACU, 0x005E8708U, 0x005E8748U, 0x005E8778U, 0x005E87FCU, 0x005E8840U, 0x005E8874U,
    0x005E88A4U, 0x005E8924U, 0x005E8950U, 0x00000000U,
};

u32 D_00752960[8] = {
    0x005EDF0CU, 0x005EDF40U, 0x005EDFD8U, 0x005EE038U, 0x005EE0CCU, 0x005EE144U, 0x00000000U, 0x00000000U,
};

u32 D_00752980[8] = {
    0x005EE73CU, 0x005EE760U, 0x005EE800U, 0x005EE8D4U, 0x005EE8F8U, 0x005EE968U, 0x00000000U, 0x00000000U,
};

u32 D_007529A0[16] = {
    0x005EEBDCU, 0x005EEDD0U, 0x005EEE20U, 0x005EEE5CU, 0x005EEE7CU, 0x005EEEECU, 0x005EEF20U, 0x005EEF58U,
    0x005EEF80U, 0x005EF0C4U, 0x005EF118U, 0x005EF140U, 0x005EF160U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007529E0[16] = {
    0x005EF3D4U, 0x005EF704U, 0x005EF754U, 0x005EF790U, 0x005EF7B0U, 0x005EF820U, 0x005EF854U, 0x005EF88CU,
    0x005EF8B4U, 0x005EF9F8U, 0x005EFA4CU, 0x005EFA74U, 0x005EFA94U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752A20[8] = {
    0x005F9AE4U, 0x005F9B44U, 0x005F9BA4U, 0x005F9C0CU, 0x005F9C6CU, 0x005F9CE0U, 0x005F9D64U, 0x00000000U,
};

u32 D_00752A60[12] = {
    0x005FCB8CU, 0x005FCB9CU, 0x005FCBD8U, 0x005FCBF4U, 0x005FCC30U, 0x005FCB9CU, 0x005FCC6CU, 0x005FCCA8U,
    0x005FCD0CU, 0x005FCCA8U, 0x005FCC6CU, 0x00000000U,
};

u32 D_00752AC0[12] = {
    0x0060008CU, 0x006000ECU, 0x0060014CU, 0x0060018CU, 0x006001CCU, 0x00600264U, 0x00600388U, 0x006003D8U,
    0x006002C4U, 0x00600340U, 0x00600420U, 0x00000000U,
};

u32 D_00752AF0[12] = {
    0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU,
    0x0060399CU, 0x0060399CU, 0x0060399CU, 0x00000000U,
};

u32 D_00752B20[16] = {
    0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U,
    0x00603B60U, 0x00000000U, 0x20584F42U, 0x5453414DU, 0x00005245U, 0x00000000U, 0x00000020U, 0x00000000U,
};

u32 D_00752BE0[8] = {
    0x00603D6CU, 0x00603DC8U, 0x00603D6CU, 0x00603D6CU, 0x00603D6CU, 0x00603DC8U, 0x00603D6CU, 0x00000000U,
};

u32 D_00752C40[8] = {
    0x00604194U, 0x006041CCU, 0x006041F4U, 0x006041F4U, 0x00604194U, 0x00604194U, 0x006041F4U, 0x00000000U,
};

u32 D_00752C60[8] = {
    0x00604058U, 0x00604030U, 0x00604030U, 0x00604030U, 0x00604058U, 0x00604058U, 0x00604030U, 0x00000000U,
};

u32 D_00752CC0[8] = {
    0x00604414U, 0x00604490U, 0x00604490U, 0x00604490U, 0x00604414U, 0x00604414U, 0x00604490U, 0x00000000U,
};

u32 D_00752D20[8] = {
    0x00604948U, 0x00604980U, 0x006049A8U, 0x006049A8U, 0x006049A8U, 0x00604948U, 0x006049A8U, 0x00000000U,
};

u32 D_00752D40[12] = {
    0x0060941CU, 0x0060942CU, 0x0060943CU, 0x0060944CU, 0x00609454U, 0x0060945CU, 0x00609464U, 0x00609474U,
    0x00609484U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752D70[12] = {
    0x006092F4U, 0x00609300U, 0x0060930CU, 0x00609318U, 0x00609324U, 0x00609330U, 0x0060933CU, 0x00609348U,
    0x00609354U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752DA0[12] = {
    0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U,
    0x00609248U, 0x00609248U, 0x00608F80U, 0x00000000U,
};

u32 D_00752DD0[12] = {
    0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U,
    0x00609D14U, 0x00609D14U, 0x00609AB8U, 0x00000000U,
};

u32 D_00752F40[8] = {
    0x0060AD64U, 0x0060ADE4U, 0x0060AF38U, 0x0060AF54U, 0x0060AF38U, 0x0060AFB4U, 0x00000000U, 0x00000000U,
};

u32 D_00753010[12] = {
    0x0060F630U, 0x0060F544U, 0x0060F574U, 0x0060F630U, 0x0060F5A4U, 0x0060F5C4U, 0x0060F630U, 0x0060F5E4U,
    0x0060F60CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753040[12] = {
    0x0060F630U, 0x0060F418U, 0x0060F448U, 0x0060F630U, 0x0060F478U, 0x0060F4A0U, 0x0060F630U, 0x0060F4C8U,
    0x0060F4F0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753070[8] = {
    0x006121C4U, 0x006121D4U, 0x006121FCU, 0x00612224U, 0x00612234U, 0x00612274U, 0x00000000U, 0x00000000U,
};

u32 D_00753090[8] = {
    0x00612D8CU, 0x00612D74U, 0x00612D74U, 0x00612DC4U, 0x00612D24U, 0x00612DACU, 0x00000000U, 0x00000000U,
};

u32 D_007531B0[8] = {
    0x006293E8U, 0x006292E4U, 0x006292F4U, 0x0062936CU, 0x00629384U, 0x00629390U, 0x006293D4U, 0x00629300U,
};

u32 D_007531D0[8] = {
    0x00629050U, 0x006290D8U, 0x0062949CU, 0x0062968CU, 0x006294B8U, 0x00629548U, 0x006295D8U, 0x00000000U,
};

u32 D_007531F0[12] = {
    0x0062C2ECU, 0x0062C39CU, 0x0062C410U, 0x0062C578U, 0x0062C5C8U, 0x0062C610U, 0x0062C69CU, 0x0062C69CU,
    0x0062C69CU, 0x0062C69CU, 0x0062C638U, 0x0062C654U,
};

u32 D_00753220[12] = {
    0x0062E5C8U, 0x0062E6C4U, 0x0062E5D8U, 0x0062E614U, 0x0062E5D8U, 0x0062E614U, 0x0062E5D8U, 0x0062E614U,
    0x0062E614U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007532B0[8] = {
    0x006354D0U, 0x0063559CU, 0x00635A88U, 0x00636010U, 0x00635BACU, 0x00635DD4U, 0x00635EC8U, 0x00000000U,
};

u32 D_007532D0[12] = {
    0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U,
    0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U,
};

u32 D_00753300[12] = {
    0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U,
    0x006380B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753350[8] = {
    0x0063A544U, 0x0063A5E8U, 0x0063A5D8U, 0x0063A550U, 0x0063A60CU, 0x0063A644U, 0x00000000U, 0x00000000U,
};

u32 D_007533A0[8] = {
    0x0064008CU, 0x0064006CU, 0x0064008CU, 0x0064008CU, 0x0064005CU, 0x0064008CU, 0x006400ECU, 0x006400ECU,
};

u32 D_007533E0[8] = {
    0x006412D4U, 0x006412D4U, 0x006412D4U, 0x006412D4U, 0x006412D4U, 0x006412D4U, 0x00000000U, 0x00000000U,
};

u32 D_00753400[8] = {
    0x00641660U, 0x00641660U, 0x00641660U, 0x00641660U, 0x00641660U, 0x00641660U, 0x00000000U, 0x00000000U,
};

u32 D_00753420[8] = {
    0x00642118U, 0x00642190U, 0x0064219CU, 0x00642254U, 0x00642334U, 0x00642534U, 0x006426ACU, 0x00642720U,
};

u32 D_00753460[8] = {
    0x006458ECU, 0x00645948U, 0x0064598CU, 0x006459ECU, 0x00645B54U, 0x00645BB4U, 0x00645D38U, 0x00000000U,
};

u32 D_00753480[8] = {
    0x006460ACU, 0x00646190U, 0x006461E8U, 0x00646284U, 0x006462B0U, 0x006462F4U, 0x00646354U, 0x006463F4U,
};

u32 D_007534A0[12] = {
    0x0064B9B0U, 0x0064AB30U, 0x0064B9B0U, 0x0064AB30U, 0x0064B9B0U, 0x0064AB30U, 0x0064AB30U, 0x0064AB30U,
    0x0064AB30U, 0x0064AB30U, 0x00000000U, 0x00000000U,
};

u32 D_007534F0[12] = {
    0x0064CCBCU, 0x0064CD68U, 0x0064CD90U, 0x0064CE40U, 0x0064CEB0U, 0x0064CF10U, 0x0064CFE4U, 0x0064D044U,
    0x0064D118U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753520[24] = {
    0x00650D58U, 0x00650D84U, 0x00650E5CU, 0x00650E8CU, 0x00650EC8U, 0x00650F94U, 0x00651010U, 0x0065104CU,
    0x00651118U, 0x00651148U, 0x00651184U, 0x006511E4U, 0x00650E5CU, 0x00650F94U, 0x00651118U, 0x00651270U,
    0x00651270U, 0x00651270U, 0x00651270U, 0x00651270U, 0x00651214U, 0x00651248U, 0x00000000U, 0x00000000U,
};

u32 D_00753580[12] = {
    0x0065175CU, 0x006517A4U, 0x006517ECU, 0x006517ECU, 0x00651968U, 0x006517ECU, 0x00651A40U, 0x00651A40U,
    0x00651A40U, 0x00651A40U, 0x0065199CU, 0x006519D0U,
};

u32 D_00753650[12] = {
    0x00659270U, 0x0065928CU, 0x00659304U, 0x006592C8U, 0x00659304U, 0x00659338U, 0x00659374U, 0x00659304U,
    0x00659394U, 0x00659394U, 0x00000000U, 0x00000000U,
};

u32 D_007536C0[12] = {
    0x0065CD18U, 0x0065CD60U, 0x0065CDB8U, 0x0065CEC0U, 0x0065CF9CU, 0x0065CFD8U, 0x0065CFF8U, 0x0065D020U,
    0x0065D04CU, 0x0065D038U, 0x00000000U, 0x00000000U,
};

u32 D_007536F0[16] = {
    0x0065D220U, 0x0065D228U, 0x0065D410U, 0x0065D500U, 0x0065D540U, 0x0065D578U, 0x0065D6ACU, 0x0065D6D0U,
    0x0065D884U, 0x0065D948U, 0x0065D9B8U, 0x0065D9F0U, 0x0065DA6CU, 0x0065DA94U, 0x0065DA9CU, 0x0065DAC0U,
};

u32 D_00753780[16] = {
    0x0065DEF8U, 0x0065DF00U, 0x0065E2FCU, 0x0065E510U, 0x0065E53CU, 0x0065E560U, 0x0065E768U, 0x0065E7A8U,
    0x0065EF08U, 0x0065EFACU, 0x0065F100U, 0x0065F128U, 0x0065F18CU, 0x0065F1A4U, 0x0065F1B8U, 0x0065F1CCU,
};

u32 D_007537E0[12] = {
    0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U,
    0x006610F8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753810[24] = {
    0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U,
    0x00661160U, 0x00661160U, 0x00661108U, 0x006610C8U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U,
    0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661130U, 0x00000000U, 0x00000000U,
};

u32 D_00753890[8] = {
    0x00663DC8U, 0x00663E4CU, 0x00663F00U, 0x00663FA8U, 0x00664014U, 0x006640ACU, 0x00664150U, 0x0066421CU,
};

u32 D_007538B0[12] = {
    0x006644F0U, 0x006645BCU, 0x00664728U, 0x006647B0U, 0x00664860U, 0x006645BCU, 0x00664920U, 0x006648D4U,
    0x00664728U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753900[8] = {
    0x00671268U, 0x00671284U, 0x006712A0U, 0x006712C0U, 0x006712E0U, 0x00671300U, 0x00000000U, 0x00000000U,
};

u32 D_007539A0[8] = {
    0x0067D0A4U, 0x0067D10CU, 0x0067D1A8U, 0x0067D26CU, 0x0067D3DCU, 0x0067D324U, 0x0067D360U, 0x00000000U,
};

u32 D_007539C0[8] = {
    0x0067D564U, 0x0067D5CCU, 0x0067D668U, 0x0067D738U, 0x0067D8A0U, 0x0067D7F0U, 0x0067D828U, 0x00000000U,
};

u32 D_00753AC0[8] = {
    0x00684134U, 0x00684120U, 0x0068412CU, 0x0068412CU, 0x0068412CU, 0x00684134U, 0x00684120U, 0x00000000U,
};

u32 D_00753AE0[28] = {
    0x00688378U, 0x00688378U, 0x006883E0U, 0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x006883E0U,
    0x006883E0U, 0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x006883E0U,
    0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x722F7325U, 0x64333025U,
    0x6F74732EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753BD0[8] = {
    0x00695350U, 0x00695398U, 0x00695398U, 0x00695350U, 0x00695350U, 0x00695398U, 0x00695398U, 0x00000000U,
};

u32 D_00753DA0[8] = {
    0x006A9098U, 0x006A90C4U, 0x006A9130U, 0x006A91C0U, 0x006A9210U, 0x006A9288U, 0x00000000U, 0x00000000U,
};

u32 D_00753E00[8] = {
    0x006B1840U, 0x006B1840U, 0x006B1840U, 0x006B1840U, 0x006B1840U, 0x006B1840U, 0x00000000U, 0x00000000U,
};

u32 D_00753E20[8] = {
    0x006B30ACU, 0x006B3134U, 0x006B3134U, 0x006B3134U, 0x006B32D4U, 0x006B34A4U, 0x00000000U, 0x00000000U,
};

u32 D_00755070[8] = {
    0x006BBE94U, 0x006BBFD0U, 0x006BC080U, 0x006BC0A8U, 0x006BC090U, 0x006BC0A0U, 0x003E493CU, 0x00000000U,
};

u32 D_007550B0[8] = {
    0x006BCFB0U, 0x006BCF48U, 0x006BCF98U, 0x006BCFB0U, 0x006BCFA0U, 0x006BCFA8U, 0x00000000U, 0x00000000U,
};

u32 D_007550D0[8] = {
    0x006BDFB0U, 0x006BE094U, 0x006BE114U, 0x006BE13CU, 0x006BE21CU, 0x006BE2B0U, 0x00000000U, 0x00000000U,
};

u32 D_007550F0[12] = {
    0x006BFC24U, 0x006BFC24U, 0x006BFC7CU, 0x006BFC34U, 0x006BFC4CU, 0x006BFCD4U, 0x006BFCF0U, 0x006BFD10U,
    0x006BFD08U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755120[12] = {
    0x006BFAA4U, 0x006BFAC8U, 0x006BFD68U, 0x006C0244U, 0x006C0294U, 0x006C02F4U, 0x006C0318U, 0x006C03B8U,
    0x006C03C4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755150[12] = {
    0x006C08F0U, 0x006C08F0U, 0x006C0940U, 0x006C0900U, 0x006C0918U, 0x006C09F0U, 0x006C0A0CU, 0x006C0AD4U,
    0x006C0A24U, 0x006C0A50U, 0x006C0AACU, 0x00000000U,
};

u32 D_00755180[12] = {
    0x006C05C0U, 0x006C061CU, 0x006C0B38U, 0x006C0DE4U, 0x006C0E38U, 0x006C0E80U, 0x006C0EA0U, 0x006C0FECU,
    0x006C1000U, 0x006C11FCU, 0x006C1568U, 0x00000000U,
};

u32 D_00755330[8] = {
    0x006CF138U, 0x006CF220U, 0x006CF270U, 0x006CF368U, 0x006CF408U, 0x006CF4A8U, 0x006CF4C4U, 0x006CF508U,
};

u32 D_00755350[8] = {
    0x006D3574U, 0x006D3404U, 0x006D33CCU, 0x006D33CCU, 0x006D33CCU, 0x006D33F8U, 0x006D33F8U, 0x00000000U,
};

u32 D_00755370[8] = {
    0x006D3AC4U, 0x006D39F4U, 0x006D399CU, 0x006D399CU, 0x006D399CU, 0x006D39D8U, 0x006D39D8U, 0x00000000U,
};

u32 D_00755390[8] = {
    0x006D6328U, 0x006D639CU, 0x006D6420U, 0x006D64C8U, 0x006D6420U, 0x006D64C8U, 0x006D6570U, 0x006D6328U,
};

u32 D_007553B0[8] = {
    0x006DF3F0U, 0x006DF484U, 0x006DF4A8U, 0x006DF50CU, 0x006DF52CU, 0x006DF54CU, 0x006DF5D4U, 0x00000000U,
};

u32 D_007553D0[8] = {
    0x006DF954U, 0x006DFA40U, 0x006DFAACU, 0x006DFACCU, 0x006DFB7CU, 0x006DFC14U, 0x00000000U, 0x00000000U,
};

u32 D_007553F0[8] = {
    0x006E156CU, 0x006E15F4U, 0x006E166CU, 0x006E16C0U, 0x006E172CU, 0x006E1754U, 0x006E17D8U, 0x00000000U,
};

u32 D_00755410[12] = {
    0x006E18DCU, 0x006E1B20U, 0x006E2648U, 0x006E2970U, 0x006E2AE8U, 0x006E2BF4U, 0x006E30E4U, 0x006E3520U,
    0x006E35D4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755440[8] = {
    0x006E36CCU, 0x006E3740U, 0x006E3780U, 0x006E3800U, 0x006E3828U, 0x006E38A0U, 0x00000000U, 0x00000000U,
};

u32 D_00755460[8] = {
    0x006E6660U, 0x006E66FCU, 0x006E6764U, 0x006E68C4U, 0x006E6984U, 0x006E69A0U, 0x00000000U, 0x00000000U,
};

u32 D_00755480[92] = {
    0x006E8508U, 0x006E8518U, 0x006E8528U, 0x006E8538U, 0x006E8548U, 0x006E8924U, 0x006E8558U, 0x006E8568U,
    0x006E8578U, 0x006E8588U, 0x006E8598U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E85A8U, 0x006E8924U,
    0x006E8924U, 0x006E85B8U, 0x006E85C8U, 0x006E85D8U, 0x006E85E8U, 0x006E8924U, 0x006E8924U, 0x006E8924U,
    0x006E85F8U, 0x006E8608U, 0x006E8924U, 0x006E8924U, 0x006E8618U, 0x006E8628U, 0x006E8638U, 0x006E8648U,
    0x006E8658U, 0x006E8668U, 0x006E8678U, 0x006E8688U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U,
    0x006E8698U, 0x006E86A8U, 0x006E86B8U, 0x006E86C8U, 0x006E86D8U, 0x006E86E8U, 0x006E86F8U, 0x006E8708U,
    0x006E8924U, 0x006E8924U, 0x006E8718U, 0x006E8728U, 0x006E8738U, 0x006E8748U, 0x006E8758U, 0x006E8768U,
    0x006E8778U, 0x006E8788U, 0x006E8798U, 0x006E87A8U, 0x006E87B8U, 0x006E87C8U, 0x006E87D8U, 0x006E87E8U,
    0x006E87F8U, 0x006E8808U, 0x006E8818U, 0x006E8828U, 0x006E8838U, 0x006E8848U, 0x006E8858U, 0x006E8868U,
    0x006E8878U, 0x006E8888U, 0x006E8898U, 0x006E8924U, 0x006E88A8U, 0x006E88B8U, 0x006E88C8U, 0x006E88D8U,
    0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E88E8U,
    0x006E88F8U, 0x006E8908U, 0x006E8918U, 0x00000000U,
};

u32 D_00755650[16] = {
    0x006F846CU, 0x006F8484U, 0x006F849CU, 0x006F8558U, 0x006F8568U, 0x006F8578U, 0x006F8588U, 0x006F8718U,
    0x006F8718U, 0x006F8718U, 0x006F8598U, 0x006F85A8U, 0x006F85B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755690[8] = {
    0x006FA2E8U, 0x006FA3DCU, 0x006FA44CU, 0x006FA46CU, 0x006FA530U, 0x006FA5B8U, 0x00000000U, 0x00000000U,
};

u32 D_007556B0[8] = {
    0x006FB104U, 0x006FB224U, 0x006FB274U, 0x006FB29CU, 0x006FB30CU, 0x006FB34CU, 0x00000000U, 0x00000000U,
};

u32 D_007556D0[8] = {
    0x006FB4B0U, 0x006FB5E8U, 0x006FB638U, 0x006FB660U, 0x006FB6D8U, 0x006FB6ECU, 0x00000000U, 0x00000000U,
};

u32 D_00755710[8] = {
    0x00707D78U, 0x00707D18U, 0x00707C9CU, 0x00707C9CU, 0x00707C9CU, 0x00707CD8U, 0x00707CD8U, 0x00000000U,
};

u32 D_00755730[8] = {
    0x0070CA5CU, 0x0070CB04U, 0x0070CB5CU, 0x0070CC40U, 0x0070CCD8U, 0x0070CD08U, 0x00000000U, 0x00000000U,
};

u32 D_007557F0[8] = {
    0x00711E68U, 0x00711EDCU, 0x00711F44U, 0x00711F84U, 0x00711FE4U, 0x00712000U, 0x00000000U, 0x00000000U,
};

u32 D_00755810[8] = {
    0x00712194U, 0x007122F4U, 0x0071237CU, 0x007124E0U, 0x00712670U, 0x007126A0U, 0x007126BCU, 0x00000000U,
};

u32 D_00755830[8] = {
    0x0071282CU, 0x0071284CU, 0x00712870U, 0x007128B0U, 0x007128ECU, 0x00712908U, 0x00000000U, 0x00000000U,
};

u32 D_00755890[8] = {
    0x00714D94U, 0x00714CBCU, 0x00714CE0U, 0x00714CF8U, 0x00714D10U, 0x00714D28U, 0x00714D68U, 0x00714D84U,
};
