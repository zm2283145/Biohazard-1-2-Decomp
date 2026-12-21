/* BOTH GAMES | game > player > scripted_actor_motion.c */
/* A scripted actor's motion: started on its first step, advanced after. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"

extern u8 D_0048CD00[];
extern u8 D_0048D990[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void configure_actor_motion_with_node_layout_admission_candidate(f32 blend, DrawObjFull *o, s8 mode);
void advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
/* The animation speed factor (1, or 0.5 when the actor's flag is set) and the blend length factor (1 or 2). */
f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o);
f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o);

/* A scripted actor as its motion step sees it. */
typedef struct {
    u8 pad0[0xA];
    u8 step;            /* 0xA */
#ifdef VERSION_F2 /* File 2's actors have 0x18 more bytes before these */
    u8 pad0B[CHR(0xB5B) - CHR(0xB)];
    s8 mode;            /* 0xB5B */
    f32 blend;          /* 0xB5C */
    u8 padB60[0xB94 - 0xB60];
    s16 pendingTrack;   /* 0xB94 */
#else
    u8 pad0B[CHR(0xB43) - CHR(0xB)];
    s8 mode;            /* 0xB43 */
    f32 blend;          /* 0xB44 */
    u8 padB48[0xB7C - 0xB48];
    s16 pendingTrack;   /* 0xB7C */
#endif
} ScriptedView;

/* Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track
   motion.
   Both games. */
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o) {
    s32 pending;
    ScriptedView *v = (ScriptedView *)o;

    o->moveFlags |= 0x17;
    switch (v->step) {
    case 0:
        v->step++;
        o->motionKind = 0x14;
        o->motionSpeed = 1.0f;
        o->motions[0] = o->unkB40 == 1 ? D_0048D990 : D_004B9AF0;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        configure_actor_motion_with_node_layout_admission_candidate(v->blend * select_scripted_blend_duration_factor_one_or_two_from_b40(o), o, v->mode);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        advance_actor_motion_with_temporary_node_track_ids_candidate(select_scripted_animation_tick_factor_one_or_half_from_b40(o), o);
        break;
    }
    pending = v->pendingTrack;
    if (pending != 0 && o->form != 1) {
        configure_actor_animation_track_candidate(o, D_0048CD00, (s16)pending, 2, 0.0f, 0.0f);
        v->pendingTrack = 0;
    }
}
