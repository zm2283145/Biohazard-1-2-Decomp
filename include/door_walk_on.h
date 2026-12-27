#ifndef DOOR_WALK_ON_H
#define DOOR_WALK_ON_H
#include "ver.h"

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} UnalignedVec3;

typedef struct {
    u8 pad0[0x30];
    UnalignedVec3 pos;
    u8 pad3C[0x78 - 0x3C];
    f32 boneZ;
    u8 pad7C[0x124 - 0x7C];
    f32 rootZ;
} ModelRootOffsets;

typedef struct {
    s16 motion;
    s16 pad;
    s16 outMotion;
    u8 pad6[0x1A];
} WeaponRaiseRow;

typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} EnemySlotRow;

typedef struct {
    u8 pad[CHR_VER(0xFDC, 0xFFC)];
    f32 goal[3];
} NpcAimGoal;

extern f32 D_006E78FC[][4];
extern f32 D_00239D30;
extern f32 D_002491B4;
extern void (*D_006DF100[])(DrawObjFull *o);
extern WeaponRaiseRow D_006F17B0[];
extern void *D_006F16F0[][2];
extern void *D_003967EC[][15];
extern EnemySlotRow D_0071A031[];
extern Thing gEnemyPool[];

void plmatMakeLookDir(f32 *m, f32 *dir, f32 *up);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
void announce_own_player_left_room(s32 id);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void Char_StepWalk(DrawObjFull *o);
void Char_UpdateFloor(DrawObjFull *o);
void actor_action_one_states_09_0a_0b(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 alpha, s32 frames);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 sound);
u8 evaluate_curve_matrix(void *model, void *curves, f32 time);
void Geom_PitchAndHeadingTo(s16 *out, f32 *from, f32 *to);
#ifdef VERSION_F2
DrawObjFull *func_0063E0D0(u8 id);
void get_angles_between_bones(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);
#else
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
#endif

#endif
