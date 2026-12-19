// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_frame.c */
/* What a message does on each frame: its moves, effects, lights, camera cuts and room lights run when their frame
   number comes. Times count whole frames, or pairs of frames when the game runs at half rate. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern MsgSection *D_0023BD60;
extern MsgMove *D_003613B0[][2];
extern MsgSetMove *D_00360E80[16][8];
extern MsgThingMove *D_00360AE0[16][7];
extern MsgEffect *D_0023BD70;
extern MsgLightMove *D_003612A0[][2];
extern MsgCut *D_0023BE8C;
extern MsgRoomLight *D_0023BD64;
void RoomCamera_RememberRecord(MsgMove *m);
void Msg_ApplyActorCommand(s32 id, MsgSetMove *m);
void Msg_AttachThing(MsgThing *t, s32 to,
                                                                                              MsgThingMove *m, s32 n);
void func_005479C0(s32 n);
s32 MsgPlay_GetModelNode(s32 a, s32 n, s32 c);
void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(MsgLightMove *m, s8 i);
void install_camera_chunk_channels(void *p, s32 flag, f32 a, f32 b);

/* match: this one function was compiled at optimization level 4; the others in the file are at level 3. */
#pragma push

#pragma optimization_level 4

/* Each frame of a message: moves to the message's next section when its time comes (or both its move lists have
   ended), then runs that section's moves that are due now.
   Both games. */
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

#pragma pop

/* Each frame of a message: runs the moves of the sets that are due now.
   Both games. */
#ifdef NON_MATCHING   /* 7 words: the set's row and type addresses are computed in another order */
void Msg_RunSetMoves(void) {
    MsgSetMove *m;
    s32 i;
    s32 j;
    u16 t;
    MsgSetMove **row;
    s8 *ty;
    u16 now;
    s32 *id;

    for (i = 0; i < gMsgWork.unk16; i++) {
        row = D_00360E80[i];
        ty = &gMsgWork.sets[i].type;
        id = &gMsgWork.sets[i].id;
        for (j = 0; j < 7; j++) {
            m = row[j];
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
                switch (*ty) {
                case 0:
                case 1:
                case 2:
                    Msg_ApplyActorCommand(*id, m);
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            row[j] = m;
        }
    }
}
#endif

/* Each frame of a message: runs the moves of the things that are due now.
   File 1 only. */
#ifdef NON_MATCHING   /* the field pointers' stack slots and registers (247 vs 248) */
void Msg_RunThingMoves(void) {
    MsgThing *things = gMsgWork.things;
    MsgThing *t;
    MsgThingMove *m;
    MsgThingMove **pp;
    u16 tm;
    u16 now;
    s32 i;
    s32 j;
    s32 *px;
    s32 *py;
    f32 *pz;
    s16 *r0;
    s16 *r1;
    s16 *r2;
    void **pl;
    s32 *pu;

    for (i = 0; i < gMsgWork.unk18; i++) {
        t = &things[i];
        px = &t->x;
        py = &t->y;
        pz = &t->z;
        r0 = &t->rot[0];
        r1 = &t->rot[1];
        r2 = &t->rot[2];
        pl = &t->placed;
        pu = &t->unk117C;
        for (j = 0; j < 7; j++) {
            pp = &D_00360AE0[i][j];
            m = *pp;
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
                switch (m->op) {
                case 0:
                    t->on = 1;
                    t->shown = 1;
                    *px = m->a;
                    *py = m->b;
                    *pz = m->z;
                    *r0 = (u32)(65536.0f * m->ang[0] / 360.0f + 0.5f);
                    *r1 = (u32)(65536.0f * m->ang[1] / 360.0f + 0.5f);
                    *r2 = (u32)(65536.0f * m->ang[2] / 360.0f + 0.5f);
                    *pl = m;
                    t->flags |= 2;
                    break;
                case 2:
                    t->flags |= 1;
                    *pu = m->a;
                    break;
                case 3:
                    if (m->a != 0) {
                        if (m->b != 0) {
                            Msg_AttachThing(
                                    t, (s32)gMsgWork.things + m->who * 0x11A0, m, m->a - 1);
                        } else {
                            Msg_AttachThing(
                                    t, gMsgWork.sets[m->who].id, m, m->a - 1);
                        }
                    }
                    break;
                case 1:
                    t->shown = m->a;
                    break;
                }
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

/* Each frame of a message: starts the effects whose time has come.
   Both games. */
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
            if (e->id & 0x8000) {
                func_005479C0(e->unk6 & 0x7FFF);
            } else {
                pos = e->pos;
                rot = e->rot;
                n = e->n - 1;
                if (n == 0) {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, 0, &pos.x, &rot.x);
                } else {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, MsgPlay_GetModelNode(e->unk6, n, e->unk22), &pos.x, &rot.x);
                }
            }
            e->time = 0xFFFF;
        }
    }
}

/* Each frame of a message: runs the light changes that are due now.
   Both games. */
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

/* Each frame of a message: installs the camera chunk of each cut whose time has come.
   Both games. */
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

/* Each frame of a message: sets the room light of each entry whose time has come.
   Both games. */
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

/* Does nothing; it fills one of the 16 slots of the per-frame function table D_006D8A70.
   File 1 only. */
void Msg_RunEmptySlot(void) {
}
