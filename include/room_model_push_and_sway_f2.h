/* FILE 2 ONLY | include > room_model_push_and_sway_f2.h */
#ifndef ROOM_MODEL_PUSH_AND_SWAY_F2_H
#define ROOM_MODEL_PUSH_AND_SWAY_F2_H

#include "common.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* The model of a thing of the room. */
typedef struct {
    u8 unk0;
    u8 visible;         /* 0x01 */
    u8 unk2[3];
    u8 dir;             /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[0x1E7];
    Vec3 drawnAt;       /* 0x1F0 */
    u8 unk1FC[4];
    Vec3 at;            /* 0x200 */
    u8 unk20C[0x30];
    s32 flags;          /* 0x23C */
    u8 slot;            /* 0x240 */
} PushedModel;

extern DrawObjFull gPlayers[];
extern PlayerWord D_47C8E8[];
extern u8 gOptionsHalfRate[];
extern RoomModelMats D_00470090;
extern RoomObjRec gRoomObjects[];
extern u32 D_0024AFCC;    /* how many players there are */
extern f32 D_00729410[];    /* by character */
extern PlayerByte D_47BD33[];
extern PlayerByte D_47C9F0[];
extern s8 D_0024B1A0;
extern SwayKey *D_0024A3B4;

s32 get_session_mode_byte(void);
void request_bank2_sound_remapped();
s32 Task_Free();
void bind_model_slot_to_external_pose_and_copy_current_pose();
u8 Grid_GetPushSoundF2(u8 a);
void request_bank2_sound_unremapped();
void publish_room_grid_object_center();
void RoomObj_GetAreaCorners();
void Char_SendOwnState();
void build_room_grid_object_pair_of_offset_quads_candidate();
void build_grid_object_quad();
void unbind_model_slot_and_clear_external_pose_pointer();

void RoomModel_UpdatePushed(PushedModel *t);
void RoomModel_StepPushed(ActorF2 *t, RoomObjRec *s);
void animate_y_translation_child_second_copy(SwayTask *t);

#endif
