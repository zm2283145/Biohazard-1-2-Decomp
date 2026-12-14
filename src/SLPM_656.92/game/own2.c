/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */

#include "common.h"
#include "gamedecl.h"

extern s16 D_0024ADA8;
extern s8 D_0024B19C;
extern s8 D_0024B1A0;
extern s8 D_0024B1A4;
extern s8 D_0024B1A8;
extern s8 D_0024B1AC;
extern u8 D_0024B1D0;
extern u8 D_00386310[];
extern s32 D_00395720[];
extern s32 D_00395EA0[];
extern s8 D_003967D0[];
extern u8 D_00476DD0[];
extern u8 D_0048AC10[];
extern s32 D_0070DDB0[];
extern u8 D_0071A004[];
extern u8 D_00720BE1[];
extern u8 D_00760669[];
extern u8 D_00760670[];
extern s8 D_00766CF0[];
extern s8 D_00766DE0[];
extern u8 D_475080[];
extern u8 D_47C279[];
extern u8 D_4900F0[];
extern u8 D_490190[];

s32 f2_func_006A4680();
s32 configure_stream_channel_level_ramp(s32, s32, s32);
s32 get_session_mode_byte();
s32 is_session_submode_1_or_2();
s32 set_font_line_and_advance_size(s32);
s32 set_active_font_cursor_xy(s32, s32);
s32 set_active_font_draw_order_word78(s32);
s32 set_active_font_palette_index_word(s32);
s32 set_active_font_packed_rgba(s32);
s32 *get_plain_yes_no_label_unchecked(s32);
s32 set_bounded_byte_bank_flag(s32);
s32 Map_ShowLevel(s32);
s32 func_005479C0(s32);
s32 func_00547A10(s32);
s32 resolve_resource_byte_id_table16(u8);
s32 resolve_resource_byte_id_table32(u8);
s32 enable_resource_alternate_create(s16);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *, s8);
s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *, u8 *, s8);
s32 route_resource_operation_state_message_candidate(s32, s32, s32);
s32 func_0058A890(s32);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(void *);
s32 clear_indexed_upper_scene_render_mask_bit_candidate(s32);
s32 func_005CDB10(s32);
s32 func_005CED20();
s32 flush_queued_actor_control_publication_candidate(void *);
s32 actor_command_post_update_original_noop(void *);
s32 Char_SaveStart();
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(void *);
s32 serialize_actor_state_message_candidate(void *, s32);
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id);
void disable_grid_object(s8 id);
s32 initialize_command_state_one_without_activation_or_phase_reset_candidate();
s32 consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(u8 *);
s32 consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(u8 *);
s32 func_006A08C0();
s32 func_006A09A0();
s32 func_006A09C0();
s32 func_006A09D0();
s32 func_006A09E0();
s32 func_006A09F0();
s32 func_006A0A00();
s32 func_006A0A10();
s32 func_006A45B0();
s32 func_006A4630();
s32 func_006A4650();
s32 func_006A4660();
s32 func_006A4670();
s32 func_006A4690();
s32 func_006A46A0();
s32 initialize_actor_6d6de0_command_fields();
s32 func_006A4B00();
s32 func_006A4B80();
s32 func_006A4BA0();
s32 func_006A4BB0();
s32 func_006A4BC0();
s32 func_006A4BD0();
s32 func_006A4BE0();
s32 func_006A4BF0();
s32 func_006A55F0();
s32 func_006A5610();
s32 func_006A5620();
s32 func_006A5630();
s32 func_006A5640();
s32 func_006A5650();
s32 func_006A5660();
s32 func_006AE930();
s32 func_006B4540();
s32 func_006B4560();
s32 func_006B4570();
s32 func_006B4580();
s32 func_006B4590();
s32 func_006B45A0();
s32 func_006B45B0();
s32 initialize_actor_6ed9c0_record_flags();
s32 func_006CA670();
s32 func_006CA690();
s32 func_006CA6A0();
s32 func_006CA6B0();
s32 func_006CA6C0();
s32 func_006CA6D0();
s32 func_006CA6E0();
void *func_006EFE00();
s32 func_1B5090(s32 *);
s32 get_message_table_entry_text();
s32 get_message_string_second();
s32 **func_1C1DA0();
s32 memset(s32 *, s32, s32);
s32 strcpy(s8 *, s32);
void func_005CED80(void);
s32 func_0066CBD0(s16 *arg0);
s32 func_0066D6F0(s32 *arg0);
s32 func_0066DAC0(s32 *arg0);
s32 func_0066E210(void *arg0);
s32 func_0066E730(u8 *arg0);
s32 func_0066EB50(s32 *arg0);
s32 func_0066EB80(s32 *arg0);
s32 func_0066F2A0(void *arg0);
s32 func_0066FA80(s32 *arg0);
s32 func_0066FAA0(s32 *arg0);
s32 func_0066FC50(u8 *arg0);
s32 func_0066FC90(u8 *arg0);
s32 func_0066FCD0(u8 *arg0);
s32 func_0066FD10(u8 *arg0);
s32 func_006700C0(s8 *arg0);
s32 func_006700E0(s8 *arg0);
s32 func_00671410(s32 *arg0);
s32 func_00671690(s32 *arg0);
s32 func_00671810(void *arg0);
s32 func_00672150(void);
s32 func_00672180(s32 *arg0);
void func_006794E0(void *arg0);
void func_00679DC0(void *arg0);
void func_0067A7B0(void *arg0);
void func_0067B680(void *arg0);
void func_0067FEA0(void *arg0);
void func_00684DD0(void *arg0);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(void *arg0);
void func_006883F0(void *arg0);
void func_00688840(void);
s32 func_00697B70(s32 arg0);
void func_0069C590(void *arg0);
s32 func_0069C5C0(void *arg0);
void func_0069E1F0(void *arg0);
void func_0069E2E0(void *arg0);
s32 func_0069E4B0(void *arg0);
void func_006A07D0(void *arg0);
void func_006A33C0(void *arg0);
void func_006A3800(void *arg0);
void func_006A3EF0(void *arg0);
void func_006A3F40(void *arg0);
void func_006A44C0(void *arg0);
void func_006A4A10(void *arg0);
void func_006A54C0(void *arg0);
void func_006A9820(void *arg0);
void func_006ABD90(u8 *arg0);
void func_006B1770(u8 *arg0);
void func_006B18B0(void *arg0);
void func_006B2F00(void *arg0);
void func_006B43B0(void *arg0);
void func_006B4F30(void *arg0);
void func_006B4F40(void *arg0);
s8 *func_006BB160(void);
s8 *func_006BB1B0(void);
void func_006CA1C0(void);
void func_006CA520(void *arg0);
s32 func_006D08F0(void *arg0);
s32 func_006D0950(void *arg0);
s32 func_006D9C00(u32 *arg0);
void func_006DEF10(void *arg0);
void func_006E9A60(void *arg0);
void *func_006EA2E0(void *arg0, s16 *arg1);
void func_006EA340(void *arg0, void *arg1);
s32 func_006EA380(void *arg0, void *arg1);
void func_006EAFE0(s32 arg0, s16 *arg1);
void *func_006EB400(s32 arg0, void *arg1);
void *func_006EB560(s32 arg0, void *arg1);
void func_006ED570(void *arg0, void *arg1);
void func_006ED6E0(void *arg0, void *arg1);
void *func_006ED810(void *arg0);
void func_006ED940(void *arg0);
void *func_006ED960(s32 arg0, void *arg1);
void func_006ED9B0(void *arg0);
s32 func_006ED9E0(void *arg0, u8 *arg1);
void *func_006EE520(void *arg0, void *arg1);
void *func_006EEAE0(void *arg0, u8 *arg1);
void *func_006EF0F0(void *arg0, void *arg1);
void *func_006EF240(void *arg0, void *arg1);

