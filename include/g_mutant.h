#ifndef G_MUTANT_H
#define G_MUTANT_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_angles.h"
#include "enemy_knock.h"

typedef struct {
    u8 pad0[6];
    u8 stopFlag;
    u8 stepIdx;
    u8 pad8[0x3C - 8];
} GMutantScaleSlot;

typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[0x10E0 - 0x44];
} GMutantPlayerSlot;

typedef struct {
    u8 setDelay;
    u8 pad1[0x5F];
} GMutantSetDelay;

typedef struct {
    u8 pad0[0x90C];
    f32 *presetBase;
} GMutantModelView;

typedef struct {
    u8 pad0[0x9A];
    s16 rotVelY;
    u8 pad9C[0x11C - 0x9C];
    void *partner;
    u8 pad120[0x13C - 0x120];
    u8 hitStopByte;
    u8 pad13D[0x148 - 0x13D];
    u8 hitFromGeom;
    u8 pad149[0x1E8 - 0x149];
    f32 motionEnd;
    u8 pad1EC[0x1F2 - 0x1EC];
    u16 motionTag;
    u8 pad1F4[0x553 - 0x1F4];
    u8 drawReady;
    u8 pad554[VER(0xC83, 0xC9F) - 0x554];
#ifdef VERSION_F2
    s8 narrowTurn;
#else
    u8 narrowTurn;
#endif
    s8 turnSide;
    u8 padC85[0xCE8 - (VER(0xC83, 0xC9F) + 2)];
    u8 swayA;
    u8 padCE9[0xCFC - 0xCE9];
    u8 swayB;
    u8 padCFD[VER(0xD08, 0xD20) - 0xCFD];
    s32 cueValue;
    u16 *motionSeq;
    s16 timerCur;
    s16 cueTicks;
    s16 burstTicks;
    s16 timerSaved;
    s16 timerReload;
    u8 hitSide;
    u8 padD1B[6];
    u8 cueMask;
    u8 padD22;
    u8 patRow;
    u8 patCol;
    u8 scaleGroup;
    u8 hitPlayerIdx;
    u8 motionCycle;
    u8 padD28;
    u8 hitCountA;
    u8 hitCountB;
    u8 seenFlag;
    u8 attackByte;
    u8 hitPendingClear;
} GMutantActor;

extern u8 D_0023BF7C;
extern s16 D_0023BF30;
extern f32 D_0023BF20;
extern void *D_0023BF24;
extern void *D_0023BF28;
extern s8 D_0023BF2C;
extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern u8 D_0023ACF8[8];
extern s16 D_0023AD00[4];
extern s16 D_249D38[4];
extern u8 D_0023AD08[8];
extern u8 D_00386310[];
extern GMutantPlayerSlot D_00476DD0[];
extern u16 D_006E0650[];
extern u16 D_006E065E[];
extern u16 D_006E0670[];
extern u16 D_006E0680[];
extern u16 D_006E0688[];
extern Vec4f **D_006F4CF4[];
extern void (*D_006F74F0[])(Thing *, u8);
extern GMutantScaleSlot D_00710100[];
extern EnemySet D_0071A030[];
extern GMutantSetDelay D_0071A060[];

s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *who, s16 max);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *who);
void construct_room_local_pose_work_from_preset_without_initial_descriptor_attachment(
    DrawObjFull *t, f32 *mtx, f32 *preset, s16 *rot, s32 a, s32 b);
void effect_family_noop();
u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(Thing *t);
void func_00340310(s32 x, s32 y, s32 z, Mat44 *m);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_00346CD0();
void func_005758E0();
s32 func_00613E30(Thing *t, SeePos *goal, s32 step, u16 a, s8 b);
s32 func_00655FD0(Thing *t);
s32 func_006567C0(Thing *t, s32 a);
void func_00658520(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00659BF0(Thing *t);
/* match: declared s32 so G-Mutant checks v0 without an 8-bit sign-extension. */
s32 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *tbl, Knock *slots);
s16 mark_actor_contact_flag(Thing *t);
void *memset(void *p, s32 c, u32 n);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
    Thing *t, SeePos *goal, s32 step, u16 a, s8 b);
void Player_CountHit(DrawObjFull *o);
/* match: declared u32 so G-Mutant comparisons use sltu without a 16-bit mask. */
u32 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate();
u32 return_geometric_target_bearing_relative();
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 a);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void set_flag28_only_for_scenario23();
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 test_reaction_substate_and_phase_for_alternate_death_route(Thing *t);
void *Thing_GetHeldObject(Thing *t);
s32 Thing_IsInView(Thing *t, f32 *pos, u32 ang);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *t, f32 speed);

void GMutant_Init(Thing *t);
void GMutant_WalkAlongRoute(Thing *t);
void GMutant_HeavyHitSequence(Thing *t);
void GMutant_StaggerSequence(Thing *t);
void GMutant_DeathSequence(Thing *t);
void GMutant_ChaseAlongRoute(Thing *t);
void GMutant_TakeHit(Thing *t);
void GMutant_RunPendingCues(Thing *t);

#endif
