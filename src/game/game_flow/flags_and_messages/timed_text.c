/* BOTH GAMES | game > game flow > flags and messages > timed_text.c */
/* A line of text from the game's text file, shown at the bottom of the screen (x 64, y 380) for a number of frames:
   the lock-pick messages, item messages and the like.
   TimedText_Request starts a task (tick_spk_text_task, talk/speech/speech_2.c) that waits `delay` frames, shows the
   line and takes it down after `life` frames. Only one such line is up at a time: a new request takes down the line
   that is up, unless that line's priority number is lower than the new one's (the new request is then dropped). The
   other TimedText_ functions only
   fix some of the arguments (timed_text_shortcuts.c). What the two text kinds, mode 0 and mode 2, mean is not known
   (it is the first argument of the text-bank drawing function). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

/* The task tick_spk_text_task runs (its other members are in speech_2.c). */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[4];
    u8 priority;        /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 life;           /* 0x0C: frames the line stays up */
    s16 mode;           /* 0x0E: the text kind, 0 or 2 */
    s16 delay;          /* 0x10: frames before it shows */
    s16 text;           /* 0x12: which line */
    void (*onKill)(void); /* 0x14 */
    u8 unk18[0x70 - 0x18];
    f32 x;              /* 0x70 */
    f32 y;              /* 0x74 */
} TimedTextTask;

extern u8 D_00476DC4[];                 /* the priority of the line that is up */
extern TimedTextTask *D_00476DC0[];     /* the task of the line that is up */
void tick_spk_text_task(void);
void remove_text_bank_messages(s32 a, s32 b);

/* Starts the task that shows line `text` of text kind `mode`, after `delay` frames and for `life` frames. A line that
   is up is taken down first; when its priority number is lower than prio, it stays and the new request is dropped.
   Both games. */
void TimedText_Request(s16 text, u8 mode, s16 delay, s16 life, u8 prio) {
    TimedTextTask *t;

    if ((u8)gGame.unk3A != 0) {
        if (D_00476DC4[0] < prio) {
            return;
        }
        t = D_00476DC0[0];
        if (t->active != 0 && t->onKill == tick_spk_text_task) {
            remove_text_bank_messages(t->mode, t->text);
            t->step = 2;
            gGame.unk3A = 0;
        }
    }
    t = create_callback_task(NULL, tick_spk_text_task);
    if (t == NULL) {
        return;
    }
    D_00476DC0[0] = t;
    gGame.unk3A = 1;
    t->priority = prio;
    D_00476DC4[0] = prio;
    t->life = life;
    t->mode = mode;
    t->delay = delay;
    t->text = text;
    t->x = 64.0f;
    t->y = 380.0f;
}