/* If the item slot is in use, passes operation 4 on for it and runs its next step. */
void func_0058A830(s32 arg0) {
    s32 temp_a1;
    s32 temp_s0;

    temp_a1 = arg0 & 0xFF;
    if (*(D_003967D0 + (temp_a1 * 0x3C)) != 0) {
        temp_s0 = temp_a1 & 0xFFFF;
        route_resource_operation_state_message_candidate(temp_s0, 0, 4);
        func_0058A890(temp_s0);
    }
}

/* Toggles the pause-like flag on the pad button when the game is offline and not busy. */
void func_005CED80(void) {
    if ((get_session_mode_byte() != 1) && (D_0024ADA8 == 0)) {
        if (*(u8 *)0x491367 == 1) {
            *(u8 *)0x491364 = 1;
            return;
        }
        if (func_005CDB10(1) == 0) {
            if (*(s32 *)0x3136E0 & 0x4000) {
                if (*(u8 *)0x491364 != 0) {
                    func_006AE930();
                }
                *(u8 *)0x491364 = (u8)(*(u8 *)0x491364 ^ 1);
                return;
            }
            func_005CED20();
            return;
        }
        if (*(u8 *)0x491364 != 0) {
            func_006AE930();
        }
        *(u8 *)0x491364 = 0U;
    }
}

/* Script command: enables the alternate way an item resource is created. */
s32 func_0066CBD0(s16 *arg0) {
    enable_resource_alternate_create(*arg0);
    return 0;
}

/* Script command: sets a flag in the bounded byte bank. */
s32 func_0066D6F0(s32 *arg0) {
    set_bounded_byte_bank_flag(*arg0);
    return 0;
}

/* Script command: shows a map level. */
s32 func_0066DAC0(s32 *arg0) {
    Map_ShowLevel(*arg0);
    return 0;
}

/* Script command: stores a byte at an index in the session byte table. */
s32 func_0066E210(void *arg0) {
    *(D_0048AEB0 + *(s32 *)((u8 *)arg0 + 0)) = (s8)*(s32 *)((u8 *)arg0 + 4);
    return 0;
}

/* Clears the entry of a three-byte table row given by the first byte of the argument when it was set. */
s32 func_0066E730(u8 *arg0) {
    u8 *temp_v1;

    temp_v1 = D_4900F0 + (*arg0 * 3);
    if (*temp_v1 != 0) {
        *temp_v1 = 0xFF;
    }
    return 0;
}

/* Script command: sets a stream channel's level ramp to 0. */
s32 func_0066EB50(s32 *arg0) {
    configure_stream_channel_level_ramp(0, 0, *arg0);
    return 0;
}

