/* BOTH GAMES | game > game flow > messages > message_data.c */
/* The files and tables of a message that are not playing code: releasing the last message's models, loading its event
   file, finding its camera chunks and telling when every player has seen it to the end. */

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

extern u8 D_00360000[];
extern u8 D_00360001[];
extern u8 D_00360002[];
extern char D_0070A1E0[];
extern char D_0070A210[];
extern u8 *gMsgData;
extern u8 gMsgPlayerAcks[];
extern u8 D_0048BFC2[];
extern u8 D_0048D990[];
extern u8 D_0048CD00[];
extern u8 D_0048C070[];
extern u8 D_0048D994[];
extern u8 D_0048CD04[];
extern u8 D_0048C074[];
void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 func_005C08C0(u8 *p);
void release_asset_key_range_from_pair_table(s32 a);
void release_model_and_node_ownership(void *m);
void flReleaseMotionSetHandle(u16 h);
void release_all_char_motion_families(void);
void release_all_motion_handles(void *p);
extern s32 *D_0023BE88;

/* Releases the NPC and thing models and motions of the last message and clears the pools and effects before the next
   one loads.
   Both games. */
/* match: the motion handle is held in an s32 local so the call argument is masked as in the original. */
void Msg_ReleaseForNext(void) {
    s32 i;
    MsgThing *p;
    s32 h;

    Npcs_ReleaseModels(0);
    release_asset_key_range_from_pair_table(0x10);
    p = D_00360104[0];
    for (i = 0; i < 16; i++, p++) {
        if (p->modelLoaded != 0) {
            release_model_and_node_ownership(p->model);
            h = p->motionHandle;
            if (h != 0) {
                flReleaseMotionSetHandle(h);
            }
        }
    }
    release_all_char_motion_families();
    release_all_motion_handles(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    release_all_motion_handles(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    release_all_motion_handles(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    func_00651040();
    func_00687E90();
    Shot_ResetPool();
    SoundSlot_ResetPool();
    Zone_ResetPool();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    init_in_game_menu();
    Effect_ResetPool();
    Task_ResetPool();
    Job_ClearLargeRecords();
    Char_ClearRequestsAndPushWalls();
    trim_model_part_arena_tail();
    flCompact();
}

/* Loads the message's dm event file for its part (loose or from the archive), ends it with -1 and reads it. Returns 1
   when it cannot be loaded.
   Both games. */
/* match: one local holds both the file size and the load result (kept in s0 across the calls). */
s32 Msg_LoadEventFile(void) {
    char name[0x80];
    s32 n;

    if (D_0023BB98 != 1) {
        gMsgData = gOptions.unk68 + 0x40000;
        memset(name, 0, 0x80);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_0070A1E0, gOptions.scenario, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = flFileLength(name);
            if (gfx_decode_image_dispatch(name, gMsgData, 1, n) == 0) {
                return 1;
            }
        } else {
            sprintf(name, D_0070A210, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = read_room_file(name, gMsgData);
            if (n == 0) {
                return 1;
            }
        }
        *(s32 *)(gMsgData + n) = -1;
    }
    return func_005C08C0(gMsgData);
}

/* Returns the address of record idx in the table D_0023BE88 of 32 length-prefixed records, or 0.
   Both games. */
s32 *Msg_FindCameraChunk(s32 idx) {
    s32 *p = D_0023BE88;
    s32 i;

    for (i = 0; i < 32; i++) {
        s32 n = *p++;

        if (i == idx) {
            return p;
        }
        if (n != 0) {
            p += n / 4;
        }
    }
    return 0;
}

/* Returns 1 when every player has seen the message to its end (offline: when we have).
   Both games. */
s32 Msg_AllSeenToEnd(void) {
    s32 i;
    s32 cnt;
    s32 mask;
    s32 n;

    if (is_session_offline() == 1) {
        if (gMsgPlayerAcks[0] != 0) {
            return 1;
        }
    } else {
        mask = gMsgPlayerAcks[0];
        n = D_0048BFC2[0];
        cnt = 0;
        for (i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cnt++;
            }
        }
        if (cnt == n) {
            return 1;
        }
    }
    return 0;
}

/* Does nothing; called when a message ends in a split-screen or network session.
   File 1 only. */
void Msg_RunNothing(void) {
}
