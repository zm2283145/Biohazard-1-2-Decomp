/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_enter_f2.c */
/* NETWK.BIN, File 2: choosing a plaza and entering it, with the plaza's entry conditions. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "options.h"

extern NetPlazaInfo f2_D_0062CAE0[];
extern u8 ClassInfo_by39[];

void ui_sound_play_a(s32, s32);
void PlazaList_Build(void);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_predefined_modal_text_callback(s32);
void create_modal_for_tagged_text(s32, char *);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_PlazaEntry(u16, void *);
void PlazaList_TakeEntryAnswer();
u8 PlazaTable_GetKind(u16);
u8 PlazaTable_GetEntryBar(u16);
s8 PlazaTable_GetByte2(u16);
s32 FloorEntry_AskQuestion(NetF2Work *, s32);
s32 PlazaList_CheckEntry(NetF2Work *w, s32 n);

/* Screen step of the floor list: moves the cursor over the ten floors (two columns of five), enters the chosen
   one (PlazaList_CheckEntry) and waits for the server's answer. */
void PlazaList_StepChoose(NetF2Work *w) {
    switch (w->unkF) {
    case 0:
        ui_sound_play_a(0, 0xA);
        w->unkF++;
        w->unk16 = 0xA;
        PlazaList_Build();
        break;
    case 1:
        if (--w->unk16 < 0) {
            w->unkF++;
            w->unk16 = 0;
            w->unk45A = 1;
        }
        break;
    case 2:
        w->unk98A = 1;
        if (input_pressed(0x40004) != 0) {
            if (w->unk8FF > 4) {
                w->unk8FF -= 5;
                request_bank12_sound_by_event(9);
            }
        } else if (input_pressed(0x80008) != 0) {
            if (w->unk8FF < 5) {
                w->unk8FF += 5;
                request_bank12_sound_by_event(9);
            }
        } else if (input_pressed(0x10001) != 0) {
            w->unk8FF--;
            if (w->unk8FF < 0) {
                w->unk8FF = 4;
            } else if (w->unk8FF == 4) {
                w->unk8FF = 9;
            }
            request_bank12_sound_by_event(9);
        } else if (input_pressed(0x20002) != 0) {
            w->unk8FF++;
            if (w->unk8FF == 5) {
                w->unk8FF = 0;
            } else if (w->unk8FF == 0xA) {
                w->unk8FF = 5;
            }
            request_bank12_sound_by_event(9);
        } else if (input_pressed(0x20) != 0) {
            w->unkF++;
            w->unk98A = 0;
        }
        break;
    case 3:
        w->unk98A = 0;
        switch (PlazaList_CheckEntry(w, w->unk8FF)) {
        case 0:
            break;
        case 1:
            w->unkF++;
            w->unk10 = 0;
            w->unk11 = 0;
            request_bank12_sound_by_event(1);
            break;
        case -1:
            w->unkF = 2;
            w->unk10 = 0;
            w->unk11 = 0;
            request_bank12_sound_by_event(5);
            break;
        }
        break;
    case 4:
        timeout_counter_reset();
        w->unk42B = 1;
        cnLBS_PlazaEntry(cnLbc_CheckInFloorOrder(0), PlazaList_TakeEntryAnswer);
        w->unkF++;
        break;
    case 5:
        timeout_counter_tick();
        break;
    case 6:
        create_modal_for_tagged_text(0x14, w->message);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 7:
        if (w->unk16 != 0) {
            w->unk16--;
        } else if (input_pressed(0x30) != 0) {
            request_bank12_sound_by_event(1);
            w->unkF = 2;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

/* Checks whether floor n may be entered: 1 yes (and sets the class), -1 no, 0 while it still asks the player
   (the class question, the two kind questions, or the refusal message). */
s32 PlazaList_CheckEntry(NetF2Work *w, s32 n) {
    u8 k;
    s32 kind;
    s32 r;

    switch (w->unk10) {
    case 0:
        if (f2_D_0062CAE0[n].unkE != 3) {
            return -1;
        }
        k = PlazaTable_GetEntryBar(n);
        w->unk8E4 = 0;
        w->unk8E5 = 0;
        if (k != 0) {
            /* match: tries left is read as *(u8 *)&; with a u8 array or a plain read mwcc drops the second load */
            if ((k & 0xFF) == (u8)D_003131A0[0]) {
                if (*(u8 *)&D_003131A0[1] <= 0) {
                    w->unk10 = 4;
                    w->unk11 = 0;
                    break;
                }
                w->unk8E4 = D_003131A0[0];
                w->unk8E5 = *(u8 *)&D_003131A0[1];
            } else {
                w->unk8E4 = k;
                w->unk8E5 = PlazaTable_GetByte2(n);
            }
        }
        kind = (s8)PlazaTable_GetKind(n);
        if (kind == 2) {
            if (D_00306590.unk10[1] != 2) {
                if (D_00306590.unk10[1] != 0) {
                    w->unk10 = 1;
                    w->unk11 = 0;
                } else {
                    w->unk10 = 3;
                    w->unk11 = 0;
                }
                break;
            }
        } else if (kind == 1) {
            if (D_00306590.unk10[1] == 2) {
                w->unk10 = 2;
                w->unk11 = 0;
                break;
            }
        }
        w->unk98A = 0;
        w->unk98A = 0;
        ClassInfo_by39[0] = n + 1;
        return 1;
    case 1:
        r = FloorEntry_AskQuestion(w, 1);
        if (r != 0) {
            if (r < 0) {
                return -1;
            }
            w->unk98A = 0;
            ClassInfo_by39[0] = n + 1;
            return 1;
        }
        break;
    case 2:
        r = FloorEntry_AskQuestion(w, 0);
        if (r != 0) {
            if (r < 0) {
                return -1;
            }
            w->unk98A = 0;
            ClassInfo_by39[0] = n + 1;
            return 1;
        }
        break;
    case 3:
        switch (w->unk11) {
        case 0:
            create_predefined_modal_text_callback(-0x4F);
            w->unk16 = 0x10;
            w->unk11++;
            break;
        case 1:
            if (--w->unk16 < 0) {
                w->unk16 = 0;
                w->unk11++;
            }
            break;
        case 2:
            if (input_pressed(0x30) != 0) {
                request_modal_close_by_id_or_all_marker(0x4C);
                request_bank12_sound_by_event(1);
                return -1;
            }
            break;
        }
        break;
    case 4:
        w->unk10 = 3;
        w->unk11 = 1;
        create_predefined_modal_text_callback(-0x4B);
        w->unk16 = 0x10;
        break;
    }
    return 0;
}