/* Script command: sets a stream channel's level ramp to 0x7F. */
s32 func_0066EB80(s32 *arg0) {
    configure_stream_channel_level_ramp(0, 0x7F, *arg0);
    return 0;
}

/* Script command: stores a byte at an index in a session byte table. */
s32 func_0066F2A0(void *arg0) {
    *(D_490190 + *(s32 *)((u8 *)arg0 + 0)) = (s8)*(s32 *)((u8 *)arg0 + 4);
    return 0;
}

/* Script command: calls a scene routine with one parameter. */
s32 func_0066FA80(s32 *arg0) {
    func_005479C0(*arg0);
    return 0;
}

/* Script command: calls a second scene routine with one parameter. */
s32 func_0066FAA0(s32 *arg0) {
    func_00547A10(*arg0);
    return 0;
}

/* Script command: clears flag 0x80 of an actor's mapping entry. */
s32 func_0066FC50(u8 *arg0) {
    u8 *temp_a0;

    temp_a0 = D_475080 + (resolve_resource_byte_id_table32(*arg0) & 0xFF);
    *temp_a0 &= 0x7F;
    return 0;
}

/* Script command: sets flag 0x80 of an actor's mapping entry. */
s32 func_0066FC90(u8 *arg0) {
    u8 *temp_a0;

    temp_a0 = D_475080 + (resolve_resource_byte_id_table32(*arg0) & 0xFF);
    *temp_a0 |= 0x80;
    return 0;
}

/* Script command: clears flag 0x80 of an actor's alternate mapping entry. */
s32 func_0066FCD0(u8 *arg0) {
    u8 *temp_a0;

    temp_a0 = D_475080 + (resolve_resource_byte_id_table16(*arg0) & 0xFF);
    *temp_a0 &= 0x7F;
    return 0;
}

/* Script command: sets flag 0x80 of an actor's alternate mapping entry. */
s32 func_0066FD10(u8 *arg0) {
    u8 *temp_a0;

    temp_a0 = D_475080 + (resolve_resource_byte_id_table16(*arg0) & 0xFF);
    *temp_a0 |= 0x80;
    return 0;
}

/* Script command: enables a room grid object and rebuilds the room's collision. */
s32 func_006700C0(s8 *arg0) {
    enable_room_grid_object_by_id_and_rebuild_collision_candidate(*arg0);
    return 0;
}

/* Script command: disables a room grid object. */
s32 func_006700E0(s8 *arg0) {
    disable_grid_object(*arg0);
    return 0;
}

/* Script command: clears one bit of the upper scene render mask. */
s32 func_00671410(s32 *arg0) {
    clear_indexed_upper_scene_render_mask_bit_candidate(*arg0);
    return 0;
}

/* Script command: stores a halfword in a session value. */
s32 func_00671690(s32 *arg0) {
    *(s16 *)0x475078 = (s16)*arg0;
    return 0;
}

/* Script command: stores a byte in a player's record. */
s32 func_00671810(void *arg0) {
    *(D_47C279 + (*(s32 *)((u8 *)arg0 + 0) * 0x1100)) = (s8)*(s32 *)((u8 *)arg0 + 4);
    return 0;
}

/* Clears the four halfwords of a counter table. */
s32 func_00672150(void) {
    u32 var_a0;
    void *temp_v0;

    var_a0 = 0;
    do {
        temp_v0 = D_0048AC10 + (var_a0 * 2);
        var_a0 += 1;
        *(s16 *)((u8 *)temp_v0 + 0x1318) = 0;
    } while (var_a0 < 4U);
    return 0;
}

/* Script command: stores a halfword in a session value. */
s32 func_00672180(s32 *arg0) {
    *(s16 *)0x491190 = (s16)*arg0;
    return 0;
}

/* Moves to the next phase and sets a one-second wait scaled by the frame rate. */
void func_006794E0(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xA) = (u8)(*(u8 *)((u8 *)arg0 + 0xA) + 1);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16)(0x3C / (s32)D_0024B1D0);
    *(s8 *)((u8 *)arg0 + 0xC9E) = 1;
}

/* Moves to the next phase and sets a one-second wait scaled by the frame rate. */
void func_00679DC0(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xA) = (u8)(*(u8 *)((u8 *)arg0 + 0xA) + 1);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16)(0x3C / (s32)D_0024B1D0);
    *(s8 *)((u8 *)arg0 + 0xC9E) = 1;
}

/* Moves to the next phase and sets a one-second wait scaled by the frame rate. */
void func_0067A7B0(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xA) = (u8)(*(u8 *)((u8 *)arg0 + 0xA) + 1);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16)(0x3C / (s32)D_0024B1D0);
}

/* Moves to the next phase and sets a one-second wait scaled by the frame rate. */
void func_0067B680(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xA) = (u8)(*(u8 *)((u8 *)arg0 + 0xA) + 1);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16)(0x3C / (s32)D_0024B1D0);
}

/* Resets the actor's state for its next life: first byte cleared, control value 0x1F, flags set and a byte set. */
void func_0067FEA0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0x1F;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xBBD) = 1;
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 0x201);
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 8);
}

/* Puts the actor in action 1, substate 0x17. */
void func_00684DD0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x17;
}

