#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > paired_grab_f1.h */
#ifndef PAIRED_GRAB_F1_H
#define PAIRED_GRAB_F1_H

#include "common.h"
#include "ver.h"
#include "model.h"
#include "motion_ref.h"
#include "object.h"
#include "thing.h"
#include "actor_step.h"

typedef struct {
    f32 v[3];
} PairedGrabVec3;

typedef struct {
    u8 pad0[0x30];
    f32 x;                  /* 0x30 */
    f32 y;                  /* 0x34 */
    f32 z;                  /* 0x38 */
} GrabJointPosView;

typedef struct {
    u8 pad0[ENM(0xC26)];
    u8 targetSlot;          /* 0xC26 */
} EnemyGrabSlotView;

typedef struct {
    u8 pad0[1];
    u8 active1;             /* 0x001 */
    u8 pad2[0x30];
    u8 hitOffTimer;         /* 0x032 */
    u8 pad33[0x1D];
    f32 mtx[4][4];          /* 0x050 */
    u8 pad90[0x38];
    f32 recoilY;            /* 0x0C8 */
    u8 padCC[8];
    f32 recoilStepY;        /* 0x0D4 */
    u8 padD8[8];
    f32 recoilCurY;         /* 0x0E0 */
    u8 padE4[0x31];
    u8 contactFlags;        /* 0x115 */
    u8 pad116[0x32];
    u8 grabReqType;         /* 0x148 */
    u8 grabReqSlot;         /* 0x149 */
    u8 pad14A[0x3A];
    f32 floorY;             /* 0x184 */
    u8 pad188[0x5C];
    f32 track0Frame;        /* 0x1E4 */
    f32 track0Speed;        /* 0x1E8 */
    f32 track0End;          /* 0x1EC */
    u8 pad1F0[8];
    f32 blendWeight;        /* 0x1F8 */
    u8 pad1FC[0x2DC];
    f32 prevPos[3];         /* 0x4D8 */
    f32 vel[3];             /* 0x4E4 */
    u8 pad4F0[0x54];
    s16 hp;                 /* 0x544 */
    s16 maxHp;              /* 0x546 */
    s16 hurtFlags;          /* 0x548 */
    u16 moveFlags;          /* 0x54A */
    u8 pad54C[3];
    u8 grabLock;            /* 0x54F */
    u8 pad550[0x5CC];
#ifdef VERSION_F1_PAL
    u8 padToPartner[0x18];
#endif
    u8 grabActive;          /* 0xB1C / 0xB34 */
    u8 grabEnemySet;        /* 0xB1D / 0xB35 */
    u8 grabSignal;          /* 0xB1E / 0xB36 */
    u8 grabDir;             /* 0xB1F / 0xB37 */
    u8 grabResponseKind;    /* 0xB20 / 0xB38 */
    u8 padB21[1];
    s16 grabTimer;          /* 0xB22 / 0xB3A */
    void *grabPartner;      /* 0xB24 / 0xB3C */
    PairedGrabVec3 partnerOfs; /* 0xB28 / 0xB40 */
    u8 padToFx[CHR(0xB90) - CHR(0xB34)];
    s32 grabFxTimer;        /* 0xB90 / 0xBA8 */
    f32 grabFxRate;         /* 0xB94 / 0xBAC */
    u8 charId;              /* 0xB98 / 0xBB0 */
    u8 sex;                 /* 0xB99 / 0xBB1 */
    u8 padToSub[CHR(0xB9F) - (CHR(0xB99) + 1)];
    u8 grabSubFlag;         /* 0xB9F / 0xBB7 */
    u32 netStatusFlags;     /* 0xBA0 / 0xBB8 */
    u8 padToEase[CHR(0xC34) - (CHR(0xBA0) + 4)];
    PairedGrabVec3 easeGoalPos;  /* 0xC34 / 0xC44 */
    PairedGrabVec3 easeStartPos; /* 0xC40 / 0xC50 */
    s16 easeGoalYaw;        /* 0xC4C / 0xC5C */
    s16 easeStepYaw;        /* 0xC4E / 0xC5E */
    u8 padToExp[CHR(0xCF4) - (CHR(0xC4E) + 2)];
    PairedGrabVec3 grabExportOfs;/* 0xCF4 / 0xD04 */
    u8 padToInit[CHR(0xD10) - (CHR(0xCF4) + 12)];
    u8 grabInitFlag;        /* 0xD10 / 0xD20 */
} CharPairedGrabView;

