/* BOTH GAMES | online > lobby > talking to the server > cnlbsd.c */
/* NETWK.BIN: the lobby client's background jobs that read the rule table: the number of rules, then each rule's
 * caption, choices and the choice set now.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbsd.c. */
#include "capcom/lbnet_proto.h"
#pragma readonly_strings on

/* _cnet_CallBack_Result_Rule_NumOfRule: lobby client, call back result rule count of rule.
   Burst job 5's callback for a count, and for the name and password permission answers: moves the job on.
   Both games. */
// src: MH1 0x005A7B20
void _cnet_CallBack_Result_Rule_NumOfRule(CNET_RES res) {
    if (res.val == 0) {
        CnetSys_w.burst[5].res = 1;
        return;
    }
    CnetSys_w.burst[5].res = 2;
}

/* Reports one more answered room rule request to the caller.
   Both games. */
// src: MH1 0x005A7B60
void _cnet_CallBack_Result_RoomRuleCaption(void) {
    CNET_RES r;

    r.val = 2;
    r.id = 0xB;
    CnetSys_w.burst[5].cb(r, &r);
}

int cnLBS_Read_RoomRuleCount(int, int);
int cnLBS_Read_RoomNamePermission(int, int);
int RoomRule_RequestCaption(int, u8, void (*)());
int RoomRule_RequestChoiceCount(int, u8, void (*)());
int RoomRule_RequestChoice(int, u8, void (*)());
int RoomRule_RequestChoiceValues(int, int, u8, void (*)());
int LobbyReq_Level1SetGroupInfo(int, u8, void (*)());
int LobbyReq_TownMsgTo(int, int, u8, void (*)());

/* Burst job 5: reads one room's rules, rule by rule and choice by choice (their count, caption, choices and the choice
   made), then reports the result.
   Both games. */
void __cnet_bgProg_ReadRoomRule(void) {
    CNET_BURST *b = &CnetSys_w.burst[5];
    CNET_RES res;

    if (b->state != 0) {
        switch (b->x21) {
        case 0:
            b->x21++;
            CNW(u16, 0x1032) = 0;
            CnetSys_w.ruletbl.unk_0x2 = 0;
            memset(&CnetSys_w.ruletbl, 0, sizeof(CnetSys_w.ruletbl));
            b->a08 = 1;
            b->a0C = 1;
            b->res = 0;
            cnLBS_Read_RoomRuleCount((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 1:
            if (b->res == 1) {
                b->x21++;
                b->res = 0;
                if (CnetSys_w.ruletbl.unk_0x2 == 0) {
                    b->x21 = 5;
                }
            } else if (b->res == 2) {
                b->x21 = 0x10;
            }
            break;
        case 2:
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 3: {
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() > 0) {
                RoomRule_RequestChoiceCount((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 4: {
            int i;
            int n = CnetSys_w.ruletbl.unk_0x2;
            int ok = 1;
            for (i = 0; i < n; i++) {
                if ((CnetSys_w.ruletbl.e[i].flags & 0xF) != 4) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0) {
                b->x21++;
                b->a08 = 0;
                for (i = 31; i >= 0; i--) {
                    CnetSys_w.ruletbl.e[i].flags = 0;
                }
            }
            break;
        }
        case 5: {
            int n;
            int sum;
            int i;
            b->x21++;
            sum = 0;
            n = CnetSys_w.ruletbl.unk_0x2;
            for (i = 0; i < n; i++) {
                sum += CnetSys_w.ruletbl.e[i].numof;
            }
            CNW(u16, 0x1032) = n * 3 + 2 + sum * 2;
            res.val = 2;
            res.id = 0xA;
            b->cb(res, &res);
            cnLBS_Read_RoomNamePermission((u16)b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        }
        case 6:
            if (b->res != 0) {
                b->x21++;
                b->res = 0;
                res.val = 2;
                res.id = 0xB;
                b->cb(res, &res);
            }
            break;
        case 7:
            b->x21++;
            cnLBS_Read_RoomPasswordPermission(b->x14, (int)_cnet_CallBack_Result_Rule_NumOfRule);
            break;
        case 8:
            if (b->res != 0) {
                b->res = 0;
                if (CnetSys_w.ruletbl.unk_0x2 == 0) {
                    b->x21 = 0xF;
                } else {
                    b->x21++;
                    res.val = 2;
                    res.id = 0xB;
                    b->cb(res, &res);
                }
            }
            break;
        case 9:
            b->x21++;
            b->a08 = 0;
            b->a0C = 0;
        case 10: {
            int k = b->a0C;
            if (__cnetSub_Get_RestBgWork() >= 3) {
                RoomRule_RequestCaption((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                RoomRule_RequestChoice((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                LobbyReq_Level1SetGroupInfo((u16)b->x14, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                }
            }
            break;
        }
        case 11: {
            int n = CnetSys_w.ruletbl.unk_0x2;
            int ok = 1;
            int i;
            for (i = 0; i < n; i++) {
                if ((CnetSys_w.ruletbl.e[i].flags & 0xF) != 0xB) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0) {
                b->x21++;
                b->a08 = 0;
                for (i = 0; i < 32; i++) {
                    memset(CnetSys_w.ruletbl.e[i].cflag, 0, 0x20);
                }
            }
            break;
        }
        case 12:
            b->x21++;
            b->a0C = 0;
            break;
        case 13: {
            int r = b->a08;
            int k = b->a0C;
            if (CnetSys_w.ruletbl.e[r].numof == 0) {
                b->x21++;
                break;
            }
            if (__cnetSub_Get_RestBgWork() >= 2) {
                LobbyReq_TownMsgTo((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                RoomRule_RequestChoiceValues((u16)b->x14, (u8)b->a08, k, _cnet_CallBack_Result_RoomRuleCaption);
                b->a0C++;
                if (k + 1 >= CnetSys_w.ruletbl.e[b->a08].numof) {
                    b->x21++;
                }
            }
            break;
        }
        case 14: {
            int ok = 1;
            int i;
            for (i = 0; i < CnetSys_w.ruletbl.e[b->a08].numof; i++) {
                if ((CnetSys_w.ruletbl.e[b->a08].cflag[i] & 3) != 3) {
                    ok = 0;
                }
            }
            if (ok != 0) {
                b->a08++;
                if ((u32)b->a08 >= CnetSys_w.ruletbl.unk_0x2) {
                    b->x21++;
                } else {
                    b->x21 = 0xC;
                }
            }
            break;
        }
        case 15:
            res.val = 0;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        case 16:
            res.val = -1;
            b->state = 0;
            b->x21 = 0;
            b->cb(res, &res);
            break;
        }
    }
}
