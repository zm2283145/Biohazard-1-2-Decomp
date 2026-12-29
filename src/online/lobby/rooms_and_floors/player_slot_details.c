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
#ifdef VERSION_F1_US
        draw_big_text(v->match[w->unk3].unk288, p->pos[2], p->pos[3], centred, 0x10);
        sprintf(buf, D_005FE690);
        draw_big_text(buf, p->pos[4], p->pos[5], centred, 0x10);
        sprintf(buf, D_005FE6A0, m->unk4);
        draw_big_text(buf, p->pos[6], p->pos[7], centred, 0x10);
#else
        sprintf(buf, v->match[w->unk3].name);
        draw_big_text(buf, p->pos[2], p->pos[3], centred, 0x10);
        Text_WidenToDoubleByte(v->match[w->unk3].unk288, buf);
        draw_big_text(buf, p->pos[4], p->pos[5], centred, 0x10);
        sprintf(buf, D_005FE690);
        draw_big_text(buf, p->pos[6], p->pos[7], centred, 0x10);
        sprintf(buf, D_005FE6A0, m->unk4);
        draw_big_text(buf, p->pos[8], p->pos[9], centred, 0x10);
#endif
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

s16 D_005ECBE0[32] = {
    80, 96, 16, 96, 96, 160, 72, 192, 80, 96, 296, 96, -8, 192, 248, 192, 80, 96, 16, 96, 304, 160, -8, 128, 80, 96,
    328, 96, 96, 160, 328, 128,
};

NetCardPos D_005ECC20[1] = {
    { { 272, 224, 272, 252, 272, 268, 272, 284, 272, 300 } },
};

NetCardPos D_005ECC40[2] = {
    { { 224, 224, 224, 252, 224, 268, 224, 284, 232, 300 } },
    { { 288, 224, 288, 252, 288, 268, 288, 284, 288, 300 } },
};

NetCardPos D_005ECC70[3] = {
    { { 240, 212, 240, 240, 240, 256, 240, 272, 240, 288 } },
    { { 32, 36, 32, 64, 32, 80, 32, 96, 32, 112 } },
    { { 480, 36, 480, 64, 480, 80, 480, 96, 488, 112 } },
};

#ifdef VERSION_F2
NetCardPos D_005ECCB0[18] = {
    { { 184, 232, 184, 260, 184, 276, 184, 292, 192, 308 } },
    { { 328, 232, 328, 260, 328, 276, 328, 292, 328, 308 } },
    { { 224, 36, 224, 64, 224, 80, 224, 96, 232, 112 } },
    { { 288, 36, 288, 64, 288, 80, 288, 96, 288, 112 } },
    { { 122, 0, 0, 0, -13792, 92, 109, 0, 0, 0 } },
    { { -13024, 92, 110, 0, 256, 0, -13024, 92, 108, 1 } },
    { { 512, 0, -13024, 92, 108, 2, 768, 0, -13024, 92 } },
    { { 108, 3, 1024, 0, -13024, 92, 108, 4, 1280, 0 } },
    { { -13024, 92, 108, 5, 1536, 0, -13024, 92, 108, 6 } },
    { { 1792, 0, -13024, 92, 108, 7, 2048, 0, -13024, 92 } },
    { { 255, 0, 0, 0, -12688, 92, -1, 0, 0, 0 } },
    { { 0, 0, 122, 0, 0, 0, -13792, 92, 109, 0 } },
    { { 0, 0, -13024, 92, 110, 0, 256, 0, -13024, 92 } },
    { { 108, 1, 512, 0, -13024, 92, 108, 2, 768, 0 } },
    { { -13024, 92, 108, 3, 1024, 0, -13024, 92, 108, 4 } },
    { { 1280, 0, -13024, 92, 108, 5, 1536, 0, -13024, 92 } },
    { { 108, 6, 1792, 0, -13024, 92, 108, 7, 2048, 0 } },
    { { -13024, 92, -1, 0, 0, 0, 0, 0, 0, 0 } },
};
#else
NetCardPos D_005ECCB0[4] = {
    { { 184, 232, 184, 260, 184, 276, 184, 292, 192, 308 } },
    { { 328, 232, 328, 260, 328, 276, 328, 292, 328, 308 } },
    { { 224, 36, 224, 64, 224, 80, 224, 96, 232, 112 } },
    { { 288, 36, 288, 64, 288, 80, 288, 96, 288, 112 } },
};
#endif

char D_005FE678[] = "%s%s";

char D_005FE680[16] = {
    32, 0, 0, 0, 0, 0, 0, 0, 37, 115, 0, 0, 0, 0, 0, 0,
};

#ifdef VERSION_F2
char D_005FE690[16] = "RESULT POINTS";
#else
char D_005FE690[16] = "RESULT POINT";
#endif

char D_005FE6A0[32] =
    "%12d \0\0\0"
    "BWNETCNF";
