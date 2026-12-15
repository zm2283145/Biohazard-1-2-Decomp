/* FILE 2 ONLY | online > game session > keeping players in step > enemy_messages_f2.c */
/* Turning, timers and which machine runs an enemy online. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"
#include "motionm.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "actor_f2.h"

void func_00617370(s32 frame, void *t, s32 bit, f32 speed);
extern u8 D_0071A004[];
void clear_work_byte45_bit20_candidate(u8 *w);
s32 func_00615CB0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* The short message record at D_0071A000: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad0[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
    s16 more[4]; /* 0x0C */
} ShortMsg;

/* The short message record read with two action bytes at 4 and two halfwords at 6. */
typedef struct {
    u8 pad00[4];
    u8 act[2]; /* 0x04 */
    s16 half[2]; /* 0x06 */
} ShortMsgPair;

/* The tail of the short message record from 0xE, read as four bytes or as four halfwords. */
typedef struct {
    u8 pad00[0xE];
    u8 b[4]; /* 0x0E */
} MsgTailBytes;

typedef struct {
    u8 pad00[0xE];
    s16 h[4]; /* 0x0E */
} MsgTailHalves;

/* A message carrying a position as three halfwords, a heading and two action bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    s16 extra; /* 0x0A */
    u8 act0; /* 0x0C */
    u8 act1; /* 0x0D */
    u8 rest[1]; /* 0x0E */
} MsgPos;

/* A message that starts a player-bound actor: a position, a heading, a block of compact words from 0xA and the action
   bytes from 0x12. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[2];
    s16 yaw; /* 0x08 */
    u8 words[8]; /* 0x0A */
    u8 act0; /* 0x12 */
    u8 act1; /* 0x13 */
    u8 unk14; /* 0x14 */
    u8 player; /* 0x15 */
} MsgBound;

/* A message that starts an actor in action 3: a position, a heading, its health and the actor's bytes. */
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 pad06[4];
    s16 yaw; /* 0x0A */
    s16 hp; /* 0x0C */
    s16 unk0E; /* 0x0E */
    u8 act1; /* 0x10 */
    u8 pad11;
    u8 b12; /* 0x12 */
    u8 b13; /* 0x13 */
    u8 b14; /* 0x14 */
    u8 b15; /* 0x15 */
    u8 b16; /* 0x16 */
    u8 b17; /* 0x17 */
    u8 b18; /* 0x18 */
    u8 flag; /* 0x19 */
} MsgAct3;

/* A short message as it arrives: four action bytes and four halfwords at 4 (the last two overlap the packed values,
   which start at 8). */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 half[4]; /* 0x04 */
} ShortMsgIn;

/* A message as it arrives: four action bytes, two halfwords at 4, four at 8 and two bytes at 0x10. */
typedef struct {
    u8 act[4]; /* 0x00 */
    s16 pair[2]; /* 0x04 */
    s16 more[4]; /* 0x08 */
    u8 unk10; /* 0x10 */
    u8 unk11; /* 0x11 */
} MsgIn;

extern ShortMsg D_0071A000;
extern u8 D_0071A008[];
extern u8 D_00760607[];
extern u8 D_00760609[];
extern u8 D_0076060A[];
extern u8 D_0071A00B[];
extern u8 D_0071A00C[];
extern s16 D_0071A00E[];
extern u8 D_00760610[];
extern u8 D_00760611[];
extern u8 D_00760612[];
extern u8 D_00760613[];
extern u8 D_00760618[];
extern u8 D_00760619[];
extern u8 D_0076061A[];
extern u8 D_0076061B[];
extern u8 D_0076061C[];
extern u8 D_0076061D[];
extern u8 D_00760614[];
extern u8 D_00760616[];
extern u8 D_00760617[];
extern u8 D_00760615[];
extern DrawObjFull D_00476DD0[];
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
u8 *append_low_order_integer_bits(s32 value, u8 *p, s8 bit, s32 width, s8 *outBit);
ActorF2 *func_006EFE00(NetRecord *rec);
void func_006EFF00(ActorF2 *a, s32 b);
void func_0057D4E0(ActorF2 *a, NetRecord *rec);
void Nav_GetNodePos(f32 *out, s32 node);
void func_006F04C0(ActorF2 *a, u8 *out);
void restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(ActorF2 *a, u16 *words);
u8 *decode_three_signed18bit_xyz_fields_to_integer_words_candidate(s32 *out, u8 *src, s32 mode, s8 *flag);
u8 *func_006F0310(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);
u8 *func_006F03B0(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);

