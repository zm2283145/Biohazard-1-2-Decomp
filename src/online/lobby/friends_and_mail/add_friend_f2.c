/* FILE 2 ONLY | online > lobby > friends and mail > add_friend_f2.c */
/* NETWK.BIN, File 2: adding a friend by name and ID from the message screen. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern NetF2Friend tmp_friend_data[];

s32 find_first_name_row(void *, s32, char *);
int strncmp(const char *, const char *, unsigned int);
void create_predefined_modal_text_callback(s32);
void create_modal_with_choice_cursor(s32, void *);
void func_00543610(u8 *, s32, s32);
s32 input_confirm_pressed(void);
s32 input_cancel_pressed(void);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
s32 func_005AB210(void *, char *, char *);
void copy_temp_friends_to_cnfile(void);
s32 save_net_settings_lobby_screen(void);
void FriendData_CopyToTemp(void);
void restore_friends_from_temp(void);
void FriendMarks_Update(NetF2Friend *list);

/* Adds the sender of the message being read to the friend list, one step a frame. A friend already listed under the
   same name gets a message saying so. Otherwise the player answers yes or no; yes puts the friend in a free row (a
   full list gets its own message), then waits for a step that answers success or failure (not traced yet) and
   updates the friend marks.
   File 2 only. */
s32 Mailbox_StepAddSenderToFriends(NetF2Work *w, NetF2Dialog *d) {
    s32 i;
    s32 r;

    switch (d->step) {
    case 0:
        d->step++;
        i = find_first_name_row(tmp_friend_data, 0x32, w->edit.text + 1);
        if (i != -1 && strncmp(tmp_friend_data[i].name, w->edit.text + 9, 0x10) == 0) {
            d->step = 9;
            d->timer = 0x88;
            create_predefined_modal_text_callback(5);
        }
        break;
    case 1:
        d->step++;
        w->yesNoCursor = 1;
        d->timer = 0x10;
        create_modal_with_choice_cursor(0x20, &w->yesNoCursor);
        break;
    case 2:
        d->timer--;
        if (d->timer == 0) {
            d->step++;
        }
        break;
    case 3:
        func_00543610((u8 *)&w->yesNoCursor, 1, 3);
        if (input_confirm_pressed() != 0) {
            d->step++;
            w->questionUp = 1;
            d->timer = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            d->state = 2;
            d->step = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x20);
        }
        break;
    case 4:
        d->timer--;
        if (d->timer < 0) {
            request_modal_close_by_id_or_all_marker(0x20);
            if (w->yesNoCursor == 0) {
                d->step++;
                d->timer = 0x10;
            } else {
                d->state = 2;
                d->step = 0;
            }
        }
        break;
    case 5:
        if (--d->timer <= 0) {
            d->step++;
            if (func_005AB210(tmp_friend_data, w->edit.text + 1, w->edit.text + 9) == -1) {
                d->step = 9;
                d->timer = 0x88;
                create_predefined_modal_text_callback(0x16);
            }
        }
        break;
    case 6:
        d->step++;
        d->sub = 0;
        copy_temp_friends_to_cnfile();
        break;
    case 7:
        switch (d->sub) {
        case 0:
            r = save_net_settings_lobby_screen();
            if (r != 0) {
                if (r < 0) {
                    FriendData_CopyToTemp();
                    d->sub = 1;
                } else {
                    restore_friends_from_temp();
                    d->sub = 2;
                }
            }
            break;
        case 1:
            d->step = 8;
            d->sub = 0;
            w->unk45A = 1;
            FriendMarks_Update(tmp_friend_data);
            break;
        case 2:
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
            FriendMarks_Update(tmp_friend_data);
            break;
        }
        break;
    case 8:
        d->step++;
        d->timer = 0x88;
        create_predefined_modal_text_callback(0x15);
        break;
    case 9:
        if (--d->timer <= 0) {
            d->step++;
            d->sub = 0;
            d->timer = 0x10;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        if (--d->timer <= 0) {
            d->state = 2;
            d->step = 0;
            d->sub = 0;
            w->unk45A = 1;
        }
        break;
    }
    return -1;
}
