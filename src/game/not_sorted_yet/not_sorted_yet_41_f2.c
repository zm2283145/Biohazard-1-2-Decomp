// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_41_f2.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00470090[0x6D40];
void func_0056AB70(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00663560(void);
void choose_scene_slot_program_from_resource_type_and_room_variant_candidate(u8 i);
void func_005A8A90(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
void func_0057CB50(Thing *t, s16 id, f32 start, f32 blend);
extern u8 D_0023BF7C;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

/* Whether a condition's result is not the one its record expects. */
static inline s32 Cond_Differs(s32 result, s32 expect) {
    return result != expect;
}

typedef struct {
    u32 v[8];
} Tbl8;
extern Tbl8 D_007198F0;
void func_00588650(s32 slot);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 a);
s32 func_1B98F0(DrawObjFull *who, s32 a, s32 b);
void ItemSlot_RemoveObj(u8 i);

/* Plays the footsteps, sounds and effects of the motions 0x65 to 0x68, 0x125 and 0x12C at their frames. */
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_0056AB70(0x1A, o, 0, 0, speed);
        func_0056AB70(0x46, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_0056AB70(0x1A, o, 0, 0, speed);
        func_0056AB70(0x4E, o, 0, 0, speed);
        func_0056AB70(0x7E, o, 0, 0, speed);
        func_0056AB70(0xB1, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_0056AB70(0x16, o, 1, 0, speed);
        func_0056AB70(0x30, o, 1, 0, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, o, 0, 0, speed);
        func_0056AB70(0x18, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        func_0056AB70(0x28, o, 0, 0, speed);
        func_0056AB70(0x3E, o, 0, 0, speed);
        break;
    case 0x12C:
        func_0056AB70(0xA, o, 0, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Runs a script condition against a character: mode 1 and 2 compare its kind or character number with the value (the
   result must equal expect), mode 3 is true for a remote character in a session, mode 4 for a local one. */
s32 f2_func_0059B090(DrawObjFull *o, CheckRec *rec) {
    switch (rec->mode) {
    case 0:
        break;
    case 1:
        if (Cond_Differs(o->kind != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 2:
        if (Cond_Differs(o->unkB98 != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 3:
        if (is_idle() == 0) {
            return 0;
        }
        if (is_locally_controlled_actor(o) != 0) {
            return 0;
        }
        break;
    case 4:
        if (is_locally_controlled_actor(o) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

/* Applies the saved model style to the player slots, starts each room record's program once it is pending and idle, and
   clears the interaction records. */
void apply_model_style_override_and_advance_interaction_records_candidate(void) {
    s32 i;
    u8 *records;
    u8 *pending;
    u8 *rec;
    u8 *state;

    records = D_00470090;
    if (FIELD(D_00470090, s32, 0x894) != -1) {
        for (i = 0; i < 128; i++) {
            *(s32 *)(records + i * 4 + 0x920) = FIELD(records, s32, 0x894);
        }
    }
    if (disabled_feature_query_zero(0x64) != 0 && D_00306590.scenario == 1 && D_00306590.unk1C == 0x19) {
        func_00663560();
    }
    for (i = 0; i < 16; i++) {
        rec = records + i * 0x60;
        if (*(pending = rec + 0x4F4B) != 0 && rec[0x4F43] == 0) {
            choose_scene_slot_program_from_resource_type_and_room_variant_candidate(i);
            *pending = 0;
            state = rec + 0x4F55;
            if (*state == 0x80 || *state == 0) {
                *(s16 *)(rec + 0x4F56) = 0x28;
            } else {
                *(s16 *)(rec + 0x4F56) = 0;
                *state = 0;
            }
        }
    }
    func_005A8A90();
    for (i = 31; i >= 0; i--) {
        *(s16 *)(D_00470090 + i * 2 + 0x4F00) = 0;
    }
}

/* Runs the owner's resource action: starts it at the owner's location, makes the owner's remote actor speak a voice
   line chosen by its character, and removes the model when the action ends. */
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x28);
    Tbl8 voices = D_007198F0;
    s32 model;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        o->act[0] = 0xFF;
    }
    if (p->unkBA4 & 0x2000000) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 0x80) = p->unkC7F;
        func_00588650(FIELD(o, u8, 0x80));
        if (is_idle() == 1) {
            if (p->kind != 0) {
                request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
                model = p->unkBB4;
                if (model == 0 || (u16)model == 0x5B) {
                    func_1B98F0(p, 1, voices.v[p->unkB98]);
                } else {
                    func_1B98F0(p, 1, 0xBD);
                }
            }
        } else if (p->kind != D_0048BF7D[0]) {
            request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0);
            model = p->unkBB4;
            if (model == 0 || (u16)model == 0x5B) {
                func_1B98F0(p, 1, voices.v[p->unkB98]);
            } else {
                func_1B98F0(p, 1, 0xBD);
            }
        }
        break;
    case 1:
        break;
    default:
        if (FIELD(o, u8, 0x80) != 0) {
            ItemSlot_RemoveObj(FIELD(o, u8, 0x80));
        }
        func_005436F0(o);
        break;
    }
}
#ifdef NON_MATCHING

/* OTHER, 4 words: the original sets a dead v0 = 5 on the path for any action but 0 and 1 (52 against 56 words); no source form tried kept it. */
/* Starts motion id on a thing unless it is already the current one; the blend is 0 in action 0, and in action 1 5 (or
   -5 for step 0xB) frames scaled by the game speed byte. */
void func_005B9FC0(Thing *t, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != id) {
        if (t->act[0] != 0) {
            if (t->act[0] == 1) {
                if (t->act[1] == 0xB) {
                    blend = -5.0f * (u32)D_0023BF7C;
                } else {
                    blend = 5.0f * (u32)D_0023BF7C;
                }
            }
        }
        func_0057CB50(t, id, start, blend);
    }
}
#endif

/* Seeds the idle countdown of an actor from its action: a random span (in frames, scaled by the frame rate) that
   depends on the step, then sets its facing phase. */
void func_005B7E40(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 4:
            t->unkE = (random_number(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        case 2:
        case 6:
            t->unkE = (random_number(1) % 0x3C + 0x1E) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (random_number(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->unkE = random_number(1) % 0x64 + 0x64;
        }
        break;
    case 5:
        if (t->act[1] == 0) {
            t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        }
        break;
    }
    initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(t);
}
