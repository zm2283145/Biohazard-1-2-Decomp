// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_41_f2.c */
/* File 2 code that has no folder of its own yet: the motion events of motion set 9, a script condition that tests a
 * character, the room's interaction records, the task that plays an item's use voice, and the crow's and tentacle
 * tip's motion and timer helpers. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00470090[0x6D40];
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00663560(void);
void start_door_slot_program_from_zone(u8 i);
void func_005A8A90(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
void func_0057CB50(Thing *t, s16 id, f32 start, f32 blend);
extern u8 gFrameStep;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

/* Whether a condition's result is not the one its record expects.
   File 2 only. */
static inline s32 Cond_Differs(s32 result, s32 expect) {
    return result != expect;
}

typedef struct {
    u32 v[8];
} Tbl8;
extern Tbl8 D_007198F0;
void func_00588650(s32 slot);
void TimedText_ShowMode2For60(s32 a);
s32 start_object_stream();
void ItemSlot_RemoveObj(u8 i);

/* Plays the sounds, footsteps and effects for the characters whose motion set is 9: motions 0x65 to 0x68, 0x125 and
   0x12C, at their frames.
   File 2 only. */
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        Actor_SoundAtFrame(0x1A, o, 0, 0, speed);
        Actor_SoundAtFrame(0x46, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        Actor_SoundAtFrame(0x1A, o, 0, 0, speed);
        Actor_SoundAtFrame(0x4E, o, 0, 0, speed);
        Actor_SoundAtFrame(0x7E, o, 0, 0, speed);
        Actor_SoundAtFrame(0xB1, o, 0, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        Actor_SoundAtFrame(0x16, o, 1, 0, speed);
        Actor_SoundAtFrame(0x30, o, 1, 0, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(0x18, o, 0, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        Actor_SoundAtFrame(0x28, o, 0, 0, speed);
        Actor_SoundAtFrame(0x3E, o, 0, 0, speed);
        break;
    case 0x12C:
        Actor_SoundAtFrame(0xA, o, 0, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Runs one condition of a script against a character: mode 1 or 2 compares its player number or its character with
   the value (the result must equal what the record expects); mode 3 is true for a character on another machine in a
   session, mode 4 for one we control.
   File 2 only. */
s32 Script_CheckCharacterCondition(DrawObjFull *o, CheckRec *rec) {
    switch (rec->mode) {
    case 0:
        break;
    case 1:
        if (Cond_Differs(o->kind != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 2:
        if (Cond_Differs(o->character != rec->value, rec->expect)) {
            return 0;
        }
        break;
    case 3:
        if (is_session_offline() == 0) {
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

/* Runs the room's 16 interaction records once a frame. It applies a style override, when one is set, to the model
   records; in Outbreak scenario room 0x19 it runs a special call; it starts the program of each record that is
   pending and idle; and it clears a small table of halfwords.
   File 2 only. */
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
    if (disabled_feature_query_zero(0x64) != 0 && gOptions.scenario == 1 && gOptions.room == 0x19) {
        func_00663560();
    }
    for (i = 0; i < 16; i++) {
        rec = records + i * 0x60;
        if (*(pending = rec + 0x4F4B) != 0 && rec[0x4F43] == 0) {
            start_door_slot_program_from_zone(i);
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

/* A task that follows a character using an item. For a character on another machine it plays the voice line of the
   item (by the character, or 0xBD for an NPC model), and it removes the item object when the use ends.
   File 2 only. */
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x28);
    Tbl8 voices = D_007198F0;
    s32 model;

    if (p->act[0] != 1 || p->act[1] != 0x24) {
        o->act[0] = 0xFF;
    }
    if (p->flags & 0x2000000) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 0x80) = p->useItem;
        func_00588650(FIELD(o, u8, 0x80));
        if (is_session_offline() == 1) {
            if (p->kind != 0) {
                TimedText_ShowMode2For60(0);
                model = p->npcModel;
                if (model == 0 || (u16)model == 0x5B) {
                    start_object_stream(p, 1, voices.v[p->character]);
                } else {
                    start_object_stream(p, 1, 0xBD);
                }
            }
        } else if (p->kind != gGamePlayerNo[0]) {
            TimedText_ShowMode2For60(0);
            model = p->npcModel;
            if (model == 0 || (u16)model == 0x5B) {
                start_object_stream(p, 1, voices.v[p->character]);
            } else {
                start_object_stream(p, 1, 0xBD);
            }
        }
        break;
    case 1:
        break;
    default:
        if (FIELD(o, u8, 0x80) != 0) {
            ItemSlot_RemoveObj(FIELD(o, u8, 0x80));
        }
        Task_Free(o);
        break;
    }
}
#ifdef NON_MATCHING

/* Starts a motion from the given frame, unless it is playing already, with the blend that the crow's action gives:
   none in action 0, 5 frames in action 1 (-5 in step 0xB).
   File 2 only. */
/* match: the original sets a dead register to 5 on the path for any action but 0 and 1 (52 words against 56 here); no source form tried kept it. */
void Crow_SetMotion(Thing *t, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (t->motion != id) {
        if (t->act[0] != 0) {
            if (t->act[0] == 1) {
                if (t->act[1] == 0xB) {
                    blend = -5.0f * (u32)gFrameStep;
                } else {
                    blend = 5.0f * (u32)gFrameStep;
                }
            }
        }
        func_0057CB50(t, id, start, blend);
    }
}
#endif

/* Starts the timers of the tentacle tip's step: a random time scaled by the frame rate that depends on the step.
   File 2 only. */
void func_005B7E40(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 4:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        case 2:
        case 6:
            t->timer1 = (random_number(1) % 0x3C + 0x1E) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->timer1 = random_number(1) % 0x64 + 0x64;
        }
        break;
    case 5:
        if (t->act[1] == 0) {
            t->timer1 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t,
                    t->unkC2A);
        }
        break;
    }
    initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(t);
}
