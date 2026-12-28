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
s32 Msg_ReadEventFile(u8 *p);
void release_asset_key_range_from_pair_table(s32 a);
void release_model_and_node_ownership(void *m);
void flReleaseMotionSetHandle(u16 h);
void release_all_char_motion_families(void);
void release_all_motion_handles(void *p);
extern s32 *D_0023BE88;

char D_0070A1E0[48] = "data/edit/eve/r%03d/dm%02d%02d%c.bin";

char D_0070A210[32] = "dm%02d%02d%c.bin";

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
    return Msg_ReadEventFile(gMsgData);
}

extern void *D_0023BD60;
extern void *D_0023BD70;
extern void *D_0023BD58;
extern void *D_0023BD54;
extern void *D_0023BD5C;
extern void *D_0023BD64;
extern void *D_0023BE8C;
extern void *D_003613B0[][2];
extern void *D_00360E80[][8];
extern void *D_00360AE0[][7];
extern void *D_003612A0[][2];

/* Reads a message's dm event file p: the room it plays in, then each table, as a count and the entries, pointing the
   message's table pointers at them. Returns 1 when the file stops after the effect sets (no light moves or later
   tables), else 0.
   Both games. */
s32 Msg_ReadEventFile(u8 *p) {
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    gMsgWork.room2[0] = ((s32 *)p)[1];
    gMsgWork.room2[1] = ((s32 *)p)[2];
    gMsgWork.room2[2] = ((s32 *)p)[3];
    gMsgWork.count = ((s32 *)p)[8];
    n = ((s32 *)p)[9];
    gMsgWork.unk14 = n;
    p += 0x28;
    D_0023BD60 = p;
    p += (n * 0x10) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            k = *(s32 *)p;
            p += 4;
            D_003613B0[i][j] = p;
            p += (k * 0x38) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gNextMsgCue = (MsgCue *)p;
    p += (n * 0x18) & ~3;
    n = *(s32 *)p;
    gMsgWork.unk2E = n;
    p += 4;
    D_0023BD70 = p;
    p += (n * 0x24) & ~3;
    n = *(s32 *)p;
    p += 4;
    gMsgWork.unk16 = n;
    D_0023BD58 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            k = *(s32 *)p;
            p += 4;
            D_00360E80[i][j] = p;
            p += (k * 0x24) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gMsgWork.unk18 = n;
    D_0023BD54 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            k = *(s32 *)p;
            p += 4;
            D_00360AE0[i][j] = p;
            p += (k * 0x24) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0023BD6C = (MsgAction *)p;
    gMsgWork.n2 = n;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    p += 4;
    if (n == -1) {
        gMsgWork.unk1C = 0;
        D_0023BD5C = NULL;
        gMsgWork.n3 = 0;
        D_0023BD68 = NULL;
        return 1;
    }
    gMsgWork.unk1C = n;
    D_0023BD5C = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            k = *(s32 *)p;
            p += 4;
            D_003612A0[i][j] = p;
            p += (k * 0x30) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gMsgWork.n3 = n;
    D_0023BD68 = (MsgCall *)p;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    p += 4;
    gMsgWork.unk22 = n;
    D_0023BD64 = p;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    gMsgWork.unk20 = n;
    p += 4;
    D_0023BE8C = p;
    p += (n * 0x10) & ~3;
    D_0023BE88 = (s32 *)p;
    return 0;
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

#ifdef VERSION_F1
extern DrawObjFull gPlayers[];
extern u8 D_004B9AF0[];
extern u8 D_004B9AF4[];
void release_model_parts_and_motion(void *m);
void func_0064A670(void);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);

/* Releases models of players outside the message's room, frees cutscene NPC and thing models/motions, and resets room pools.
   File 1 only. */
void Msg_ReleaseSceneResources(void) {
    s32 i;
    u8 *workModel;
    MsgThing *t;
    s32 n;
    s32 cnt;
    s32 st;
    DrawObjFull *o;

    release_asset_key_range_from_pair_table(0xC);
    workModel = (u8 *)(WORK(0x2FF000) + gOptions.workMemory);
    release_model_parts_and_motion(workModel);
    if (*(void **)(workModel + 0x808) != NULL) {
        clear_model_part_span(*(void **)(workModel + 0x808));
        *(void **)(workModel + 0x808) = NULL;
    }
    Effect_FreeAllInList(0);
    D_0023BDBC = 0x100;
    memset(gOptions.unk84, 0, 0x10000);
    t = D_00360104[0];
    if (t != NULL) {
        for (i = 0; i < gMsgWork.unk18; i++, t++) {
            destroy_model_nodes_and_parts(t->model);
        }
    }
    cnt = D_0023BE14;
    gMsgWork.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &gPlayers[i];
        o->visible = 0;
        st = o->status;
        if (st & 0x5E0) {
            continue;
        }
        if (gMsgWork.who2 == 4 || gMsgWork.who2 == 5) {
            if (gMsgWork.owner == 0) {
                continue;
            }
            if ((&gPlayers[-1])[gMsgWork.owner].room != o->room) {
                continue;
            }
        } else if (gMsgWork.who2 == 6) {
            if (gMsgWork.owner - 1 != i && D_0048AC10.players[gMsgWork.owner - 1][1] != o->room) {
                continue;
            }
        }
        gMsgWork.chr[n] = o->character;
        gMsgWork.status[n] = st;
        gMsgWork.pl[n] = o->kind;
        n++;
        gMsgWork.n++;
    }
    if (gOptions.scenario == 0x23 && gMsgWork.who2 == 6 && gMsgWork.n == 1) {
        for (i = 0; i < cnt; i++) {
            if (gPlayers[i].room == 0x13) {
                gMsgWork.chr[1] = gPlayers[i].character;
                gMsgWork.status[1] = gPlayers[i].status;
                gMsgWork.pl[1] = gPlayers[i].kind;
                gMsgWork.n++;
                break;
            }
        }
    }
    if (gMsgWork.owner != 0) {
        for (i = 0; i < gMsgWork.n; i++) {
            if (gMsgWork.pl[i] == gMsgWork.owner - 1) {
                gMsgWork.owner = i + 1;
                break;
            }
        }
    }
    release_asset_key_range_from_pair_table(0x10);
    {
        s32 j;
        MsgThing *t2 = D_00360104[0];
        if (t2 != NULL) {
            for (j = 0; j < 16; j++, t2++) {
                if (t2->modelLoaded != 0) {
                    release_model_and_node_ownership(t2->model);
                }
                {
                    s32 h = t2->motionHandle;
                    if (h != 0) {
                        flReleaseMotionSetHandle(h);
                    }
                }
            }
        }
    }
    release_all_char_motion_families();
    release_all_motion_handles(D_004B9AF4);
    D_004B9AF0[0] = 0;
    D_004B9AF0[1] = 0;
    release_all_motion_handles(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    release_all_motion_handles(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    release_all_motion_handles(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    Msg_ClearActors();
    Npcs_ReleaseModels(0);
    if (D_0023BB98 == 1) {
        Room_ReleaseModelsForChange(0);
    }
    trim_model_part_arena_tail();
    func_0064A670();
}
#endif
