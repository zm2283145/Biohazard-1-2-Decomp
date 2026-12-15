/* FILE 2 ONLY | game > partner ai > choosing_a_goal_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: starting it over, its frame, and the one step that waits
   for a move to end. */
#include "partner_ai_file2.h"

void publish_single_actor_control_byte(DrawObjFull *o, s32 a);
void func_006605C0(s32 a, u8 b);
void func_007E97D0(DrawObjFull *o, u32 n);
s32 func_007E9AD0(DrawObjFull *, s32);
s32 dispatch_goal_with_reentry(DrawObjFull *);
s32 dispatch_actor_action_unless_paused(DrawObjFull *);
s32 dispatch_single_actor_off_room_action(DrawObjFull *);

/* By stage (-1 ends): a table of rows and their count (func_007E97D0). */
typedef struct {
    s32 stage;
    u8 *rows;
    u32 count;
} StageRows;

/* By stage (-1 ends): seven-byte rows (0xFF ends): the area, its room and the mode there. */
typedef struct {
    s32 stage;
    u8 *rows;
} StageAreas;

typedef struct {
    u8 b[0x38];
} ModeEntry;

extern StageRows D_007F23C0[];
extern StageAreas D_008391A0[];
extern ModeEntry D_007F0000[];  /* the partner's mode entries */
extern u16 D_003137BC[];
extern u16 D_003137BE[];
void *memcpy(void *d, const void *s, u32 n);
extern u8 D_007F1E70[][8];      /* by character and the lead's: unk1077's start */

/* Starts a computer partner over: its AI's fields, the timers (random, half at 30 frames a second) and
   mode 0. */
void reset_partner_ai(DrawObjFull *o) {
    *(u8 *)D_008534C0 = 0;
    if (o->isNpc != 0) {
        func_006605C0(0, o->kind);
        publish_single_actor_control_byte(o, 0);
        o->unk105B = 0xFF;
        o->unk1064 = 0;
        o->unkFF1 = 0;
        ((RemarkOrder *)o)->unk10BC = 0;
        ((RemarkOrder *)o)->unk10BD = 0;
        ((RemarkOrder *)o)->unk10BE = 0;
        ((RemarkOrder *)o)->unk10C0 = 0;
        ((RemarkOrder *)o)->unk10C2 = 0;
        o->unk107C = 0xFFFF;
        o->unk1083 = 0;
        o->unk1072 = 0x3C;
        o->unk1034 = 0;
        o->unk10A0 = -1;
        o->f2_unk10BA = 0;
        o->unk1077 = D_007F1E70[o->unkB98][D_00476DD0[0].unkB98];
        FIELD(o, u16, 0x10B2) = WAIT_FRAMES(0x1C20, 0x1C20);
        FIELD(o, u16, 0x10D4) = WAIT_FRAMES(0x708, 0xE10);
        FIELD(o, u16, 0x106E) = WAIT_FRAMES(0x1A4, 0xB4);
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
        func_007E97D0(o, 0);
    }
}

/* Puts partner o in mode n of the stage's table (by the lead's and its own character), with the
   mode's entry. */
/* (File 2's 0x10D8-0x10F3; object.h has no fields there.) */
void func_007E97D0(DrawObjFull *o, u32 n) {
    s32 mode = 0x309;
    u32 count;
    StageRows *s;
    u8 *rows;
    DrawObjFull *lead = D_00476DD0;

    for (s = D_007F23C0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            count = s->count;
            break;
        }
    }
    if (rows == NULL) {
        mode = 0;
    }
    if (n >= count) {
        mode = 0;
    }
    if (mode == 0x309) {
        mode = rows[lead->unkB98 + n * 0x40 + o->unkB98 * 8];
        if (mode >= 0x57U) {
            mode = 0;
        }
    }
    o->mode = n;
    o->f2_unk100C = mode;
    FIELD(o, ModeEntry *, 0x10D8) = &D_007F0000[mode];
    memcpy((u8 *)o + 0x10DC, &D_007F0000[mode], 8);
    memset((u8 *)o + 0x10E4, 0, 8);
    memset((u8 *)o + 0x10EC, 0, 8);
}

/* Gives the three players the area's mode (D_008391A0). */
void set_players_area_mode(void) {
    StageAreas *s;
    u8 *rows;
    s32 mode = 0;
    u32 i;

    for (s = D_008391A0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            break;
        }
    }
    if (rows != NULL) {
        for (; rows[0] != 0xFF; rows += 7) {
            if (rows[0] == D_003137BC[0] && rows[1] == D_003137BE[0]) {
                mode = rows[2];
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        func_007E97D0(&D_00476DD0[i], mode);
    }
}

/* A partner's frame: its controls cleared, then (unless paused or held) its AI drives them (File 2's copy of
   update_single_actor_observations_goal_and_action_candidate). */
void update_partner_frame(DrawObjFull *obj) {
    s32 i;

    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        /* match: reached as the object's start + i * 8 + the right stick's offset; from &ctrl.rmag the two registers
           of the sum swap. */
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xFA8))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xFA8))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xFA8))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xFA8))->y = 0;
    }
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    if (D_00306590.unk10[2] == 0 && obj->unkFF1 == 0 && obj->unkBD0 == 0 && D_0049135A[3] == 0 &&
        !(obj->unkBA0 & 0x40)) {
        func_007E9AD0(obj, i);
        if (obj->f2_unk10BA & 0x800) {
            obj->unk54A |= 4;
        }
        dispatch_goal_with_reentry(obj);
        if (obj->unk105B != 0) {
            dispatch_single_actor_off_room_action(obj);
            return;
        }
        dispatch_actor_action_unless_paused(obj);
    }
}

/* The partner's thinking step 0xB: waits for unkFF8 to clear, then picks by 0xCBE. */
s32 run_partner_step_0b(DrawObjFull *o) {
    if (o->unkFFC[0] == 0) {
        o->unkFFC[0]++;
        set_single_actor_action_and_clear_substates(o, 0xB);
    }
    if (o->unkFF8 == 0) {
        if (o->unk1096 != 0 && service_inventory_event_mask(o) != 0) {
            return 1;
        }
        switch (FIELD(o, u16, 0xCBE)) {    /* (File 2) */
        case 0x3201:
        case 0x2B02:
        case 0xA0:
            set_single_actor_goal_and_clear_nested_state_candidate(o, 3);
            break;
        case 0x2CF4:
        default:
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            break;
        }
    }
    return 0;
}
