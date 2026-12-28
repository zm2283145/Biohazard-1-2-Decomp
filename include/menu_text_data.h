#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > menu_text_data.h */
#ifndef MENU_TEXT_DATA_H
#define MENU_TEXT_DATA_H

#include "common.h"

/* The lists used by the menu text getters and their backing strings. */
#ifdef VERSION_F2
extern char *D_002178C0[], *D_002178D0[], *D_0021DCD0[];
extern u32 D_002494B0[], D_002494B8[], D_002494C0[];
extern u32 D_0021D200[], D_0021D220[], D_0021D240[], f2_D_0021D340[];
extern u32 f2_D_0021D370[], D_0021D390[], D_0021D9B0[], D_0021DE50[];
extern char **D_0021DC00[];
extern u32 D_0021DC80[];
extern u32 D_00249540[];
extern u32 D_0021DFD0[], D_0021E000[], f2_D_0021E0B0[], D_0021E0D0[], D_0021E0F0[];
extern u32 D_0021E100[], D_0021E130[], D_0021E150[], D_0021E190[], f2_D_0021E1A0[];
extern u32 D_0021E1B0[], D_0021E1E8[], D_0021E200[], D_0021E240[];
extern u32 f2_D_0021E278[], D_0021E340[], D_0021E390[], D_0021E3D0[];
extern u32 D_00249548[], D_0021E410[], f2_D_0021E440[];
extern u32 D_0021E450[], D_0021E480[], D_0021E4B0[];
extern char *D_0021E6B0[];
#else
extern u32 D_00232A60[], D_00232AB0[], D_00232AF0[];
extern char D_00232A70[], D_00232A80[], D_00232A90[], D_00232AA0[], D_00232B00[];
extern u32 D_00232B20[], D_00232B30[], D_00232B80[], D_00232B90[], D_00232BA0[], D_00232BB0[];
extern char D_00232B70[];
extern u32 D_00232BC0[], D_00232C30[], D_00232C40[];
extern char D_00232630[];       /* empty string */
extern char *D_002178B0[];
extern u32 D_002178C0[], D_002178D0[], D_002178E0[], D_002178F0[];
#endif

#endif

#else
#ifndef MENU_TEXT_DATA_H
#define MENU_TEXT_DATA_H

#include "common.h"

/* The lists used by the menu text getters and their backing strings. */
#ifdef VERSION_F2
extern char *D_002178C0[], *D_002178D0[], *D_0021DCD0[];
extern u32 D_002494B0[], D_002494B8[], D_002494C0[];
extern u32 D_0021D200[], D_0021D220[], D_0021D240[], f2_D_0021D340[];
extern u32 f2_D_0021D370[], D_0021D390[], D_0021D9B0[], D_0021DE50[];
extern char **D_0021DC00[];
extern u32 D_0021DC80[];
extern u32 D_00249540[];
extern u32 D_0021DFD0[], D_0021E000[], f2_D_0021E0B0[], D_0021E0D0[], D_0021E0F0[];
extern u32 D_0021E100[], D_0021E130[], D_0021E150[], D_0021E190[], f2_D_0021E1A0[];
extern u32 D_0021E1B0[], D_0021E1E8[], D_0021E200[], D_0021E240[];
extern u32 f2_D_0021E278[], D_0021E340[], D_0021E390[], D_0021E3D0[];
extern u32 D_00249548[], D_0021E410[], f2_D_0021E440[];
extern u32 D_0021E450[], D_0021E480[], D_0021E4B0[];
extern char *D_0021E6B0[];
#else
extern u32 D_00232A60[], D_00232AB0[], D_00232AF0[];
extern char D_00232A70[], D_00232A80[], D_00232A90[], D_00232AA0[], D_00232B00[];
extern u32 D_00232B20[], D_00232B30[], D_00232B80[], D_00232B90[], D_00232BA0[], D_00232BB0[];
extern char D_00232B70[];
extern u32 D_00232BC0[], D_00232C30[], D_00232C40[];
extern char D_00232630[];       /* empty string */
extern char *D_002178B0[];
extern u32 D_002178C0[], D_002178D0[], D_002178E0[], D_002178F0[];
#endif

#endif

#endif
