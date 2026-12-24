/* FILE 2 ONLY | online > lobby > talking to the server > net_login_f2.c */
/* NETWK.BIN, File 2: the login's last steps, File 2's copy of the one in net_login_f1.c. */
#include "common.h"
#include "menu_ver.h"
#include "netwk_front.h"

extern s16 D_008B90A8[];            /* the chosen lobby entry's id */
extern s8 D_008B90AA[];             /* its kind */
extern u8 D_008B90A7[];             /* its sub-kind */
extern u8 gLobbyEntryKind[];             /* the login state: 3 on the first login, 2 once it is done */
extern u8 D_00306645[];             /* the scenario */
extern s32 gScreenWorkMem[];
extern u8 D_0062FA30[];             /* a copy of our short record */
void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
void build_play_statistics();
s32 PersonalData_RequestSendF2();                /* sends our short record (File 1's cnLBS_Send_UserMiniData) */
void FrontEnd_OnAnswerSubStepOn();
void async_request_begin();
void Download_TakeFiles();
char *resolve_profile_record_name(s8 n);
s32 cnLBS_Read_PersonalRecord();
void PersonalRecord_OnAnswer();
s32 read_boot_state_byte(void);
s32 dispatch_contact_reconcile(void);
void start_music_if_idle(s32);
s32 cnLBS_Send_LoginFinish(void);
void init_handoff_frontend_14();
void reset_screen_object_and_close_keyboard(NetFrontWork *w);
void fade_screen_out(s32, s32);
void start_request_timeout(void);
s32 wait_request_or_leave(void);

/* The login's last steps, as File 1's: fades out (unless the boot state says not to) and sends our short record,
   asks for the lobby's setting, reads the personal records of the profiles 1 to 11 that have a name, and then, on
   the first login (gLobbyEntryKind 3), clears the contacts' work, reconciles the contacts and starts the music before it
   tells the server the login is finished and starts the hand-over screen; otherwise it only tells the server.
   File 2 has no avatar scene here.
   File 2 only. */
void LoginFinish_RunStep(NetFrontWork *w) {
    NetMiniData d;
    u32 i;
    s32 n;

    switch (w->step2) {
    case 0:
        switch (w->step3) {
        case 0:
            if (read_boot_state_byte() == 0) {
                fade_screen_out(0, 10);
            }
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
            w->awaitedRequest = 0xD;
            memset(&d, 0, sizeof(NetMiniData));
            build_play_statistics(&d);
            d.id = D_008B90A8[0];
            d.kind = D_008B90AA[0];
            d.sub = D_008B90A7[0];
            d.scenario = D_00306645[0];
            memcpy(D_0062FA30, &d, sizeof(NetMiniData));
            PersonalData_RequestSendF2(&d, sizeof(NetMiniData), FrontEnd_OnAnswerSubStepOn);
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
        async_request_begin(gScreenWorkMem[0] + 0x2100, Download_TakeFiles);
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step2++;
        start_request_timeout();
        memset(w->unk457 + 3, 0, 0x30);
        i = 1;
        n = 0;
        for (; i <= 11; i++) {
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
            w->step3++;
            w->step4 = 0;
            break;
        case 1:
            memset(w->unk8D0, 0, sizeof(w->unk8D0));
            w->step3++;
            break;
        case 2:
            if (dispatch_contact_reconcile()) {
                w->step3++;
                start_music_if_idle(3);
            }
            break;
        case 3:
            cnLBS_Send_LoginFinish();
            gLobbyEntryKind[0] = 2;
            init_handoff_frontend_14();
            break;
        }
        break;
    case 7:
        w->step3 = 0;
        w->step4 = 0;
        cnLBS_Send_LoginFinish();
        gLobbyEntryKind[0] = 2;
        reset_screen_object_and_close_keyboard(w);
        break;
    }
}
