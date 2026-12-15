/* FILE 1 ONLY | online > lobby > menus > scroll_bar_f1.c */
/* NETWK.BIN, File 1: the option screen's scroll bar (File 2 has it as func_005B8CF0 in its option_screen_f2.c, reading
   the same values from one block). */
#include "capcom/types_4.h"
#include "netwk_widget.h"

extern s8 D_0062EB09[]; /* the lines shown */
extern u8 D_00633E24[]; /* the lines in all */
extern s8 D_0062EB06[];
extern s16 D_0062EB14[];

/* Widget task: a scroll bar, its length the share of the lines shown and its top at the first line. */
void func_005C0ED0(NetWidget *w) {
    f32 r;
    s32 n;
    s16 step;
    s16 h;
    s32 cur;
    u32 mx;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk26 = 0x257;
        w->unk28 = 0x30;
        w->unk24 |= 0x200;
        w->unk3C = 0x10;
        w->unk3E = 0x90;
    case 1:
        cur = D_0062EB09[0];
        mx = D_00633E24[0];
        /* match: mx <= cur instead of cur >= mx keeps the compare in $at */
        if ((s32)mx <= cur) {
            r = 1.0f;
        } else {
            r = (f32)cur / (f32)mx;
        }
        n = mx - cur;
        h = 304.0f * r;
        if (n <= 0) {
            step = 0;
        } else {
            step = (0x130 - h) / (s16)n;
        }
        w->unk28 = (f32)(step * D_0062EB06[0] + 0x48) - D_0062EB14[0] / 100.0f * step;
        w->unk3E = h;
        break;
    }
}

extern s32 D_0023C1E4;
extern s32 D_0062DCD0[];
extern u8 D_0062DCE8[];
extern s8 D_0062EB00[];
extern s8 D_006A7CD1[];
extern char D_0068BA70[];
extern char D_008B8EE0[];
extern char D_008B90AC[];
s32 CpInetGetStatus(void);
void set_substate5_with_val(u8 *o, s32 v);
s32 txn_substate_dispatch(s8 *);
void func_005BC990(void);
void ui_sound_play_b(s32, s32);
void *memcpy(void *, const void *, u32);

/* Room list screen, state 3: waits on the connection and the account menu's result; a pick copies that entry's name
   and text out and returns to the list. */
void func_005BCE30(s8 *state);
#ifdef NON_MATCHING   /* 11 words: the countdown and the two flag tests use $v0 where the original uses $v1; everything else is the same */
void func_005BCE30(s8 *state) {
    s32 r;
    char *e;

    if (CpInetGetStatus() != 0) {
        set_substate5_with_val((u8 *)state, 0);
        return;
    }
    if (D_0062DCD0[0] != 0 || D_0062DCE8[0] != 0) {
        D_0023C1E4 = 0x4650;
    }
    if (--D_0023C1E4 < 0) {
        set_substate5_with_val((u8 *)state, 1);
        return;
    }
    r = txn_substate_dispatch(D_0062EB00);
    switch (r) {
    case 0:
        e = D_0068BA70 + D_006A7CD1[D_0062EB00[6] * 2] * 0x104;
        memcpy(D_008B8EE0, e, 0x14);
        memcpy(D_008B90AC, e + 0xD, 0x40);
        func_005BC990();
        ui_sound_play_b(0, 1);
        break;
    case -1:
        break;
    case -2:
        state[0]++;
        state[1] = 0;
        ui_sound_play_b(0, 0xA);
        break;
    }
}
#endif

/* The front end work as the ranking screen sees it: the names by entry, the menu position and one record per entry. */
typedef struct {
    u8 unk0[2];
    u8 flag;                        /* 0x2: set for the second view */
    u8 unk3[5];
    s32 unk8;                       /* 0x8: the rank, 0 for none */
    s32 unkC;                       /* 0xC: the rank in the second view */
    s32 unk10;                      /* 0x10 */
    s32 unk14;                      /* 0x14: a character */
    s32 unk18;                      /* 0x18: frames */
    s32 unk1C;                      /* 0x1C: a character */
    u8 unk20[0xC4 - 0x20];
} NetRankRow;                       /* 0xC4 bytes, with its flag byte at 0x2 */

typedef struct {
    u8 unk0[0x45A];
    s8 name[0x8D6 - 0x45A];         /* 0x45A */
    s8 choice;                      /* 0x8D6 */
    s8 unk8D7;
    s8 total;                       /* 0x8D8 */
    s8 unk8D9;                      /* 0x8D9 */
    u8 unk8DA[0x8E4 - 0x8DA];
    s16 scale;                      /* 0x8E4: a percentage */
    u8 unk8E6[0x5BF8 - 0x8E6];
    NetRankRow row[1];              /* 0x5BF8 */
} NetRankView;

extern NetRankView D_0062E230[];
extern s16 D_23B818[2];
extern s16 D_005E9F90[][2];
extern char D_005FAAC0[];
extern char D_005FAAD0[];
extern char D_005FAAE0[];
extern char D_005FAAF0[];
extern char D_005FAAF8[];
extern char D_005FAB08[];
extern char D_005FAB10[];
extern char **D_005DE2E8[];
extern char **D_005DE2EC[];
void func_00542BF0(s32, s32, s32, char *);
void func_005C0490(NetRankRow *, NetWidget *, s32, s8);
char *get_alternate_character_name(s32);
char *get_default_char_name_table_2(s32);
s32 lookup_id_to_index(s32);
char *resolve_profile_record_name(s8);
s32 sprintf(char *, const char *, ...);
void ui_draw_set_color(s32);
void ui_draw_set_size(s32);

