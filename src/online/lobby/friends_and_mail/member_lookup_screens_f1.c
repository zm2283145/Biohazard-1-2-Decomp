/* FILE 1 ONLY | online > lobby > friends and mail > member_lookup_screens_f1.c */
/* NETWK.BIN, File 1: the member page and the user search: finding a member by name or from the saved list, then
   joining their room. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"

/* The member lookup menu's entries: US File 1 has three. */
#define LOOKUP_ROWS US_F1(3, 4)
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"

s16 D_005E9BE0[8][2] = {
    { 0, 0 },
    { 40, 120 },
    { 40, 152 },
    { 40, 184 },
    { 40, 216 },
    { 40, 248 },
    { 40, 280 },
    { 40, 312 },
};

/* Returns the result byte of the last member request.
   File 1 only. */
/* match: static in the same file, so its callers keep the step pointer in a1 across the call. */
static s8 get_member_lookup_async_result_byte() {
    return gMemberRequestResult[0];
}

void FriendData_CopyToTemp(void);
void func_005B8CE0(u8 *, s32);

/* Starts the user search: clears its text, copies the friend data to the working list and builds the four-entry
   menu.
   File 1 only. */
s32 init_member_lookup_modal(u8 *w, s8 *step) {
    step[0]++;
    memset(w + NFU(0xFA8), 0, 0x20A);
    FriendData_CopyToTemp();
    clear_overlay_callback_pool();
    func_005B8CE0(w, 0);
    spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, LOOKUP_ROWS);
    return -1;
}

s32 UserSearch_IsIdLengthValid();

/* The user search's four-entry menu (pick a saved member, type an ID, send a message, find the member): confirm opens
   the chosen entry after 8 frames (the last two only once a 6-character ID is typed), cancel leaves with -2.
   File 1 only. */
s32 func_005B6B00(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        m->unkC = 0;
        cursor_nav_byte(&m->cursor, F1_US(3, 2), 3);    /* US File 1 has one entry fewer */
        if (input_pressed(PAD_OK) != 0) {
            if ((m->cursor == 2 || m->cursor == 3) && UserSearch_IsIdLengthValid(w) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                m->step++;
                m->sub = 0;
                m->unkB = 1;
                m->wait = 8;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            switch (m->cursor) {
            case 0:
                m->screen = 2;
                m->step = 0;
                m->sub = 0;
                break;
            case 1:
                m->screen = 3;
                m->step = 0;
                m->sub = 0;
                break;
#ifdef VERSION_F1_US
            case 2:
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
#else
            case 2:
                m->screen = 4;
                m->step = 0;
                m->sub = 0;
                D_0062E673[0] = 1;
                break;
            case 3:
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
#endif
            }
        }
        break;
    }
    return -1;
}

void init_saved_member_list(u8 *, s8 *);
void navigate_saved_members(u8 *, s8 *);
void apply_saved_member_selection(u8 *, s8 *);
void SavedMembers_StepDelete();

/* Runs the saved member list's step: 0 sets it up, 1 moves through it, 2 takes the chosen member, 3 deletes it.
   File 1 only. */
s32 dispatch_saved_member_list(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        init_saved_member_list(w, step);
        break;
    case 1:
        navigate_saved_members(w, step);
        break;
    case 2:
        apply_saved_member_selection(w, step);
        break;
    case 3:
        SavedMembers_StepDelete(w, step);
        break;
    }
    return -1;
}

/* Starts the saved member list: counts the saved names (up to 50) and builds its menu.
   File 1 only. */
void init_saved_member_list(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[5] = count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32);
    step[6] = 0;
    step[7] = 0;
    step[8] = 0;
    clear_overlay_callback_pool();
    func_005B8CE0(w, 1);
    if (step[5] != 0) {
        spawn_menu_widgets_from_table(0x11, 0, (u8 *)step + 8, step[5]);
    }
}

void init_member_id_keyboard(u8 *, s8 *);
void func_005B7590(u8 *, s8 *);

/* Runs the ID keyboard's step: 0 opens it, 1 reads it.
   File 1 only. */
s32 dispatch_member_id_keyboard(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        init_member_id_keyboard(w, p);
        break;
    case 1:
        func_005B7590(w, p);
        break;
    }
    return -1;
}

/* Opens the soft keyboard for a member ID of 6 characters.
   File 1 only. */