/* Sets four bytes of the actor to 0xFF. */
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0xCE6) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE5) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE4) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0xCE7) = 0xFF;
}

/* Puts the actor in action 1, substate 0x25. */
void func_006883F0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x25;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
}

/* Clears two work tables and the five counters that go with them. */
void func_00688840(void) {
    memset(D_00395720, 0, 0x400);
    memset(D_00395EA0, 0, 0x930);
    D_0024B1AC = 0;
    D_0024B1A8 = 0;
    D_0024B1A4 = 0;
    D_0024B1A0 = 0;
    D_0024B19C = 0;
}

/* Returns 1 for 0, or the bit mask for the given bit number. */
s32 func_00697B70(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 == 0) {
        return 1;
    }
    return (1 << temp_v1) & 0xFFFF;
}

/* Puts the actor in action 1, substate 4 and copies its saved facing. */
void func_0069C590(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 4;
    *(u8 *)((u8 *)arg0 + 0xA) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    *(s16 *)((u8 *)arg0 + 0x92) = (s16)*(s16 *)((u8 *)arg0 + 0xD78);
}

/* Tells whether the actor's two position vectors are equal. */
s32 func_0069C5C0(void *arg0) {
    s32 var_v0;

    if (*(f32 *)((u8 *)arg0 + 0xD30) != *(f32 *)((u8 *)arg0 + 0xC60)) {
        return 0;
    }
    if (*(f32 *)((u8 *)arg0 + 0xD34) != *(f32 *)((u8 *)arg0 + 0xC64)) {
        return 0;
    }
    var_v0 = 1;
    if (*(f32 *)((u8 *)arg0 + 0xD38) != *(f32 *)((u8 *)arg0 + 0xC68)) {
        var_v0 = 0;
    }
    return var_v0 & 0xFF;
}

/* Resets the actor's state: first byte cleared, control value 0xF and a byte cleared. */
void func_0069E1F0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0xF;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xC55) = 0;
}

/* Puts the actor in action 7, substate 0. */
void func_0069E2E0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 7;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Tells whether the actor's state byte is neither 0 nor 4. */
s32 func_0069E4B0(void *arg0) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 8);
    if (temp_v0 == 0) {
        return 0;
    }
    return temp_v0 != 4;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006A07D0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_006A08C0();
        break;
    case 1:
        func_006A09A0();
        break;
    case 2:
        func_006A0A10();
        break;
    case 3:
        func_006A09E0();
        break;
    case 5:
        func_006A09C0();
        break;
    case 6:
        func_006A09D0();
        break;
    case 7:
        func_006A09F0();
        break;
    case 4:
        func_006A0A00();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* In an online session, sends the actor's current action record. */
void func_006A33C0(void *arg0) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(arg0, *(s8 *)((u8 *)arg0 + 0xC54));
    }
}

