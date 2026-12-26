/* FILE 2 ONLY | include > shots_lights_and_parts_f2.h */
#ifndef SHOTS_LIGHTS_AND_PARTS_F2_H
#define SHOTS_LIGHTS_AND_PARTS_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "shot.h"

/* A glyph in the texture: place and size. */
typedef struct {
    s8 u;
    s8 v;
    s8 w;
    s8 h;
} GlyphCell;

/* The same with bytes from 0 to 255. */
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} GlyphCellU8;

/* A sprite as Sprite2D_DrawTexRectScreen takes it. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    u32 color;          /* 0x08 */
    s16 u0;             /* 0x0C */
    s16 v0;             /* 0x0E */
    s16 u1;             /* 0x10 */
    s16 v1;             /* 0x12 */
} GlyphSprite;

/* Where each glyph is in the texture. */
typedef struct {
    GlyphCell c[13];
} TimerGlyphs;

/* The same for the white glyphs. */
typedef struct {
    GlyphCellU8 c[11];
} WhiteGlyphs;

/* A value for each of the two frames of a flash. */
typedef struct {
    f32 v[2];
} TwoFrames;

/* A light, as far as its power and reach. */
typedef struct {
    u8 unk0[0x30];
    f32 power;          /* 0x30 */
    f32 reach;          /* 0x34 */
} FadeLight;

/* By kind of shot: how it flies and its sound. */
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 sound;           /* 0x02 */
    u8 unk3;
} ShotKind;

/* The room's parts, as far as their matrices. */
typedef struct {
    u8 unk0[0xB20];
    Mat44 mtx[8];
} RoomPartPoses;

/* A part of the room on a hinge. */
typedef struct {
    u8 unk0[4];
    u8 id;              /* 0x04 */
    u8 back;            /* 0x05 */
    u8 part;            /* 0x06 */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[0x27];
    Mat44 mtx;          /* 0x30 */
} HingePart;

extern s16 D_00718860[];    /* x by place */
extern const TimerGlyphs D_00718880;
extern const WhiteGlyphs D_007188C0;
extern s8 D_2497B8[4][2];    /* x and y by place */
extern s16 gFreeShotCount;
extern TwoFrames D_002497E0;    /* the flash's power: 0.05, then 0.005 */
extern TwoFrames D_002497E8;    /* its reach: 300 both frames */
extern ShotKind D_007175C0[];    /* by kind */
extern RoomPartPoses D_00470090;

void flSetRenderState();
s32 Sprite2D_DrawTexRectScreen();
u8 resolve_resource_byte_id_table32(u8 id);
s32 Effect_Free();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 func_00680CA0();
s32 func_0068E550();
s32 Task_Free();
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
Shot *Shot_Alloc();
void Shot_Update();
void func_00341EB0();

struct Shot *Shot_CreateAt(DrawObjFull *owner, Mat44 *m, Vec3 *pos, u8 kind);
void Light_StepTwoFrameFlash(ActorF2 *o);
void Effect_StepFallAndFade(ActorF2 *o);
void RoomPart_TurnQuarter(HingePart *p);
void Timer_DrawGlyph(s8 place, s8 which, u32 color);
void Timer_DrawWhiteGlyph(s8 place, s8 which);

#endif