/* An actor's creation message as received from the network. */
typedef struct ActorMsg {
    u8 act[4]; /* 0x00 */
    s16 unk4[2]; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC; /* 0x0C */
} ActorMsg;
extern Npc D_003E8230[];

/* Tells whether the point is within `range` of the actor on the ground plane (X and Z). */
s8 func_00615C30(f32 *a, f32 *b, f32 range) {
    f32 dx = a[0] - b[0];
    f32 dz = a[2] - b[2];

    return func_00341860(dx * dx + dz * dz) <= range;
}

/* Motion events of things of kind 0x20: the sounds, attacks and camera shakes of each motion as its listed frames
   pass. */
void func_00615E80(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk4 != 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0x35, 3, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9A, t, 0x35, 3, speed);
        }
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        break;
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9D, t, 0, 2, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0, 2, speed);
        func_00617370(0x1A, t, 0, speed);
        func_00617370(0x38, t, 0, speed);
        func_00617370(0x74, t, 0, speed);
        func_00617370(0x7A, t, 0, speed);
        func_00617370(0xA8, t, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        break;
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC2, t, 0, 2, speed);
        func_00617370(1, t, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBC, t, 0, 2, speed);
        func_00617370(0x10, t, 0, speed);
        func_00617370(0x3E, t, 0, speed);
        func_00617370(0x4C, t, 0, speed);
        func_00617370(0x6E, t, 0, speed);
        func_00617370(0x82, t, 0, speed);
        func_00617370(0xAC, t, 0, speed);
        func_00617370(0xBC, t, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        func_00617370(4, t, 1, speed);
        func_00617370(0xE, t, 1, speed);
        func_00617370(0x1E, t, 1, speed);
        func_00617370(0x28, t, 1, speed);
        break;
    case 0x98:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0x35, 3, speed);
        func_00617370(0xE, t, 1, speed);
        func_00617370(0x18, t, 1, speed);
        func_00617370(0x20, t, 1, speed);
        func_00617370(0x2E, t, 1, speed);
        func_00617370(0x46, t, 1, speed);
        func_00617370(0x5E, t, 1, speed);
        break;
    case 0x99:
    case 0x9A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0x35, 3, speed);
        func_00617370(0x1E, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x3C, t, 0, speed);
        func_00617370(0x4A, t, 0, speed);
        func_00617370(0x60, t, 0, speed);
        func_00617370(0x78, t, 0, speed);
        func_00617370(0x8C, t, 0, speed);
        break;
    case 0x9B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xEA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x13A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x168, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x178, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x192, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC0, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x150, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19E, t, 0x35, 3, speed);
        func_00617370(0x126, t, 0, speed);
        func_00617370(0x19E, t, 0, speed);
        break;
    case 0x9D:
    case 0x9E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 0, 2, speed);
        func_00617370(0x18, t, 0, speed);
        func_00617370(0x26, t, 0, speed);
        func_00617370(0x3A, t, 0, speed);
        func_00617370(0x3C, t, 0, speed);
        func_00617370(0x56, t, 0, speed);
        func_00617370(0x5E, t, 0, speed);
        func_00617370(0x7C, t, 0, speed);
        func_00617370(0x7E, t, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC2, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD0, t, 0, 2, speed);
        func_00617370(0x28, t, 2, speed);
        func_00617370(0x34, t, 2, speed);
        func_00617370(0x4A, t, 2, speed);
        func_00617370(0x5A, t, 2, speed);
        func_00617370(0x74, t, 2, speed);
        func_00617370(0x9C, t, 2, speed);
        func_00617370(0xBA, t, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x26, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3A, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 0, 0xBD, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x62, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xBD, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0, 2, speed);
        func_00617370(0x5E, t, 2, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x62, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 2, 0, speed);
        if (t->unk4 == 1) {
            func_00617370(0x70, t, 3, speed);
        } else {
            func_00617370(0x70, t, 2, speed);
        }
        break;
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 2, 0, speed);
        func_00617370(0x48, t, 2, speed);
        break;
    case 0xDC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDC, t, 0, 2, speed);
        func_00617370(0x12, t, 0, speed);
        func_00617370(0x1C, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x34, t, 0, speed);
        func_00617370(0x9A, t, 0, speed);
        func_00617370(0xB2, t, 0, speed);
        func_00617370(0xDC, t, 0, speed);
        break;
    case 0xDD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0x30, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 0, 2, speed);
        func_00617370(2, t, 1, speed);
        break;
    case 0xDE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB8, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xCA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xEA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x104, t, 0, 2, speed);
        func_00617370(0x12, t, 0, speed);
        func_00617370(0x1C, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x34, t, 0, speed);
        func_00617370(0xB2, t, 0, speed);
        func_00617370(0xCA, t, 0, speed);
        func_00617370(0xEA, t, 0, speed);
        func_00617370(0x104, t, 0, speed);
        break;
    case 0xE0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0x30, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0, 2, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x32, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 4, 0, speed);
        func_00617370(0x9E, t, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8A, t, 0x35, 3, speed);
        break;
    }
}

