/* FILE 2 ONLY | online > lobby > menus > ranking_line_f2.c */
/* NETWK.BIN, File 2: one line of the online ranking list, with the record's other players (File 1's is
   ranking_line_f1.c). */
#include "netwk_ranking.h"

#pragma push
/* match: built at optimisation level 4, as File 1's twin func_005C04F0. */
#pragma optimization_level 4
/* Widget task: one line of the ranking list, by slot. It draws the record's profile name, its rank (or OUT OF
   RANKING), the character, the points (view 0) or the time, and under them up to three other players: a word by
   their state, their character, "HN:" with the handle and "ID:" with the id. View 2 shows the records from the
   sixth on. A row with no record is handed to Widget_DrawTitle.
   File 2 only. */
void func_005B8390(NetWidget *w) {
    s32 value;
    s32 view;
    char buf[64];
    char *nm;
    s32 i;
    s32 a;
    s16 x;
    s16 y;
    s32 rank;
    s32 chr;
    s32 j;
    NetRankRow *row;
    u8 st;
    NetRankViewF2 *v = (NetRankViewF2 *)gNetFront;

    switch (w->step) {
    case 0:
        w->step++;
        w->flags |= 0x200;
        w->unk3C = D_24AA38[w->unk3];
        w->unk3E = 8;
        w->x = D_24AA40[w->unk3];
        w->y = D_005E8BC0[(u8)w->unk38][w->unk3];
        w->unk39 = v->choice;
        w->unk44 = v->scale;
    case 1:
        if (w->unk39 != v->choice) {
            w->y = D_005E8BC0[(u8)w->unk38][w->unk3];
            w->unk39 = v->choice;
        }
        if (w->unk44 != v->scale) {
            w->y = (s16)(144.0f * ((f32)v->scale / 100.0f)) + D_005E8BC0[(u8)w->unk38][w->unk3];
            w->unk44 = v->scale;
        }
        if (w->unk3 != 0) {
            break;
        }
        if ((u8)w->unk38 == 5) {
            if (v->choice - 1 < 0) {
                break;
            }
            i = v->choice - 1;
        } else if ((u8)w->unk38 == 4) {
            a = v->shown;
            if (v->choice > v->total - a - 1) {
                break;
            }
            i = v->choice + a;
        } else {
            i = v->choice + (u8)w->unk38;
        }
        if (i >= v->total) {
            break;
        }
        view = v->view;
        if (view == 2) {
            i += 5;
        }
        if (view == 0) {
            if (v->row[i].points == 0) {
                Widget_DrawTitle(&v->row[i], w, i, view);
                break;
            }
        } else if (v->row[i].flag == 0 && v->row[i].frames == 0) {
            Widget_DrawTitle(&v->row[i], w, i, view);
            break;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(24);
        x = w->x;
        y = w->y - 24;
        nm = resolve_profile_record_name(v->name[i]);
        if (nm != NULL) {
            draw_lobby_text(x, y, 0, nm);
        } else {
            view = v->view;     /* match: read again after the name's look-up */
            Widget_DrawTitle(&v->row[i], w, i, view);
            break;
        }
        ui_draw_set_color(10);
        ui_draw_set_size(24);
        if (v->view == 0) {
            rank = v->row[i].pointsRank;
            value = v->row[i].points;
            chr = v->row[i].pointsChar;
        } else {
            rank = v->row[i].timeRank;
            value = v->row[i].frames;
            chr = v->row[i].timeChar;
        }
        if (rank != 0) {
            switch (rank) {
            case 1:
                sprintf(buf, f2_D_005F9430, rank);
                break;
            case 2:
                sprintf(buf, f2_D_005F9440, rank);
                break;
            case 3:
                sprintf(buf, f2_D_005F9450, rank);
                break;
            default:
                sprintf(buf, f2_D_005F9460, rank);
                break;
            }
            draw_lobby_text(x - 14, y + 50, 0, buf);
        } else {
            draw_lobby_text(x + 21, y + 47, 0, f2_D_005F9468);
            draw_lobby_text(x + 16, y + 77, 0, f2_D_005F9470);
        }
        ui_draw_set_size(20);
        ui_draw_set_color(0);
        if (chr >= 8) {
            nm = get_alternate_character_name(lookup_id_to_index(chr - 8));
            if (nm != NULL) {
                draw_lobby_text(x + 144, y + 32, 0, nm);
            }
        } else {
            draw_lobby_text(x + 144, y + 32, 0, get_scenario_name(chr));
        }
        if (v->row[i].flag != 0) {
            draw_lobby_text(x + 244, y + 32, 0, *D_005DCE88[0]);
        } else {
            draw_lobby_text(x + 244, y + 32, 0, *D_005DCE8C[0]);
        }
        if (v->view == 0) {
            sprintf(buf, f2_D_005F9478, value);
        } else {
            sprintf(buf, f2_D_005F9480, (s16)(value / 108000), (s16)(value / 1800 % 60), (s16)(value / 30 % 60));
        }
        draw_lobby_text(x + 394, y + 32, 0, buf);
        row = &v->row[i];
        y += 64;
        ui_draw_set_size(16);
        x += 144;
        for (j = 0; j < RANK_MATES; j++) {
            if (v->view == 0) {
                st = row->pointsMates.state[j];
                if (!st) {
                    ui_draw_set_color(0);
                    continue;
                }
                if (st == 1) {
                    ui_draw_set_color(0);
                    draw_lobby_text(x + 90, y, 0, *D_005DCE88[0]);
                } else {
                    ui_draw_set_color(7);
                    draw_lobby_text(x + 90, y, 0, *D_005DCE8C[0]);
                }
                if (row->pointsMates.character[j] >= 8) {
                    nm = get_alternate_character_name(lookup_id_to_index(row->pointsMates.character[j] - 8));
                    if (nm != NULL) {
                        draw_lobby_text(x, y, 0, nm);
                    }
                } else {
                    draw_lobby_text(x, y, 0, get_scenario_name(row->pointsMates.character[j]));
                }
                sprintf(buf, f2_D_005F9498, row->pointsMates.handle[j]);
                draw_lobby_text(x + 150, y, 0, buf);
                sprintf(buf, f2_D_005F94A0, row->pointsMates.id[j]);
                draw_lobby_text(x + 300, y, 0, buf);
            } else {
                st = row->timeMates.state[j];
                if (!st) {
                    ui_draw_set_color(0);
                    continue;
                }
                if (st == 1) {
                    ui_draw_set_color(0);
                    draw_lobby_text(x + 90, y, 0, *D_005DCE88[0]);
                } else {
                    ui_draw_set_color(7);
                    draw_lobby_text(x + 90, y, 0, *D_005DCE8C[0]);
                }
                if (row->timeMates.character[j] >= 8) {
                    nm = get_alternate_character_name(lookup_id_to_index(row->timeMates.character[j] - 8));
                    if (nm != NULL) {
                        draw_lobby_text(x, y, 0, nm);
                    }
                } else {
                    draw_lobby_text(x, y, 0, get_scenario_name(row->timeMates.character[j]));
                }
                sprintf(buf, f2_D_005F9498, row->timeMates.handle[j]);
                draw_lobby_text(x + 150, y, 0, buf);
                sprintf(buf, f2_D_005F94A0, row->timeMates.id[j]);
                draw_lobby_text(x + 300, y, 0, buf);
            }
            y += 18;
        }
        break;
    }
}
#pragma pop

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

s16 D_005E8BC0[8][3] = {
    {80, 112, 176},  {224, 256, 320}, {368, 400, 464}, {512, 544, 608},
    {656, 688, 752}, {-64, -32, 32},  {0, 0, 0},       {0, 0, 0},
};

char f2_D_005F9430[16] = "        1st";

char f2_D_005F9440[16] = "        2nd";

char f2_D_005F9450[16] = "        3rd";

char f2_D_005F9460[16] = "%9dth\0\0\0"
                         "OUT OF";

char f2_D_005F9470[16] = "RANKING\0"
                         "%9dpts";

char f2_D_005F9480[24] = "    %02d'%02d\"%02d";

char f2_D_005F9498[] = "HN:%s";

char f2_D_005F94A0[32] = "ID:%s\0\0\0"
                         "NO RECORD\0\0\0\0\0\0\0"
                         "%2d/3";