void init_member_id_keyboard(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
    /* US File 1 types the handle here, 15 letters of any kind */
    SoftKeyboard_set(1, F1_US(6, 0), F1_US(6, 0xF), (char *)w + F1_US(0xF0A, 0xF6A));
}

/* Reads the ID keyboard: when the ID is confirmed it looks it up in the saved list and copies that member's comment;
   either way it goes back to the menu and closes the keyboard.
   File 1 only. */
void func_005B7590(u8 *w, s8 *step) {
#ifndef VERSION_F1_US
    s32 i;
#endif
    NetPadState *pad = &gNetPad;
    s32 r = SoftKeyboard_move(w + F1_US(0xF0A, 0xF6A), pad->unk0, pad->unk8 | pad->unk10);

    switch ((s8)r) {
    case 0:
        break;
    case 1:
#ifdef VERSION_F1_US
        find_first_name_row((NetListName *)tmp_friend_data, 0x32, (char *)w + 0xF6A);
#else
        memset(w + NFU(0xF12), 0, 0x14);
        i = find_first_name_row((NetListName *)tmp_friend_data, 0x32, (char *)w + NFU(0xF0A));
        if (i != -1) {
            strncpy((char *)w + NFU(0xF12), (char *)&((NetListName *)tmp_friend_data)[i].name[NET_ID_LEN], 0x10);
        }
#endif
    case -1:
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        SoftKeyboard_exit();
        break;
    }
}

void func_005B7720();
void func_005B7750();
void func_005B7880();
void func_005B7970();
void func_005B7D30();

/* Runs the message entry's step: 0 builds its menu, 1 the three-way choice, 2 types the text, 3 the send question and
   request, 4 goes back to the menu.
   File 1 only. */
s32 func_005B7680(void *w, s8 *p) {
#ifndef VERSION_F1_US
    switch (p[1]) {
    case 0:
        func_005B7720();
        break;
    case 1:
        func_005B7750();
        break;
    case 2:
        func_005B7880();
        break;
    case 3:
        func_005B7970();
        break;
    case 4:
        func_005B7D30();
        break;
    }
#endif
    return -1;
}

/* Builds the message entry's three-entry menu with the cursor on the second entry.
   File 1 only. */
void func_005B7720(s32 a0, u8 *o) {
    ((s8 *)o)[1]++;
    o[2] = 0;
    o[6] = 1;
    spawn_menu_widgets_from_table(0x12, 0, o + 6, 3);
}

void create_predefined_modal_text_callback();
s8 get_member_lookup_async_result_byte();
void UserSearch_SendMessage(NetFrontWork *);

/* The send question: asks yes or no; yes shows the sending message for 76 frames, sends the ID and text, waits for the
   answer and shows the result; no goes back to the three-way choice.
   File 1 only. */
void func_005B7970(s8 *w, s8 *p) {
    switch (p[2]) {
    case 0:
        p[2]++;
        w[0x43C] = 1;
        w[0x43F] = 0;
        *(s32 *)(p + 0x18) = 0x10;
        create_modal_with_choice_cursor(-0x7A, w + 0x43C);
        break;
    case 1:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
        }
        break;
    case 2:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 'P' || (gNetUsbKey[0] == '+' && (gNetUsbMods[0] & 0x22) != 0)) {
            if (w[0x43C] != 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 'O' || gNetUsbKey[0] == '+') {
            if (w[0x43C] == 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 1;
        } else if (input_confirm_pressed() != 0) {
            p[2]++;
            w[0x43F] = 1;
            *(s32 *)(p + 0x18) = 8;
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            p[1] = 1;
            p[2] = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            p[2]++;
            w[0x43F] = 0;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            if (w[0x43C] != 0) {
                p[1] = 1;
                p[2] = 0;
            } else {
                p[2] = 5;
                *(s32 *)(p + 0x18) = 0x4C;
                create_predefined_modal_text_callback(0x5C);
            }
        }
        break;
    case 5:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            UserSearch_SendMessage((NetFrontWork *)w);
        }
        break;
    case 6:
        switch ((s8)get_member_lookup_async_result_byte(0)) {
        case 0:
            break;
        case 1:
            p[2] = 7;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        case 2:
            p[2] = 8;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        }
        break;
    case 7:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2] = 9;
            *(s32 *)(p + 0x18) = 0x4C;
            create_modal_for_tagged_text(0x14, w + 0x5C8);
        }
        break;
    case 8:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 0x4C;
            create_predefined_modal_text_callback(0x73);
        }
        break;
    case 9:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[1] = 1;
            p[2] = 0;
        }
        break;
    }
}

