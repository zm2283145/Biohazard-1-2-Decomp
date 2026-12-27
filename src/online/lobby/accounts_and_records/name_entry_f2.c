/* FILE 2 ONLY | online > lobby > accounts and records > name_entry_f2.c */
/* NETWK.BIN, File 2: the lobby's name and password entry steps, driven by the pad and the keyboard. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 gNetUsbKey[], gNetUsbMods[];
extern u8 D_008B5440[];
extern char D_005FD170[], D_005FD190[];

s32 input_pressed(s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
void create_modal_with_choice_cursor(s32, void *);
void create_modal_for_tagged_text(s32, char *);
void Cursor_NavRepeat(s8 *, s32, s32);
s32 find_first_name_row(u8 *, s32, char *);
s32 add_name_to_first_free_slot();
void start_request_timeout(void);
void Mail_RequestSendF2(char *, char *, void *);
void WriteMail_TakeSendAnswer(NetResult res);
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s32 send_mail_to_targets(NetF2Work *w, NetF2Dialog *d);

char D_005FD170[32] = "<BODY><SIZE=3><BR><BR><BR>";

char D_005FD190[16] = "<END>";

/* Blocks the sender of the mail picked: asks yes or no, then adds the name to the refused senders (D_008B5440),
   whose mail is dropped; says so when the name is already there or the list is full.
   File 2 only. */
s32 Mailbox_StepBlockSender(NetF2Work *w, NetF2Dialog *d) {
    s8 *u = (s8 *)w + NF2(0x8F8);        /* [0xB]: this question's yes/no cursor, byte 0x903 of the work */

    switch (d->step) {
    case 0:
        d->step++;
        if (find_first_name_row(D_008B5440, 0x1E, w->edit.id) != -1) {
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
        Cursor_NavRepeat(&u[0xB], 1, 3);
        if (input_confirm_pressed() != 0) {
            w->questionUp = 1;
            d->step++;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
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
                if (add_name_to_first_free_slot(D_008B5440, w->edit.id) != 0) {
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
        if (d->timer < 0 || (d->timer < 0xB4 && input_pressed((PAD_OK | PAD_BACK)) != 0)) {
            d->state = 2;
            d->step = 0;
            d->timer = 1;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
    return -1;
}

/* Asks yes or no (message -0x7A) before the mail is sent; on yes runs send_mail_to_targets. File 2 only.
   File 2 only. */
s32 WriteMail_StepConfirmSend(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->step++;
        w->yesNoCursor = 1;
        w->questionUp = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x7A, &w->yesNoCursor);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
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
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        if (--d->timer < 0) {
            d->step++;
            w->questionUp = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            if (w->yesNoCursor != 0) {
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
        if (send_mail_to_targets(w, d) != 0) {
            d->state = 1;
            d->step = 0;
            d->sub = 0;
        }
        break;
    }
    return 0;
}

/* Sends the written mail to each of the three recipients in turn, shows how many arrived and waits for a button;
   returns 1 when finished. File 2 only.
   File 2 only. */
s32 send_mail_to_targets(NetF2Work *w, NetF2Dialog *d) {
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
            if (NETF2_TARGET_KEY(w->target[w->unk13F0])[0] == 0) {
                w->unk13F0++;
                continue;
            }
            d->sub = 2;
            start_request_timeout();
            w->request = 0x1D;
            Mail_RequestSendF2(NETF2_TARGET_KEY(w->target[w->unk13F0]), w->unkF6C, WriteMail_TakeSendAnswer);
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
        if (input_pressed(PAD_OK | PAD_BACK) != 0) {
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

/* Asks yes or no (message -0x78) before the chosen recipient is removed; on yes empties that recipient. File 2 only.
   File 2 only. */
s32 WriteMail_StepConfirmRemoveRecipient(NetF2Work *w, NetF2Dialog *d) {
    switch (d->step) {
    case 0:
        d->step++;
        w->yesNoCursor = 1;
        w->questionUp = 0;
        d->timer = 0x10;
        create_modal_with_choice_cursor(-0x78, &w->yesNoCursor);
        break;
    case 1:
        if (--d->timer <= 0) {
            d->step++;
        }
        break;
    case 2:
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
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 1;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        if (--d->timer < 0) {
            d->step++;
            w->questionUp = 0;
            d->timer = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--d->timer < 0) {
            if (w->yesNoCursor != 0) {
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
