/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_36_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"

/* Where an actor's pending-interaction marker sits, one position per kind. */
typedef struct {
    Vec3 pos[2];
} InteractionMarkers;

/* The member of an actor that says whether its marker was published, and the kind that picks the marker. */
typedef struct {
    u8 pad0[0x5];
    s8 published;               /* 0x5 */
    u8 pad6[0x60 - 0x6];
    s32 kind;                   /* 0x60 */
} MarkerOwner;

/* The actor that receives the marker. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 markerPos;         /* 0xABC */
    s32 markerValue;            /* 0xAC8 */
} MarkerTarget;

extern InteractionMarkers D_006D5DD0;
extern f32 D_0023A814;
extern f32 D_0023A818;
void Actor_QueueReaction(void *o, u8 code, void *markers, s64 extra);

/* Once per actor, copies the marker for its kind into the target and publishes its interaction code. */
void Char_QueueMarkerReaction(MarkerOwner *t, MarkerTarget *target);
void Job_Clear(void *j);
void play_bank_sound_default(s32 id, s32 bank);
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 resolve_resource_byte_id_table32(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 slot, void *pose);
void reset_all_128_model_slot_style_words_to_minus_one(void);
void set_remapped_model_slot_style_word(u8 i, s32 v);
void display_indexed_task_message_without_extra_parameter_candidate(s32 index, s32 a);
void initialize_confirmation_selection_and_register_draw_callback_candidate(void *task, s8 side);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 message, u16 color);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(void *task, s8 yes, s8 no);

/* The 4x4 light puzzle's work area (task + 0x60): which lights each press flips and the lit state. */
typedef struct MaskPuzzleWork {
    s16 start[8];       /* 0x00: the starting patterns */
    u16 toggle[16];     /* 0x10: the lights a press of each cell flips */
    u8 order[4][4];     /* 0x30: cell number of each cursor position */
    s16 unk40;          /* 0x40 */
    u16 lit;            /* 0x42: the lit lights, one bit each */
    u16 prevLit;        /* 0x44 */
    u16 flip;           /* 0x46: the lights the cell under the cursor flips */
    u16 unk48;          /* 0x48 */
    u8 unk4A[2];
    u8 model;           /* 0x4C */
    u8 unk4D[3];
    s32 slot;           /* 0x50 */
    u16 timer;          /* 0x54 */
} MaskPuzzleWork;

typedef struct MaskPuzzleTask {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    s8 step;            /* 0x04 */
    u8 unk5[3];
    s8 timer;           /* 0x08 */
    s8 col;             /* 0x09 */
    s8 row;             /* 0x0A */
    u8 unkB[0x15];
    f32 mtx[16];        /* 0x20 */
    MaskPuzzleWork w;   /* 0x60 */
    u8 unkB8[0x100 - 0xB8];
    u8 player;          /* 0x100 */
} MaskPuzzleTask;

typedef struct {
    f32 m[16];
} Mtx64;

typedef struct {
    u32 status;         /* 0x00 (a player's 0xBA0) */
    u8 unk4[0x10E0 - 4];
} PlayerStatus;

extern PlayerStatus D_00477970[];
typedef struct {
    u8 unk0[0xB20];
    Mtx64 pose[0x80];   /* 0xB20: per model slot */
} RoomWork;
extern RoomWork D_00470090;
extern u32 gEventFlags[];
extern u32 gMenuPad[];
extern u32 D_0048C020[];

#ifdef NON_MATCHING   /* the same 43 instructions in a different order: the original keeps the 8 bytes it copied from D_006D5DD0 in a3 and passes them straight on as the fourth argument, then sets up the two gp-loaded words through pointers; mine reloads them from the stack copy */

/* Once, queues a reaction on the target with a marker position and value that depend on the job's kind (kind 10
   uses the second entry, others the first).
   File 1 only. */
void Char_QueueMarkerReaction(MarkerOwner *t, MarkerTarget *target) {
    InteractionMarkers m;
    s16 value[2];
    u8 code[2][2];
    s32 k;

    m = D_006D5DD0;
    *(f32 *)value = D_0023A814;
    *(f32 *)code = D_0023A818;
    if (t->published == 0) {
        t->published = 1;
        k = (t->kind != 0xA);
        target->markerPos = m.pos[k];
        target->markerValue = value[k];
        Actor_QueueReaction(target, code[k][0], value, *(s64 *)&m.pos[1].y);
    }
}
#endif

