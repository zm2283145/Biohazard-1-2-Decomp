/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_select_f2.c */
/* NETWK.BIN, File 2: the step that enters the plaza menu: asks the plaza for its players, then works out what each
   lobby row shows (D_0024B480). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 D_0024B480[8];
extern NetPlazaInfo D_0062B670[];
extern u8 ClassInfo_by39[], D_0062DCBC[];

void clear_overlay_callback_pool(void);
void *memset(void *, s32, u32);
void PlazaMenu_Build(NetF2Work *);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00559DC0(s32, s32, void *);
void LobbyList_TakeAnswer(void);
void unused_screen_check(void);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_Read_PlazaJoinUser(u16, void *);
void ScenarioPick_Fill(NetF2Work *);
u32 PlazaTable_GetScenarioMask(u16);

/* Screen step: asks the server for the plaza and waits, then asks for its players and fills D_0024B480 with each
   lobby row's scenario: 0 for a lobby with none, 0xFF for no lobby (row 0 is 1 when it has one). */
void PlazaMenu_StepEnter(NetF2Work *w) {
    u32 mask;
    s32 i;
    s32 n;

    w->unk45A = 0;
    switch (w->unkF) {
    case 0:
        w->unkF++;
        w->unk16 = 10;
        D_0062DCBC[0] = 0;
        clear_overlay_callback_pool();
        memset(D_0024B480, 0xFF, 8);
        PlazaMenu_Build(w);
        w->unk45A = 0;
        w->unk454 = 1;
        w->unk1043[0] = 0;
        timeout_counter_reset();
        w->unk42B = 7;
        func_00559DC0(0, 7, LobbyList_TakeAnswer);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        if (--w->unk16 < 0) {
            cnLBS_Read_PlazaJoinUser(cnLbc_CheckInFloorOrder(0), unused_screen_check);
            w->unkE++;
            w->unkF = 0;
            ScenarioPick_Fill(w);
            memset(D_0024B480, 0xFF, 8);
            if (D_0062B670[0].unkE != 0) {
                D_0024B480[0] = 1;
            }
            for (i = 1; i < 6; i++) {
                if (D_0062B670[i].unkE == 0) {
                    D_0024B480[i] = 0xFF;
                } else {
                    D_0024B480[i] = 0;
                }
            }
            mask = PlazaTable_GetScenarioMask(ClassInfo_by39[0] - 1);
            for (i = 1, n = 1; i <= 11; i++) {
                if (mask & (1 << (i - 1))) {
                    if (D_0024B480[n] == 0) {
                        D_0024B480[n] = i;
                    }
                    n++;
                }
            }
            for (n = 1; n < 6; n++) {
                if (D_0024B480[n] != 0 && D_0024B480[n] != 0xFF && D_0024B480[n] == 5 && w->pick[5] == -1) {
                    D_0024B480[n] = 0;
                }
            }
        }
        break;
    }
}
