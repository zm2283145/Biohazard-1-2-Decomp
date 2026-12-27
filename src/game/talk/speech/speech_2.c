/* BOTH GAMES | game > talk > speech > speech_2.c */
/* Choosing, saying and showing spoken lines. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"

extern u8 *D_0030660C[];
extern u8 *D_00306608[];
extern u8 D_0048BF9A[];

/* A text bank entry: where its table of line offsets is and how many lines it has. */
typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

/* What the draw call needs: the bank mode, the entry, where the first line goes and the gap between lines. */
typedef struct {
    s32 mode;
    s32 n;
    s32 x;
    s32 y;
    s32 color;
    s32 size;
    s32 dy;
} TextDraw;

/* The spoken line task: its state, delay, timer and where the line goes. */
typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 pad6[2];
    u8 state;
    u8 pad9[3];
    s16 timer;
    s16 unkE;
    s16 delay;
    s16 unk12;
    u8 pad14[0x70 - 0x14];
    f32 x;
    f32 y;
} SpkTask;

char *get_interaction_prompt_string(s32 id);
void deactivate_queued_messages_by_text(u8 *buf);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

typedef struct {
    s16 a;
    s16 b;
} Pair16;

typedef struct {
    u8 unk0[0xE4];
    s32 unkE4[0x20];
    u8 unk164[0xA3C - 0x164];
} Work7194C0;

typedef struct {
    u8 unk0[CHR(0xDB0)];
    s32 unkDB0;
    s32 unkDB4;
    s32 unkDB8;
    s16 unkDBC;
    s16 unkDBE;
    s8 unkDC0;
    s8 unkDC1;
    s16 unkDC2;
    s8 unkDC4;
    s8 unkDC5;
    s8 unkDC6;
    s8 unkDC7;
    u8 unkDC8[0x10E0 - 0xDC8];
} PlayerDB0;

extern DrawObjFull gPlayers[8];   /* the players */
extern u32 D_0023BE14;              /* characters in the game */
extern u8 D_00718B40[0x980];
extern u8 D_0023BF78[2];
extern s32 D_00718AC0[2][0x10];
extern Work7194C0 gTalkWork;
extern Pair16 D_00717B20[0x3E8];
extern s32 D_0023BF74;
extern s32 D_0023BF70;
extern s32 D_00719590[];
extern s32 D_007195A4[];
s16 *find_or_claim_first_free_spk_history(s32 n);
void remove_text_bank_messages(s32 mode, s32 n);
void zero_scene_auxiliary_sixteen_record_pool(void);

/* NOT USED BY FILE 2: its own is in game/talk/speech/speech_2_f2.c. */
/* Task for a spoken line: waits its delay, shows the line and holds it for its time; ends early when the speaker
   display is switched off.
   File 1 only. */
void tick_spk_text_task(SpkTask *t) {
    if (D_0048BF9A[0] == 0 || D_0048BF7E[0] != 0) {
#ifdef VERSION_F1_PAL
        remove_text_bank_messages(t->unkE, t->unk12);    /* SLES_515.89 names the bank, as File 2 does */
#else
        remove_text_bank_messages(VER(0, t->unkE), t->unk12);
#endif
        D_0048BF9A[0] = 0;
        t->state = 2;
    }
    switch (t->state) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(t->unkE, t->unk12, (s32)t->x, (s32)t->y,
                                                                               t->timer, t->unk5);
        t->state++;
    case 1:
        if (--t->timer <= 0) {
            t->state++;
            D_0048BF9A[0] = 0;
        }
        break;
    case 2:
        Task_Free(t);
        break;
    }
}

/* Clears the scene's work tables and each player's counters.
   File 1 only. */
void func_00685280(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    memset(&gTalkWork, 0, sizeof(gTalkWork));
    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        gTalkWork.unkE4[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)gPlayers)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* The same without clearing gTalkWork.
   File 1 only. */
void reset_scene_auxiliary_work_pools(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        gTalkWork.unkE4[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)gPlayers)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* Clears the scene's auxiliary pool of sixteen records and its two lists.
   Both games. */
void zero_scene_auxiliary_sixteen_record_pool(void) {
    s32 i;
    s32 j;

    memset(D_00718B40, 0, sizeof(D_00718B40));
    memset(D_0023BF78, 0, sizeof(D_0023BF78));
    for (i = 0; i < 2; i++) {
        for (j = 15; j >= 0; j--) {
            D_00718AC0[i][j] = 0;
        }
    }
}

/* Copies the speaker key at 0x7195A4 to the one the history functions use.
   Both games. */
void copy_selected_spk_history_key_into_pending_category_three_candidate(void) {
    D_00719590[0] = D_007195A4[0];
}

/* Counts one more use in the selected speaker's history, up to 9999.
   Both games. */
void increment_selected_spk_history_counter(void) {
    s16 *e = find_or_claim_first_free_spk_history(D_00719590[0]);

    if (e != NULL) {
        e[1]++;
        if (e[1] > 0x270F) {
            e[1] = 0x270F;
        }
    }
}

/* Removes the queued messages of every line of entry n of text bank 0 or 1, or (mode 2) of the one line the id
   resolves to.
   Both games. */
void remove_text_bank_messages(s32 mode, s32 n) {
    u8 *pack;
    PackEntry *table;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (mode) {
    case 0:
        pack = D_0030660C[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = D_00306608[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        deactivate_queued_messages_by_text((u8 *)get_interaction_prompt_string(n));
        return;
    }
    table += n;
    offsets = (s32 *)(pack + table->offset);
    count = table->count;
    for (i = 0; i < count; i++) {
        deactivate_queued_messages_by_text(pack + offsets[i]);
    }
}

/* Queues every line of entry d->n of text bank 0 or 1, one gap below the last, or (mode 2) the one line the id
   resolves to; returns the entry's table of line offsets.
   Both games. */
s32 *draw_text_bank_entries(TextDraw *d, s32 layer) {
    u8 *pack;
    PackEntry *table;
    PackEntry *e;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (d->mode) {
    case 0:
        pack = D_0030660C[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = D_00306608[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        create_text_message_unless_suppressed(layer, d->x, d->y, d->color, d->size,
                                              get_interaction_prompt_string(d->n));
        return 0;
    }
    e = table + d->n;
    offsets = (s32 *)(pack + e->offset);
    count = e->count;
    for (i = 0; i < count; i++) {
        create_text_message_unless_suppressed(layer, d->x, d->y + i * d->dy, d->color, d->size,
                                              (char *)(pack + offsets[i]));
    }
    return offsets;
}
