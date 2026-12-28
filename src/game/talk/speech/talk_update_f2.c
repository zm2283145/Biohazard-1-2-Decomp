// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > talk > speech > talk_update_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's talk, once a frame. */

#include "common.h"
#include "talk_update_f2.h"

s16 D_00730730[16] = {
    4, 1, 2, 3, 7, 8, 128, -1, 5, 6, 0, 0, 0, 0, 0, 0,
};

/* Once a frame: what our characters say by the buttons and the others by what was sent, then the next line of every
   character and NPC.
   Runs when Game_UpdateFrame calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Talk_Update(void) {
    Npc *n;
    TalkChar *p;
    TalkChar *q;
    TalkChar *r;
    u32 i;
    s8 v;

    if (is_session_offline() == 0) {
        if (Talk_CheckInput(&((TalkChar *)gPlayers)[gGamePlayerNo[0]]) == 0 && (D_0048C020[0] & 0x100)) {
            D_47CADC[gGamePlayerNo[0]].v = 1;
            if (D_003135F8[0] & 0x80) {
                D_47CADD[gGamePlayerNo[0]].v = 8;
            } else {
                D_47CADD[gGamePlayerNo[0]].v = 0;
            }
            D_47CB14[gGamePlayerNo[0]].v = 0;
        }
    } else {
        for (i = 0, p = ((TalkChar *)gPlayers); i < D_0023BE14; i++, p++) {
            if (p->kind == 0) {
                if (Talk_CheckInput(p) == 0 && (D_0048C020[0] & 0x100)) {
                    p->unkDAC = 1;
                    if (D_003135F8[0] & 0x80) {
                        p->unkDAD = 8;
                    } else {
                        p->unkDAD = 0;
                    }
                    p->unkDE4 = 0;
                }
            } else if (p->said != 0) {
                if (func_006AC490() != 0) {
                    p->said = 0;
                    continue;
                }
                p->unkDAC = 1;
                v = D_00730730[p->said - 1];
                p->unkDAD = v;
                if (v == -1) {
                    p->unkDAC = 0;
                    p->unkDAD = 0;
                    p->unkDE4 = 0;
                    p->calm = 0;
                } else {
                    p->calm = Virus_GetPercent(p) >= 90.0f;
                    p->unkDE4 = 0;
                    if (p->unkDAD == 0 && p->room != ((TalkChar *)gPlayers)[gGamePlayerNo[0]].room) {
                        p->unkDAC = 0;
                        p->unkDAD = 0;
                        p->unkDE4 = 0;
                        p->calm = 0;
                    }
                }
                p->said = 0;
            }
        }
    }
    Talk_ScanIdleEntries();
    if (is_session_offline() == 1) {
        for (i = 0, q = ((TalkChar *)gPlayers); i < D_0023BE14; i++, q++) {
            Talk_UpdateChar(q);
            Talk_AfterLine(q);
        }
    } else {
        Talk_UpdateChar(&((TalkChar *)gPlayers)[gGamePlayerNo[0]]);
        for (i = 0, r = ((TalkChar *)gPlayers); i < D_0023BE14; i++, r++) {
            Talk_AfterLine(r);
        }
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        Talk_UpdateChar(n);
        Talk_AfterLine(n);
    }
    Speech_UpdateAll();
    Talk_CountSaid();
}
