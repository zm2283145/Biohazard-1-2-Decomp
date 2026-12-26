/* BOTH GAMES | include > and_scripted_play_motion_f1_decls.h */
#ifndef AND_SCRIPTED_PLAY_MOTION_F1_DECLS_H
#define AND_SCRIPTED_PLAY_MOTION_F1_DECLS_H

#include "common.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
typedef struct EventBank {
    struct {
        f32 frame;
        f32 unk4[5];
    } e[4];
} EventBank;
extern EventBank D_006E76F0[];

#endif
