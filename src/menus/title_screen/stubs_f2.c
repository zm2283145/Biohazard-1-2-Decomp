/* FILE 2 ONLY | menus > title screen > stubs_f2.c */
/* DEMO.BIN, File 2 only: small functions without a File 1 twin: empty ones, ones that only call another function, an
   unlock flag test, and steps of the list screen. */
#include "common.h"
#include "demoui.h"

/* The mode list's task (ModeListTask in lists_f2.c), as far as the functions here use it. */
typedef struct {
    u8 unk0[0x70];
    s32 unk70;              /* 0x70 */
} ListTask;

/* The list screens' work (ScreenWork and RankWork in lists_f2.c), as far as the functions here use it. */
typedef struct {
    u8 unk0[0x2D98];
    UiElem choice[0x6B];    /* 0x2D98: the choice screen's */
} ListWork;

extern u8 D_00311D53[];     /* unlock flags */

s32 Collection_SwitchScreen();
void unregister_render_callback(void (*fn)(void));
void Frame_RunSystemFrames(s32 n);
void AreaFade_ResetAndClearPause(void);
void func_00542F70(void *task);
void func_00554870(void);
s32 disabled_feature_query_zero(s32 id);

/* Empty function.
   File 2 only. */
void func_00544B40(void) {
}

/* Empty function.
   File 2 only. */
void func_00546170(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 func_00546180(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void func_00546190(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 func_005461A0(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void func_005461B0(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 func_005461C0(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void func_00550C10(void) {
}

/* Leaves the mode list: takes its drawing off, runs three system frames, ends the profile fade, runs the exit step and
   sets unk70.
   File 2 only. */
void f2_func_00552C10(ListTask *task) {
#ifdef VERSION_F2_PAL
    Frame_RunSystemFrames(3);
#endif
    unregister_render_callback(func_00554870);
    Frame_RunSystemFrames(3);
    AreaFade_ResetAndClearPause();
    func_00542F70(task);
    task->unk70 = 1;
}

/* Returns bit 3 of the first unlock byte.
   File 2 only. */
s32 func_00551820(void) {
    return D_00311D53[0] & 8;
}

/* Shows the choice screen's element 0x54.
   File 2 only. */
void func_0055AF50(ListWork *w) {
    w->choice[84].visible = 1;
}

/* Asks the disabled-feature query about feature 0x52 and returns the answer.
   File 2 only. */
/* match: without this pragma the compiler turns the call into a jump; the original has a stack frame. */
#pragma tailcall off
s32 is_hdd_option_disabled(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