/* Puts the actor in action 5, substate 0. */
void func_006A3800(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 5;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1, substate 0x12, saves its start state and publishes the change. */
void func_006A3EF0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 0x12;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Puts the actor in action 3, substate 0x13, saves its start state and publishes the change. */
void func_006A3F40(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 3;
    *(s8 *)((u8 *)arg0 + 9) = 0x13;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006A44C0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_006A45B0();
        break;
    case 1:
        func_006A4630();
        break;
    case 2:
        func_006A46A0();
        break;
    case 3:
        func_006A4670();
        break;
    case 5:
        func_006A4650();
        break;
    case 6:
        func_006A4660();
        break;
    case 7:
        f2_func_006A4680();
        break;
    case 4:
        func_006A4690();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006A4A10(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_006A4B00();
        break;
    case 1:
        func_006A4B80();
        break;
    case 2:
        func_006A4BF0();
        break;
    case 3:
        func_006A4BC0();
        break;
    case 5:
        func_006A4BA0();
        break;
    case 6:
        func_006A4BB0();
        break;
    case 7:
        func_006A4BD0();
        break;
    case 4:
        func_006A4BE0();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006A54C0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        initialize_command_state_one_without_activation_or_phase_reset_candidate();
        break;
    case 1:
        func_006A55F0();
        break;
    case 2:
        func_006A5660();
        break;
    case 3:
        func_006A5630();
        break;
    case 5:
        func_006A5610();
        break;
    case 6:
        func_006A5620();
        break;
    case 7:
        func_006A5640();
        break;
    case 4:
        func_006A5650();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Resets the actor's state for its next life: first byte cleared, control value 0x1F, flags set and a byte set. */
void func_006A9820(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0x1F;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xBBD) = 1;
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 0x201);
    *(s32 *)((u8 *)arg0 + 0xCB0) = (s32)(*(s32 *)((u8 *)arg0 + 0xCB0) | 8);
}

/* In action 1, substate 7, copies the actor's position to a saved position, then aligns the actor to its ground
   normal and commits its matrix. */
void func_006ABD90(u8 *arg0) {
    if ((*(u8 *)((u8 *)arg0 + 8) == 1) && (*(u8 *)((u8 *)arg0 + 9) == 7)) {
        *(f32 *)((u8 *)arg0 + 0x80) = (f32)*(f32 *)((u8 *)arg0 + 0x38);
        *(f32 *)((u8 *)arg0 + 0x84) = (f32)*(f32 *)((u8 *)arg0 + 0x3C);
        *(f32 *)((u8 *)arg0 + 0x88) = (f32)*(f32 *)((u8 *)arg0 + 0x40);
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(arg0 + 0xD30, arg0 + 0xD18, *(s8 *)((u8 *)arg0 + 0xBBB));
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(arg0);
}

/* In action 1, substate 7, copies the actor's position to a saved position, then aligns the actor to its ground
   normal and commits its matrix. */
void func_006B1770(u8 *arg0) {
    if ((*(u8 *)((u8 *)arg0 + 8) == 1) && (*(u8 *)((u8 *)arg0 + 9) == 7)) {
        *(f32 *)((u8 *)arg0 + 0x80) = (f32)*(f32 *)((u8 *)arg0 + 0x38);
        *(f32 *)((u8 *)arg0 + 0x84) = (f32)*(f32 *)((u8 *)arg0 + 0x3C);
        *(f32 *)((u8 *)arg0 + 0x88) = (f32)*(f32 *)((u8 *)arg0 + 0x40);
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(arg0 + 0xD30, arg0 + 0xD18, *(s8 *)((u8 *)arg0 + 0xBBB));
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(arg0);
}

/* Puts the actor in action 1, substate 8. */
void func_006B18B0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

/* Puts the actor in action 1 and resets its state, with a target value copied from a table. */
void func_006B2F00(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x540) = 1;
    *(s16 *)((u8 *)arg0 + 0xC) = 1;
    *(s32 *)((u8 *)arg0 + 0x1D8) = (s32)*(s32 *)0x24970C;
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006B43B0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        initialize_actor_6d6de0_command_fields();
        break;
    case 1:
        func_006B4540();
        break;
    case 2:
        func_006B45B0();
        break;
    case 3:
        func_006B4580();
        break;
    case 5:
        func_006B4560();
        break;
    case 6:
        func_006B4570();
        break;
    case 7:
        func_006B4590();
        break;
    case 4:
        func_006B45A0();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Sets the actor's first state byte to 1. */
void func_006B4F30(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

/* Sets the actor's first state byte to 1. */
void func_006B4F40(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

/* Copies a message string into a buffer (or empties the buffer when there is none) and returns the buffer. */
s8 *func_006BB160(void) {
    s32 temp_v0;

    temp_v0 = get_message_table_entry_text();
    if (temp_v0 == 0) {
        D_00766DE0[0] = 0;
    } else {
        strcpy(D_00766DE0, temp_v0);
    }
    return D_00766DE0;
}

/* Copies the second message string into a buffer (or empties the buffer when there is none) and returns the
   buffer. */
s8 *func_006BB1B0(void) {
    s32 temp_v0;

    temp_v0 = get_message_string_second();
    if (temp_v0 == 0) {
        D_00766CF0[0] = 0;
    } else {
        strcpy(D_00766CF0, temp_v0);
    }
    return D_00766CF0;
}

/* Draws a two-line question with a yes and no choice, highlighting the current answer. */
void func_006CA1C0(void) {
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x96, 0xB8);
    func_1B5090(*func_1C1DA0());
    set_active_font_cursor_xy(0x96, 0xCC);
    func_1B5090(*(s32 **)((u8 *)(func_1C1DA0()) + 4));
    if (D_00720BE1[0] == 0) {
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(D_0070DDB0);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
        return;
    }
    set_active_font_packed_rgba(0x80808080);
    func_1B5090(get_plain_yes_no_label_unchecked(0));
    func_1B5090(D_0070DDB0);
    set_active_font_packed_rgba(0x80000080);
    func_1B5090(get_plain_yes_no_label_unchecked(1));
}

/* Runs the handler for the NPC's current command state, then its common updates. */
void func_006CA520(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        initialize_actor_6ed9c0_record_flags();
        break;
    case 1:
        func_006CA670();
        break;
    case 2:
        func_006CA6E0();
        break;
    case 3:
        func_006CA6B0();
        break;
    case 5:
        func_006CA690();
        break;
    case 6:
        func_006CA6A0();
        break;
    case 7:
        func_006CA6C0();
        break;
    case 4:
        func_006CA6D0();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(arg0);
    flush_queued_actor_control_publication_candidate(arg0);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(arg0);
    actor_command_post_update_original_noop(arg0);
}

/* Tells whether the actor's two position vectors are equal. */
s32 func_006D08F0(void *arg0) {
    s32 var_v0;

    if (*(f32 *)((u8 *)arg0 + 0xD2C) != *(f32 *)((u8 *)arg0 + 0xC60)) {
        return 0;
    }
    if (*(f32 *)((u8 *)arg0 + 0xD30) != *(f32 *)((u8 *)arg0 + 0xC64)) {
        return 0;
    }
    var_v0 = 1;
    if (*(f32 *)((u8 *)arg0 + 0xD34) != *(f32 *)((u8 *)arg0 + 0xC68)) {
        var_v0 = 0;
    }
    return var_v0 & 0xFF;
}

/* Tells whether the actor's saved position equals its target position. */
s32 func_006D0950(void *arg0) {
    s32 var_v0;

    if (*(f32 *)((u8 *)arg0 + 0xABC) != *(f32 *)((u8 *)arg0 + 0xC60)) {
        return 0;
    }
    if (*(f32 *)((u8 *)arg0 + 0xAC0) != *(f32 *)((u8 *)arg0 + 0xC64)) {
        return 0;
    }
    var_v0 = 1;
    if (*(f32 *)((u8 *)arg0 + 0xAC4) != *(f32 *)((u8 *)arg0 + 0xC68)) {
        var_v0 = 0;
    }
    return var_v0 & 0xFF;
}

/* Flags one of the first three player actors (when it is in use) and returns 0. */
s32 func_006D9C00(u32 *arg0) {
    u32 temp_a0;
    void *temp_a1;

    temp_a0 = *arg0;
    if (temp_a0 >= 3U) {
        return 0;
    }
    temp_a1 = D_00476DD0 + (temp_a0 * 0x1100);
    if (*(s8 *)((u8 *)temp_a1 + 0) == 0) {
        return 0;
    }
    *(s8 *)((u8 *)temp_a1 + 0x32) = 1;
    *(s32 *)((u8 *)temp_a1 + 0xBB8) = (s32)(*(s32 *)((u8 *)temp_a1 + 0xBB8) | 0x10000000);
    return 0;
}

/* Puts the actor in action 1, substate 0xE1, saves its start state and publishes the change. */
void func_006DEF10(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(u8 *)((u8 *)arg0 + 9) = 0xE1;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    Char_SaveStart();
    serialize_actor_state_message_candidate(arg0, 3);
}

/* Copies a second byte of the actor's data into a send buffer, taking it from one pair of fields or the other. */
void func_006E9A60(void *arg0) {
    u8 var_a0;
    u8 var_a1;

    var_a1 = *(u8 *)((u8 *)arg0 + 0x14A);
    if (var_a1 != 0xFF) {
        var_a0 = *(u8 *)((u8 *)arg0 + 0x14B);
    } else {
        var_a1 = *(u8 *)((u8 *)arg0 + 0x148);
        var_a0 = *(u8 *)((u8 *)arg0 + 0x149);
    }
    if (!(var_a1 & 0xFF)) {
        D_0071A004[0] = var_a0;
    }
}

/* Creates an actor from a spawn record, stores its id and clears its slot's owner mark; returns the actor or NULL. */
void *func_006EA2E0(void *arg0, s16 *arg1) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = (s16)*arg1;
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(D_00386310 + *(u8 *)((u8 *)temp_v0 + 0xBB0)) = 0xFF;
    *(s16 *)((u8 *)temp_v0 + 0x540) = (s16)*arg1;
    return temp_v0;
}

/* Copies two actor values into the record and the shared work bytes. */
void func_006EA340(void *arg0, void *arg1) {
    *(u8 *)((u8 *)arg1 + 0x21) = (u8)*(u8 *)((u8 *)arg0 + 0xBB6);
    D_0071A004[0] = *(D_00386310 + *(u8 *)((u8 *)arg0 + 0xBB0));
    D_0071A005[0] = *(u8 *)((u8 *)arg0 + 0xBB6);
}

/* Copies an owner byte for an actor from a record, counts it up (not past 0xFE) and stores its second byte. */
s32 func_006EA380(void *arg0, void *arg1) {
    u8 *temp_a2;
    u8 *temp_a2_2;

    *(D_00386310 + *(u8 *)((u8 *)arg0 + 0)) = *(u8 *)((u8 *)arg1 + 0);
    temp_a2 = D_00386310 + *(u8 *)((u8 *)arg0 + 0);
    *temp_a2 += 1;
    temp_a2_2 = D_00386310 + *(u8 *)((u8 *)arg0 + 0);
    if (*temp_a2_2 == 0xFF) {
        *temp_a2_2 = 0xFE;
    }
    *(u8 *)((u8 *)arg0 + 0x21) = (u8)*(u8 *)((u8 *)arg1 + 1);
    return 0;
}

/* Creates an actor at the given position in action 2, substate 3 and flags it. */
void func_006EAFE0(s32 arg0, s16 *arg1) {
    void *temp_v0;

    temp_v0 = func_006EFE00();
    if (temp_v0 != NULL) {
        *(f32 *)((u8 *)temp_v0 + 0x38) = (f32)*arg1;
        *(s8 *)((u8 *)temp_v0 + 8) = 2;
        *(s8 *)((u8 *)temp_v0 + 9) = 3;
        *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
        *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
        *(s8 *)((u8 *)temp_v0 + 0xC55) = 1;
        *(u8 *)((u8 *)temp_v0 + 0x115) = (u8)(*(u8 *)((u8 *)temp_v0 + 0x115) | 1);
    }
}

/* Creates an actor in action 1 from a spawn record and stores its extra values; returns it or NULL. */
void *func_006EB400(s32 arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(s8 *)((u8 *)temp_v0 + 8) = 1;
    *(u8 *)((u8 *)temp_v0 + 9) = (u8)*(u8 *)((u8 *)arg1 + 2);
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    *(s16 *)((u8 *)temp_v0 + 0xE) = (s16)*(s16 *)((u8 *)arg1 + 0);
    *(u8 *)((u8 *)temp_v0 + 0xCFF) = (u8)*(u8 *)((u8 *)arg1 + 3);
    return temp_v0;
}

/* Creates an actor from a spawn record: position, facing, ids and data bytes; returns it or NULL. */
void *func_006EB560(s32 arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(u8 *)((u8 *)temp_v0 + 0x115) = (u8)(*(u8 *)((u8 *)temp_v0 + 0x115) | 1);
    *(f32 *)((u8 *)temp_v0 + 0x38) = (f32)*(s16 *)((u8 *)arg1 + 0);
    *(f32 *)((u8 *)temp_v0 + 0x3C) = (f32)*(s16 *)((u8 *)arg1 + 2);
    *(f32 *)((u8 *)temp_v0 + 0x40) = (f32)*(s16 *)((u8 *)arg1 + 4);
    *(s16 *)((u8 *)temp_v0 + 0x92) = (s16)*(s16 *)((u8 *)arg1 + 8);
    *(s16 *)((u8 *)temp_v0 + 0xCFC) = (s16)*(s16 *)((u8 *)arg1 + 0xC);
    *(s16 *)((u8 *)temp_v0 + 0x540) = (s16)*(s16 *)((u8 *)arg1 + 0xA);
    *(u8 *)((u8 *)temp_v0 + 0x148) = (u8)*(u8 *)((u8 *)arg1 + 0xE);
    *(u8 *)((u8 *)temp_v0 + 0x149) = (u8)*(u8 *)((u8 *)arg1 + 0xF);
    *(u8 *)((u8 *)temp_v0 + 0x14A) = (u8)*(u8 *)((u8 *)arg1 + 0x10);
    *(u8 *)((u8 *)temp_v0 + 0x14B) = (u8)*(u8 *)((u8 *)arg1 + 0x11);
    *(u8 *)((u8 *)temp_v0 + 0x141) = (u8)*(u8 *)((u8 *)arg1 + 0x12);
    *(s8 *)((u8 *)temp_v0 + 8) = 3;
    *(s8 *)((u8 *)temp_v0 + 9) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    return temp_v0;
}

/* Copies two actor values into the shared work bytes and the record. */
void func_006ED570(void *arg0, void *arg1) {
    D_0071A004[0] = *(u8 *)((u8 *)arg0 + 6);
    D_0071A005[0] = *(u8 *)((u8 *)arg0 + 0xC48);
    *(u8 *)((u8 *)arg1 + 0x2A) = (u8)D_0071A005[0];
}

/* Copies two actor values into the shared work bytes and the record. */
void func_006ED6E0(void *arg0, void *arg1) {
    D_0071A004[0] = *(u8 *)((u8 *)arg0 + 6);
    D_0071A005[0] = *(D_00760669 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60));
    *(u8 *)((u8 *)arg1 + 0x39) = (u8)D_0071A005[0];
}

/* Creates an actor in action 2, substate 0 with an unset id; returns it or NULL. */
void *func_006ED810(void *arg0) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = -1;
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(s8 *)((u8 *)temp_v0 + 8) = 2;
    *(s8 *)((u8 *)temp_v0 + 9) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    *(s32 *)((u8 *)temp_v0 + 0x1D8) = (s32)*(s32 *)0x24970C;
    *(s16 *)((u8 *)temp_v0 + 0x540) = -1;
    return temp_v0;
}

/* Copies two actor values into the shared work bytes. */
void func_006ED940(void *arg0) {
    D_0071A004[0] = *(u8 *)((u8 *)arg0 + 0xCB7);
    D_0071A005[0] = *(u8 *)((u8 *)arg0 + 0xCB6);
}

/* Creates an actor and stores two bytes of its spawn data; returns it or NULL. */
void *func_006ED960(s32 arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(u8 *)((u8 *)temp_v0 + 0xCB7) = (u8)*(u8 *)((u8 *)arg1 + 0);
    *(u8 *)((u8 *)temp_v0 + 0xCB6) = (u8)*(u8 *)((u8 *)arg1 + 1);
    return temp_v0;
}

/* Copies one actor value into the shared work byte. */
void func_006ED9B0(void *arg0) {
    D_0071A004[0] = *(D_00760670 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60));
}

