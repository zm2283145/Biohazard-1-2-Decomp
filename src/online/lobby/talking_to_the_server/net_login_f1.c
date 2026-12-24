/* FILE 1 ONLY | online > lobby > talking to the server > net_login_f1.c */
/* NETWK.BIN, File 1: the login's last steps (LoginFinish_RunStep), and
   _cnet_RecvFromLbs_AnswerBillEstimate, a login answer File 1 ignores; File 2's is in
   lobby_server_requests_f2.c (the same code is in Monster Hunter 2's decomp,
   mh2-decomp, CC0, src/lobby/net_login.c; the name is Capcom's, from Monster Hunter's symbol table). */
#include "common.h"
#include "menu_ver.h"

/* _cnet_RecvFromLbs_AnswerBillEstimate: message from the lobby server, answer bill estimate.
   The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it.
   File 1 only. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}

#include "netwk_front.h"

extern s16 D_008B90A8[];            /* the chosen lobby entry's id */
extern s8 D_008B90AA[];             /* its kind */
extern u8 D_008B90A7[];             /* its sub-kind */
extern s8 D_008B90A3[];
extern u8 gLobbyEntryKind[];             /* the login state: 3 on the first login, 2 once it is done */
extern u8 D_00306645[];             /* the scenario */
extern s32 gScreenWorkMem[];
extern u8 D_0062FC28[];             /* a copy of our short record */
void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
void build_play_statistics();
s32 cnLBS_Send_UserMiniData();
void FrontEnd_OnAnswerSubStepOn();
void async_request_begin();
void Download_TakeList();
char *resolve_profile_record_name(s8 n);
s32 cnLBS_Read_PersonalRecord();
void PersonalRecord_OnAnswer();
s32 AvatarScene_StepStart();
void func_34AA60(void);
s32 dispatch_contact_reconcile(void);
void start_music_if_idle(s32);
s32 cnLBS_Send_LoginFinish(void);
void init_handoff_frontend_14();
void reset_screen_object_and_close_keyboard(NetFrontWork *w);

/* The login's last steps: fades out and sends our short record (build_play_statistics, with the chosen lobby
   entry and the scenario), asks for the lobby's setting, reads the personal records of the profiles that have a
   name, and then, on the first login (gLobbyEntryKind 3), starts the avatar scene, reconciles the contacts and starts the
   music before it tells the server the login is finished; otherwise it only starts the avatar scene.
   File 2 has its own copy in net_login_f2.c.
   File 1 only. */
void LoginFinish_RunStep(NetFrontWork *w) {
    NetMiniData d;
    u32 i;
    s32 n;

    switch (w->step2) {
    case 0:
        switch (w->step3) {
        case 0:
            fade_screen_out(0, 10);
            w->step3++;
            w->countdown = 10;
            break;
        case 1:
            if (--w->countdown < 0) {
                w->step3++;
            }
            break;
        case 2:
            start_request_timeout();
            w->awaitedRequest = 0xC;
            memset(&d, 0, sizeof(NetMiniData));
            build_play_statistics(&d);
            d.id = D_008B90A8[0];
            d.kind = D_008B90AA[0];
            d.sub = D_008B90A7[0];
            d.scenario = D_00306645[0];
            memcpy(D_0062FC28, &d, sizeof(NetMiniData));
            cnLBS_Send_UserMiniData(&d, sizeof(NetMiniData), FrontEnd_OnAnswerSubStepOn);
            w->step3++;
            break;
        case 3:
            wait_request_or_leave();
            break;
        }
        break;
    case 1:
        w->step2++;
        start_request_timeout();
        async_request_begin(gScreenWorkMem[0] + 0x17640, Download_TakeList);
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step2++;
        start_request_timeout();
        memset(w->unk457 + 3, 0, 0x30);
        i = 0;
        n = 0;
        for (; i <= 4; i++) {
            if (resolve_profile_record_name((s8)i) != NULL) {
                w->unk457[3 + n] = i;
                n++;
            }
        }
        cnLBS_Read_PersonalRecord(n & 0xFF, w->unk457 + 3, PersonalRecord_OnAnswer);
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        if (gLobbyEntryKind[0] == 3) {
            w->step2 = 6;
            w->step3 = 0;
            w->step4 = 0;
        } else {
            w->step2 = 7;
        }
        w->step3 = 0;
        break;
    case 6:
        switch (w->step3) {
        case 0:
            if (AvatarScene_StepStart(w)) {
                w->step3++;
                w->step4 = 0;
            }
            break;
        case 1:
            func_34AA60();
            memset(w->unk8D0, 0, sizeof(w->unk8D0));
            w->step3++;
            break;
        case 2:
            if (dispatch_contact_reconcile()) {
                w->step3++;
                start_music_if_idle(0x3D);
            }
            break;
        case 3:
            cnLBS_Send_LoginFinish();
            gLobbyEntryKind[0] = 2;
            if (D_008B90A3[0] == 1) {
                init_handoff_frontend_14();
            } else {
                reset_screen_object_and_close_keyboard(w);
            }
            break;
        }
        break;
    case 7:
        if (AvatarScene_StepStart(w)) {
            w->step3 = 0;
            w->step4 = 0;
            cnLBS_Send_LoginFinish();
            gLobbyEntryKind[0] = 2;
            reset_screen_object_and_close_keyboard(w);
        }
        break;
    }
}