// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_11.c */
/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "prompt_wait_step.h"
#define BIT_TEST(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])

/* Sets bit args[1] of entry args[0]'s flags. */

/* What room 1's jobs keep in their args. */
typedef struct {
    u8 unk0[8];
    u8 part;            /* 0x08: (args[2]) */
    u8 unk9[0x18 - 9];
    u8 *task;           /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    u8 n;               /* 0x28: tasks started */
    u8 n2;              /* 0x29 */
} JobRoom1;

/* The players' status words (D_00476DD0's unkBA0) seen through their own symbol. */
typedef struct {
    s32 status;
    u8 pad[0x10E0 - 4];
} PlayerStatusView;

/* Two hooks: a job and the per-frame function (register_unique_render_callback_up) it runs. */
typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s8 u, v, w, h;
} PicRect;

typedef struct {
    PicRect r[12];
} PicRects;

/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];
extern u32 D_0048AD90[];        /* the event flags */
extern DrawObjFull D_00476DD0[];

extern void (*D_006D5CD0[])(Job *j);   /* room 1's jobs, by kind */
extern void (*D_006D5D30[])(Job *j);   /* the same, another player's online */
extern PlayerStatusView D_00477970[];
extern JobHook D_00387650[];
extern s16 D_006D6800[];
extern PicRects D_006D6820;
void *memset(void *p, s32 c, u32 n);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(void *t);
u8 resolve_resource_byte_id_table32(u8 model);
void Job_Clear(Job *j);
void clear_scene_auxiliary_work_bit_by_signed_index_candidate(s32 n);
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 a);
void render_registered_timer_digits_or_pulsing_status_glyph_candidate(Job *j);
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j));
void emit_textured_sprite_from_desc(SpriteQuad *q);
void register_unique_render_callback_up(void (*fn)(Job *j));
void unregister_render_callback(void (*fn)(Job *j));

/* Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in
   action 0x16 with object 0x1D (of type 1). */
void refresh_session_flag(Job *j) {
    s32 *args = j->args;
    DrawObjFull *h;
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 8; i++) {
        o = &D_00476DD0[i];
        h = Char_GetLinked(o);
        if (o->active == 0 || o->kind != D_0048BF60.unk1D) {
            continue;
        }
        PlayerFlag_Put(args[1], 0, j->player);
        if (o->unkB98 == 1 && o->unk54F == 0x16 && h->type == 1 && h->unkBB4 == 0x1D) {
            PlayerFlag_Put(args[1], 1, j->player);
        }
    }
}

/* Room 1's job kind 0x12: starts animate_z_rotation_child_using_split_curve_and_time_tables_candidate for room part args[2], then every 90 frames
   pokes it (0x10) and plays sound 0x73 or 0x74; step 2 ends the job. */
void periodically_signal_callback605100_child(Job *j) {
    JobRoom1 *d = (JobRoom1 *)j->args;
    u8 *t;

    switch (j->step) {
    case 0:
        j->step++;
        d->n = 0;
        d->n2 = 0;
        if ((t = create_callback_task(j, animate_z_rotation_child_using_split_curve_and_time_tables_candidate)) != NULL) {
            t[6] = resolve_resource_byte_id_table32(d->part);
            t[4] = 0;
            d->task = t;
            d->n++;
        }
        break;
    case 1:
        if ((D_0048AD90[0] & 2) == 1) {
            j->step++;
            break;
        }
        if (++j->count == 0x5A) {
            j->count = 0;
            *(u16 *)(d->task + 0x10) = 1;
            request_bank2_sound_remapped(NULL, (random_number(1) & 0xFFFF & 1) + 0x73);
        }
        break;
    case 2:
        Job_Clear(j);
        break;
    }
}

/* Room 1's (and 2's) job: by its kind, the online version for another player's. */
void dispatch_scenario_task_by_session_owner(Job *j) {
    if (is_idle() == 1 && j->player != 0) {
        D_006D5D30[j->kind](j);
        return;
    }
    D_006D5CD0[j->kind](j);
}

/* Runs the script routines of the kind-11 zones that ask for it. */
void clear_auxiliary_work_bits(void) {
    Zone *z;

    if (D_0023BD88 != 0x80) {
        for (z = D_0023BD90; z != NULL; z = z->next) {
            if (z->kind == 11 && z->unk4C == 1) {
                clear_scene_auxiliary_work_bit_by_signed_index_candidate(z->unk48);
            }
        }
    }
}