/* Goes back to the four-entry menu with its cursor on the third entry.
   File 1 only. */
void func_005B7D30(u8 *w, s8 *step) {
    switch (step[2]) {
    case 0:
        step[2]++;
        D_0062E673[0] = 1;
        break;
    case 1:
        w[0x456] = 1;
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        step[6] = 2;
        spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, LOOKUP_ROWS);
        break;
    }
}

void func_005B7E40(u8 *, s8 *);
void func_005B7F60(s32, u8 *);
void func_005B7EC0(u8 *, s8 *);
void func_005B7F80(u8 *, s8 *);

/* Runs the member search's step: 0 shows the searching message, 1 waits for the answer, 2 ends the search, 3 shows an
   error.
   File 1 only. */
s32 func_005B7DB0(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        func_005B7E40(w, step);
        break;
    case 1:
        func_005B7EC0(w, step);
        break;
    case 2:
        func_005B7F60((s32)w, (u8 *)step);
        break;
    case 3:
        func_005B7F80(w, step);
        break;
    }
    return -1;
}

void create_predefined_modal_text_callback(s32);
typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStep;
void UserSearch_RequestMember(NetFrontWork *);

/* Shows the searching message for 46 frames, then asks the server where the member is (UserSearch_RequestMember).
   File 1 only. */
void func_005B7E40(u8 *w, s8 *step) {
    NetStep *p = (NetStep *)step;

    switch (p->unk2) {
    case 0:
        p->unk2++;
        p->unk18 = 0x2E;
        create_predefined_modal_text_callback(0x64);
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk1++;
            p->unk2 = 0;
#ifdef VERSION_F1_US
            p->unk18 = 0x384; /* SLUS_207.65 waits up to 900 frames for the answer */
#endif
            UserSearch_RequestMember((NetFrontWork *)w);
        }
        break;
    }
}

/* Waits for the search answer: a failure goes to the error step with a refusal sound, a result to the end step with its
   sound.
   File 1 only. */
void func_005B7EC0(u8 *w, s8 *p) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
#ifdef VERSION_F1_US
        if (--*(s32 *)(p + 0x18) > 0) {
            break;
        }
        /* fallthrough */
#else
        break;
#endif
    case 1:
        p[1] = 3;
        p[2] = 0;
#ifdef VERSION_F1_US
        sprintf((char *)w + NFU(0x5C8), D_us_006251E0);
#endif
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(5);
        break;
    case 2:
        p[1] = 2;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(4);
        break;
    }
}

/* The search found the member: moves on to the join phase (phase 6).
   File 1 only. */
void func_005B7F60(s32 a0, u8 *o) {
    o[0] = 6;
    o[1] = 0;
    o[2] = 0;
    D_0062E673[0] = 1;
}

typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStepT;

/* Waits, shows the server's error message for 76 frames, then goes back to the menu.
   File 1 only. */
void func_005B7F80(u8 *w, s8 *step) {
    NetStepT *p = (NetStepT *)step;

    switch (p->unk2) {
    case 0:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk2++;
            p->unk18 = 0x4C;
            /* match: w is passed as a third argument, which create_modal_for_tagged_text does not read */
            create_modal_for_tagged_text(0x14, (s32)w + NFU(0x5C8), w);
        }
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk0 = 1;
            p->unk1 = 0;
            p->unk2 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

void func_005B8150();
void func_005B81C0();
void show_member_join_progress();
void request_found_member_join();
void poll_member_room_join_async_result();
void show_join_failure();
/* The state of a screen waiting to enter the chosen room (validate_found_member_room's second argument). */
typedef struct {
    u8 unk0[2];
    s8 step;                        /* 0x2 */
    u8 unk3[0x11];
    s16 msg;                        /* 0x14: the message when entry is refused */
    u8 unk16[2];
    s32 wait;                       /* 0x18 */
} RoomEnterStep;
void validate_found_member_room(NetFrontWork *, RoomEnterStep *);

/* Runs the join's step: 0 and 1 ask whether to follow the member, 2 shows the progress message, 3 sends the request,
   4 waits for the answer, 5 shows a failure and 6 checks the room before entering.
   File 1 only. */
s32 func_005B8030(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B8150();
        break;
    case 1:
        func_005B81C0();
        break;
    case 2:
        show_member_join_progress();
        break;
    case 3:
        request_found_member_join();
        break;
    case 4:
        poll_member_room_join_async_result();
        break;
    case 5:
        show_join_failure();
        break;
    case 6:
        validate_found_member_room((NetFrontWork *)w, (RoomEnterStep *)p);
        break;
    }
    return -1;
}

