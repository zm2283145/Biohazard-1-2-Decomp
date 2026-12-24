/* BOTH GAMES | include > settings_menu_steps_externs.h */
#ifndef SETTINGS_MENU_STEPS_EXTERNS_H
#define SETTINGS_MENU_STEPS_EXTERNS_H

#include "common.h"
#include "capcom/yn.h"

extern s32 D_0068C740[];
void yn_backup_allwork(NetcnfData *data);
void DispSoftkeyboard(s32 mode);
extern u8 D_0035F920[];
void yn_setup_allwork(NetcnfData *data);
s32 yn_netcnf_magicno_check(YnNetcnf *n);
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combos, s32 n);

#endif
