/* FILE 2 ONLY | include > enemy_dives_and_shapes_f2.h */
#ifndef ENEMY_DIVES_AND_SHAPES_F2_H
#define ENEMY_DIVES_AND_SHAPES_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "options.h"
#include "vu0.h"
#include "enemy_step_messages_f2.h"
#include "effect.h"

/* A model, as far as its chest. */
typedef struct {
    u8 unk0[0x84C];
    BonePlace *chest;
} ModelToChest;

/* By shape: chance of a hard hit and walking scale. */
typedef struct {
    f32 crit;
    f32 walk;
} ShapeRates;

typedef struct {
    u8 v[6];
} ShapeParts;

typedef struct {
    f32 v[4];
} Tint;

typedef struct {
    u16 v;
    u8 unk2[0x10FE];
} PlayerRoom;

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A073[];
extern EnemyRowByte D_00760633[];
extern u8 gEnemySetTimer[];    /* by set: 0xFF once its time to come back is there */
extern u8 gRoomVariant[];
extern Vec3 D_00750850[];    /* where it goes back to */
extern f32 kGpTwoPi;
extern s32 D_00720940[];    /* by shape: the shadow */
extern s32 D_007209F0[];    /* by shape: the hit shape */
extern BodySphere *D_00720A40[];    /* by shape: the sphere */
extern ShapeRates D_00720210[];    /* by shape */
extern const Vec3 D_0074EC98;    /* from the head to where it holds on */
extern ShapeParts D_00249CF8;    /* by shape: three parts to show or not */
extern const Vec3 D_00720B50;
extern const Tint D_00720B60;
extern PlayerRoom D_47BF12[];
extern PlayerPlace D_00476E08[];

u16 random_number(s32 n);
void Enemy44_PickMotion();
s32 func_0070F8F0();
void func_0070D990();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy_ForgetTargets();
f32 Math_SafeSqrt(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void PointToPoint();
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Geom_PitchAndHeadingTo();
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void Actor_GetPartPosition();
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void Enemy45_SetStep();
void Enemy_StartMotionLayers(Thing *t, s16 id, f32 start, f32 blend);
void func_0057CD80(Thing *t, s16 id, s8 track, f32 start, f32 blend);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint);

void Crow_StartDiveAtTarget(ActorF2 *o);
void Enemy_StartDiveAtTarget(ActorF2 *o);
void Enemy_StayAtTargetHead(ActorF2 *o);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
void Enemy_StepGoBackToSpot(ActorF2 *o);
void Enemy16_SetStepTimer(ActorF2 *o);
void Enemy45_GoOnWithMotion(ActorF2 *o, s32 motion, s8 whole);
void Enemy45_StepComeBack(ActorF2 *o);
void Enemy_SpawnStepDustAtFrame(s32 frame, ActorF2 *o, f32 scale, f32 speed);
s32 Actor_IsPlayerInClearLine(ActorF2 *o, u8 n);

#endif
