// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > messages > message_frame_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* What a message (cutscene) does each frame: its section and camera moves, character and model moves, effects, light
   changes, camera cuts and room lights, each when its time comes. Times are in 60ths of a second, halved at half
   rate (30 frames a second, normal play).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "message_cue.h"
#include "game_game_flow_messages_decls.h"

extern MsgSection *D_0023BD60;
extern MsgSetMove *D_00360E80[16][8];
extern MsgEffect *D_0023BD70;
extern MsgRoomLight *D_0023BD64;
void RoomCamera_RememberRecord(MsgMove *m);
s32 MsgPlay_GetModelNode(s32 a, s32 n, s32 c);
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(MsgLightMove *m, s8 i);
void install_camera_chunk_channels(void *p, s32 flag, f32 a, f32 b);

/* Code note: match: this one function is built with a different build setting from the rest of the file
   (optimization level 4 instead of 3), as in the original. */
#pragma push

#pragma optimization_level 4

/* Moves a message (cutscene) on to its next section and runs that section's camera moves. When the next section's
   time comes, or both of the current section's move lists have ended, it switches the room light and the section;
   then each of the section's two move lists passes the move whose time has come to RoomCamera_RememberRecord.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunSectionMoves(void) {
    MsgSection *e;
    MsgMove *m;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD60;
    if (e != NULL) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        /* Next section: on its time, or once both move lists have ended (the "ended" byte gets 1 for the first list
           and 2 for the second, so 3 is both). 0xFFFF ends the sections. */
        if (gMsgWorkPtr->ended == 3 || t == now) {
            gMsgWorkPtr->ended = 0;
            if (e->time == 0xFFFF) {
                e = NULL;
            } else {
                RoomLight_SetCurrent(e->kind);
                gMsgWorkPtr->scene = e->section;
                e++;
            }
        }
    }
    D_0023BD60 = e;
    /* The section's two camera move lists; a list that reaches 0xFFFF sets its "ended" bit. */
    for (i = 0; i < 2; i++) {
        m = D_003613B0[gMsgWorkPtr->scene][i];
        if (m == NULL) {
            continue;
        }
        t = m->time;
        now = gMsgWorkPtr->frames;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            RoomCamera_RememberRecord(m);
            m++;
            if (m->time == 0xFFFF) {
                m = NULL;
                gMsgWorkPtr->ended |= 1 << i;
            }
        }
        D_003613B0[gMsgWorkPtr->scene][i] = m;
    }
}
#endif

#pragma pop

/* Runs the moves of a message's character sets (the characters it places): for each set, each of its 7 move lists
   hands the move whose time has come to Msg_ApplyActorCommand. Only sets of type 0 to 2 (the kinds of character set;
   what each type is, the code does not show) take moves.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunSetMoves(void) {
    MsgSetMove *m;
    s32 i;
    s32 j;
    u16 t;
    u16 now;

    for (i = 0; i < gMsgWork.unk16; i++) {
        for (j = 0; j < 7; j++) {
            m = D_00360E80[i][j];
            if (m == NULL) {
                continue;
            }
            now = gMsgWorkPtr->frames;
            t = m->time;
            if (gOptions.halfRate != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                switch (gMsgWork.sets[i].type) {
                case 0:
                case 1:
                case 2:
                    Msg_ApplyActorCommand((CueActor *)gMsgWork.sets[i].id, (CueCommand *)m);
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            D_00360E80[i][j] = m;
        }
    }
}
#endif

/* Runs the moves of a message's things (models it places, 0x11A0 bytes each): for each thing, each of its 7 move
   lists does the move whose time has come. Move 0 places the thing (its angles in degrees, turned into 0x10000 a full
   turn) and shows it (its mark 2); 1 shows or hides it; 2 sets its mark 1 and its word unk117C (neither known yet);
   3 attaches it to another thing or a character set (Msg_AttachActor). You see props move in a cutscene.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   match: the things are kept as a plain pointer and each member is reached from it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Msg_RunActorMoves(void) {
    MsgThingMove *m;
    void *things = gMsgWork.things;
    s32 i;
    s32 j;
    u16 tm;
    u16 now;
    s32 to;

    for (i = 0; i < gMsgWork.unk18; i++) {
        for (j = 0; j < 7; j++) {
            m = D_00360AE0[i][j];
            if (m == NULL) {
                continue;
            }
            now = gMsgWorkPtr->frames;
            tm = m->time;
            if (gOptions.halfRate != 0) {
                tm >>= 1;
                now >>= 1;
            }
            if (tm == now) {
                /* Move 0: place and show the thing. 2: flag 1 and unk117C. 3: attach it to thing or set `who`. 1:
                   show or hide. */
                switch (m->op) {
                case 0:
                    ((MsgThing *)things)[i].on = 1;
                    ((MsgThing *)things)[i].shown = 1;
                    ((MsgThing *)things)[i].x = m->x;
                    ((MsgThing *)things)[i].y = m->y;
                    ((MsgThing *)things)[i].z = m->z;
                    ((MsgThing *)things)[i].rot[0] = (u32)(65536.0f * m->ang[0] / 360.0f + 0.5f);
                    ((MsgThing *)things)[i].rot[1] = (u32)(65536.0f * m->ang[1] / 360.0f + 0.5f);
                    ((MsgThing *)things)[i].rot[2] = (u32)(65536.0f * m->ang[2] / 360.0f + 0.5f);
                    ((MsgThing *)things)[i].placed = m;
                    ((MsgThing *)things)[i].flags |= 2;
                    break;
                case 2:
                    ((MsgThing *)things)[i].flags |= 1;
                    ((MsgThing *)things)[i].unk117C = m->a;
                    break;
                case 3:
#ifdef VERSION_F1
                    if (m->a != 0) {
                        if (m->b != 0) {
                            to = (s32)gMsgWork.things + m->who * 0x11A0;
                        } else {
                            to = gMsgWork.sets[m->who].id;
                        }
                        Msg_AttachActor(&((MsgThing *)things)[i], to, m, m->a - 1);
                    }
#endif
                    break;
                case 1:
                    ((MsgThing *)things)[i].shown = m->a;
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            D_00360AE0[i][j] = m;
        }
    }
}