/* Counts a hit by player p[0] on the enemy set record a; returns 0. */
s32 func_006E9AA0(void *a, u8 *p) {
    func_00615CB0(a, 1, 0, p[0], 0xFF, 0xFF);
    return 0;
}

/* Copies the actor's position and heading into a network record and the shared message, its first four scores (0xC00)
   into the message and its timer, step and bytes at 0xD39, 0xCB7, 0xD3B and 0xD3C into the shared bytes. */
void func_006EA670(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    for (i = 0; i < 4; i++) {
        D_0071A000.more[i] = a->unkC00[i];
    }
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_00760616 = a->unkE;
    D_00760618[0] = a->act[1];
    D_00760619[0] = a->unkD39;
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unkD3B;
    D_0076061C[0] = a->unkD3C;
}

/* Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading
   likewise, its first four scores (0xC00) into the message tail and its step and byte 0xC43 into two shared bytes. */
void func_006EAD50(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailHalves *)&D_0071A000)->h[i] = a->unkC00[i];
    }
    D_00760616[0] = a->act[1];
    D_00760617[0] = a->unkC43;
}

/* Copies the actor's action bytes and two halfword groups into the shared message record, then its target (with bit
   0x80 for an NPC) into that record and the network record. */
void func_006EB050(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;

    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
        D_0071A000.more[i] = a->unkC00[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = (&a->unkC)[j];
    }
    D_00760615[0] = rec->unk45;
    D_00760614[0] = a->unkC43;
    if (a->unkC42 == 1) {
        D_00760614[0] |= 0x80;
    }
    rec->unk7 = D_00760614[0];
}

/* Takes a free actor for a network record and fills its action bytes and halfwords from the message, then starts it
   from the message's byte 0x10. Returns the actor or NULL. */
ActorF2 *func_006EB120(NetRecord *rec, MsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;

    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
        a->unkC00[i] = src->more[i];
    }
    for (j = 0; j < 2; j++) {
        (&a->unkC)[j] = src->pair[j];
    }
    rec->unk7 = src->unk10;
    rec->unk45 = src->unk11;
    func_006EFF00(a, src->unk10);
    return a;
}