/* match: static in the same file, so func_005B8150 keeps the step pointer in a2 across the call. The step is
 * passed but not read. */
/* Returns 1 when the member found stands on the same level as we do, in an area of kind 3 and in an area or floor other
   than ours, so that we can follow them.
   File 1 only. */
static s32 func_005B80E0(NetFrontWork *w, s8 *step) {
    s32 r = 0;
    u16 level = w->unkFA8;
    s32 sub;

    if (ClassInfo_by39[0] == level && level == 2 && w->unkFAF == 3) {
        sub = w->unkFAA;
        if (sub != 0 && ((u16)sub != gLobbyArea[0] || w->unkFAC != gLobbyFloor[0])) {
            r = 1;
        }
    }
    return r;
}

s32 func_005B80E0(NetFrontWork *w, s8 *step);

/* Starts the join question: builds its two-entry menu, a different one when we cannot follow the member.
   File 1 only. */
void func_005B8150(NetFrontWork *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[6] = 0;
    step[0xC] = 1;
#ifdef VERSION_F1_US
    spawn_menu_widgets_from_table(0x15, 1, (u8 *)step + 6, 1);
#else
    if (func_005B80E0(w, step) == 0) {
        spawn_menu_widgets_from_table(0x15, 1, (u8 *)step + 6, 2);
    } else {
        spawn_menu_widgets_from_table(0x13, 1, (u8 *)step + 6, 2);
    }
#endif
}

/* Moves the join question's cursor; confirm on the first entry follows the member when we can (else a refusal sound),
   confirm on the second backs out to the failure step, cancel picks the second entry.
   File 1 only. */
void func_005B81C0(NetFrontWork *w, s8 *step) {
#ifdef VERSION_F1_US
    if (input_confirm_pressed() != 0) {
        step[1] = 5;
        step[2] = 2;
        request_bank12_sound_by_event(1);
        *(s32 *)(step + 0x18) = 8;
    } else if (input_cancel_pressed() != 0) {
        step[1] = 5;
        step[2] = 2;
        request_bank12_sound_by_event(1);
        *(s32 *)(step + 0x18) = 8;
    }
}
#else
    if (step[6] == 0) {
        if (input_pressed(0x80008) != 0) {
            step[6] = 1;
            request_bank12_sound_by_event(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            step[6] = 0;
            request_bank12_sound_by_event(0);
        }
    }
    if (input_confirm_pressed() != 0) {
        if (step[6] == 0) {
            if (func_005B80E0(w, step) != 0) {
                step[1]++;
                step[2] = 0;
                request_bank12_sound_by_event(1);
                *(s32 *)(step + 0x18) = 8;
            } else {
                request_bank12_sound_by_event(5);
            }
        } else {
            step[1] = 5;
            step[2] = 2;
            request_bank12_sound_by_event(1);
            *(s32 *)(step + 0x18) = 8;
        }
    } else if (input_cancel_pressed() != 0) {
        if (step[6] == 0) {
            step[6] = 1;
            request_bank12_sound_by_event(2);
        }
    }
}

#endif

typedef struct { u8 unk0; s8 unk1; u8 unk2; u8 pad3[0x15]; s32 unk18; } ObStepTimer;

/* After a wait, shows the entering message for 46 frames.
   File 1 only. */
void show_member_join_progress(void *w, ObStepTimer *p) {
    p->unk18--;
    if (p->unk18 <= 0) {
        p->unk1++;
        p->unk2 = 0;
        p->unk18 = 0x2E;
        create_predefined_modal_text_callback(0x34);
    }
}

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
void UserSearch_RequestEnter(s32, u8 *);

/* After a wait, asks the server to enter the member's level, area and floor (UserSearch_RequestEnter).
   File 1 only. */
void request_found_member_join(s32 a0, u8 *o) {
    F(s32, o, 0x18)--;
    if (F(s32, o, 0x18) <= 0) {
        ((s8 *)o)[1]++;
        o[2] = 0;
        UserSearch_RequestEnter(a0, o);
    }
}