extern Thing gEnemyPool[];
extern MotRef D_006DD1E0[];
extern MotRef D_006DD340[];
extern MotRef D_006DD440[];
extern MotRef D_006DD410[];
extern MotRef D_006DD460[];
extern MotRef D_006DD4A0[];
extern MotRef D_006DD4C0[];
extern MotRef D_006DD530[];
extern MotRef D_006DD590[];
extern MotRef D_006DD5E0[];
extern MotRef D_006DD610[];
extern MotRef D_006DD6F0[];
extern MotRef D_006DD7B0[];
extern MotRef D_006DD830[];
extern Vec3 D_006DD910[];
extern f32 D_00239DD0;
extern f32 D_0023AC8C;
extern s32 D_0023AC90;
extern f32 D_0023AC94;

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
/* match: callers evaluate (o, start, blend, ref) before passing ref in $a1 and floats in $f12/$f13. */
typedef void CharStartMotionRefFn(DrawObjFull *o, f32 a, f32 b, MotRef *m);
extern CharStartMotionRefFn Char_StartMotionRef;
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w);
void Char_TakeHitByKind(DrawObjFull *o, u8 kind);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_PickEndAction(DrawObjFull *o, s32 step);
void Char_KnockDown(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
s32 Enemy_HasActionTwoFlag();
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 track, f32 frame, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
    DrawObjFull *o, f32 speed, f32 w);
s16 Licker_GetFacingAngle();
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void transform_local_offset_by_actor_yaw(DrawObjFull *o, f32 *out, f32 *local);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
typedef struct SndOwner SndOwner;
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

#endif

#else
#ifndef PAIRED_GRAB_F1_H
#define PAIRED_GRAB_F1_H

#include "common.h"
#include "ver.h"
#include "model.h"
#include "motion_ref.h"
#include "object.h"
#include "thing.h"
#include "actor_step.h"

typedef struct {
    f32 v[3];
} PairedGrabVec3;

typedef struct {
    u8 pad0[0x30];
    f32 x;                  /* 0x30 */
    f32 y;                  /* 0x34 */
    f32 z;                  /* 0x38 */
} GrabJointPosView;

typedef struct {
    u8 pad0[ENM(0xC26)];
    u8 targetSlot;          /* 0xC26 */
} EnemyGrabSlotView;

typedef struct {
    u8 pad0[1];
    u8 active1;             /* 0x001 */
    u8 pad2[0x30];
    u8 hitOffTimer;         /* 0x032 */
    u8 pad33[0x1D];
    f32 mtx[4][4];          /* 0x050 */
    u8 pad90[0x38];
    f32 recoilY;            /* 0x0C8 */
    u8 padCC[8];
    f32 recoilStepY;        /* 0x0D4 */
    u8 padD8[8];
    f32 recoilCurY;         /* 0x0E0 */
    u8 padE4[0x31];
    u8 contactFlags;        /* 0x115 */
    u8 pad116[0x32];
    u8 grabReqType;         /* 0x148 */
    u8 grabReqSlot;         /* 0x149 */
    u8 pad14A[0x3A];
    f32 floorY;             /* 0x184 */
    u8 pad188[0x5C];
    f32 track0Frame;        /* 0x1E4 */
    f32 track0Speed;        /* 0x1E8 */
    f32 track0End;          /* 0x1EC */
    u8 pad1F0[8];
    f32 blendWeight;        /* 0x1F8 */
    u8 pad1FC[0x2DC];
    f32 prevPos[3];         /* 0x4D8 */
    f32 vel[3];             /* 0x4E4 */
    u8 pad4F0[0x54];
    s16 hp;                 /* 0x544 */
    s16 maxHp;              /* 0x546 */
    s16 hurtFlags;          /* 0x548 */
    u16 moveFlags;          /* 0x54A */
    u8 pad54C[3];
    u8 grabLock;            /* 0x54F */
    u8 pad550[0x5CC];
#ifdef VERSION_F1_PAL
    u8 padToPartner[0x18];
#endif
    u8 grabActive;          /* 0xB1C / 0xB34 */
    u8 grabEnemySet;        /* 0xB1D / 0xB35 */
    u8 grabSignal;          /* 0xB1E / 0xB36 */
    u8 grabDir;             /* 0xB1F / 0xB37 */
    u8 grabResponseKind;    /* 0xB20 / 0xB38 */
    u8 padB21[1];
    s16 grabTimer;          /* 0xB22 / 0xB3A */
    void *grabPartner;      /* 0xB24 / 0xB3C */
    PairedGrabVec3 partnerOfs; /* 0xB28 / 0xB40 */
    u8 padToFx[CHR(0xB90) - CHR(0xB34)];
    s32 grabFxTimer;        /* 0xB90 / 0xBA8 */
    f32 grabFxRate;         /* 0xB94 / 0xBAC */
    u8 charId;              /* 0xB98 / 0xBB0 */
    u8 sex;                 /* 0xB99 / 0xBB1 */
    u8 padToSub[CHR(0xB9F) - (CHR(0xB99) + 1)];
    u8 grabSubFlag;         /* 0xB9F / 0xBB7 */
    u32 netStatusFlags;     /* 0xBA0 / 0xBB8 */
    u8 padToEase[CHR(0xC34) - (CHR(0xBA0) + 4)];
    PairedGrabVec3 easeGoalPos;  /* 0xC34 / 0xC44 */
    PairedGrabVec3 easeStartPos; /* 0xC40 / 0xC50 */
    s16 easeGoalYaw;        /* 0xC4C / 0xC5C */
    s16 easeStepYaw;        /* 0xC4E / 0xC5E */
    u8 padToExp[CHR(0xCF4) - (CHR(0xC4E) + 2)];
    PairedGrabVec3 grabExportOfs;/* 0xCF4 / 0xD04 */
    u8 padToInit[CHR(0xD10) - (CHR(0xCF4) + 12)];
    u8 grabInitFlag;        /* 0xD10 / 0xD20 */
} CharPairedGrabView;