/* Widget task: one line of the ranking list, by entry: the entry's name, rank, characters and time. */
void func_005BFD40(NetWidget *w);
void func_005BFD40(NetWidget *w) {
    char buf[0x40];
    char *nm;
    s32 i;
    s32 a;
    s32 sec;
    s32 t;
    s16 x;
    s16 y;
    NetRankView *v = D_0062E230;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk24 |= 0x200;
        w->unk3C = D_23B818[w->unk3];
        w->unk3E = 8;
        w->unk26 = 0x20;
        w->unk28 = D_005E9F90[(u8)w->unk38][w->unk3];
        w->unk39 = v->choice;
        w->unk44 = v->scale;
    case 1:
        if (w->unk39 != v->choice) {
            w->unk28 = D_005E9F90[(u8)w->unk38][w->unk3];
            w->unk39 = v->choice;
        }
        if (w->unk44 != v->scale) {
            w->unk28 = (s16)(88.0f * ((f32)v->scale / 100.0f)) + D_005E9F90[(u8)w->unk38][w->unk3];
            w->unk44 = v->scale;
        }
        t = w->unk3;
        if (t != 0) {
            return;
        }
        if ((u8)w->unk38 == 5) {
            /* match: tested before it is stored, as the original branches straight out */
            if (v->choice - 1 < 0) {
                return;
            }
            i = v->choice - 1;
        } else if ((u8)w->unk38 == 4) {
            a = v->unk8D9;
            if (v->choice > v->total - a - 1) {
                return;
            }
            i = v->choice + a;
        } else {
            i = v->choice + (u8)w->unk38;
        }
        if (i >= v->total) {
            return;
        }
        if (w->unk2 == 2) {
            if (v->row[i].unk10 == 0) {
                func_005C0490(&v->row[i], w, i, (s8)t);
                return;
            }
        } else if (v->row[i].flag == 0 && v->row[i].unk18 == 0) {
            func_005C0490(&v->row[i], w, i, (s8)t);
            return;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x18);
        x = w->unk26;
        y = w->unk28 - 0x18;
        nm = resolve_profile_record_name(v->name[i]);
        if (nm != NULL) {
            func_00542BF0(x, y, 0, nm);
        } else {
            func_005C0490(&v->row[i], w, i, w->unk3);
            return;
        }
        if (w->unk2 == 2) {
            ui_draw_set_size(0x18);
            ui_draw_set_color(0xA);
            if (v->row[i].unk8 != 0) {
                switch (v->row[i].unk8) {
                case 1:
                    sprintf(buf, D_005FAAC0, v->row[i].unk8);
                    break;
                case 2:
                    sprintf(buf, D_005FAAD0, v->row[i].unk8);
                    break;
                case 3:
                    sprintf(buf, D_005FAAE0, v->row[i].unk8);
                    break;
                default:
                    sprintf(buf, D_005FAAF0, v->row[i].unk8);
                    break;
                }
                func_00542BF0(x + 0x10, y + 0x1E, 0, buf);
            } else {
                func_00542BF0(x + 0x10, y + 0x1E, 0, D_005FAAF8);
            }
            ui_draw_set_size(0x14);
            ui_draw_set_color(0);
            if (v->row[i].unk14 >= 8) {
                nm = get_alternate_character_name(lookup_id_to_index(v->row[i].unk14 - 8));
                if (nm != NULL) {
                    func_00542BF0(x + 0x102, y + 0x20, 0, nm);
                }
            } else {
                func_00542BF0(x + 0x102, y + 0x20, 0, get_default_char_name_table_2(v->row[i].unk14));
            }
            if (v->row[i].flag != 0) {
                func_00542BF0(x + 0x152, y + 0x20, 0, *D_005DE2E8[0]);
            } else {
                func_00542BF0(x + 0x152, y + 0x20, 0, *D_005DE2EC[0]);
            }
            sprintf(buf, D_005FAB08, v->row[i].unk10);
            func_00542BF0(x + 0x1AC, y + 0x20, 0, buf);
            return;
        }
        ui_draw_set_size(0x18);
        ui_draw_set_color(0xA);
        if (v->row[i].unkC != 0) {
            switch (v->row[i].unkC) {
            case 1:
                sprintf(buf, D_005FAAC0, v->row[i].unkC);
                break;
            case 2:
                sprintf(buf, D_005FAAD0, v->row[i].unkC);
                break;
            case 3:
                sprintf(buf, D_005FAAE0, v->row[i].unkC);
                break;
            default:
                sprintf(buf, D_005FAAF0, v->row[i].unkC);
                break;
            }
            func_00542BF0(x + 0x10, y + 0x1E, 0, buf);
        } else {
            func_00542BF0(x + 0x10, y + 0x1E, 0, D_005FAAF8);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0);
        if (v->row[i].unk1C >= 8) {
            nm = get_alternate_character_name(lookup_id_to_index(v->row[i].unk1C - 8));
            if (nm != NULL) {
                func_00542BF0(x + 0x102, y + 0x20, 0, nm);
            }
        } else {
            func_00542BF0(x + 0x102, y + 0x20, 0, get_default_char_name_table_2(v->row[i].unk1C));
        }
        if (v->row[i].flag != 0) {
            func_00542BF0(x + 0x16A, y + 0x20, 0, *D_005DE2E8[0]);
        } else {
            func_00542BF0(x + 0x16A, y + 0x20, 0, *D_005DE2EC[0]);
        }
        sec = (s16)((u32)v->row[i].unk18 / 30);
        sprintf(buf, D_005FAB10, (s16)(sec / 3600), (s16)(sec / 60 % 60), (s16)(sec % 60));
        func_00542BF0(x + 0x1C4, y + 0x20, 0, buf);
        break;
    }
}