/* Waits for the enter request's answer: a failure goes to the failure step, a success to the room check.
   File 1 only. */
void poll_member_room_join_async_result(u8 *w, s8 *p) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
        break;
    case 1:
        p[1] = 5;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 2:
        p[1] = 6;
        p[2] = 0;
        break;
    }
}

void func_005B87F0(NET_RES_T);
void func_005B8890(NET_RES_T);
s32 cnLBS_Read_RoomAllocation();
void UserSearch_OpenMemberFloor(NetFrontWork *);
void init_dir3_room_frontend(void);

/* Asks for the member's room details and checks its rules against this disc and scenario file, then waits up to 1,800
   frames for the answer; any refusal shows a message and goes back (init_dir3_room_frontend).
   File 1 only. */
void validate_found_member_room(NetFrontWork *w, RoomEnterStep *s) {
    s32 attr;
    u32 disc;

    switch (s->step) {
    case 0:
        start_request_timeout();
        w->awaitedRequest = 8;
        cnLBS_Read_RoomAllocation(0, 0x80, func_005B87F0);
        s->step++;
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        cnLbc_CheckInFloorOrder(2);
        cnLBS_Get_RoomProperty(D_0062F1DC[0], &attr);
        if (w->unk0 != 4 || w->unkFAC == 0) {
            s->step = 4;
            s->msg = 0xAA;
            break;
        }
        disc = (u32)(attr & 0xF00000) >> 20;
        if (disc != D_00306645[0]) {
            s->step = 4;
            s->msg = 0xA5;
            w->unk49D = disc;
            break;
        }
        if (attr & 0x10000) {
            if (D_003065A1[0] == 2) {
                s->step = 4;
                s->msg = 0xA8;
                break;
            }
        } else if ((attr & 0x20000) && D_003065A1[0] != 2) {
            s->step = 4;
            s->msg = 0xA6;
            break;
        }
        s->step++;
        w->unk974 = 0x708;
        break;
    case 3:
        w->unk974--;
        if (w->unk979 == 0) {
            UserSearch_OpenMemberFloor(w);
        } else if ((s8)(s32)w->unk979 == 1) {
            s->step = 4;
            s->msg = 0xA9;
        } else if (w->unk974 <= 0) {
            s->step = 4;
            s->msg = 0xA9;
        }
        break;
    case 4:
        s->step++;
        s->wait = 4;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 5:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            s->wait = 0x88;
            create_predefined_modal_text_callback((s8)s->msg);
            start_request_timeout();
            w->awaitedRequest = 0x13;
            NET_ROOMS_STEP(w);
            Room_RequestLeave(func_005B8890);
        }
        break;
    case 6:
        wait_request_or_leave();
        break;
    case 7:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 8:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
        }
        break;
    case 9:
        init_dir3_room_frontend();
        break;
    }
}

/* Answer to the room details request: on success moves to the next step; on failure goes to the message step and shows
   the server's message.
   File 1 only. */
void func_005B87F0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)(u8)gNetFrontAwaitedRequest[0] == 8) {
        NetLobbySel *s = gLobbySelection;

        if (res.val != 2) {
            if (res.val == 0) {
                gNetFrontAwaitedRequest[0] = 0;
                s->unk2++;
                s->unk3 = 0;
            } else {
                gNetFrontAwaitedRequest[0] = 0;
                s->unk1 = 5;
                s->unk2 = 0;
                s->unk18 = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
                cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            }
        }
    }
}

/* Answer to the enter request: on success takes the level and area it gives, on failure goes to error screen mode 4.
   File 1 only. */
void func_005B8890(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x13) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062F1D6[0] = 0;
            D_0062EB02[0]++;
            ClassInfo_by39[0] = D_0062F1D8[0];
            gLobbyArea[0] = D_0062F1DA[0];
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Returns 1 when the typed member ID is exactly 6 characters long.
   File 1 only. */
s32 UserSearch_IsIdLengthValid(u8 *o) {
#ifdef VERSION_F1_US
    return ((s8 *)o)[0xF6A] != 0;
#else
    if (((s8 *)o)[NFU(0xF0A)] != 0 && strlen((char *)o + NFU(0xF0A)) == 6) {
        return 1;
    }
    return 0;
#endif
}