/* Script command: stores a byte in a record. */
s32 func_006ED9E0(void *arg0, u8 *arg1) {
    *(u8 *)((u8 *)arg0 + 0x40) = (u8)*arg1;
    return 0;
}

/* Creates an actor from a spawn record, sets its flag and copies its id and data bytes; returns it or NULL. */
void *func_006EE520(void *arg0, void *arg1) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = (s16)*(s16 *)((u8 *)arg1 + 0xC);
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(s8 *)((u8 *)temp_v0 + 0xD6D) = 1;
    *(s16 *)((u8 *)temp_v0 + 0x540) = (s16)*(s16 *)((u8 *)arg1 + 0);
    *(u8 *)((u8 *)temp_v0 + 0x148) = (u8)*(u8 *)((u8 *)arg1 + 2);
    *(u8 *)((u8 *)temp_v0 + 0x149) = (u8)*(u8 *)((u8 *)arg1 + 3);
    *(u8 *)((u8 *)temp_v0 + 0x14A) = (u8)*(u8 *)((u8 *)arg1 + 4);
    *(u8 *)((u8 *)temp_v0 + 0x14B) = (u8)*(u8 *)((u8 *)arg1 + 5);
    *(u8 *)((u8 *)temp_v0 + 0x141) = (u8)*(u8 *)((u8 *)arg1 + 6);
    *(u8 *)((u8 *)temp_v0 + 0x13E) = (u8)*(u8 *)((u8 *)arg1 + 8);
    *(u8 *)((u8 *)temp_v0 + 0xB37) = (u8)*(u8 *)((u8 *)arg1 + 7);
    return temp_v0;
}

