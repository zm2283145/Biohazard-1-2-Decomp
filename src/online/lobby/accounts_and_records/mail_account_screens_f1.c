/* FILE 1 ONLY | online > lobby > accounts and records > mail_account_screens_f1.c */
/* NETWK.BIN, File 1: the marker beside the chosen entry of the account lists. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

typedef struct { u8 unk0; u8 unk1; u8 unk2[2]; s8 unk4; u8 unk5[0x1D]; s16 unk22; } ObMark;

/* Picks the marker's picture by which of the two lists the chosen account is in (File 1 only).
   File 1 only. */
void switch_account_marker(ObMark *m) {
    NetLobbySel *sel = gLobbySelection;

    switch (m->unk4) {
    case 0:
        m->unk4++;
        m->unk1 = 1;
    case 1:
        if (D_006A7CD0[sel->unk6][0] == 0) {
            m->unk22 = 0x1F;
        } else {
            m->unk22 = 0x1E;
        }
        break;
    }
}