extern Thing gEnemyPool[];
extern MotRef D_006DD1E0[];
extern MotRef D_006DD340[];
extern MotRef D_006DD440[];
extern MotRef D_006DD410[];
extern MotRef D_006DD460[];
extern MotRef D_006DD4A0[];
extern MotRef D_006DD4C0[];
extern MotRef D_006DD530[];
extern MotRef D_006DD590[];
extern MotRef D_006DD5E0[];
extern MotRef D_006DD610[];
extern MotRef D_006DD6F0[];
extern MotRef D_006DD7B0[];
extern MotRef D_006DD830[];
extern Vec3 D_006DD8F8;
extern Vec3 D_006DD8E8;
extern Vec3 D_006DD8D8;
extern Vec3 D_006DD8C8;
extern u8 D_006DD1C0[];
extern MotRef D_006DD7D0[];
extern MotRef D_006DD690[];
extern MotRef D_006DD630[];
extern Vec3 D_006DD910[];
extern f32 D_00239DD0;
extern f32 D_0023AC8C;
extern s32 D_0023AC90;
extern f32 D_0023AC94;

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
/* match: callers evaluate (o, start, blend, ref) before passing ref in $a1 and floats in $f12/$f13. */
typedef void CharStartMotionRefFn(DrawObjFull *o, f32 a, f32 b, MotRef *m);
extern CharStartMotionRefFn Char_StartMotionRef;
void Char_BlendTwoMotions(DrawObjFull *o, void *ref1, void *ref2, f32 w);
void Char_TakeHitByKind(DrawObjFull *o, s32 kind);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_PickEndAction(DrawObjFull *o, s32 step);
void Char_KnockDown(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
u8 Enemy_SavesActionInSet(Thing *t);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 track, f32 frame, f32 speed);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(
    DrawObjFull *o, f32 speed, f32 w);
s16 Licker_GetFacingAngle();
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void transform_local_offset_by_actor_yaw(DrawObjFull *o, f32 *out, f32 *local);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
typedef struct SndOwner SndOwner;
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

void play_footstep_sound(DrawObjFull *o, s32 kind);


typedef struct {
    u8 pad0[ENM(0xBF8)];
    s16 interest[2][10];
    u8 playerSight;
    u8 npcSight;
} EnemyRankInterestView;

typedef struct {
    f32 world[4][4];
    f32 local[4][4];
} GrabBoneMtxPair;

typedef struct {
    u8 pad0[0x820];
    GrabBoneMtxPair *bones[32];
} GrabModelBones;

extern MotRef D_006DD4E0[];
extern MotRef D_006DD710[];
extern MotRef D_006DD760[];

#endif

#endif
