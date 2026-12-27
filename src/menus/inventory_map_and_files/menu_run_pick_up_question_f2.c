// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_run_pick_up_question_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* File 2's question whether an item is taken. */

#include "common.h"
#include "menu_run_pick_up_question_f2.h"

/* Runs the question whether an item is taken: yes takes it into the chosen place or a free one of the bag, no leaves

extern union {

extern union {

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 v[1]; } f_D_491355;
} D_0048C015;
#undef D_491355
#define D_491355 (D_0048C015.f_D_491355.v)
    u8 _non_gp[16];
    struct { u8 v[1]; } f_D_491354;
} D_0048C014;
#undef D_491354
#define D_491354 (D_0048C014.f_D_491354.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x1502]; TakerRowByte v[1]; } f_D_47AC38;
    struct { u8 _pad[0x1503]; TakerRowByte v[1]; } f_D_47AC39;
} D_00479736;
#undef D_47AC38
#define D_47AC38 (D_00479736.f_D_47AC38.v)
#undef D_47AC39
#define D_47AC39 (D_00479736.f_D_47AC39.v)
    u8 _non_gp[16];
    struct { u8 v[1]; } f_D_38AE30;
} D_00389740;
#undef D_38AE30
#define D_38AE30 (D_00389740.f_D_38AE30.v)
   it. Asks once more when someone else holds it out. Returns 1 when it is over.
   File 2 only. */
s32 Menu_RunPickUpQuestion(ItemTaker *o) {
    s32 i;
    s32 place;
    s32 who;
    NpcStepView *n;

    Menu_Open(0, o->kind);
    if (func_006AC490() == 0) {
        goto refuse;
    }
    ItemPosition_Record(o, o->place);
    func_005C3950(o, 0);
    if (D_491354[0] < 2 && !(o->pressed & 0x20)) {
        if (o->pressed & 0x10) {
            goto refuse;
        }
        return 0;
    }
    if (D_491354[0] != 0) {
        if (D_491354[0] < 2) {
            D_491354[0]++;
            return 0;
        }
        who = D_003967F8[o->place].v;
        if (who != 0) {
            if ((u8)who < 5) {
                if (D_47AC38[(u8)who].v != 1 || D_47AC39[(u8)who].v != 0x24) {
                    goto refuse;
                }
            } else {
                n = (NpcStepView *)Npc_FindByModel((u8)who - 5);
                if (n == NULL || n->act[0] != 1 || n->act[1] != 0x24) {
                    goto refuse;
                }
            }
        }
        if (o->pressed & 0x10) {
            goto refuse;
        }
        if (!(o->pressed & 0x20)) {
            return 0;
        }
        if (D_491355[0] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
    }
    if (D_38AE30[0] < 4) {
        Item_TakeConfirmed(o, o->held[D_38AE30[0]]);
    } else {
        if (o->character == 6) {
            for (i = 0; i < 4; i++) {
                if (o->bag[0][i] == 0) {
                    Item_TakeConfirmed(o, o->bag[0][i]);
                    break;
                }
            }
            if (i == 4) {
                clear_answer_and_send_item_message(o, 2, o->place);
            }
        }
        if (o->character == 7) {
            place = o->place;
            if (gRoomItemId[place].v >= 0x12C && gRoomItemId[place].v < 0x12F) {
                switch (gRoomItemId[place].v) {
                case 0x12C:
                    for (i = 0; i < 3; i++) {
                        if (o->bag[0][i] == 0) {
                            Item_TakeConfirmed(o, o->bag[0][i]);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_answer_and_send_item_message(o, 2, o->place);
                    }
                    break;
                case 0x12D:
                    for (i = 0; i < 3; i++) {
                        if (o->bag[1][i] == 0) {
                            Item_TakeConfirmed(o, o->bag[1][i]);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_answer_and_send_item_message(o, 2, o->place);
                    }
                    break;
                case 0x12E:
                    for (i = 0; i < 3; i++) {
                        if (o->bag[2][i] == 0) {
                            Item_TakeConfirmed(o, o->bag[2][i]);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_answer_and_send_item_message(o, 2, o->place);
                    }
                    break;
                }
            } else {
                clear_answer_and_send_item_message(o, 2, place);
            }
        }
    }
    D_491354[0] = 0;
    close_status_menu();
    return 1;
refuse:
    clear_answer_and_send_item_message(o, 2, o->place);
    close_status_menu();
    return 1;
}