void func_005B89C0(NET_RES_T);
void Mail_RequestSend(char *, char *, void (*)(NET_RES_T));

/* Sends the typed message to the typed member ID (request 0x1C) and waits for the answer.
   File 1 only. */
void UserSearch_SendMessage(NetFrontWork *w) {
    w->step = 2;
    w->step2 = 0;
    w->unkFA7 = 0;
    start_request_timeout();
    w->awaitedRequest = 0x1C;
    Mail_RequestSend(w->unkF0A, w->unkF26, func_005B89C0);
}

/* Answer to the send message request: records success or failure and, on failure, the server's message.
   File 1 only. */
void func_005B89C0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1C) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void func_005B8AA0(NET_RES_T);
int LobbyReq_SearchUser(char *id, void (*done)());

/* Asks the server where the member with the typed ID is (LobbyReq_SearchUser, request 0x1D) and waits for the
   answer.
   File 1 only. */
void UserSearch_RequestMember(NetFrontWork *w) {
    w->step = 2;
    w->step2 = 0;
    w->unkFA7 = 0;
    start_request_timeout();
    w->awaitedRequest = 0x1D;
    LobbyReq_SearchUser(w->unkF0A + NET_KEY_OFS, func_005B8AA0);    /* US File 1 searches by the second name */
}

void cnLBS_Get_SerchUserPlace(u16 *, u16 *, u16 *, u8 *);
void cnLBS_Get_SerchUserPlaceMessage(u8 *);

/* Answer to the member search: on success records the member's level, area, floor and message, on failure the server's
   message.
   File 1 only. */
void func_005B8AA0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1D) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
            cnLBS_Get_SerchUserPlace(D_0062F1D8, D_0062F1DA, D_0062F1DC, D_0062F1DF);
            cnLBS_Get_SerchUserPlaceMessage(D_0062F1E0);
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void func_005B8BC0(NET_RES_T);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NET_RES_T));

/* Asks the server to enter the level, area and floor of the member found (LobbyReq_EnterLevels, request 0x1E).
   File 1 only. */
void UserSearch_RequestEnter(s32 obj, u8 *o) {
    NetFrontWork *w = (NetFrontWork *)obj;

    w->step = 2;
    w->step2 = 0;
    w->unkFA7 = 0;
    w->unk979 = -1;
    start_request_timeout();
    w->awaitedRequest = 0x1E;
    LobbyReq_EnterLevels(w->unkFA8, w->unkFAA, w->unkFAC, func_005B8BC0);
}

/* Answer to the enter request: on success takes the level, area and floor it gives; on failure keeps the server's
   message.
   File 1 only. */
void func_005B8BC0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x1E) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep[0] = 1;
        gNetFrontStep2[0] = 0;
        if (res.val == 0) {
            gMemberRequestResult[0] = 2;
            ClassInfo_by39[0] = D_0062F1D8[0];
            gLobbyArea[0] = D_0062F1DA[0];
            gLobbyFloor[0] = D_0062F1DC[0];
        } else {
            gMemberRequestResult[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Takes over the member's level, area and floor and opens the lobby front end for it: the floor list when the floor is
   zero, else the joined room.
   File 1 only. */
void UserSearch_OpenMemberFloor(NetFrontWork *w) {
    ClassInfo_by39[0] = w->unkFA8;
    gLobbyArea[0] = w->unkFAA;
    gLobbyFloor[0] = w->unkFAC;
    if (w->unkFAC == 0) {
        init_dir3_room_frontend();
    } else {
        init_joined_room_frontend_plain();
    }
}

/* Clears the state of the match entry request.
   File 1 only. */
void MatchEntry_Reset(void) {
    D_0023C1D0 = 0;
    D_0023C1CC = 0;
}

void func_005B9680();

/* Cancels our match entry (Lobby_AskMatchEntry with 0, request 0x17) once on screen 4 and waits for the answer;
   returns 1 when it worked, -1 when it failed, 2 when not on screen 4 and 0 while waiting.
   File 1 only. */
s32 MatchEntry_Cancel(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        w[0x456] = 0;
        if (w[0] == 4) {
            start_request_timeout();
            w[0x42B] = 0x17;
            Lobby_AskMatchEntry(0, func_005B9680);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        wait_request_or_leave((NetFrontWork *)w);
        break;
    case 2:
        return D_0023C1CC;
    }
    return 0;
}

void func_005B9610();

/* Enters the match (Lobby_AskMatchEntry with 1, request 0x16) once on screen 4 and waits for the answer; returns 1
   when it worked, -1 when it failed, 2 when not on screen 4 and 0 while waiting.
   File 1 only. */
s32 MatchEntry_Enter(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        if (w[0] == 4) {
            start_request_timeout();
            w[0x42B] = 0x16;
            Lobby_AskMatchEntry(1, func_005B9610);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        wait_request_or_leave((NetFrontWork *)w);
        break;
    case 2:
        w[0x456] = 1;
        return D_0023C1CC;
    }
    return 0;
}

/* The answer to request 0x16: counts it, noting whether it worked.
   File 1 only. */
void func_005B9610(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x16) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
}

/* The answer to request 0x17, counted the same way.
   File 1 only. */
void func_005B9680(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x17) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
}

