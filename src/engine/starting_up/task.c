/* BOTH GAMES | engine > starting up > task.c */
/* The task slots and the code overlays (PROG/*.BIN) the tasks live in. */
#ifdef VERSION_F2   /* File 2's names for these */
#define D_540080 screen_gfx_reset
#endif
#include "sce.h"
#include "task.h"
#include "options.h"
#include "game.h"

/* The numbers of the overlays with the online and the offline game's code. */
#if defined(VERSION_F1_PAL)
#define OVL_ONLINE 9
#define OVL_OFFLINE 4
#elif defined(VERSION_F1_US)
#define OVL_ONLINE 8
#define OVL_OFFLINE 9
#elif defined(VERSION_F2)
#define OVL_ONLINE 9
#define OVL_OFFLINE 8
#else
#define OVL_ONLINE 7
#define OVL_OFFLINE 8
#endif

extern s8 gPendingMainOverlay;    /* overlay to load next frame (slot 0x540000), -1 none */
extern s8 gPendingSecondOverlay;    /* overlay to load next frame (slot 0x820000), -1 none */
void D_540080(Task *t);          /* DEMO.BIN */
void D_5CD580(Task *t);          /* GAME.BIN */
void D_599570(Task *t);          /* NETWK.BIN */
void D_599730(Task *t);          /* NETWK.BIN */
s32 get_session_mode_byte(void);
extern u8 D_003063A0[];   /* (in a structure not mapped yet) */
s32 load_overlay(s8 ovl);
void DrawCb_ResetAndRun(void);
void Fade_StepFullAndArea(void);
extern u16 gGamePaused;        /* the game is paused */

/* Starts a task in the given slot, running the function.
   Both games. */
// src: MH1 0x00125200
void Tsk_Execute(void (*fn)(Task *), s16 slot) {
    Task *t = &tcb_w[slot];

    memset(t, 0, sizeof(Task));
    t->state = TASK_RESUME;
    t->fn = fn;
}

/* Replaces the task in a slot, calling the old one's cleanup first.
   Both games. */
void replace_resident_callback_slot(void (*fn)(Task *), s16 slot) {
    Task *t = &tcb_w[slot];

    if (t->onKill != NULL) {
        t->onKill();
    }
    memset(t, 0, sizeof(Task));
    t->fn = fn;
    t->state = TASK_START;
}

/* Ends the task in a slot, calling its cleanup function, and clears the slot.
   Both games. */
void remove_resident_callback_slot(s16 slot) {
    Task *t = &tcb_w[slot];

    t->state = TASK_FREE;
    if (t->onKill != NULL) {
        t->onKill();
    }
    memset(t, 0, sizeof(Task));
}

/* Clears slots 0-11, calling the cleanup function of the tasks that are running or waiting.
   Both games. */
void clear_resident_callback_slots(void) {
    s32 i;
    Task *t;

    for (i = 0, t = tcb_w; i < TASK_MAX; i++, t++) {
        if (i < 12) {
            switch (t->state) {
            case TASK_RUN:
            case 1:
            case TASK_WAIT:
                if (t->onKill != NULL) {
                    t->onKill();
                }
                break;
            }
            memset(t, 0, sizeof(Task));
        }
    }
}

/* Sets the function called when the task in a slot is ended.
   Both games. */
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void)) {
    Task *t = &tcb_w[slot];

    t->onKill = onKill;
}

/* Requests the next two overlays to load, unless they are already the current ones.
   Both games. */
void request_overlays(s8 ovl, s8 ovl2) {
    if (ovl != gOptions.ovl54 && gPendingMainOverlay != ovl) {
        gPendingMainOverlay = ovl;
    }
    if (ovl2 != -1 && ovl2 != gOptions.ovl82 && gPendingSecondOverlay != ovl2) {
        gPendingSecondOverlay = ovl2;
    }
}

/* Overlays: 0 SUBMAIN, 1 DEMO, 2 GAME, 3 NETWK (at 0x540000), 4 NETDNAS, 5 NETHTTP (0x6C0000), 6 EDITOR, 7 NETAQ,
   8 SINGLE (0x820000). File 2's: 6 INSDNAS (0x6C0000), no 7, 8 SINGLE, 9 NETAQ. */

