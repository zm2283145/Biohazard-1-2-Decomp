/* BOTH GAMES | online > lobby > accounts and records > front_prefs.c */
/* NETWK.BIN: the personal data screen's steps as the preferences update runs them (func_00540CC0 in
   online_front_end_small.c is the same screen's other version); it ends by loading the lobby dictionary. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_personal.h"

#ifndef VERSION_F2
extern char D_0068C4A0[], D_005F29D8[];
#endif
extern s32 D_003065F4[];

#ifndef VERSION_F2
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
#endif
s32 memcmp(const void *, const void *, u32);
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
s32 is_fade_idle(void);
s32 input_pressed(s32);
void clear_overlay_callback_pool(void);
void start_request_timeout();
s32 wait_request_or_leave();
void cnLBS_RegistPersonalData();
void create_modal_for_tagged_text(u8 kind, void *arg);
void func_0054EC70();
int func_00540FA0();
void func_0034AA60(void);
void func_0059A980(void);
void func_0059A740(s32, s32);
s32 load_lobby_dictionary_into_workspace(void);

/* Saves a copy of the personal data, runs its steps (func_00540FA0) and, if the data changed, sends it to the
   server; then shows message 0x14 for up to 300 frames and goes on to load the lobby dictionary.
   Both games. */
void save_personal_data_and_load_dictionary(NetFrontWork *w) {
    s32 r;

    w->unk964 = 1;
    switch (w->step2) {
    case 0:
        w->step2++;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (is_fade_idle() != 0) {
#ifdef VERSION_F2
            w->step2 = 3;
            D_0064A810 = D_008B59E0;
#else
            w->step2++;
            D_0064A810 = D_008B59E0;
            memset(D_0068C4A0, 0, 0x100);
            strcpy(D_0068C4A0, D_005F29D8);
            w->unk963 = 0;
#endif
        }
        break;
    case 2:
        switch (func_00540FA0(w)) {
        case 0:
            break;
        case 1:
        case -1:
            w->step2++;
            w->unk963 = 0;
            break;
        }
        break;
    case 3:
        if (memcmp(&D_0064A810, &D_008B59E0, sizeof(NetPersonalData)) != 0) {
            start_request_timeout();
            w->step2++;
            cnLBS_RegistPersonalData(&D_008B59E0, func_0054EC70);
        } else {
            w->step2 = 8;
        }
        func_0034AA60();
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        w->step2++;
        w->countdown = 0;
        create_modal_for_tagged_text(0x14, w->unk5C8);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(0x30) != 0)) {
            w->step2++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        if (is_fade_idle() != 0) {
            w->step2++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
        w->step = 3;
        w->step2 = 1;
        w->step3 = 0;
        func_0059A980();
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            func_0059A740(D_003065F4[0] + BY_GAME(0x47640, 0x32100), r);
        } else {
            func_0059A740(0, 0);
        }
        break;
    }
}
