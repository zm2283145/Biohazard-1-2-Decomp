/* BOTH GAMES | include > cnf_work_f2_decls.h */
#ifndef CNF_WORK_F2_DECLS_H
#define CNF_WORK_F2_DECLS_H

#include "common.h"
#include "capcom/sprite.h"
#include "ctrl.h"

extern u8 f2_D_005E5730[];
extern char D_005FCFC0[];
int sprintf(char *, const char *, ...);
void Prim_ScrollSprite(Sprite *s, f32 u);
void Ncm_spr_SVAE_GAME_set(); /* match: the call passes 10, which the function ignores */
void Ncm_spr_kill();
s32 CnfWork_RunCardSteps(void);
s32 check_option_flags();
s32 NetFront_RunModes(void);
extern s16 D_0031F866[];
extern char f2_D_005FCFE0[];


/* The front end's modes, which its mode runner (NetFront_RunModes) calls. */
s32 NetFront_ModeStart(void);
s32 CnfWork_AskFirstPage(void);
s32 CnfWork_ReadCard(void);
s32 func_005CA3D0(void);
s32 CnfWork_Connect(void);
s32 func_005CA660(void);
s32 CnfWork_OpenStartPage(void);
s32 CnfWork_RunLobby(void);
s32 NetFront_ModeLeave(void);
s32 NetMenu_Run(void);
s32 NetMenu_EraseLogin(void);
s32 NetSetup_DnasF2(void);
s32 run_network_start_steps(void);
s32 run_join_yes_no(void);
void Net_work_move();
s32 disabled_feature_query_zero();
void set_active_font_render_flag(s32 v);
void stop_three_stream_channels(void);
extern s32 D_006AE378[];          /* 1 in modes 1 to 0x21, 0 on the start page and in the lobby */
extern s8 D_00360701[];
extern s32 ps2_v_counter;      /* counts the frames (the vertical blanks) */
void start_card_job_two(s32 a, s32 b);

#endif