/* Puts the character in action 1, step 37 and clears its next step.
   File 1 only. */
void Char_StartAction1Step37(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

/* Ends the job: a table entry that only calls Job_Clear.
   File 1 only. */
void Job_ClearViaTableEntry(void *j) {
    Job_Clear(j);
}

/* Runs the 4 by 4 light puzzle: pad presses move a cursor over the grid and flip a pattern of lights around it;
   when all 16 are lit it sets an event flag. Times out after 900 frames and can be cancelled.
   File 1 only. */
void Job_RunLightPuzzle(MaskPuzzleTask *t) {
    MaskPuzzleWork *w = &t->w;
    RoomWork *rw = &D_00470090;
    s16 i;
    s16 k;
    u16 m;
    u16 p;
    u32 pad;
    f32 dy;
    f32 dz;

    if (D_00477970[gGamePlayerNo[0]].status & 0x20000) {
        t->step = 7;
    }
    if (gEventFlags[2] & 0x40000000) {
        t->step = 0xC;
    }
    switch (t->step) {
    case 0:
        t->step = 1;
        t->kind = 0xD;
        w->start[0] = 0x33CC;
        w->start[1] = -0x661;
        w->start[2] = -0x6FF7;
        w->start[3] = 0x4422;
        w->start[4] = 0x300C;
        w->start[5] = 0xE22;
        w->start[6] = 0;
        w->start[7] = 0x810;
        w->toggle[0] = 0x21;
        w->toggle[1] = 0x52;
        w->toggle[2] = 0xA4;
        w->toggle[3] = 0x48;
        w->toggle[4] = 0x212;
        w->toggle[5] = 0x525;
        w->toggle[6] = 0xA4A;
        w->toggle[7] = 0x484;
        w->toggle[8] = 0x2120;
        w->toggle[9] = 0x5250;
        w->toggle[10] = 0xA4A0;
        w->toggle[11] = 0x4840;
        w->toggle[12] = 0x1200;
        w->toggle[13] = 0x2500;
        w->toggle[14] = 0x4A00;
        w->toggle[15] = 0x8400;
        w->order[0][0] = 0;
        w->order[0][1] = 1;
        w->order[0][2] = 2;
        w->order[0][3] = 3;
        w->order[1][0] = 4;
        w->order[1][1] = 5;
        w->order[1][2] = 6;
        w->order[1][3] = 7;
        w->order[2][0] = 8;
        w->order[2][1] = 9;
        w->order[2][2] = 0xA;
        w->order[2][3] = 0xB;
        w->order[3][0] = 0xC;
        w->order[3][1] = 0xD;
        w->order[3][2] = 0xE;
        w->order[3][3] = 0xF;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, -1);
        set_remapped_model_slot_style_word(2, 0x88888888);
        break;
    case 1:
        t->step = 2;
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, 0x88888888);
        }
        break;
    case 2:
        if (*(u32 *)&D_0048AC10 & 0x20000000) {
            t->step = 3;
            t->timer = 0;
        }
        break;
    case 3:
        k = gGameDifficulty[0] * 2;
        i = k + (random_number(0) & 1);
        w->lit = w->start[i];
        m = w->lit;
        if (++t->timer < 0xF) {
            for (i = 0; i < 16; m = m >> 1, i++) {
                if ((m & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL + 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
            }
        } else {
            t->step = 4;
        }
        break;
    case 4:
        t->step = 5;
        w->unk40 = 0;
        w->lit = 0;
        w->prevLit = 0;
        w->flip = w->toggle[w->order[t->row][t->col]];
        k = gGameDifficulty[0] * 2;
        i = k + (random_number(0) & 1);
        w->lit = w->start[i];
        w->unk48 = w->flip;
        w->timer = 0x384;
        m = w->lit;
        for (i = 0; i < 16; m = m >> 1, i++) {
            if ((m & 1) == 1) {
                set_remapped_model_slot_style_word(i + 3, -1);
            } else {
                set_remapped_model_slot_style_word(i + 3, 0x88888888);
            }
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, t->mtx);
        break;
    case 5:
        if (--w->timer <= 0) {
            t->step = 0xB;
            request_bank2_sound_remapped(0, 0xCE);
            display_indexed_task_message_without_extra_parameter_candidate(0x17, 0x28);
            w->timer = 0x3C;
            break;
        }
        if (w->lit == 0xFFFF) {
            t->step = 8;
            set_remapped_model_slot_style_word(1, 0x88888888);
            set_remapped_model_slot_style_word(2, -1);
            w->timer = 0x3C;
            request_bank2_sound_remapped(0, 0x9E);
            break;
        }
        pad = gMenuPad[0];
        if (pad & 1) {
            if (--t->row <= -1) {
                t->row = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 2) {
            if (++t->row >= 4) {
                t->row = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 4) {
            if (--t->col <= -1) {
                t->col = 0;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        } else if (pad & 8) {
            if (++t->col >= 4) {
                t->col = 3;
            } else {
                play_bank_sound_default(0xB, 0);
            }
            w->flip = w->toggle[w->order[t->row][t->col]];
        }
        if (D_0048C020[0] & 0x20) {
            t->step = 9;
            t->timer = 0;
            w->prevLit = w->lit;
            w->lit = w->lit ^ w->flip;
            request_bank2_sound_remapped(0, 0x9D);
        }
        if (D_0048C020[0] & 0x10) {
            t->step = 6;
            initialize_confirmation_selection_and_register_draw_callback_candidate(t, 1);
        }
        dy = t->row * 8;
        dz = t->col * -12;
        t->mtx[12] = rw->pose[w->slot].m[12];
        t->mtx[13] = rw->pose[w->slot].m[13] - dy;
        t->mtx[14] = rw->pose[w->slot].m[14] + dz;
        t->mtx[15] = rw->pose[w->slot].m[15];
        break;
    case 6:
        tick_confirmation_input_and_route_parent_task_phase_candidate(t, 7, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(0x46, 1);
        break;
    case 7:
        t->step = 0;
        t->timer = 0;
        t->col = 0;
        t->row = 0;
        if (*(u32 *)&D_0048AC10 & 0x20000000) {
            PlayerFlag_Put(0x1D, 0, t->player);
            PlayerFlag_Put(0x1E, 1, t->player);
        }
        w->slot = resolve_resource_byte_id_table32(w->model) & 0xFF;
        *(Mtx64 *)t->mtx = rw->pose[w->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(w->slot, t->mtx);
        break;
    case 8:
        if (--w->timer <= 0) {
            t->step = 0xA;
            EvFlag_PutAsOurs(0x5E, 1);
        }
        break;
    case 9:
        if (++t->timer < 8) {
            m = w->lit;
            p = w->prevLit;
            for (i = 0; i < 16; i++) {
                if ((m & 1) == 1) {
                    if ((p & 1) == 1) {
                        set_remapped_model_slot_style_word(i + 3, -1);
                    } else {
                        set_remapped_model_slot_style_word(i + 3, (s32)(t->timer * 0x1111111111111111LL + 0x8888888888888888ULL));
                    }
                } else if ((p & 1) == 1) {
                    set_remapped_model_slot_style_word(i + 3, (s32)(-1ULL - t->timer * 0x1111111111111111LL));
                } else {
                    set_remapped_model_slot_style_word(i + 3, 0x88888888);
                }
                m = m >> 1;
                p = p >> 1;
            }
        } else {
            t->step = 5;
        }
        break;
    case 10:
        Job_Clear(t);
        break;
    case 11:
        if (--w->timer <= 0) {
            t->step = 7;
        }
        break;
    case 12:
        t->step = 0xA;
        reset_all_128_model_slot_style_words_to_minus_one();
        set_remapped_model_slot_style_word(1, 0x88888888);
        set_remapped_model_slot_style_word(2, -1);
        for (i = 0; i < 16; i++) {
            set_remapped_model_slot_style_word(i + 3, -1);
        }
        break;
    case 13:
        t->step = 7;
        break;
    }
}
