/* BOTH GAMES | include > cnf_work_f1_externs.h */
#ifndef CNF_WORK_F1_EXTERNS_H
#define CNF_WORK_F1_EXTERNS_H

#include "common.h"

/* What cnf_work_f1.c's settings file screen calls (File 1). */
extern s32 gOptionsWorkMemory[];
extern u8 CNFile[];
extern s32 D_0023C0E4;                /* the memory card slot the settings file was found in */
void Ncm_spr_D_MENU_set(s8, s8);
void Ncm_spr_kill2(s32 mask);
s32 net_yesno_operation_move(void);
void func_0058D760(void);
s32 NetFile_Load(void);
s32 NetFile_Create(void);
void init_card_work(void);
void start_card_save(int data);
s32 run_card_job(void);
void start_card_check(void);
s32 step_card_check(void);

#endif
