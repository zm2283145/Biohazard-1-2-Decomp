/* GAME.BIN: script ops (s32 op(u32 *args), 0 returned) that only pass their first argument on to the function
   that does the work, or store it. */

#include "common.h"
#include "gamedecl.h"

void set_bounded_byte_bank_flag(s32 id);
void Map_ShowLevel(s32 n);
void force_player_terminal_state(s32 a);
void func_005479C0(s32 n);
void func_00547A10(s32 n);
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id);
void disable_grid_object(s8 id);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void invalidate_local_registry_ownership(void);

/* Script command: sets a flag in the bounded byte bank. */
s32 script_op_flag_value_adapter(u32 *args) {
    set_bounded_byte_bank_flag(args[0]);
    return 0;
}

/* Script command: shows a map level. */
s32 script_op_flag_value_adapter_5709e0(u32 *args) {
    Map_ShowLevel(args[0]);
    return 0;
}

/* Script command: stores a byte at an index in the session byte table. */
s32 script_op_store_indexed_byte_4b9d20(u32 *args) {
    D_0048AEB0[args[0]] = args[1];
    return 0;
}

/* Script command: forces the player into its terminal state. */
s32 script_op_actor_control_adapter_6671d0(u32 *args) {
    force_player_terminal_state(args[0]);
    return 0;
}

/* Script command: calls a scene routine with one parameter. */
s32 script_op_call_scene_parameter_577ab0(u32 *args) {
    func_005479C0(args[0]);
    return 0;
}

/* Script command: calls a second scene routine with one parameter. */
s32 script_op_call_scene_parameter_577b00(u32 *args) {
    func_00547A10(args[0]);
    return 0;
}

/* Script command: enables a room grid object and rebuilds the room's collision. */
s32 script_op_signed_byte_adapter_6ae310(s8 *args) {
    enable_room_grid_object_by_id_and_rebuild_collision_candidate(args[0]);
    return 0;
}

/* Script command: disables a room grid object. */
s32 script_op_signed_byte_adapter_6ae390(s8 *args) {
    disable_grid_object(args[0]);
    return 0;
}

/* Script command: clears one bit of the upper scene render mask. */
s32 script_op_word_adapter_5dcb60(u32 *args) {
    clear_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

/* Script command: sets one bit of the upper scene render mask. */
s32 script_op_word_adapter_5dcb90(u32 *args) {
    set_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

/* Script command: clears the local player's ownership in the registry. */
s32 script_op_call_681c70(u32 *args) {
    invalidate_local_registry_ownership();
    return 0;
}

typedef struct {
    s8 type;
    u8 pad1;
    s8 phase;
    u8 pad3[0xD];
    f32 x;
} SwayState;
typedef struct {
    u8 pad0[0xC];
    s16 amplitude;
    u16 period;
} SwayPlace;
extern SwayPlace D_006E3F30[][4];
extern SwayState D_3873D0[];
f32 func_003400C0(s16 a);

/* Moves each swaying part along x by a sine of its phase, then advances the phase. */
void tick_simple_component_sinusoidal_x_displacements(u8 *t);
#ifdef NON_MATCHING   /* 15 words differ: same length; the loop counter and the pointer to the actor end up in other registers, so the prologue copies and the first loop instructions are reordered */
void tick_simple_component_sinusoidal_x_displacements(u8 *t) {
    s8 base = *(s8 *)(t + 0xCD8);
    s32 i;
    s32 k;

    for (i = 0; (k = (s8)i) < *(s8 *)(t + 0xCD9); i = (s8)(k + 1)) {
        SwayState *s = &D_3873D0[base + k];
        u16 period = D_006E3F30[s->type][k].period;

        if (period != 0) {
            s->x = D_006E3F30[s->type][k].amplitude * func_003400C0((s16)(0x10000 / period) * s->phase);
            s->phase++;
            if (s->phase >= D_006E3F30[s->type][k].period) {
                s->phase = 0;
            }
        }
    }
}
#endif
