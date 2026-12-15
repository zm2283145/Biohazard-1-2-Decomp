/* FILE 2 ONLY | menus > inventory map and files > files_and_map_14_f2.c */
/* The file, map, message and inventory screens. */

#include "uiscreen.h"
#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"

/* The files screen background's sparks: position and velocity per spark. */
typedef struct {
    f32 x;
    f32 y;
} SparkVec;

typedef struct {
    u8 pad0[0x12C];
    SparkVec vel[32];   /* 0x12C */
    u8 pad22C[0x32C - 0x22C];
    SparkVec pos[32];   /* 0x32C */
} SparkBg;

extern SparkBg *D_0023BFD4;

/* Keeps a spark inside the box x 522..580, y 334..392 and flips its velocity on the side it hit. */
void func_006AAA50(s32 i);

typedef struct {
    u8 pad0[0x74];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} FarPlayers;
extern FarPlayers *D_24B228;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];     /* our player number */
extern u8 D_00389740[];
extern u8 D_0038AE31[];
extern u8 D_0038AE33[];
extern u8 D_00389744[];
extern u8 D_00389745[];
extern u8 D_0030659C[];
extern u8 D_00720B8C[];
extern u16 D_00723EA0[];
extern s8 D_00723F94[];

void func_006AE930(void);
void func_006BE460(s32 a, u8 *b, u8 c, s32 d, s32 e);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 func_006AFA90(DrawObjFull *o, s32 a);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);
void func_00660390();
void clear_scene_text_counter_and_first_byte_candidate(void);
void func_006BCD40(void *p, s32 a);
void func_006BC750(void *p);

typedef struct {
    u8 unk0;
    u8 item;
    u16 id;
} Choice;

/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */
typedef struct {
    s8 used;
    u8 pad[0x3B];
} Slot3C;
extern Slot3C D_003967D0[];

/* Returns v. */
static inline u32 U8Val(u8 v) {
    return v;
}
extern u8 *D_00720B84[];
extern u8 D_00740B10[];
extern u8 D_00740B78[];
extern u8 D_00740BE0[];
void flSetRenderState(s32 state, void *value);
void emit_full_viewport_color_packet(s32 a, s32 b);
void func_00348A60(void);
void func_00345740(void);
void func_006C6850(u8 *out, u8 *src, s32 flag, s32 c);
void func_00345770(u8 *p);

#pragma push
#pragma optimization_level 4
void func_006AAA50(s32 i) {
    SparkBg *bg = D_0023BFD4;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}
#pragma pop

/* Stores another player's room and position in the table of remembered positions with a 90-frame wait. */
void func_006BCE70(s32 p) {
    DrawObjFull *o;

    if (p != D_0048BF7D[0] && D_24B228 != NULL) {
        o = &D_00476DD0[p];
        D_24B228->room[p] = o->unk1E2;
        D_24B228->x[p] = o->unk38[0];
        D_24B228->y[p] = o->unk38[1];
        D_24B228->z[p] = o->unk38[2];
        D_24B228->wait[p] = 0x5A;
    }
}

/* Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on
   cancel and 1 otherwise. */
s32 func_006BEF50(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (D_003967D0[c->item].used != 0) {
            func_00660390(D_0048BF7D[0], D_0023BFBC->sel, c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        if (D_003967D0[c->item].used != 0) {
            func_006BCD40(&D_00476DD0[D_0023BFBC->sel], 0);
            func_006BC750(&D_00476DD0[D_0048BF7D[0]]);
        }
        func_006AE930();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    }
    return 1;
}

/* Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0
   on cancel and 1 otherwise. */
s32 func_006BF0C0(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (D_003967D0[c->item].used != 0) {
            func_00660390(D_0048BF7D[0], D_0023BFBC->sel, c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        if (D_003967D0[c->item].used != 0) {
            func_006BCD40(&D_00476DD0[D_0023BFBC->sel], 1);
        }
        func_006AE930();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    }
    return 1;
}

/* Runs the handover of the chosen item from another player: request, wait for the reply, pick the slot, take it.
   Returns 0 when it ends and 1 while it runs. */
s32 func_006BF200(UiScreen *scr, Choice *c) {
    DrawObjFull *o = &D_00476DD0[D_0048BF7D[0]];

    switch (D_00389745[0]) {
    case 0:
        o->unkC7A = c->item;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7A);
        D_0023BFBC->unk310D = 1;
        o->unkC = D_0030659C[0] ? 0x258 : 0x4B0;
        D_0038AE31[0] = D_0023BFBC->sel;
        D_00389745[0]++;
        D_0038AE33[0] = 0;
        break;
    case 1:
        D_0038AE31[0] = D_0023BFBC->sel;
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        if (o->unkB34 == 1) {
            D_00389745[0]++;
        }
        if (--o->unkC != 0) {
            if (o->unkB34 != 2) {
                break;
            }
        }
        return 0;
    case 2:
        D_0038AE31[0] = D_0023BFBC->sel;
        if (func_006AFA90(o, 0) == 1) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        D_0038AE33[0] = D_00389740[0];
        if (D_00723EA0[0] & 0x20) {
            D_0023BFBC->sel = D_0048BF7D[0];
            D_0023BFBC->cursor = 0;
            D_00389740[0] = 0;
            D_00720B8C[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        if (move_bounded_byte_cursor(scr, &D_0023BFBC->cursor, D_0023BFBC->unk3109[D_0023BFBC->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; the inline makes the call load it first. */
        func_006BE460(D_0023BFBC->cursor, &D_0023BFBC->cursor, U8Val(D_0023BFBC->sel), 0, 0);
        D_00720B8C[0] = D_0023BFBC->cursor;
        D_00389740[0] = D_0023BFBC->cursor;
        if (D_00723EA0[0] & 0x20) {
            func_006AFA90(o, 1);
            D_0023BFBC->unk310D = 0;
            if (o->unkD92 != 0) {
                serialize_actor_state_message_candidate(o, 7);
                o->unkD92 = 0;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping
   empty entries) after the selected one, or -1 when there is none. */
s32 func_006B3200(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = D_0023BFBC;
    selp = &s->sel;
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    if (buttons & 8) {
        for (n = 0; n < 4; n++) {
            k = (k + 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            k = (k - 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    }
    return -1;
}

/* While the item screen is at its first step, draws the item in the cell at 0x1CA0 (local player in state 9) or the one
   D_00720B84 points at, if that cell is in use. */
void func_006B6F00(void) {
    u8 buf[0x250];
    UiScreen *ui = D_0023BFBC;
    u8 *sel;

    if (ui->unk0[0] == 0) {
        if (D_00476DD0[D_0048BF7D[0]].unk54F == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = D_00720B84[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(0x6C, (void *)1);
            emit_full_viewport_color_packet(0, 0);
            func_00348A60();
            flSetRenderState(0x63, 0);
            flSetRenderState(0x67, (void *)-1);
            flSetRenderState(0xE, (void *)-1);
            flSetRenderState(0x5A, D_00740B10);
            flSetRenderState(0x5B, D_00740B78);
            flSetRenderState(0x5C, D_00740BE0);
            func_006C6850(buf, sel, sel[0x4D] != 0, 0);
            func_00345770(buf);
            func_00345740();
        }
    }
}
