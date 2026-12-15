/* BOTH GAMES | game > game flow > flags and messages > flags_and_messages.c */
/* GAME.BIN: the scene's flags: the event flags (D_0048AD90), the per-player flags (D_0048AC10:
   online, 0x10 words a player) and the 16-bit flag words of D_0048AFB0 (6 a row); changes are
   passed on to the other players (send_or_apply_scenario_flag_owner_byte, Net_SendFlagWord). */

#include "common.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"

extern u32 D_0048AD90[];
extern u32 D_0048AC10[][0x10];
extern u8 D_0048AE10[];         /* flags, a bit each */
extern u16 D_0048BDE0[];        /* the map levels shown, a bit each */

void send_or_apply_scenario_flag_owner_byte(s32 id, s32 on, s32 player);
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(s32 a, s32 b, s32 c, s32 d, s32 e);
void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(void *o, u8 model);
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(void *e);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);
void clear_room_flag_slot_three_and_notify(u8 a, u8 b);
void *Zone_FindDoor(u8 id);

/* request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with c, d, mode 2. */
void request_mode2_spk_text(s32 a, s32 c, s32 d) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(a, 2, c, d, 1);
}

/* request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with d and mode 1. */
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(a, 0, 0, d, 1);
}

/* request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with d and e. */
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 a, s32 d, s32 e) {
    request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup(a, 0, 0, d, e);
}

#ifdef VERSION_F2
void func_00690E30(void *o, u8 model);
#endif
/* Only passes on to admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate. */
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(void *o, u8 model) {
#ifdef VERSION_F2
    func_00690E30(o, model);
#else
    admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(o, model);
#endif
}

/* For a player (type 0): a job (tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate) holding room model `model` with b. */
void create_actor_bound_callback_task(u8 *o, u8 model, u8 b) {
    u8 *e;

    if (o[2] == 0 && (e = create_callback_task(0, tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate)) != NULL) {
        bind_model_slot_to_external_pose_and_copy_current_pose(model, e + 0x30);
        e[6] = model;
        e[4] = b;
        FIELD(e, u8 *, 0x28) = o;
    }
}

/* Sets event flag n. */
void EvFlag_Set(u32 n) {
#ifdef VERSION_F2
    if (n < 0x200) {
#endif
    D_0048AD90[n >> 5] |= 1 << (n & 0x1F);
}
#ifdef VERSION_F2
}
#endif

/* Clears event flag n. */
void EvFlag_Clear(u32 n) {
#ifdef VERSION_F2
    if (n < 0x200) {
#endif
    D_0048AD90[n >> 5] &= ~(1 << (n & 0x1F));
}
#ifdef VERSION_F2
}
#endif

/* An event flag set (on) or cleared, told to the others as ours. */
/* likely: EvFlag_PutAsOurs (high; sets or clears an event flag and sends it to the others as our player;
   not applied: another overlay has its own function at this address) */
void EvFlag_PutAsOurs(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    send_or_apply_scenario_flag_owner_byte(id, on, (u8)(D_0048BF60.unk1D + 1));
}

/* The same, told as the scene's. */
/* likely: EvFlag_PutAsScene (high; sets or clears an event flag and sends it to the others as the scene;
   not applied: another overlay has its own function at this address) */
void EvFlag_PutAsScene(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    send_or_apply_scenario_flag_owner_byte(id, on, 0);
}

/* A player's flag (online; offline the one set). */
/* likely: PlayerFlag_Set (high; sets bit n of a player flag block D_0048AC10;
   not applied: another overlay has its own function at this address) */
void PlayerFlag_Set(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n < 0x200) {
#endif
    if (is_idle() == 1) {
        D_0048AC10[player][n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC10[0][n >> 5] |= 1 << (n & 0x1F);
    }
}
#ifdef VERSION_F2
}
#endif

#ifdef VERSION_F2
s32 is_idle(void);
#endif
/* Clears a player's flag (online; offline the one set). */
void PlayerFlag_Clear(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n < 0x200) {
#endif
    if (is_idle() == 1) {
        D_0048AC10[player][n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048AC10[0][n >> 5] &= ~(1 << (n & 0x1F));
    }
}
#ifdef VERSION_F2
}
#endif

/* Sets (on) or clears a player's flag. */
void PlayerFlag_Put(u32 n, s32 on, u8 player) {
    if (on != 0) {
        PlayerFlag_Set(n, player);
    } else {
        PlayerFlag_Clear(n, player);
    }
}

/* Clears bit of flag word (row, col). */
void FlagWord_Clear(s32 row, s32 bit, s32 col) {
    D_0048AFB0[row][(u8)col] &= ~(1 << bit);
}

/* Sets bit of flag word (row, col). */
void FlagWord_Set(s32 row, s32 bit, s32 col) {
    D_0048AFB0[row][(u8)col] |= 1 << bit;
}

/* Sets or clears a bit of row's word 2 and tells the others. */
void set_room_flag_channel_two(u8 row, u8 bit, s32 on) {
    if (on != 0) {
        D_0048AFB0[row][2] |= 1 << bit;
        Net_SendFlagWord(row, bit, 1, 2);
    } else {
        D_0048AFB0[row][2] &= ~(1 << bit);
        Net_SendFlagWord(row, bit, 0, 2);
    }
}

/* Sets bit of flag word (row, col) and tells the others. */
void FlagWord_SetTold(s32 row, s32 bit, s32 col) {
    FlagWord_Set(row, bit, col);
    Net_SendFlagWord(row, bit, 1, col);
}

/* Clears bit of flag word (row, col) and tells the others. */
void FlagWord_ClearTold(s32 row, s32 bit, s32 col) {
    FlagWord_Clear(row, bit, col);
    Net_SendFlagWord(row, bit, 0, col);
}

/* Whether flag n of D_0048AE10 is set. */
s32 test_byte_bank_flag_unbounded(u32 n) {
    return (D_0048AE10[n >> 3] & (1 << (n & 7))) != 0;
}

/* Sets flag n of D_0048AE10 (0 to 0x7F). */
void set_bounded_byte_bank_flag(u32 n) {
    if (n < 0x80) {
        D_0048AE10[n >> 3] |= 1 << (n & 7);
    }
}

/* Whether the map shows level n. */
s32 Map_IsLevelShown(s32 n) {
    return (D_0048BDE0[0] & (1 << (n & 0xF))) != 0;
}

/* For character o leaving zone unkAD0: when it is our player, clear_room_flag_slot_three_and_notify with the room and
   the zone, and again with the zone record's unk44 and unk48 when that record's unk30 is 0;
   clears our player's D_00476DC5. */
void func_00540750(u8 *o) {
    u8 *z;

    if (o[3] == D_0048BF60.unk1D) {
        clear_room_flag_slot_three_and_notify(D_00306590.unk1C, o[0xAD0]);
    }
    D_00476DC5[D_0048BF60.unk1D] = 0;
    z = Zone_FindDoor(o[0xAD0]);
    if (z != NULL && z[0x30] == 0 && o[3] == D_0048BF60.unk1D) {
        clear_room_flag_slot_three_and_notify(z[0x44], z[0x48]);
    }
}

/* Shows map level n (0 to 15). */
void Map_ShowLevel(u32 n) {
    if (n < 0x10) {
        D_0048BDE0[0] |= 1 << n;
    }
}
