/* BOTH GAMES | online > lobby > accounts and records > front_prefs.c */
/* NETWK.BIN: the personal data screen's steps as the preferences update runs them (func_00540CC0 in
   online_front_end_small.c is the same screen's other version); it ends by loading the lobby dictionary. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_personal.h"

#ifndef VERSION_F2
extern char gBrowserStartUrl[], D_005F29D8[];
#endif
extern s32 gScreenWorkMem[];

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
void FrontEnd_OnAnswerSubStep8();
int LobbyPage_RunBrowserStep();
void Movie_PlaySmallLoop(void);
void func_0059A980(void);
void AskRom_SetDictionary(s32, s32);
s32 load_lobby_dictionary_into_workspace(void);

#ifndef VERSION_F2
char D_005F29D8[] = "afs://02/3";
#endif

/* Saves a copy of the personal data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends it to the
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
            D_0064A810 = gPersonalData;
#else
            w->step2++;
            D_0064A810 = gPersonalData;
            memset(gBrowserStartUrl, 0, 0x100);
            strcpy(gBrowserStartUrl, D_005F29D8);
            w->unk963 = 0;
#endif
        }
        break;
    case 2:
        switch (LobbyPage_RunBrowserStep(w)) {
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
        if (memcmp(&D_0064A810, &gPersonalData, sizeof(NetPersonalData)) != 0) {
            start_request_timeout();
            w->step2++;
            cnLBS_RegistPersonalData(&gPersonalData, FrontEnd_OnAnswerSubStep8);
        } else {
            w->step2 = 8;
        }
        Movie_PlaySmallLoop();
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
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(PAD_OK | PAD_BACK) != 0)) {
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
#ifndef VERSION_F2_PAL
        func_0059A980();
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, F2_WEST(0x32100, 0x38000)), r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
#endif
        break;
    }
}
