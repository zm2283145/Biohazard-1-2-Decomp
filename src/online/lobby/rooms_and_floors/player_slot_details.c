// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | online > lobby > rooms and floors > player_slot_details.c */
/* NETWK.BIN: the text of one player's slot on the game start screen. It sits in the middle of game_start.c's
   functions but only compiler build 3.0.3 gives the game's code for it (the rest of that file needs 3.0b52), so it
   has its own file. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "common.h"
#include "netwk_widget.h"
#include "netwk_yn.h"
#include "netwk_message_boxes.h"
#include "capcom/lbnet_proto.h"
#include "gamedecl.h"
#include "keyboard_functions.h"
#include "mcjob.h"
#include "netwk_f2_screens.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "lobby_accounts_and_records_decls.h"
#include "online_lobby_decls.h"
#include "netwk_ext_decls.h"
char *get_alternate_character_name(s32);
char *get_scenario_name(s32);
#include "netwk_ext_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "game_start_decls.h"


/* Draws the selected player's name, id, ranks and counts at the slot's positions.
   match: the player count is read once into n for the test and the first table read; the second table read
   takes it from memory again, as the original does.
   File 1 JP/US + File 2 only.
   Both games. */
void PlayerSlot_DrawDetails(NetWidget *w) {
    NetListedView *v = (NetListedView *)gNetFront;
    NetMiniData *m;
    s32 centred;
    NetCardPos *p;
    char buf[64];
    s32 n;

    switch (w->step) {
    case 0:
        w->step++;
        n = gNetFrontVars.playerCount;
        if (w->unk3 >= n) {
            w->drawn = 0;
            release_overlay_callback_record(w);
            return;
        }
        w->x = D_005ECBE0[w->unk3 * 8 + (n - 1) * 2];
        w->x = 1.25f * w->x;
        w->y = D_005ECBE2[w->unk3 * 8 + (gNetFrontVars.playerCount - 1) * 2];
    case 1:
        switch (gNetFrontVars.playerCount) {
        case 1:
            centred = 0;
            p = D_005ECC20;
            break;
        case 2:
            p = D_005ECC40;
            centred = w->unk3 == 0;
            break;
        case 3:
            p = D_005ECC70;
            centred = w->unk3 == 2;
            break;
        case 4:
            p = D_005ECCB0;
            centred = !(w->unk3 & 1);
            break;
        default:
            release_overlay_callback_record(w);
            break;
        }
        p += w->unk3;
        m = (NetMiniData *)v->match[w->unk3].info;
        ui_draw_set_size(0x1C);
        ui_draw_set_color(0);
        if (m->kind == 0) {
            sprintf(buf, D_005FE678, get_scenario_name(m->id), D_005DE358[m->sub]);
        } else {
            s32 i = lookup_id_to_index(m->id);

            if (i < 0) {
                sprintf(buf, D_005FE680);
            } else {
                char *n = get_alternate_character_name(i);

                if (n != 0) {
                    sprintf(buf, D_005FE688, n);
                } else {
                    sprintf(buf, D_005FE680);
                }
            }
        }
        draw_big_text(buf, p->pos[0], p->pos[1], centred, 0x1C);
        ui_draw_set_size(0x10);
        sprintf(buf, v->match[w->unk3].name);
        draw_big_text(buf, p->pos[2], p->pos[3], centred, 0x10);
        Text_WidenToDoubleByte(v->match[w->unk3].unk288, buf);
        draw_big_text(buf, p->pos[4], p->pos[5], centred, 0x10);
        sprintf(buf, D_005FE690);
        draw_big_text(buf, p->pos[6], p->pos[7], centred, 0x10);
        sprintf(buf, D_005FE6A0, m->unk4);
        draw_big_text(buf, p->pos[8], p->pos[9], centred, 0x10);
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
