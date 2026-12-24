/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_select_f2.c */
/* NETWK.BIN, File 2: the step that enters the plaza menu: asks the plaza for its players, then works out what each
   lobby row shows (gLobbyRowScenarios). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 gLobbyRowScenarios[8];
extern NetPlazaInfo gLobbyRecords[];
extern u8 ClassInfo_by39[], gLobbyArea[];

void clear_overlay_callback_pool(void);
void *memset(void *, s32, u32);
void PlazaMenu_Build(NetF2Work *);
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void Lbs_RefreshLobbyList(s32, s32, void *);
void LobbyList_TakeAnswer(NetResult res);
void unused_screen_check(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_Read_PlazaJoinUser(u16, void *);
void ScenarioPick_Fill(NetF2Work *);
s32 PlazaTable_GetScenarioMask(u16 i);

/* Screen step: asks the server for the plaza and waits, then asks for its players and fills gLobbyRowScenarios with each
   lobby row's scenario: 0 for a lobby with none, 0xFF for no lobby (row 0 is 1 when it has one).
   File 2 only. */
void PlazaMenu_StepEnter(NetF2Work *w) {
    u32 mask;
    s32 i;
    s32 n;

    w->unk45A = 0;
    switch (w->step2) {
    case 0:
        w->step2++;
        w->countdown = 10;
        gLobbyArea[0] = 0;
        clear_overlay_callback_pool();
        memset(gLobbyRowScenarios, 0xFF, 8);
        PlazaMenu_Build(w);
        w->unk45A = 0;
        w->unk454 = 1;
        w->unk1043[0] = 0;
        start_request_timeout();
        w->request = 7;
        Lbs_RefreshLobbyList(0, 7, LobbyList_TakeAnswer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        if (--w->countdown < 0) {
            cnLBS_Read_PlazaJoinUser(cnLbc_CheckInFloorOrder(0), unused_screen_check);
            w->step++;
            w->step2 = 0;
            ScenarioPick_Fill(w);
            memset(gLobbyRowScenarios, 0xFF, 8);
            if (gLobbyRecords[0].unkE != 0) {
                gLobbyRowScenarios[0] = 1;
            }
            for (i = 1; i < 6; i++) {
                if (gLobbyRecords[i].unkE == 0) {
                    gLobbyRowScenarios[i] = 0xFF;
                } else {
                    gLobbyRowScenarios[i] = 0;
                }
            }
            mask = PlazaTable_GetScenarioMask(ClassInfo_by39[0] - 1);
            for (i = 1, n = 1; i <= 11; i++) {
                if (mask & (1 << (i - 1))) {
                    if (gLobbyRowScenarios[n] == 0) {
                        gLobbyRowScenarios[n] = i;
                    }
                    n++;
                }
            }
            for (n = 1; n < 6; n++) {
                if (gLobbyRowScenarios[n] != 0 && gLobbyRowScenarios[n] != 0xFF && gLobbyRowScenarios[n] == 5 && w->pick[5] == -1) {
                    gLobbyRowScenarios[n] = 0;
                }
            }
        }
        break;
    }
}
