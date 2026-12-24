/* BOTH GAMES | include > network_save_dialog_decls.h */
#ifndef NETWORK_SAVE_DIALOG_DECLS_H
#define NETWORK_SAVE_DIALOG_DECLS_H

#include "common.h"

extern s8 gNetCommonDialogStep[], gNetCommonDialogKind[];
#include "netwk_cnfwork.h"

/* The memory card jobs (mcjob.h), as this part calls them: McActStopSet without its argument, which the function
   does not use. */
s32 McActResult(void);
s32 McActConChk(s32 port);
void McActNewClr(void);
void McActStopSet();
s32 func_00593730(s32 unused);
void init_card_work(void);
s32 load_network_card_icon_asset(void *buf);
void start_card_save(int data);
s32 run_card_job(void);
void save_net_settings(void *dst);
void start_card_check(void);
void start_card_load(s32 data);
s32 check_option_flags(s8 *p);
void *memcpy(void *, const void *, unsigned int);
extern u8 CNFile[];
s32 step_card_check(void);
void Net_McWorkInit(void);
void Ncm_mssage_disp_req(u8 id);
void Ncm_spr_kill(u32 flag);
s32 is_confirm_pressed(void);
extern u32 gOptionsWorkMemory[];
/* The work memory's buffers for the memory card: the settings file's image and the save's icon pack. */
#define NET_FILE_BUFFER (gOptionsWorkMemory[0] + 0x31F000)
#define NET_ICON_BUFFER (gOptionsWorkMemory[0] + 0x33F000)

#endif
