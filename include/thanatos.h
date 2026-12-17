#ifndef THANATOS_H
#define THANATOS_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;         /* 0xABC: door stand position */
    s32 savedYaw;       /* 0xAC8: door stand heading */
    s32 padACC;
    u8 link;            /* 0xAD0: door link id */
} ThanatosDoorLinkView;

extern void *D_0023BFF0;
extern u8 D_0023B2A8[8];
extern s16 D_0023B2B0[4];
extern s16 D_0023B2B8[4];
extern void (*D_006F74F0[])(Thing *, s32);

#ifdef VERSION_F1
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *src, s16 cap);
s32 bind_cached_target(Thing *t, u8 slot);
#endif
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 flag, s32 val);
void func_00346DE0(DrawObjFull *a, DrawObjFull *b, s16 *out);
s32 func_006C1150(Thing *t);
void func_006C1270(Thing *t, Vec3 *p, s16 rate);
#ifdef VERSION_F1
s32 func_006C4DA0(Thing *t);
#endif
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 param);
void *Thing_GetHeldObject(Thing *t);
s32 Thing_IsInView(Thing *t, f32 *pos, u32 halfFov);

/* match: empty parameter list passes Thing * as first word while agreeing with rooms_3.c. */
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate();
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
/* match: empty parameter list accepts Thing * or DrawObjFull * while agreeing with player_3.c. */
void clear_active_byte_zero_for_both_actor_animation_track_banks();
/* match: empty parameter list preserves C89 u8 zero-extension while agreeing with thanatos_7_f1.c. */
void func_006C31B0();
s32 func_006C3270(Thing *t, Vec3 *dst, s32 targetYaw, s32 dur);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *a, u8 *b, u8 *c);

void Thanatos_TurnAndWatchTarget(Thing *t);
void Thanatos_StaggerAndHold(Thing *t);
void Thanatos_OpenAndCrossDoor(Thing *t);
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos);
s32 Thanatos_TakeHit(Thing *t);
void Thanatos_StepDoorBreakthrough(Thing *t);

#endif
