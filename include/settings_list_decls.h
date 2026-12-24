/* BOTH GAMES | include > settings_list_decls.h */
#ifndef SETTINGS_LIST_DECLS_H
#define SETTINGS_LIST_DECLS_H

#include "common.h"
#include "capcom/yn.h"
#include "ctrl.h"

int yn_netcnf_exit();
void yn_netcnf_net_allload(YnNetcnf *n);
extern NetYnProxy D_0035F920[];
s32 yn_netcnf_magicno_check(YnNetcnf *n);
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combos, s32 n);
void yn_setup_allwork(NetcnfData *data);

#endif
