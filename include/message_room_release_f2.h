#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > message_room_release_f2.h */
#ifndef MESSAGE_ROOM_RELEASE_F2_H
#define MESSAGE_ROOM_RELEASE_F2_H

#include "common.h"
#include "message.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "collection_f2.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "game_game_flow_messages_decls.h"
#include "message_data_decls.h"

/* Where the work memory holds the model of the room list. */
#define ROOM_LIST_MODEL_AT 0x2FF000

typedef struct {
    u8 unk0[0x808];
    void *span;
} MenuModel;

extern u8 D_0048D990[];
extern u8 D_0048CD00[];
extern u8 D_4BEE94[];
extern u8 D_004BEE90[];
extern s16 D_0024AF74;
extern s16 D_0024ADA8;

void release_model_and_node_ownership();
s32 flReleaseMotionSetHandle();
void release_all_motion_handles();

void Msg_ReleaseRoomAndListChars(void);

#endif
#endif