/* Copies the actor's action bytes and two halfwords into the shared message record, then packs two groups of its values
   after it. */
void func_006EB1F0(ActorF2 *a) {
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        D_0071A000.half[j] = (&a->unkC)[j];
    }
    end = 0;
    next = func_006F0310(a, D_0071A00C, 0, &end, 0, 4);
    func_006F0310(a, next, end, &end, 1, 6);
}

/* Takes a free actor and fills its action bytes and halfwords from the message, then unpacks two groups of values that
   follow it. Returns the actor or NULL. */
ActorF2 *func_006EB2C0(NetRecord *rec, ShortMsgIn *src) {
    ActorF2 *a;
    u16 i;
    u16 j;
    u8 *next;
    s8 end;

    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src->act[i];
    }
    /* @bug: copies four halfwords where the sender writes two; the last two are packed values. */
    for (j = 0; j < 4; j++) {
        (&a->unkC)[j] = src->half[j];
    }
    end = 0;
    next = func_006F03B0(a, (u8 *)src + 8, 0, &end, 0, 4);
    func_006F03B0(a, next, end, &end, 1, 6);
    return a;
}

/* Copies the actor's goal (0xC60) as integers and its byte at 0xC48 into a network record and the shared message. */
void func_006EB630(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->unkC60[0];
    rec->unk14 = (s32)a->unkC60[1];
    rec->unk18 = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
}

/* Copies the actor's heading and health into a network record, and with its action bytes, two timers and the record's
   byte 0x45 into the shared message. */
void func_006EBC80(ActorF2 *a, NetRecord *rec) {
    u16 i;

    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    for (i = 0; i < 4; i++) {
        D_0071A000.act[i] = a->act[i];
    }
    for (i = 0; i < 2; i++) {
        D_0071A000.half[i] = (&a->unkC)[i];
    }
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->unk540;
    D_00760610[0] = rec->unk45;
}

/* Creates the actor for a network message, with the message's heading, health, action bytes and two timers, and returns
   it (NULL when none is free). */
ActorF2 *func_006EBD20(NetRecord *rec, ActorMsg *msg) {
    ActorF2 *a;
    u16 i;

    rec->unkC = msg->unk8;
    rec->unk1C = msg->unkA;
    rec->unk45 = msg->unkC;
    a = func_006EFE00(rec);
    if (a == NULL) {
        return NULL;
    }
    a->rot[1] = msg->unk8;
    a->unk540 = msg->unkA;
    for (i = 0; i < 4; i++) {
        a->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        (&a->unkC)[i] = msg->unk4[i];
    }
    return a;
}

/* Takes a free actor for a network record and fills its action bytes, heading and position from the message; for a
   record of type 1 it also keeps the position at 0xD60. Returns the actor or NULL. */
ActorF2 *func_006EBE40(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;
    u16 i;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 6, 0, &end);
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        a->act[i] = src[i];
    }
    a->rot[1] = *(s16 *)(src + 4);
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    switch (rec->type) {
    case 1:
        *(Vec3 *)((ActorAltF2 *)a)->unkD60 = *(Vec3 *)a->pos;
        break;
    }
    return a;
}

