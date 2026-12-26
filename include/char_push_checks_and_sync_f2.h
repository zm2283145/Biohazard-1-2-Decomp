/* FILE 2 ONLY | include > char_push_checks_and_sync_f2.h */
#ifndef CHAR_PUSH_CHECKS_AND_SYNC_F2_H
#define CHAR_PUSH_CHECKS_AND_SYNC_F2_H

#include "common.h"
#include "actord.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* A byte of a character (0x1100 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x10FF];
} PlayerByteWide;

/* A character, as far as where it waits. */
typedef struct {
    u8 unk0[0x1028];
    s8 place;
} WaitPlace;

/* A character, as far as the item it uses. */
typedef struct {
    u8 unk0[0x204];
    f32 frame2;         /* 0x204: the frame its second motion is at */
    u8 unk208[0xC88 - 0x208];
    u8 asked;           /* 0xC88 */
    u8 unkC89[6];
    u8 item;            /* 0xC8F */
} ItemUser;

/* A word of a weapon (0x44 bytes). */
typedef struct {
    u32 v;
    u8 unk4[0x40];
} WeaponWord;

extern const char D_00752B48[];    /* "BOX MASTER" */
extern const char D_00752B58[];    /* " " */
extern const char D_00752B60[];    /* "%08x : Box00C: nboCheckObjOshi PLID %02d TYPE %02d %s \n" */
extern const char D_00752BA0[];    /* "%08x : Box00C: nbSendPlayerOther 04 PLID %02d %s\n" */
extern const char D_00752CE0[];    /* "%08x : Box06C: nboCheckObjOshi PLID %02d TYPE %02d %s \n" */
extern const char D_00753370[];    /* "Route Ga Okashii Rashii Desuyo!!" */
extern DrawObjFull gPlayers[];
extern u16 gOptionsRoom[];
extern Vec3 D_00476E08;
extern u32 D_0023BE14;
extern u8 gGamePlayerNo[];
extern PlayerByteWide D_47BD39[];
extern PlayerByteWide D_47C27B[];
extern WeaponWord gWeapons[];

s32 is_session_submode_1_or_2();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void serialize_actor_state_message_candidate();
s32 is_session_offline();
void *create_callback_task();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void activate_actor_animation_track_banks();
void Eff_StepBonePeriodicD0(Obj250L *fxIn);
void start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate();
s8 func_7D70C0(f32 *pos, u16 room, s32 a);
s32 func_7D6770(DrawObjFull *o, f32 *pos, u16 room);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
s32 remove_item_object_for_actor();
s32 printf(const char *fmt, ...);

s32 Char_CheckPushAnswer(DrawObjFull *o);
s32 Char_CheckPushTogether(DrawObjFull *o);
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o);
s32 Char_NeedsPeriodicSync(DrawObjFull *o);
void Char_PlaceInNewRoom(DrawObjFull *o);

extern RoomObjRec gRoomObjects[];
extern const char D_00752C00[];
extern const char D_00752C80[];

s32 Grid_PushWeightOk();
ActorD *func_0060F750();
s32 Char_CheckPushWhileHolding(DrawObjFull *o);
s32 Char_CheckPushWhilePushing(DrawObjFull *o);

#endif