void func_005B98C0(u8 *);
s32 func_005B9B20(u8 *);

/* Runs the member page: sets it up, then runs it until it ends and returns to the screen it was opened from.
   File 1 only. */
void run_member_page(u8 *w) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        w[0xE] = 1;
        func_005B98C0(w);
        break;
    case 1:
        if (func_005B9B20(w) == 0) {
            w[1] = 0;
            if (*(s8 *)w == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[NFU(0x8D6)] = 0;
                w[NFU(0x8D7)] = *(s8 *)(w + 0x448);
                w[NFU(0x8D8)] = 0;
            } else if (*(s8 *)w == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else {
                if (*(s8 *)(w + NFU(0xFA6)) != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
        }
        break;
    }
}

/* Shows the server's failure message after a wait, then goes back to the menu with its cursor on the fourth entry.
   File 1 only. */
void show_join_failure(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            *(s32 *)(state + 0x18) = 0x88;
            create_modal_for_tagged_text(0x14, screen + NFU(0x5C8));
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2] = 2;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            D_0062E673[0] = 1;
        }
        break;
    case 3:
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = LOOKUP_ROWS - 1;
        spawn_menu_widgets_from_table(0x10, 0, state + 6, LOOKUP_ROWS);
        break;
    }
}

/* Types the message text (up to 96 characters) with the soft keyboard; confirming or cancelling closes it.
   File 1 only. */
void func_005B7880(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        state[2]++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(0, 0, 0x60, (char *)screen + 0xF26);
        break;
    case 1:
        switch ((s8)SoftKeyboard_move(screen + 0xF26, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            state[1] = 0;
            state[2] = 0;
            D_0062E673[0] = 1;
            SoftKeyboard_exit();
            request_bank12_sound_by_event(1);
            break;
        }
        break;
    }
}

/* Makes the room header's widgets from the list of its kind, which ends with a negative entry.
   File 1 only. */
void func_005B8CE0(u8 *unused, int kind) {
    u8 *entry = D_0023B7F8[kind];
    u8 *w;

    while (*(s16 *)entry >= 0) {
        w = allocate_first_free_overlay_callback();
        if (w == 0) {
            return;
        }
        w[0] = 1;
        w[1] = 1;
        *(s16 *)(w + 0x22) = *(s16 *)entry;
        *(s32 *)(w + 0xC) = *(s32 *)(entry + 8);
        w[3] = *(s8 *)(entry + 5);
        *(s16 *)(w + 0x26) = D_005E9BE0[*(s16 *)(entry + 2)][0];
        *(s16 *)(w + 0x28) = D_005E9BE0[*(s16 *)(entry + 2)][1];
        entry += 0xC;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x12);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}

/* Moves through the saved members; confirm takes the chosen one after 8 frames, cancel goes back to the menu.
   File 1 only. */
void navigate_saved_members(u8 *screen, s8 *state) {
    if (state[5] != 0) {
        Menu_MoveListCursor(state + 7, state + 6, (u8)state[5], 7, 0);
        cursor_nav_byte(state + 8, 1, 3);
    }
    if (state[5] != 0 && input_pressed(PAD_OK) != 0) {
        state[1]++;
        state[2] = 0;
        state[0xB] = 1;
        *(s32 *)(state + 0x18) = 8;
        request_bank12_sound_by_event(1);
    } else if (input_pressed(PAD_BACK) != 0) {
        request_bank12_sound_by_event(2);
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = 0;
        clear_overlay_callback_pool();
        func_005B8CE0(screen, 0);
        spawn_menu_widgets_from_table(0x10, 0, state + 6, LOOKUP_ROWS);
    }
}

