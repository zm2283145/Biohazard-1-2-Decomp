/* BOTH GAMES | engine > starting up > boottask.c */
/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */
#ifdef VERSION_F2   /* File 2's names for these */
#define run_boot_sequence func_001BC6C0
#define load_demo_shared_textures load_init_tex_pictures
#endif
#include "options.h"
#include "task.h"

extern s8 gPlayerCount;
extern s32 D_0023BBB0;      /* func_001D99C0's answer (0: still working) */

void load_overlay(u32 ovl);
#ifdef VERSION_F2_PAL
void func_0019FEC0(void);
#endif
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void remove_resident_callback_slot(s16 slot);
#ifdef VERSION_F2
void release_list_screen_assets();
void MemcardInit(void);
#else
void func_001BB200(void);
void MemcardInit(void);
#endif
#if (!defined(VERSION_F2) && !defined(VERSION_F1_PAL)) || defined(VERSION_F2_US)
void run_vibration_task(Task *t);
#endif
void select_font6_reset_text_workspace(void);
void load_common_sound_bank(void);
s32 func_001D99C0(void);
#ifdef VERSION_F1_US
void load_netdnas_overlay(s32 which);   /* 0: overlay 4, else overlay 5 */
#define NETDNAS_ARG 1
#else
void load_netdnas_overlay(void);
#define NETDNAS_ARG
#endif
void PatchLoadinDNAS_Init(void);
void reset_front_end_graphics(void);
void load_demo_shared_textures(void);
s32 poll_pad_identify(void);
s32 run_hdd_check_screen(Task *t);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void AreaFade_Start(s32 id);
s32 UsbKb_RunSetupStep(void);
void flSetRenderState(s32 cmd, u32 arg);
void Logo_Draw(s32 logo);
void Backdrop_DrawBarsAndFade(void);
void start_session_options(void);
void AreaFade_ResetAndClearPause(void);
void start_front_end_task(void);

#ifdef VERSION_F1_US
#define LAST_BOOT_STEP 12
#else
#define LAST_BOOT_STEP 10
#endif

void init_boot_task(Task *t);
void run_boot_step(Task *t);

/* The task's function: the set-up on the first frame, then the boot sequence.
   Both games. */
void run_boot_task(Task *t) {
    switch (t->step) {
    case 0:
        init_boot_task(t);
        break;
    case 1:
        run_boot_step(t);
        break;
    }
}

/* Loads SUBMAIN.BIN (overlay 0) and starts the memory card, the text and the common sounds; File 1 also starts the
   vibration task.
   Both games. */
void init_boot_task(Task *t) {
    t->step++;
    t->sub = 0;
#ifdef VERSION_F2_PAL
    func_0019FEC0();
#endif
    load_overlay(0);
#ifdef VERSION_F2
    set_callback_slot_cleanup(0, release_list_screen_assets);
    MemcardInit();
#else
    set_callback_slot_cleanup(0, func_001BB200);
    MemcardInit();
#endif
#if (!defined(VERSION_F2) && !defined(VERSION_F1_PAL)) || defined(VERSION_F2_US)
    Tsk_Execute(run_vibration_task, 14);
#endif
    gPlayerCount = 1;
    select_font6_reset_text_workspace();
    load_common_sound_bank();
#if defined(VERSION_F2_PAL)
    gOptions.unkCE = 1;
#elif defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 == 2) {
        gOptions.unkCE = 1;
    }
#endif
#ifdef VERSION_F2
    flSetRenderState(0x14, 0xFF000000);
#endif
}

/* Runs a step of loading the DNAS patch until it answers, and keeps the answer.
   File 1 only. */
void func_001BAE50(void) {
    if (D_0023BBB0 == 0) {
        D_0023BBB0 = func_001D99C0();
    }
}

/* Loads overlay 4 and resets the DNAS patch loading.
   File 1 only. */
void load_dnas_overlay_and_reset_patch(void) {
    load_netdnas_overlay(NETDNAS_ARG);
    PatchLoadinDNAS_Init();
}

/* Starts the front end and loads the demo's shared textures.
   Both games. */
void init_transition_frontend(void) {
    reset_front_end_graphics();
    load_demo_shared_textures();
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/stubs_f2.c. */
/* The boot sequence: controllers, memory card, hard disk, then the logos, then the title (DEMO.BIN).
   File 1 only. */
void run_boot_sequence(Task *t) {
    switch (t->sub) {
    case 0:
        if ((s8)poll_pad_identify() != -1) {
            t->sub++;
        }
        break;
    case 1:
        if (run_hdd_check_screen(t) == 0) {
            t->sub++;
        }
        break;
    case 2:
        func_001C0940(0, 0);
        t->sub = 4;
        break;
    case 3:
        t->sub++;
        break;
    case 4:
        if (func_001C0C20() == 0) {
            t->count = 0x80;
            AreaFade_Start(8);
            t->sub++;
        }
        break;
    case 5:
        init_transition_frontend();
        load_dnas_overlay_and_reset_patch();
        D_0023BBB0 = 0;
        t->sub++;
        AreaFade_Start(8);
        break;
    case 6:
        if (UsbKb_RunSetupStep() == 0) {
            t->sub++;
        }
        break;
#ifdef VERSION_F1_US   /* five logos on an unchanged background */
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(1);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(2);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(4);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 10:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(5);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 11:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            Logo_Draw(3);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
        }
        break;
#else
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            Logo_Draw(3);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            AreaFade_Start(8);
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            Logo_Draw(1);
            Backdrop_DrawBarsAndFade();
        } else {
            t->sub++;
            t->count = 0x80;
            flSetRenderState(0x14, -1);
            AreaFade_Start(8);
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                AreaFade_Start(7);
            }
            flSetRenderState(0x14, -1);
            Logo_Draw(2);
            Backdrop_DrawBarsAndFade();
        } else {
            flSetRenderState(0x14, 0xFF000000);
            t->sub++;
        }
        break;
#endif
    case LAST_BOOT_STEP:
        if (D_0023BBB0 == 0) {
            func_001BAE50();
            return;
        }
        start_session_options();
#ifndef VERSION_F1_US
        flSetRenderState(0x14, 0xFF000000);
#endif
        AreaFade_ResetAndClearPause();
        start_front_end_task();
        remove_resident_callback_slot(0);
        break;
    }
    if (t->sub >= 7 && t->sub < LAST_BOOT_STEP) {
        func_001BAE50();
    }
}

/* Runs the boot sequence for the task.
   Both games. */
void run_boot_step(Task *t) {
    run_boot_sequence(t);
}