/* The zone of kind 0 or 2 with id `id` (the last one first), or NULL. */
void *Zone_FindDoor(u8 id) {
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one
   first), or NULL. */
Zone *Zone_FindDoorSub(u8 id, u8 sub) {
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id && *(s32 *)&z->unk50 == sub) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* Whether our player is busy: D_0048BF7E is set or its status has bit 0x80000. */
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void) {
    if (D_0048BF7E[0] != 0 || (D_00477970[D_0048BF60.unk1D].status & 0x80000)) {
        return 1;
    }
    return 0;
}

/* Whether our player is busy, or its status has bit 0x20000. */
s32 test_selected_player_BA0_mask20000(void) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    if ((p->unkBA0 & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
        return 1;
    }
    return 0;
}

/* When our player is busy (test_selected_player_BA0_mask20000's test), stores v in j[4] and with mode 1
   publish_actor_pending_interaction_code_candidate; returns whether it was. */
s32 set_callback_cancel_phase(u8 *j, u8 v, s32 mode) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

#ifdef VERSION_F2
    if ((p->unkBA0 & 0x4000000) || func_0058EBD0()) {
#else
    if ((p->unkBA0 & 0x20000) || test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
#endif
        j[4] = v;
        if (mode == 1) {
            publish_actor_pending_interaction_code_candidate(p, 0);
        }
        return 1;
    }
    return 0;
}

/* Room job: once scene bit args[2] is set (and no menu is up), hands over to render_registered_timer_digits_or_pulsing_status_glyph_candidate. */
void admit_flag68_timer_callback(Job *j) {
    if (!BIT_TEST(D_0048AC10, j->args[2])) {
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step = 1;
    case 1:
        if (D_0048BF7E[0] != 0) {
            break;
        }
        D_00387650[1].unk0 = 1;
        Job_Hook(1, j, render_registered_timer_digits_or_pulsing_status_glyph_candidate);
    case 2:
        j->step = 1;
        break;
    }
}

/* Draws picture pic of D_006D6820 at column col (D_006D6800) in color. */
void emit_timer_sprite(s8 col, s8 pic, u32 color) {
    PicRects t;
    SpriteQuad q;

    t = D_006D6820;
    q.x = D_006D6800[col];
    q.y = 0x18;
    q.w = t.r[pic].w;
    q.h = t.r[pic].h;
    q.color = color;
    q.u0 = t.r[pic].u;
    q.v0 = t.r[pic].v;
    q.u1 = q.u0 + q.w;
    q.v1 = q.v0 + q.h;
    emit_textured_sprite_from_desc(&q);
}

/* Clears a job, unhooking it first. */
void Job_Clear(Job *j) {
    if (D_00387650[0].j == j) {
        Job_Unhook(0);
    } else if (D_00387650[1].j == j) {
        Job_Unhook(1);
    }
    memset(j, 0, sizeof(Job));
}

/* Registers a job's draw callback in its hook slot. */
void Job_Hook(s32 a, Job *j, void (*fn)(Job *j)) {
    JobHook *h = &D_00387650[a];

    h->j = j;
    h->fn = fn;
    register_unique_render_callback_up(fn);
}

/* Removes a hook slot's draw callback and clears the slot. */
void Job_Unhook(s32 a) {
    JobHook *h = &D_00387650[a];

    if (h->fn != NULL) {
        unregister_render_callback(h->fn);
    }
    memset(h, 0, sizeof(JobHook));
}

/* Shows message args[3] for up to 60 frames before a yes/no prompt (args[4]) that updates player flags. */
/* @bug: calls display_indexed_task_message_without_extra_parameter_candidate without its second color argument. */
void Job_StepPromptWait(Job *j) {
    PromptWaitTimer *wj = (PromptWaitTimer *)j;
    s32 id;

    set_callback_cancel_phase((u8 *)j, 4, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        wj->timer = 60;
        j->step++;
        break;
    case 1:
        if (VER(D_003064D0, D_0048C020)[0] & 0x20) {
            initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            j->step++;
        } else if (--wj->timer == 0) {
            initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            j->step++;
        } else {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[3]);
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate((SideJob *)j, 3, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 3:
        PlayerFlag_Put(j->args[1], 1, j->player);
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 4:
        if (D_003AEF55[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}
