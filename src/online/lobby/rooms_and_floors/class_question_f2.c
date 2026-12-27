/* FILE 2 ONLY | online > lobby > rooms and floors > class_question_f2.c */
/* NETWK.BIN, File 2: the class question before entering a floor. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 gNetUsbKey[], gNetUsbMods[];

s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
void create_modal_with_choice_cursor(s32, void *);
void begin_resource_root_switch(s32);
s32 service_resource_root_switch(void);
void start_music_if_idle(s32);

/* Asks the question about the floor's class (kind picks the wording) by pad or keyboard, then runs
   begin_resource_root_switch and shows its result; returns 1 to enter, -1 to give up, 0 while asking.
   File 2 only. */
s32 FloorEntry_AskQuestion(NetF2Work *w, s32 kind) {
    s32 r = 0;

    switch (w->step4) {
    case 0:
        w->yesNoCursor = 1;
        w->questionUp = 0;
        w->step4++;
        if (kind != 0) {
            create_modal_with_choice_cursor(-0x4A, &w->yesNoCursor);
        } else {
            create_modal_with_choice_cursor(-0x49, &w->yesNoCursor);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 || (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
            if (w->yesNoCursor != 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
            if (w->yesNoCursor == 0) {
                request_bank12_sound_by_event(0);
            }
            w->yesNoCursor = 1;
        } else if (input_confirm_pressed() != 0) {
            if (w->yesNoCursor == 0) {
                w->step4++;
                w->questionUp = 1;
                w->countdown = 8;
                w->unk45A = 0;
            } else {
                request_modal_close_by_id_or_all_marker(0x4C);
                r = -1;
            }
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            r = -1;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step4++;
            w->questionUp = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_resource_root_switch(kind);
        }
        break;
    case 3:
        switch (service_resource_root_switch()) {
        case 1:
            w->unk98E = 0;
            break;
        case 0:
            w->unk98E = 1;
            start_music_if_idle(3);
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x4C);
            } else {
                create_predefined_modal_text_callback(-0x4D);
            }
            w->step4++;
            w->countdown = 0x5A;
            break;
        case -1:
            w->step4 = 5;
            start_music_if_idle(3);
            create_predefined_modal_text_callback(-0x53);
            w->countdown = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            r = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = r;
        }
        break;
    case 5:
        if (--w->countdown < 0) {
            w->step4++;
            w->countdown = 0x5A;
        }
        break;
    case 6:
        w->countdown--;
        if (input_pressed((PAD_OK | PAD_BACK)) != 0 || w->countdown < 0) {
            r = -1;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk45A = 1;
        }
        break;
    }
    return r;
}
