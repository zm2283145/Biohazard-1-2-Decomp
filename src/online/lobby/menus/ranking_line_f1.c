/* FILE 1 ONLY | online > lobby > menus > ranking_line_f1.c */
/* NETWK.BIN, File 1: one line of the online ranking list. The list screen makes one widget for each slot and part;
   Lobby_RunRankingLine is their task. The ranking list shows each record's profile name, its rank (1st, 2nd, 3rd,
   then "nth", or OUT OF RANKING), the character played and either the points (view 2) or the time (the other view). */
#include "netwk_ranking.h"

#define RANK_TEXT_SIZE 64
#define RANK_SLOT_BELOW 4           /* the slot after the rows shown at once */
#define RANK_SLOT_ABOVE 5           /* the slot above the chosen row (slots 0 to 3: the chosen row and those after) */
#define RANK_PART_DRAWS 0           /* the part of a line that draws; the other parts only follow the line's position */
#define RANK_VIEW_POINTS 2          /* the widget's unk2 for the points view; any other value is the time view */
#define RANK_NAME_ABOVE 24          /* the name sits this far above the line's y */
#define RANK_RANK_X 16
#define RANK_RANK_Y 30
#define RANK_CHAR_X 258
#define RANK_ROW_Y 32               /* the character, flag word and value sit this far below the name's line */
#define RANK_POINTS_FLAG_X 338
#define RANK_POINTS_X 428
#define RANK_TIME_FLAG_X 362
#define RANK_TIME_X 452
#define RANK_CHAR_OTHER 8           /* character ids from 8 on are the extra characters, looked up by id minus 8 */
#define RANK_SCALE_SHIFT 88.0f      /* how far the lines move at 100 percent scale */
#define FRAMES_PER_SECOND 30

/* Widget task: one line of the ranking list, by slot. Slots 0 to 3 are the rows from the chosen one on, slot 4 the row
   after the rows shown, slot 5 the row above the chosen one. The line follows the list's chosen row and scale (the
   part 0 does the drawing, the others only follow). It draws the record's profile name, its rank, the character and,
   by the screen's view, the points (view 2) or the time. A row with no record is handed to func_005C0490.
   File 1 only. */
