#ifndef MOTION_LAYOUT_DECLS_H
#define MOTION_LAYOUT_DECLS_H

#include "common.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u16 head[2];
    u16 slots[1];
} MotionSetSlots;

s32 Motion_IsLayoutCompatible(Thing *t, s64 slot);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(DrawObjFull *o, void *slots,
                                                                                   s32 motion, f32 start, f32 blend);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s32 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed);

void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s64 motion);
s8 Motion_StepWithLayout(f32 tick, DrawObjFull *o);

#endif
