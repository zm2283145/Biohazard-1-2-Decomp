/* FILE 2 ONLY | online > lobby > accounts and records > name_entry_f2.c */
/* NETWK.BIN, File 2: the lobby's name and password entry steps, driven by the pad and the keyboard. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 D_0062DCEA[], D_0062DCEB[];
extern u8 D_008B5440[];
extern char D_005FD170[], D_005FD190[];

s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
void create_modal_with_choice_cursor(s32, void *);
void create_modal_for_tagged_text(s32, char *);
void func_00543610(s8 *, s32, s32);
s32 find_first_name_row(u8 *, s32, char *);
s32 func_00542EB0(u8 *, char *);
void timeout_counter_reset(void);
void func_0055F230(char *, char *, void *);
void WriteMail_TakeSendAnswer(NetResult res);
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s32 func_005CECD0(NetF2Work *w, NetF2Dialog *d);

/* Blocks the sender of the mail picked: asks yes or no, then adds the name to the refused senders (D_008B5440),
   whose mail is dropped; says so when the name is already there or the list is full. */
s32 Mailbox_StepBlockSender(NetF2Work *w, NetF2Dialog *d) {
    s8 *u = (s8 *)w + 0x8F8;        /* [0xB]: this question's yes/no cursor, byte 0x903 of the work */

    switch (d->step) {
    case 0:
        d->step++;
        if (find_first_name_row(D_008B5440, 0x1E, w->edit.text + 1) != -1) {
            d->step = 7;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(5);
        }
        break;
    case 1:
        d->step++;
        u[0xB] = 1;
        d->timer = 0x10;
        create_modal_with_choice_cursor(0x5D, &u[0xB]);
        break;
    case 2:
        d->timer--;
        if (d->timer < 0) {
            d->step++;
        }
        break;
    case 3:
        func_00543610(&u[0xB], 1, 3);
        if (input_pressed_L() != 0) {
            w->unk43F = 1;
            d->step++;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed_R() != 0) {
            request_bank12_sound_by_event(2);
            d->state = 2;
            d->step = 0;
            request_modal_close_by_id_or_all_marker(0x5D);
        }
        break;
    case 4:
        d->timer--;
        if (d->timer < 0) {
            if (u[0xB] == 0) {
                d->step = 5;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x5D);
                if (func_00542EB0(D_008B5440, w->edit.text + 1) != 0) {
                    d->step = 6;
                }
            } else {
                d->state = 2;
                d->step = 0;
                request_modal_close_by_id_or_all_marker(0x5D);
            }
        }
        break;
    case 5:
        d->timer--;
        if (d->timer == 0) {
            d->step = 7;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(0x5E);
        }
        break;
    case 6:
        d->timer--;
        if (d->timer == 0) {
            d->step++;
            d->timer = 0x13C;
            create_predefined_modal_text_callback(0x63);
        }
        break;
    case 7:
        d->timer--;
        if (d->timer < 0 || (d->timer < 0xB4 && input_pressed(0x30) != 0)) {
            d->state = 2;
            d->step = 0;
            d->timer = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
    return -1;
}

/* Name entry dialog with message -0x7A: yes sends the three targets' files (func_005CECD0). */
s32 name_entry_kbd_menu(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->step++;
        w->unk43C = 1;
        w->unk43F = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x7A, &w->unk43C);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            d->step++;
            w->unk43F = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed_R() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        if (--d->timer < 0) {
            d->step++;
            w->unk43F = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            if (w->unk43C != 0) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
            } else {
                d->step++;
                d->sub = 0;
                d->unk6 = 0;
                d->timer = 0x10;
                create_predefined_modal_text_callback(0x5C);
            }
        }
        break;
    case 5:
        if (func_005CECD0(w, d) != 0) {
            d->state = 1;
            d->step = 0;
            d->sub = 0;
        }
        break;
    }
    return 0;
}

/* Fetches the three targets' files one after another (request 0x1D) into the message, then waits for a button;
   returns 1 when done. */
s32 func_005CECD0(NetF2Work *w, NetF2Dialog *d) {
    switch (d->sub) {
    case 0:
        if (--d->timer < 0) {
            d->sub++;
            w->unk13F0 = 0;
            d->unk6 = 0;
            memset(w->message, 0, sizeof(w->message));
            strcpy(w->message, D_005FD170);
        }
        break;
    case 1:
        w->unk1044 = 0;
        for (;;) {
            if (w->unk13F0 > 2) {
                d->sub = 3;
                d->timer = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
                return 0;
            }
            if (w->target[w->unk13F0].id[0] == 0) {
                w->unk13F0++;
                continue;
            }
            d->sub = 2;
            timeout_counter_reset();
            w->unk42B = 0x1D;
            func_0055F230(w->target[w->unk13F0].id, w->unkF6C, WriteMail_TakeSendAnswer);
            break;
        }
        break;
    case 2:
        if (w->unk1044 != 0) {
            w->unk13F0++;
            d->unk6++;
            d->sub = 1;
        }
        break;
    case 3:
        if (--d->timer < 0) {
            d->sub++;
            d->timer = 0x4C;
            strcat(w->message, D_005FD190);
            create_modal_for_tagged_text(0xE, w->message);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            d->sub++;
            d->timer = 0;
        }
        break;
    case 5:
        if (input_pressed(0x30) != 0) {
            d->sub++;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 6:
        if (--d->timer < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Name entry dialog with message -0x78: no clears the chosen target. */
s32 name_entry_kbd_menu2(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->step++;
        w->unk43C = 1;
        w->unk43F = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x78, &w->unk43C);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            d->step++;
            w->unk43F = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed_R() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        if (--d->timer < 0) {
            d->step++;
            w->unk43F = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            if (w->unk43C != 0) {
                d->state = 1;
                d->step = 0;
                d->sub = 0;
            } else {
                d->step++;
                d->sub = 0;
                d->unk6 = 0;
                d->timer = 0x10;
            }
        }
        break;
    case 5:
        memset(&w->target[d->sel], 0, sizeof(NetF2Target));
        d->state = 1;
        d->step = 0;
        d->sub = 0;
        break;
    }
    return 0;
}