void Lobby_RunRankingLine(NetWidget *w) {
    char buf[RANK_TEXT_SIZE];
    char *nm;
    s32 i;
    s32 a;
    s32 sec;
    s32 t;
    s16 x;
    s16 y;
    NetRankView *v = gNetFront;

    switch (w->step) {
    case 0:
        w->step++;
        w->flags |= 0x200;
        w->unk3C = D_23B818[w->unk3];
        w->unk3E = 8;
        w->x = 32;
        w->y = gRankLineY[(u8)w->unk38][w->unk3];
        w->unk39 = v->choice;
        w->unk44 = v->scale;
    case 1:
        if (w->unk39 != v->choice) {
            w->y = gRankLineY[(u8)w->unk38][w->unk3];
            w->unk39 = v->choice;
        }
        if (w->unk44 != v->scale) {
            w->y = (s16)(RANK_SCALE_SHIFT * ((f32)v->scale / 100.0f)) + gRankLineY[(u8)w->unk38][w->unk3];
            w->unk44 = v->scale;
        }
        t = w->unk3;
        if (t != RANK_PART_DRAWS) {
            return;
        }
        if ((u8)w->unk38 == RANK_SLOT_ABOVE) {
            /* match: tested before it is stored, as the original branches straight out */
            if (v->choice - 1 < 0) {
                return;
            }
            i = v->choice - 1;
        } else if ((u8)w->unk38 == RANK_SLOT_BELOW) {
            a = v->shown;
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
        if (w->channel == RANK_VIEW_POINTS) {
            if (v->row[i].points == 0) {
                func_005C0490(&v->row[i], w, i, (s8)t);
                return;
            }
        } else if (v->row[i].flag == 0 && v->row[i].frames == 0) {
            func_005C0490(&v->row[i], w, i, (s8)t);
            return;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(24);
        x = w->x;
        y = w->y - RANK_NAME_ABOVE;
        nm = resolve_profile_record_name(v->name[i]);
        if (nm != NULL) {
            draw_lobby_text(x, y, 0, nm);
        } else {
            func_005C0490(&v->row[i], w, i, w->unk3);
            return;
        }
        if (w->channel == RANK_VIEW_POINTS) {
            ui_draw_set_size(24);
            ui_draw_set_color(10);
            if (v->row[i].pointsRank != 0) {
                switch (v->row[i].pointsRank) {
                case 1:
                    sprintf(buf, gRankFormat1st, v->row[i].pointsRank);
                    break;
                case 2:
                    sprintf(buf, gRankFormat2nd, v->row[i].pointsRank);
                    break;
                case 3:
                    sprintf(buf, gRankFormat3rd, v->row[i].pointsRank);
                    break;
                default:
                    sprintf(buf, gRankFormatOther, v->row[i].pointsRank);
                    break;
                }
                draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, buf);
            } else {
                draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, gRankNone);
            }
            ui_draw_set_size(20);
            ui_draw_set_color(0);
            if (v->row[i].pointsChar >= RANK_CHAR_OTHER) {
                nm = get_alternate_character_name(lookup_id_to_index(v->row[i].pointsChar - RANK_CHAR_OTHER));
                if (nm != NULL) {
                    draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0, nm);
                }
            } else {
                draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0,
                                      get_scenario_name(v->row[i].pointsChar));
            }
            if (v->row[i].flag != 0) {
                draw_lobby_text(x + RANK_POINTS_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2E8[0]);
            } else {
                draw_lobby_text(x + RANK_POINTS_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2EC[0]);
            }
            sprintf(buf, gPointsFormat, v->row[i].points);
            draw_lobby_text(x + RANK_POINTS_X, y + RANK_ROW_Y, 0, buf);
            return;
        }
        ui_draw_set_size(24);
        ui_draw_set_color(10);
        if (v->row[i].timeRank != 0) {
            switch (v->row[i].timeRank) {
            case 1:
                sprintf(buf, gRankFormat1st, v->row[i].timeRank);
                break;
            case 2:
                sprintf(buf, gRankFormat2nd, v->row[i].timeRank);
                break;
            case 3:
                sprintf(buf, gRankFormat3rd, v->row[i].timeRank);
                break;
            default:
                sprintf(buf, gRankFormatOther, v->row[i].timeRank);
                break;
            }
            draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, buf);
        } else {
            draw_lobby_text(x + RANK_RANK_X, y + RANK_RANK_Y, 0, gRankNone);
        }
        ui_draw_set_size(20);
        ui_draw_set_color(0);
        if (v->row[i].timeChar >= RANK_CHAR_OTHER) {
            nm = get_alternate_character_name(lookup_id_to_index(v->row[i].timeChar - RANK_CHAR_OTHER));
            if (nm != NULL) {
                draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0, nm);
            }
        } else {
            draw_lobby_text(x + RANK_CHAR_X, y + RANK_ROW_Y, 0,
                                  get_scenario_name(v->row[i].timeChar));
        }
        if (v->row[i].flag != 0) {
            draw_lobby_text(x + RANK_TIME_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2E8[0]);
        } else {
            draw_lobby_text(x + RANK_TIME_FLAG_X, y + RANK_ROW_Y, 0, *D_005DE2EC[0]);
        }
        /* the time is hours, minutes and seconds */
        sec = (s16)((u32)v->row[i].frames / FRAMES_PER_SECOND);
        sprintf(buf, gTimeFormat, (s16)(sec / 3600), (s16)(sec / 60 % 60), (s16)(sec % 60));
        draw_lobby_text(x + RANK_TIME_X, y + RANK_ROW_Y, 0, buf);
        break;
    }
}
