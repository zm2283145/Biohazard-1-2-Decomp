// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > job_ask_three_choices_f1.c */
/* Three-choice menu task: opens on event flag 1, moves cursor and confirms/cancels, then dispatches the reply. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

extern u8 gGamePlayerNo[];
extern DrawObjFull gPlayers[];
void Actor_QueueReaction(void *o, u8 code);
void Job_Clear(void *w);

/* The choice menu's work block: step (0x04), cursor (0x0C), the three confirmation flags (0x60, 0x6C, 0x70), notification id (0x64) and message base (0x68). */
typedef struct {
    u8 pad0[4];
    s8 step;            /* 0x04 */
    u8 pad5[7];
    s16 cursor;         /* 0x0C */
    u8 padE[0x60 - 0xE];
    u32 flagA;          /* 0x60 */
    s32 notice;         /* 0x64 */
    s32 msg;            /* 0x68 */
    u32 flagB;          /* 0x6C */
    u32 flagC;          /* 0x70 */
} ChoiceWork;

extern s32 gMenuPad[];
extern s32 D_0048C020[];
extern u8 D_0048C019[];
extern u32 gGlobalFlags[];
extern u32 gEventFlags[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u8 D_3AEF84[];
extern u8 D_4778A4[];
s32 test_selected_player_BA0_mask20000(Vec3 *p);
void play_bank_sound_default(s32 id, s32 bank);
void EvFlag_PutAsOurs(s32 id, s32 on);
void patch_selected_color_markup(s32 msg, s32 cursor, s32 a);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void TimedText_ShowMode0(s32 a, s32 d);
void request_bank2_sound_remapped(Vec3 *pos, s32 a);

/* Three-choice menu tick: step 0 opens it, step 1 moves the cursor and confirms or cancels, step 2 picks the reply by the choice and the flags set, then step 3 closes it. */
void Job_AskThreeChoicesThenReply(ChoiceWork *w);
extern u32 D_48AC10[];

Vec3 D_006D5380 = {
    5776.0f, -658.0f, 2710.0f,
};

#ifdef VERSION_F1
static inline u32 MaskAnd(u32 w, u32 m) { return w & m; }
void Job_AskThreeChoicesThenReply(ChoiceWork *w) {
    s32 reply;
    u32 c;
    Vec3 pos;
    u32 a;
    u32 b;

    pos = D_006D5380;
    if (test_selected_player_BA0_mask20000(&D_006D5380) != 0) {
        w->step = 3;
    } else {
        D_0048C019[0] = 3;
    }
    switch (w->step) {
    case 0:
        w->step++;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_4778A4[gGamePlayerNo[0] * CHARACTER_SIZE] = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(w->notice, 0xFFFF);
        w->cursor = 2;
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        break;
    case 1:
        if (gMenuPad[0] & 0xC) {
            play_bank_sound_default(0xB, 0);
            if (gMenuPad[0] & 4) {
                w->cursor = w->cursor == 0 ? 2 : w->cursor - 1;
            } else {
                w->cursor = w->cursor == 2 ? 0 : w->cursor + 1;
            }
        } else if (D_0048C020[0] & 0x20) {
            play_bank_sound_default(0xC, 0);
            if (w->cursor == 2) {
                w->step = 3;
            } else {
                w->step = 2;
            }
        } else if (D_0048C020[0] & 0x10) {
            w->step = 3;
        }
        patch_selected_color_markup(w->msg, w->cursor, 3);
        display_indexed_task_message_without_extra_parameter_candidate(w->msg, 1);
        break;
    case 2:
        reply = 0;
        a = MaskAnd(gGlobalFlags[w->flagA >> 5], 1 << (w->flagA & 0x1F));
        b = (1 << (w->flagB & 0x1F)) & D_48AC10[w->flagB >> 5];
        c = (1 << ((w->flagB + 1) & 0x1F)) & D_48AC10[(w->flagB + 1) >> 5];
        if (w->cursor == 0) {
            if (a == 0) {
                if (c == 0) {
                    if (b == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                    } else {
                        EvFlag_PutAsOurs(w->flagA, 1);
                    }
                } else {
                    reply = 2;
                }
            } else {
                reply = 1;
            }
        }
        if (w->cursor == 1) {
            if (a == 0) {
                if (c == 0) {
                    reply = 3;
                    request_bank2_sound_remapped(&pos, 0x7D);
                } else {
                    reply = 2;
                }
            } else {
                if (MaskAnd(gEventFlags[w->flagC >> 5], 1 << (w->flagC & 0x1F)) == 0) {
                    if (c == 0) {
                        reply = 3;
                        request_bank2_sound_remapped(&pos, 0x7D);
                        EvFlag_PutAsOurs(w->flagC, 1);
                    } else {
                        reply = 2;
                    }
                } else {
                    reply = 1;
                }
            }
        }
        if (reply != 0) {
            TimedText_ShowMode0((w->msg + reply) & 0xFFFF, 0x3C);
        }
    case 3:
        if (w->notice != 0xFF) {
            if (gRoomCamerasCurrent[0] == w->notice) {
                D_003AEF56[0] = 0;
                D_3AEF84[gRoomCamerasCurrent[0] * 0x198] = 0;
            }
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(w);
        break;
    }
}
#endif
