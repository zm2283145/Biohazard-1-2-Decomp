/* BOTH GAMES | engine > starting up > boottask.c */
/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */
#ifdef VERSION_F2   /* File 2's names for these */
#define run_boot_sequence func_001BC6C0
#define load_demo_shared_textures load_init_tex_pictures
#endif
#include "task.h"

extern s8 D_0023BB90;
extern s32 D_0023BBB0;      /* func_001D99C0's answer (0: still working) */

void load_overlay(u32 ovl);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void remove_resident_callback_slot(s16 slot);
#ifdef VERSION_F2
void release_list_screen_assets();
void MemcardInit(void);
#else
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void func_001BB200(void);
void MemcardInit(void);
void run_vibration_task(Task *t);
#endif
void select_font6_reset_text_workspace(void);
void load_common_sound_bank(void);
s32 func_001D99C0(void);
void load_netdnas_overlay(void);
void PatchLoadinDNAS_Init(void);
void start_system_after_save_check(void);
void load_demo_shared_textures(void);
s32 wait_for_controller_identify(void);
s32 run_hdd_check_screen(Task *t);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void func_001BA7A0(s16 id);
s32 usbkbdm_init(void);
void flSetRenderState(s32 cmd, u32 arg);
void draw_transition_panel(s32 logo);
void draw_gated_ui_overlay_blocks(void);
void start_session_options(void);
void cancel_profile_fade_clear_fullscreen(void);
void init_slot4_and_request_primary(void);

void start_front_end_transition(Task *t);
void forward_frontend_transition_task(Task *t);

/* The task's function: the set-up on the first frame, then the boot sequence. */
void run_frontend_transition_task(Task *t) {
    switch (t->step) {
    case 0:
        start_front_end_transition(t);
        break;
    case 1:
        forward_frontend_transition_task(t);
        break;
    }
}

/* Loads SUBMAIN.BIN (overlay 0) and starts the memory card, the text and the common sounds; File 1 also starts the
   vibration task. */
void start_front_end_transition(Task *t) {
    t->step++;
    t->sub = 0;
    load_overlay(0);
#ifdef VERSION_F2
    set_callback_slot_cleanup(0, release_list_screen_assets);
    MemcardInit();
#else
    set_callback_slot_cleanup(0, func_001BB200);
    MemcardInit();
    Tsk_Execute(run_vibration_task, 14);
#endif
    D_0023BB90 = 1;
    select_font6_reset_text_workspace();
    load_common_sound_bank();
#ifdef VERSION_F2
    flSetRenderState(0x14, 0xFF000000);
#endif
}

/* Runs a step of loading the DNAS patch until it answers, and keeps the answer. */
void func_001BAE50(void) {
    if (D_0023BBB0 == 0) {
        D_0023BBB0 = func_001D99C0();
    }
}

/* Loads overlay 4 and resets the DNAS patch loading. */
void begin_transition_completion_service_pair(void) {
    load_netdnas_overlay();
    PatchLoadinDNAS_Init();
}

/* Starts the front end and loads the demo's shared textures. */
void init_transition_frontend(void) {
    start_system_after_save_check();
    load_demo_shared_textures();
}

/* NOT USED BY FILE 2: its own is in engine/not_sorted_yet/stubs_f2.c. */
/* The boot sequence: controllers, memory card, hard disk, then the logos, then the title (DEMO.BIN). */
void run_boot_sequence(Task *t) {
    switch (t->sub) {
    case 0:
        if ((s8)wait_for_controller_identify() != -1) {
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
            func_001BA7A0(8);
            t->sub++;
        }
        break;
    case 5:
        init_transition_frontend();
        begin_transition_completion_service_pair();
        D_0023BBB0 = 0;
        t->sub++;
        func_001BA7A0(8);
        break;
    case 6:
        if (usbkbdm_init() == 0) {
            t->sub++;
        }
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            draw_transition_panel(3);
            draw_gated_ui_overlay_blocks();
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, 0xFF000000);
            draw_transition_panel(1);
            draw_gated_ui_overlay_blocks();
        } else {
            t->sub++;
            t->count = 0x80;
            flSetRenderState(0x14, -1);
            func_001BA7A0(8);
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
            flSetRenderState(0x14, -1);
            draw_transition_panel(2);
            draw_gated_ui_overlay_blocks();
        } else {
            flSetRenderState(0x14, 0xFF000000);
            t->sub++;
        }
        break;
    case 10:
        if (D_0023BBB0 == 0) {
            func_001BAE50();
            return;
        }
        start_session_options();
        flSetRenderState(0x14, 0xFF000000);
        cancel_profile_fade_clear_fullscreen();
        init_slot4_and_request_primary();
        remove_resident_callback_slot(0);
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        func_001BAE50();
    }
}

/* Runs the boot sequence for the task. */
void forward_frontend_transition_task(Task *t) {
    run_boot_sequence(t);
}
