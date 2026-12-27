// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_load.c */
/* Getting a message ready: its actors cleared, its room, models, motions and textures loaded, and the pools of things
   and players it uses. A message is a cutscene that plays when the players change rooms (message.h). */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
s32 Msg_LoadEventFile(void);
void RoomCamera_ClearOverrides(void);
void clear_thirty_two_cutscene_light_start_end_record_pairs(void);
void CutWork_Clear(void);
void func_0064A670(void);
void func_005BF950(void);
void load_room_lighting(void);
void load_demo_motions(s32 room, s32 a, s32 b, s32 who);
void load_cutscene_texture_list_key_3000(u8 i, u16 id);
void load_slot_small_model(void *t, u8 i, u16 id);
void load_demo_bg_motion(s32 room, s32 a, s32 b, s32 who);
void Char_LoadFaceMotion(s32 id, s32 a, s32 x, s32 y);
void load_effect_texture_list_2(void);
void load_file_list_screen_model(void);
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o);

/* Clears the message's work memory and its 8 actors.
   Both games. */
void Msg_ClearActors(void) {
    s32 i;
    DrawObjFull *o;

    memset((void *)(gOptions.workMemory + WORK(0x2FF000)), 0, 0x20000);
    gMsgWork.objs = (void *)(gOptions.workMemory + WORK(0x31F000));
    for (i = 0, o = gMsgWork.objs; i < 8; i++, o++) {
        memset(o, 0, sizeof(DrawObjFull));
        o->kind = i;
    }
    initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(o);
}

/* Loads the message's room, textures, motions and event file. Returns 1 when it is not ready yet.
   Both games. */
s32 Msg_LoadResources(void) {
    s32 i;
    MsgThing *t;
    s32 j;

    if (gMsgWork.kind == 1) {
        Msg_LoadShown(0);
        return 0;
    }
    if (Msg_LoadEventFile() != 0) {
        return 1;
    }
    RoomCamera_ClearOverrides();
    clear_thirty_two_cutscene_light_start_end_record_pairs();
    CutWork_Clear();
    Backdrop_Init(0xFF000000);
    func_0064A670();
    gOptions.scenario = gMsgWork.room2[0];
    gOptions.room = gMsgWork.room2[1];
    gOptions.roomVariant = gMsgWork.room2[2];
    if (D_0023BB98 == 1) {
        Room_ReleaseSpecialModels();
    }
    Room_LoadResourcesIfChanged(gMsgWork.room2[0], gMsgWork.room2[1], gMsgWork.room2[2]);
    func_005BF950();
    load_room_lighting();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    initialize_scene_texture_color_and_render_program_workers_candidate();
    load_demo_motions(gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    for (i = 0, t = gMsgWork.things; i < gMsgWork.unk18; i++, t++) {
        load_cutscene_texture_list_key_3000(i, t->id);
        load_slot_small_model(t, i, t->id);
        for (j = 0; j < 8; j++) {
            t->loaded[j] = 1;
        }
    }
    load_demo_bg_motion(gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    for (j = 0; j < 16; j++) {
        for (i = 0; i < gMsgWork.sets[j].n; i++) {
            Char_LoadFaceMotion(gMsgWork.sets[j].id, gMsgWork.a, gMsgWork.sets[j].a[i][0], gMsgWork.sets[j].b[i][0]);
        }
    }
    load_effect_texture_list_2();
    load_file_list_screen_model();
    load_scenario_dm_event_file(0);
    return 0;
}

/* Releases the model slots of players 0 to 3 and the first motion family.
   Both games. */
void Msg_ReleasePlayerModels(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        CharModel_ClearSlot(i, &gPlayers[i]);
    }
    release_motion_family0();
}

/* Takes the first free one of the message's 16 things: sets its type to 10 and marks it taken. Returns NULL when all
   are taken.
   Both games. */
void *Msg_ClaimThingSlot(void) {
    MsgThing *p = D_00360104[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 16; i++, p++) {
        if (p->on == 0 && p->taken == 0) {
            p->type = 10;
            p->taken = 1;
            return p;
        }
    }
    return NULL;
}
