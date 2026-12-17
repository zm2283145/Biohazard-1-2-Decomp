#ifndef UI_PAGE_CB_H
#define UI_PAGE_CB_H

/* Shared declarations for the item-window page render callback. */

#include "common.h"

extern u8 D_00720BE4;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
extern s8 D_0048BF88[];
extern s8 D_0048BF60[];

s32 rescache_lookup_current(s32 id);
void func_006B9390(void);
void func_006B9300(void);
void func_006B72D0(void);
void draw_options_screen(void);
void func_006B92B0(void);
void func_006B7020(void);
void registered_ui_render_callback_acquire(void);

#endif
