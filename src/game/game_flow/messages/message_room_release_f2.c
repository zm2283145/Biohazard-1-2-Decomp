// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > messages > message_room_release_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2 lets go of before a message plays. */

#include "common.h"
#include "message_room_release_f2.h"
#include "enums/scenario.h"

/* Lets go of the room's models, effects and motions, and lists the characters that take part in the message.
   File 2 only. */
void Msg_ReleaseRoomAndListChars(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 cnt;
    s32 st;
    s32 room;
    s32 h;
    DrawObjFull *o;
    MsgThing *p;
    MenuModel *m;

    release_asset_key_range_from_pair_table(0xC);
    m = (MenuModel *)(gOptions.workMemory + ROOM_LIST_MODEL_AT);
    release_model_parts_and_motion(m);
    if (m->span != NULL) {
        clear_model_part_span(m->span);
        m->span = NULL;
    }
    Effect_FreeAllInList(0);
    D_0024AF74 = 0x100;
    memset(gOptions.unk_80, 0, 0x10000);
    p = gMsgWork.things;
    if (p != NULL) {
        for (i = 0; i < gMsgWork.unk18; i++, p++) {
            destroy_model_nodes_and_parts(p->model);
        }
    }
    cnt = gCharacterCount;
    gMsgWork.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &gPlayers[i];
        o->visible = 0;
        st = o->status;
        if (st & 0x1F0) {
            continue;
        }
        if (gMsgWork.who2 == 4 || gMsgWork.who2 == 5) {
            if (gMsgWork.owner == 0) {
                continue;
            }
            room = gPlayers[gMsgWork.owner - 1].room;
            if (room != o->room) {
                continue;
            }
        } else if (gMsgWork.who2 == 6) {
            if (gMsgWork.owner - 1 != i && gWorldState.players[gMsgWork.owner - 1].room != o->room) {
                continue;
            }
        }
        gMsgWork.chr[n] = o->character;
        gMsgWork.status[n] = st;
        gMsgWork.pl[n] = o->kind;
        n++;
        gMsgWork.n++;
    }
    if (gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT && gMsgWork.who2 == 6 && gMsgWork.n == 1) {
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
    p = gMsgWork.things;
    if (p != NULL) {
        for (j = 0; j < 16; j++, p++) {
            if (p->modelLoaded != 0) {
                release_model_and_node_ownership(p->model);
            }
            h = p->motionHandle;
            if (h != 0) {
                flReleaseMotionSetHandle((u16)h);
            }
        }
    }
    release_all_char_motion_families();
    release_all_motion_handles(D_4BEE94);
    D_004BEE90[0] = 0;
    D_004BEE90[1] = 0;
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
    if (D_0024ADA8 == 1) {
        Room_ReleaseModelsForChange(0);
    }
    trim_model_part_arena_tail();
    func_0064A670();
}