/* Goes to the front end: its task takes over slot 4 once DEMO is loaded.
   Both games. */
void go_to_front_end(void) {
    replace_resident_callback_slot(D_540080, 4);
    request_overlays(1, -1);
}

/* Goes to the front end as go_to_front_end does, without ending the task that was in slot 4.
   Both games. */
void start_front_end_task(void) {
    Tsk_Execute(D_540080, 4);
    request_overlays(1, -1);
}

/* Goes to the game: its task takes over slot 4 once GAME and NETAQ (online) or SINGLE (offline) are loaded.
   Both games. */
void go_to_game(void) {
    s32 online = get_session_mode_byte();

    replace_resident_callback_slot(D_5CD580, 4);
    if (online == 1) {
        request_overlays(2, OVL_ONLINE);
    } else if (online == 0) {
        request_overlays(2, OVL_OFFLINE);
    }
}

/* Goes to the network screens: their task takes over slot 4 once NETWK and NETAQ are loaded.
   Both games. */
void go_to_network_screens(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_599570, 4);
    request_overlays(3, OVL_ONLINE);
}

/* Goes to the network screens through their other task, with NETWK and the online game overlay.
   File 1 only. */
void go_to_network_screens_second_task(void) {
    get_session_mode_byte();
    replace_resident_callback_slot(D_599730, 4);
    request_overlays(3, OVL_ONLINE);
}

/* Returns the flag that holds back all tasks but those in slots 13-15.
   Both games. */
s32 get_callback_scheduler_gate(void) {
    return D_003063A0[0];
}

/* Once a frame: loads the overlays asked for, then runs the tasks, the per-frame callbacks and the screen fades. While
   the game is paused, or the options' unk0 and the game state's unk1C are both set, only slots 0-3 and 13-15 run; while
   get_callback_scheduler_gate answers, only 13-15 and no callbacks or fades.
   Both games. */
void run_frame_tasks(void) {
    s32 i;
    s32 lo;
    s32 hi;
    Task *t;
    Task *ovl;
    void (*fn)(Task *);

    if (gPendingMainOverlay != -1) {
        load_overlay(gPendingMainOverlay);
        gOptions.ovl54 = gPendingMainOverlay;
        gPendingMainOverlay = -1;
        ovl = &tcb_w[4];
        fn = ovl->fn;
        memset(ovl, 0, sizeof(Task));
        ovl->fn = fn;
        ovl->state = TASK_START;
    }
    if (gPendingSecondOverlay != -1) {
        load_overlay(gPendingSecondOverlay);
        gOptions.ovl82 = gPendingSecondOverlay;
        gPendingSecondOverlay = -1;
    }
    if (gGamePaused == 0 && (gOptions.inGame == 0 || gGame.unk1C == 0)) {
        lo = 16;
        hi = -1;
    } else {
        lo = 4;
        hi = 12;
    }
    if (get_callback_scheduler_gate() != 0) {
        lo = 0;
        hi = 12;
    }
    for (i = 0, t = tcb_w; i < TASK_MAX; i++, t++) {
        if (i < lo || hi < i) {
            switch (t->state) {
            case TASK_FREE:
                break;
            case TASK_START:
                t->state = TASK_RUN;
                break;
            case TASK_RESUME:
                t->state = TASK_RUN;
                break;
            case TASK_RUN:
                t->fn(t);
                break;
            case 1:
                break;
            case TASK_RESTART:
                t->timer = 0;
                t->state = TASK_START;
                break;
            case TASK_WAIT:
                t->timer--;
                if (t->timer < 0) {
                    t->timer = 0;
                } else if (t->timer == 0) {
                    t->state = TASK_START;
                }
                break;
            }
        }
    }
    if (get_callback_scheduler_gate() == 0) {
        DrawCb_ResetAndRun();
        Fade_StepFullAndArea();
    }
}

/* Empty function.
   Both games. */
void func_001B69B0(void) {
}

s8 gPendingMainOverlay = -1;

#ifndef VERSION_F2
s8 gPendingSecondOverlay = -1;
#endif