/* Starts each effect of a message whose time has come, once: an id with its top mark (0x8000) on starts one of the
   room's effect sets; any other id starts that effect at its place and angle, on a model's bone when the entry's n is
   anything but 1 (0 too). You see sparks, smoke and the like appear in a cutscene.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunEffects(void) {
    MsgFxPos pos;
    MsgFxRot rot;
    MsgEffect *e;
    s32 i;
    u16 t;
    u16 now;
    s32 n;

    e = D_0023BD70;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < (u8)gMsgWork.unk2E; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            /* Top mark 0x8000: one of the room's effect sets; else one effect, on a model's bone
               (MsgPlay_GetModelNode) unless its n is 1. */
            if (e->id & 0x8000) {
                func_005479C0(e->unk6 & 0x7FFF);
            } else {
                pos = e->pos;
                rot = e->rot;
                n = e->n - 1;
                if (n == 0) {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, 0, &pos.x, &rot.x);
                } else {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id,
                            MsgPlay_GetModelNode(e->unk6, n, e->unk22), &pos.x, &rot.x);
                }
            }
            e->time = 0xFFFF;
        }
    }
}
#endif

/* Runs the light changes of a message: each light's two change lists hand the change whose time has come to that
   light (bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate), so you see the room's lights change at the moments the cutscene sets.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunLightChanges(void) {
    MsgLightMove *m;
    s32 i;
    s32 j;
    MsgLightMove **row;
    MsgLightMove **pp;
    u16 t;
    u16 now;

    for (i = 0; i < gMsgWork.unk1C; i++) {
        row = D_003612A0[i];
        for (j = 0; j < 2; j++) {
            pp = &row[j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = gMsgWorkPtr->frames;
            t = m->time;
            if (gOptions.halfRate != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(m, i);
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}
#endif

/* Cuts the camera of a message: for each cut whose time has come, once, it finds the cut's camera path in the
   message data (Msg_FindCameraChunk) and starts the camera on it (install_camera_chunk_channels, with the cut's mark
   and two numbers), so you see the view jump to a new shot.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunCameraCuts(void) {
    MsgCut *e;
    void *p;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BE8C;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.unk20; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            p = Msg_FindCameraChunk(e->id);
            if (p != NULL) {
                install_camera_chunk_channels(p, e->flag, e->a, e->b);
            }
            e->time = 0xFFFF;
        }
    }
}
#endif

/* Switches the room's lighting at the times a message sets: each entry whose time has come, once, sets the room
   light it names.
   It is one of the jobs Msg_Play runs in turn once a frame while a message (cutscene) plays.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Msg_RunRoomLights(void) {
    MsgRoomLight *e;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD64;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.unk22; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            RoomLight_SetCurrent(e->kind);
            e->time = 0xFFFF;
        }
    }
}
#endif

/* Does nothing; it fills empty slots of File 1's list of jobs Msg_Play runs each frame of a cutscene.
   Name: worked out from what it does.
   How the games differ: File 2's table uses func_005C25E0 there.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void Msg_RunEmptySlot(void) {
}
#endif