/* The message entry's three-way choice: the first entry sends (step 3), the second types the text (step 2), the third
   goes back (step 4); cancel jumps to the third.
   File 1 only. */
void func_005B7750(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        cursor_nav_byte(state + 6, 2, 3);
        if (input_pressed(PAD_OK) != 0) {
            state[2]++;
            state[0xB] = 1;
            *(s32 *)(state + 0x18) = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            if (state[6] != 2) {
                request_bank12_sound_by_event(2);
                state[6] = 2;
            }
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0) {
            switch (state[6]) {
            case 1:
                state[1] = 2;
                state[2] = 0;
                state[3] = 0;
                break;
            case 0:
                state[1] = 3;
                state[2] = 0;
                state[3] = 0;
                break;
            case 2:
                state[1] = 4;
                state[2] = 0;
                state[3] = 0;
                break;
            }
        }
        break;
    }
}

/* After a short wait, takes the picked friend's ID and name, or goes on to the next step.
   File 1 only. */
void apply_saved_member_selection(u8 *screen, s8 *state) {
    (*(s32 *)(state + 0x18))--;
    if (*(s32 *)(state + 0x18) < 0) {
        switch (state[8]) {
        case 0:
            memset(screen + NFU(0xF09), 0, US_F1(0xA5, 0x9D));
            strncpy((char *)screen + NFU(0xF0A), (char *)tmp_friend_data + (state[7] + state[6]) * NET_FRIEND_SIZE, NET_ID_LEN);
            strncpy((char *)screen + NFU(0xF12), (char *)tmp_friend_data + (state[7] + state[6]) * NET_FRIEND_SIZE + NET_ID_LEN, 0x10);
            state[0] = 1;
            state[1] = 0;
            state[2] = 0;
            state[6] = 0;
            clear_overlay_callback_pool();
            func_005B8CE0(screen, 0);
            spawn_menu_widgets_from_table(0x10, 0, state + 6, LOOKUP_ROWS);
            break;
        case 1:
            state[1] = 3;
            state[2] = 0;
            state[3] = 0;
            break;
        }
    }
}

s32 dispatch_member_lookup_phases(s8 *, s8 *);

/* Runs the user search: the first call clears its state, then its phases run until one returns -2, which returns to the
   screen the search was opened from.
   File 1 only. */
void service_member_lookup_modal(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xE]) {
    case 0:
        w[0xE] = 1;
        memset(w + NFU(0x8D0), 0, 0x20);
        dispatch_member_lookup_phases(w, w + NFU(0x8D0));
        break;
    case 1:
    case 2:
        switch (dispatch_member_lookup_phases(w, w + NFU(0x8D0))) {
        case -2:
            w[1] = 0;
            if (w[0] == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else if (w[0] == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[NFU(0x8D6)] = 0;
                w[NFU(0x8D7)] = w[0x448];
                w[NFU(0x8D8)] = 0;
            } else {
                if (w[NFU(0xFA6)] != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
            break;
        case -1:
            break;
        }
        break;
    }
}

s32 init_member_lookup_modal(u8 *w, s8 *step);
s32 dispatch_saved_member_list(u8 *w, s8 *step);
s32 dispatch_member_id_keyboard(void *w, s8 *p);
s32 func_005B7680(void *w, s8 *p);
s32 func_005B7DB0(u8 *w, s8 *step);
s32 func_005B8030(void *w, s8 *p);
s32 func_005B6B00();

/* Runs the user search's phase: 0 sets up, 1 the menu, 2 the saved member list, 3 the ID keyboard, 4 the message, 5 the
   search and 6 the join.
   File 1 only. */
s32 dispatch_member_lookup_phases(s8 *screen, s8 *state) {
    switch (state[0]) {
    case 0:
        return init_member_lookup_modal((u8 *)screen, state);
    case 1:
        return func_005B6B00(screen, state);
    case 2:
        return dispatch_saved_member_list((u8 *)screen, state);
    case 3:
        return dispatch_member_id_keyboard(screen, state);
    case 4:
        return func_005B7680(screen, state);
    case 5:
        return func_005B7DB0((u8 *)screen, state);
    case 6:
        return func_005B8030(screen, state);
    }
    return -1;
}
