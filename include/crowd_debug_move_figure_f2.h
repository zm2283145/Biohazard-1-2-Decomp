#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > crowd_debug_move_figure_f2.h */
#ifndef CROWD_DEBUG_MOVE_FIGURE_F2_H
#define CROWD_DEBUG_MOVE_FIGURE_F2_H

#include "common.h"
#include "vu0.h"

extern Vec3 gCrowdFigurePositions[32];
extern s32 D_0024B190;      /* the figure that is moved */
extern s8 D_0024B198;       /* how many figures there are */
extern char D_0070BBD0[];
extern char D_0070BBE0[];
extern u32 D_00313718[];    /* what is held down */
extern s32 D_00313710[];    /* what was just pressed */

s32 is_session_submode_1_or_2();
s32 disabled_positioned_debug_text_sink();

void Crowd_DebugMoveFigure(void);

#endif
#endif