/* Creates an actor in action 4 with an unset id; returns it or NULL. */
void *func_006EEAE0(void *arg0, u8 *arg1) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = -1;
    *(s8 *)((u8 *)arg0 + 0x45) = 1;
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(u8 *)((u8 *)temp_v0 + 0x32) = 0xFF;
    *(u8 *)((u8 *)temp_v0 + 0x115) = (u8)(*(u8 *)((u8 *)temp_v0 + 0x115) | 1);
    *(u8 *)((u8 *)temp_v0 + 0xD00) = (u8)*arg1;
    *(s8 *)((u8 *)temp_v0 + 8) = 4;
    *(s8 *)((u8 *)temp_v0 + 9) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    *(s16 *)((u8 *)temp_v0 + 0x540) = -1;
    return temp_v0;
}

/* Creates an actor from a spawn record, sets its flag and copies its id and data bytes; returns it or NULL. */
void *func_006EF0F0(void *arg0, void *arg1) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = (s16)*(s16 *)((u8 *)arg1 + 0);
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(s8 *)((u8 *)temp_v0 + 0xD44) = 1;
    *(s16 *)((u8 *)temp_v0 + 0x540) = (s16)*(s16 *)((u8 *)arg1 + 0);
    *(u8 *)((u8 *)temp_v0 + 0x148) = (u8)*(u8 *)((u8 *)arg1 + 2);
    *(u8 *)((u8 *)temp_v0 + 0x149) = (u8)*(u8 *)((u8 *)arg1 + 3);
    *(u8 *)((u8 *)temp_v0 + 0x14A) = (u8)*(u8 *)((u8 *)arg1 + 4);
    *(u8 *)((u8 *)temp_v0 + 0x14B) = (u8)*(u8 *)((u8 *)arg1 + 5);
    *(u8 *)((u8 *)temp_v0 + 0x141) = (u8)*(u8 *)((u8 *)arg1 + 6);
    *(u8 *)((u8 *)temp_v0 + 0x13E) = (u8)*(u8 *)((u8 *)arg1 + 8);
    *(u8 *)((u8 *)temp_v0 + 0xB37) = (u8)*(u8 *)((u8 *)arg1 + 7);
    return temp_v0;
}