/* Like func_006ED9F0 for a message that also carries a byte at 0xB (kept in the record's byte 0x40). */
ActorF2 *func_006EBF20(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 4, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk40 = src[0xB];
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Copies the actor's two action bytes and two halfwords into the message, its heading and byte 0xB36 into the shared
   bytes, encodes its position into D_0071A00C with the byte at 0xB37 after it, and names its target (with 0x80 when
   it is an NPC) in the shared bytes and the network record. */
void func_006ED330(ActorF2 *a, NetRecord *rec) {
    u16 i;
    u16 j;
    s8 end;
    u8 *next;
    ActorF2 *target;

    for (i = 0; i < 2; i++) {
        ((ShortMsgPair *)&D_0071A000)->act[i] = a->act[i];
    }
    for (j = 0; j < 2; j++) {
        ((ShortMsgPair *)&D_0071A000)->half[j] = (&a->unkC)[j];
    }
    *(s16 *)D_0076060A = a->rot[1];
    D_00760614[0] = a->unkB36;
    end = 0;
    next = encode_float_xyz(a->pos, D_0071A00C, 0, &end);
    append_low_order_integer_bits(a->unkB37, next, end, 2, &end);
    D_00760615[0] = a->unkC43;
    target = a->target;
    if (target != NULL && target->type == 1) {
        D_00760615[0] |= 0x80;
    }
    rec->unk7 = D_00760615[0];
}

/* Reads a position from the message into a network record, keeps the message's two bytes as the record's bytes 0x22
   and 0x24, takes a free actor, puts it at that position in room variant src[0] and starts it. Returns the actor or
   NULL. */
ActorF2 *func_006ED5F0(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 2, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Like func_006ED5F0 for a message that carries a halfword at 2 (kept in the record's halfword at 0x3E) and the
   position from byte 4. */
ActorF2 *func_006ED9F0(NetRecord *rec, u8 *src) {
    s8 end;
    s32 pos[3];
    ActorF2 *a;

    end = 0;
    decode_three_signed18bit_xyz_fields_to_integer_words_candidate(pos, src + 4, 0, &end);
    rec->unk10 = pos[0];
    rec->unk14 = pos[1];
    rec->unk18 = pos[2];
    rec->unk22 = src[0];
    rec->unk24 = src[1];
    rec->unk3E = *(s16 *)(src + 2);
    rec->unk39 = 0;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = pos[0];
    a->pos[1] = pos[1];
    a->pos[2] = pos[2];
    a->unk1E2 = src[0];
    func_0057D4E0(a, rec);
    return a;
}

/* Copies the actor's position, heading, goal at 0xC60, timer at 0xE, action bytes, node byte and motion id into a
   network record and the shared message bytes, and packs the rest with func_006F04C0. */
void func_006EDAE0(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_00760614 = a->rot[1];
    *(s16 *)D_0071A00C = a->unkC60[0];
    D_0071A00E[0] = a->unkC60[1];
    *(s16 *)D_00760610 = a->unkC60[2];
    *(s16 *)D_00760616 = a->unkE;
    D_00760618[0] = a->act[0];
    D_00760619[0] = a->act[1];
    D_0076061A[0] = a->unkCB7;
    D_0076061B[0] = a->unk1F2;
    func_006F04C0(a, D_0076061C);
}

/* Copies the actor's position and heading into a network record and the shared halfwords, its two action bytes into the
   shared bytes, packs the rest with func_006F04C0 and, for kind 0x2B, keeps the halfword at 0xD6E. */
void func_006EDE40(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    func_006F04C0(a, D_00760612);
    if (a->kind == 0x2B) {
        D_0071A00E[0] = ((ActorAltF2 *)a)->unkD6E;
    }
}

/* Takes a free actor for a message that carries a position as halfwords: copies the position and heading to the record
   and the actor, starts the actor from the message's two action bytes and, for kind 0x2B, keeps the message's extra
   halfword at 0xD6E. Returns the actor or NULL. */
ActorF2 *func_006EDF40(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(a, (u16 *)src->rest);
    if (a->kind == 0x2B) {
        ((ActorAltF2 *)a)->unkD6E = src->extra;
    }
    return a;
}

/* Copies the actor's position, heading, health, halfword at 0xC4C, step and the bytes at 0xB37, 0x13E, 0x141 and 0x148
   to 0x14B into the shared message bytes and a network record. */
void func_006EE220(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    D_0076061D[0] = rec->unk45;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    D_0071A00E[0] = a->rot[1];
    D_00760616[0] = a->unk148;
    D_00760617[0] = a->unk149;
    D_00760618[0] = a->unk14A;
    D_00760619[0] = a->unk14B;
    D_0076061A[0] = a->unk141;
    D_0076061C[0] = a->unk13E;
    D_0076061B[0] = a->unkB37;
    D_00760614[0] = a->act[1];
    *(s16 *)D_00760610 = a->unk540;
    *(s16 *)D_00760612 = a->unkC4C;
}

/* Takes a free actor for a message that starts action 3: copies the position, heading and health to the record and the
   actor, starts it in action 3 and copies the message's bytes into the actor. Returns the actor or NULL. */
ActorF2 *func_006EE350(NetRecord *rec, MsgAct3 *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    rec->unk1C = src->hp;
    rec->unk45 = src->flag;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->unk115 |= 1;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unk540 = src->hp;
    a->act[0] = 3;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unk148 = src->b12;
    a->unk149 = src->b13;
    a->unk14A = src->b14;
    a->unk14B = src->b15;
    a->unk141 = src->b16;
    a->unk13E = src->b18;
    a->unkB37 = src->b17;
    a->unkC4C = src->unk0E;
    return a;
}

/* Same record copy as func_006EF040, for another kind. */
void func_006EE470(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = a->unk540;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
    D_0071A00B[0] = a->unkB37;
}

/* Copies the actor's position and heading into a network record and the shared halfwords, with its timer at 0x12, its
   two action bytes and the route node byte at 0xCB7 into the shared bytes, and for kind 0x2B the byte at 0xD3A. */
void func_006EE890(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    D_0071A00E[0] = a->unk12;
    D_00760610[0] = a->act[0];
    D_00760611[0] = a->act[1];
    D_00760612[0] = a->unkCB7;
    if (a->kind == 0x2B) {
        D_00760613[0] = a->unkD3A;
    }
}

/* Takes a free actor for a message that carries a position as halfwords and a route node at 0xE: copies the position
   and heading, takes the node's position as the actor's goal at 0xC60, and starts the actor from the message's two
   action bytes; for kind 0x2B it also keeps the byte at 0xF. Returns the actor or NULL. */
ActorF2 *func_006EE980(NetRecord *rec, MsgPos *src) {
    ActorF2 *a;

    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unk12 = src->extra;
    a->unkCB7 = src->rest[0];
    Nav_GetNodePos(a->unkC60, a->unkCB7);
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->kind == 0x2B) {
        a->unkD39 = src->rest[1];
    }
    return a;
}

/* Copies the actor's position as integers into a network record and the shared halfwords at D_0071A004, its heading and
   health likewise, and its four action bytes into the message tail. */
void func_006EEB60(ActorF2 *a, NetRecord *rec) {
    s16 i;

    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = (s32)a->pos[0];
    D_0071A006[0] = (s32)a->pos[1];
    *(s16 *)D_0071A008 = (s32)a->pos[2];
    *(s16 *)D_0071A00C = a->rot[1];
    for (i = 0; i < 4; i++) {
        ((MsgTailBytes *)&D_0071A000)->b[i] = a->act[i];
    }
}

/* Copies the actor's position as integers, its heading and its health into a network record, and the health and seven
   bytes (0xB37, 0x13E, 0x141, 0x148 to 0x14B) into the shared message. */
void func_006EF040(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    rec->unk1C = a->unk540;
    *(s16 *)D_0071A004 = a->unk540;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
    D_0071A00B[0] = a->unkB37;
}

/* Copies the actor's position and heading into a network record, sets the health of both to -1, marks the record's byte
   0x45 and copies the actor's step and its bytes at 0xB37, 0x13E, 0x140, 0x141 and 0x148 to 0x14B into the shared
   message bytes. */
void func_006EF170(ActorF2 *a, NetRecord *rec) {
    rec->unk10 = (s32)a->pos[0];
    rec->unk14 = (s32)a->pos[1];
    rec->unk18 = (s32)a->pos[2];
    rec->unkC = a->rot[1];
    a->unk540 = -1;
    rec->unk1C = -1;
    rec->unk45 = 1;
    D_0071A004[0] = a->act[1];
    D_0071A00B[0] = a->unkB37;
    D_0071A005[0] = a->unk140;
    *(u8 *)D_0071A006 = a->unk148;
    D_00760607[0] = a->unk149;
    D_0071A008[0] = a->unk14A;
    D_00760609[0] = a->unk14B;
    D_0076060A[0] = a->unk141;
    D_0071A00C[0] = a->unk13E;
}

/* Takes a free actor for a message that starts a player-bound actor: copies the position and heading to the record and
   the actor, starts it from the message's action bytes, binds it to the player the message names and restores its score
   rows from the message. Returns the actor or NULL. */
ActorF2 *func_006EFA50(NetRecord *rec, MsgBound *src) {
    ActorF2 *a;

    if ((a = func_006EFE00(rec)) == NULL) {
        return NULL;
    }
    rec->unk10 = src->x;
    rec->unk14 = src->y;
    rec->unk18 = src->z;
    rec->unkC = src->yaw;
    a->pos[0] = src->x;
    a->pos[1] = src->y;
    a->pos[2] = src->z;
    a->rot[1] = src->yaw;
    a->unkD8B = src->unk14;
    a->act[0] = src->act0;
    a->act[1] = src->act1;
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkC42 = 0;
    a->unkC43 = src->player;
    a->target = &D_00476DD0[a->unkC43];
    restore_sparse_target_score_rows_from_four_compact_rank_words_candidate(a, (u16 *)src->words);
    return a;
}

/* Keeps the work record's byte 0x45 and the actor's byte unkC26, then clears bit 0x20 of the record's byte 0x45. */
void func_006EFB60(Thing *t, u8 *w) {
    D_0071A005[0] = w[0x45];
    D_0071A004[0] = t->unkC26;
    clear_work_byte45_bit20_candidate(w);
}

/* Takes a free actor for a network record, unless it is already in action 4, and starts it in action 4 with the step
   and the bytes from the message. Returns the actor or NULL. */
ActorF2 *func_006EFC20(NetRecord *rec, u8 *src) {
    ActorF2 *a = func_006EFE00(rec);

    if (a == NULL) {
        return NULL;
    }
    if (a->act[0] == 4) {
        return a;
    }
    rec->unk1C = -1;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->act[0] = 4;
    a->act[1] = src[0];
    a->act[2] = 0;
    a->act[3] = 0;
    a->unkB37 = src[7];
    a->unk140 = src[1];
    a->unk148 = src[2];
    a->unk149 = src[3];
    a->unk14A = src[4];
    a->unk14B = src[5];
    a->unk141 = src[6];
    a->unk13E = src[8];
    a->unk540 = -1;
    return a;
}

/* Like func_006EB630, and also copies the actor's second action byte to the shared bytes at D_0071A00C. */
void func_006EFCF0(ActorF2 *a, NetRecord *rec) {
    s8 end;

    rec->unk10 = (s32)a->unkC60[0];
    rec->unk14 = (s32)a->unkC60[1];
    rec->unk18 = (s32)a->unkC60[2];
    rec->unk2A = a->unkC48;
    D_0071A00B[0] = a->unkC48;
    end = 0;
    encode_float_xyz(a->unkC60, D_0071A004, 0, &end);
    D_0071A00C[0] = a->act[1];
}

/* Sets the actor's target: player id & 3 or, when bit 0x80 of the id is set, one of the ten NPCs. */
void func_006EFF00(ActorF2 *a, s32 slot) {
    s32 id = slot & 0xFF;

    a->unkC43 = id & ~0x80;
    if (id & 0x80) {
        a->unkC42 = 1;
        a->target = &D_003E8230[a->unkC43 % 10];
    } else {
        a->unkC42 = 0;
        a->target = &D_00476DD0[a->unkC43 & 3];
    }
}