/* Creates an actor in action 4 at a position and copies its id and data bytes from a spawn record; returns it or
   NULL. */
void *func_006EF240(void *arg0, void *arg1) {
    void *temp_v0;

    *(s16 *)((u8 *)arg0 + 0x1C) = -1;
    *(s8 *)((u8 *)arg0 + 0x45) = 1;
    temp_v0 = func_006EFE00();
    if (temp_v0 == NULL) {
        return NULL;
    }
    *(u8 *)((u8 *)temp_v0 + 0x32) = 0xFF;
    *(u8 *)((u8 *)temp_v0 + 0x115) = (u8)(*(u8 *)((u8 *)temp_v0 + 0x115) | 1);
    *(s8 *)((u8 *)temp_v0 + 8) = 4;
    *(u8 *)((u8 *)temp_v0 + 9) = (u8)*(u8 *)((u8 *)arg1 + 0);
    *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
    *(s8 *)((u8 *)temp_v0 + 0xB) = 0;
    *(f32 *)((u8 *)temp_v0 + 0x38) = (f32)*(s32 *)((u8 *)arg0 + 0x10);
    *(f32 *)((u8 *)temp_v0 + 0x3C) = (f32)*(s32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)temp_v0 + 0x40) = (f32)*(s32 *)((u8 *)arg0 + 0x18);
    *(u8 *)((u8 *)temp_v0 + 0xB37) = (u8)*(u8 *)((u8 *)arg1 + 7);
    *(u8 *)((u8 *)temp_v0 + 0x140) = (u8)*(u8 *)((u8 *)arg1 + 1);
    *(u8 *)((u8 *)temp_v0 + 0x148) = (u8)*(u8 *)((u8 *)arg1 + 2);
    *(u8 *)((u8 *)temp_v0 + 0x149) = (u8)*(u8 *)((u8 *)arg1 + 3);
    *(u8 *)((u8 *)temp_v0 + 0x14A) = (u8)*(u8 *)((u8 *)arg1 + 4);
    *(u8 *)((u8 *)temp_v0 + 0x14B) = (u8)*(u8 *)((u8 *)arg1 + 5);
    *(u8 *)((u8 *)temp_v0 + 0x141) = (u8)*(u8 *)((u8 *)arg1 + 6);
    *(u8 *)((u8 *)temp_v0 + 0x13E) = (u8)*(u8 *)((u8 *)arg1 + 8);
    *(s16 *)((u8 *)temp_v0 + 0x540) = -1;
    return temp_v0;
}
