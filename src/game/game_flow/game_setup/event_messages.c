// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > event_messages.c */
/* Event messages: the queue that scripts and the game put them in, and showing and ending the next one. A message is
   a file with three tables (cues, actions, vibrations) that event_message_cues.c plays by time; start reading at
   Msg_ShowNext. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "effect.h"
#include "src/game/game_flow/game_setup/event_messages.h"

/* A message file's tables, found by MsgFile_GetTables. */
typedef struct {
    s32 unk0;           /* the file's word 0x20 */
    s32 n1;             /* 0x04: entries in t1 (0x18 bytes each) */
    s32 n2;             /* 0x08: in t2 (0x28 bytes) */
    s32 n3;             /* 0x0C: in t3 (0x28 bytes) */
    u8 *t1;             /* 0x10 */
    u8 *t2;             /* 0x14 */
    u8 *t3;             /* 0x18 */
    s32 unk1C;
} MsgFile;

/* past a table: a count, then count entries of size bytes (rounded down to words) */
#define MSG_SKIP(p, size)                \
    {                                    \
        c = *(s32 *)(p);                 \
        (p) += 4;                        \
        (p) += (c * (size)) & ~3;        \
    }

extern char D_0070A1E0[];       /* "data/edit/eve/r%03d/dm%02d%02d%c.bin" */
extern char D_0070A210[];       /* "dm%02d%02d%c.bin" */
extern s32 D_0023BD40;
extern u8 *gMsgData;          /* the loaded messages' data */
extern s32 D_0023BD54;
extern s32 D_0023BD58;
extern s32 D_0023BD5C;
extern s32 D_0023BD60;
extern s32 D_0023BD64;
extern s32 D_0023BD70;
void clear_text_window(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);
void Msg_ShowNext(s16 unused);
s32 sprintf(char *s, const char *fmt, ...);
void flMemcpy(void *dst, const void *src, s32 n);
s32 MsgFile_GetTables(u8 *file, MsgFile *out);

char D_0070A270[64] = "data\\rom\\tex\\demo\\r%03d\\obj%02d_%02d_%c_%02d.tex";

char D_0070A2B0[48] = "data\\rom\\model\\demo\\r%03d\\obj%02d_%02d_%c_%02d";

/* Adds an event message to the queue of 16 that Msg_ShowNext reads; the queue wraps around.
   Both games. */
void Msg_Queue(EventMsg *m) {
    D_003839B0[gMsgQueueWritePos].v[0] = m->v[0];
    D_003839B0[gMsgQueueWritePos].v[1] = m->v[1];
    D_003839B0[gMsgQueueWritePos].v[2] = m->v[2];
    D_003839B0[gMsgQueueWritePos].v[3] = m->v[3];
    D_003839B0[gMsgQueueWritePos].v[4] = m->v[4];
    D_003839B0[gMsgQueueWritePos].v[5] = m->v[5];
    D_003839B0[gMsgQueueWritePos].v[6] = m->v[6];
    D_003839B0[gMsgQueueWritePos].v[7] = m->v[7];
    gMsgQueueWritePos++;
    gMsgQueueWritePos &= 0xF;
}

/* Turns a message's speaker code into a character: 2 is our own character, 3 the character that holds the item (ours
   when nobody does); 1 and 5 give 1 when the item's holder is in the game, else 0.
   Both games. */
static s32 Msg_GetSpeaker(s32 kind) {
    u32 n;
    s32 r = 0;

    switch (kind) {
    case 1:
    case 5:
        if (gMsgWork.item < 0) {
            return 0;
        }
        n = gEventFlagOwners[gMsgWork.item];
        if (n == 0) {
            return 0;
        }
        if ((u8)(gPlayers - 1)[(u8)n].motionGroup == 0) {
            return 0;
        }
        r = 1;
        break;
    case 2:
        r = gPlayers[gGame.playerNo].character;
        break;
    case 3:
        n = gEventFlagOwners[gMsgWork.item];
        if (n == 0) {
            r = gPlayers[gGame.playerNo].character;
        } else {
            r = (gPlayers - 1)[(u8)n].character;
        }
        break;
    }
    return r;
}

/* Takes the next message from the queue and the ones queued after it (up to the first with kind 0) and starts the
   first: kind 1 (kind 3 is made 1) opens the text box, the others start the speech.
   Both games. */
void Msg_ShowNext(s16 unused) {
    s16 r = gMsgQueueReadPos;
    s32 i;
    s32 k;

    gMsgWork.kind = D_003839B0[r].v[0];
    gMsgWork.a = D_003839B0[r].v[1];
    gMsgWork.b = D_003839B0[r].v[2];
    gMsgWork.who = D_003839B0[r].v[3];
    gMsgWork.who2 = gMsgWork.who;
    gMsgWork.item = D_003839B0[r].v[4];
    gMsgQueueReadPos = r + 1;
    gMsgQueueReadPos &= 0xF;
    gMsgWork.who = Msg_GetSpeaker(gMsgWork.who);
    if (gMsgWork.kind == 3) {
        gMsgWork.kind = 1;
    }
    gGame.msgCount = 0;
    if (gMsgWork.kind != 0) {
        gGame.unk39 = 1;
        gGame.msgCount++;
        gGame.msgs[0][0] = gMsgWork.a;
        gGame.msgs[0][1] = gMsgWork.b;
        gGame.msgs[0][2] = gMsgWork.who;
        k = gMsgQueueReadPos;
        for (i = 0; i < 16; i++) {
            if (k == gMsgQueueWritePos) {
                break;
            }
            if (D_003839B0[k].v[0] == 0) {
                break;
            }
            gGame.msgs[gGame.msgCount][0] = D_003839B0[k].v[1];
            gGame.msgs[gGame.msgCount][1] = D_003839B0[k].v[2];
            gGame.msgs[gGame.msgCount][2] = Msg_GetSpeaker(D_003839B0[k].v[3]);
            k++;                /* match: two statements give addiu then andi on one register */
            k &= 0xF;
            gGame.msgCount++;
        }
        gMsgQueueReadPos = k;
    }
    if (gMsgWork.kind == 3 || gMsgWork.kind == 1) {
        func_00341B50();
        clear_text_window();
    } else {
        AdxDelete__Fv();
        func_006ABD70(gMsgWork.a, gMsgWork.b, 0, 0);
    }
}

/* Starts the cue playback of the messages Msg_ShowNext has just taken: clears the message work, loads their cue
   tables (Msg_LoadShown mode 1) and sets the screen's fade colour to black.
   Both games. */
void Msg_StartCuePlayback(void) {
    gGame.unk3A = 0;
    gGame.unk1E[0] = 0;
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    Msg_LoadShown(1);
    Backdrop_Init(0xFF000000);
    LevelFade_FromColour(1, 0xFF000000);
}

/* Finds the three tables of a message file (cues, actions, vibrations) by stepping over the sections before them,
   and returns their counts and positions in `f`.
   Both games. */
s32 MsgFile_GetTables(u8 *file, MsgFile *f) {
    s32 n;
    s32 i;
    s32 j;
    s32 c;

    f->unk0 = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n * 16) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x38);
        }
    }
    n = *(s32 *)file;
    f->n1 = n;
    file += 4;
    f->t1 = file;
    file += (n * 0x18) & ~3;
    MSG_SKIP(file, 0x24);
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    f->n2 = n;
    file += 4;
    f->t2 = file;
    file += (n * 0x28) & ~3;
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x30);
        }
    }
    f->n3 = *(s32 *)file;
    f->t3 = file + 4;
    return 0;
}

/* Appends a message file's tables (src) to the ones gathered so far (acc): a table's closing entry (0xFFFF) is
   dropped first, and the new entries' indices (field 2) are moved past acc's.
   Both games. */
s32 MsgFile_Append(MsgFile *src, MsgFile *acc) {
    s32 base = acc->unk0;
    u8 *q;
    s32 i;
    s32 j;
    u8 *p;

    acc->unk0 = base + src->unk0;
    p = acc->t1 + acc->n1 * 0x18;
    if (acc->n1 != 0 && *(u16 *)(p - 0x16) == 0xFFFF) {
        p -= 0x18;
        acc->n1--;
    }
    for (i = 0; i < src->n1; i++, p += 0x18) {
        flMemcpy(p, src->t1 + i * 0x18, 0x18);
        if (*(u16 *)(p + 2) != 0xFFFF) {
            *(u16 *)(p + 2) += base;
        }
    }
    acc->n1 += src->n1;
    q = acc->t2 + acc->n2 * 0x28;
    if (acc->n2 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n2--;
    }
    for (j = 0; j < src->n2; j++, q += 0x28) {
        flMemcpy(q, src->t2 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n2 += src->n2;
    q = acc->t3 + acc->n3 * 0x28;
    if (acc->n3 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n3--;
    }
    for (j = 0; j < src->n3; j++, q += 0x28) {
        flMemcpy(q, src->t3 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n3 += src->n3;
    return 0;
}

/* Loads the files of the messages being shown (gGame.msgs, one file per message), merges their tables in work memory
   and copies them to the message data; mode 0 uses the room's work memory, mode 1 the scenario's buffer.
   Both games. */
s32 Msg_LoadShown(s32 mode) {
    s32 i;
    char name[0x80];
    u8 *p;
    MsgFile f;
    MsgFile acc;
    u8 *buf;
    u8 *q;

    acc.unk0 = 0;
    acc.n1 = 0;
    acc.n2 = 0;
    acc.n3 = 0;
    if (mode == 0) {
        p = (u8 *)gOptions.workMemory;
        acc.t1 = p;
        acc.t2 = p + 0x4000;
        acc.t3 = p + 0x8000;
        memset(p, 0, 0x3000);
    } else {
        q = gOptions.unk6C;
        acc.t1 = p = q + 0x18000;
        acc.t2 = q + 0x19000;
        acc.t3 = q + 0x1A000;
        memset(p, 0, 0x3000);
    }
    for (i = 0; i < gGame.msgCount; i++) {
        if (mode != 0) {
            buf = gOptions.unk6C;
        } else {
            buf = (u8 *)gOptions.workMemory + 0x40000;
        }
        memset(name, 0, sizeof(name));
        if (gOptions.useArchives == 0) {
            sprintf(name, D_0070A1E0, gOptions.scenario, gGame.msgs[i][0], gGame.msgs[i][1],
                    gGame.msgs[i][2] + 'a');
#ifdef VERSION_F2
            if (gfx_decode_image_dispatch(name, buf, 1, 0) == 0) {
#else
            if (gfx_decode_image_dispatch(name, buf, 1, flFileLength(name)) == 0) {
#endif
                continue;
            }
        } else {
            sprintf(name, D_0070A210, gGame.msgs[i][0], gGame.msgs[i][1], gGame.msgs[i][2] + 'a');
            if (read_room_file(name, buf) == 0) {
                continue;
            }
        }
        if (MsgFile_GetTables(buf, &f) == 0) {
            MsgFile_Append(&f, &acc);
        }
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* SLES_515.89 clears the seven words first and then the counts. */
    D_0023BD70 = 0;
    D_0023BD64 = 0;
    D_0023BD60 = 0;
    D_0023BD5C = 0;
    D_0023BD58 = 0;
    D_0023BD54 = 0;
    D_0023BD40 = 0;
    gMsgWork.unk14 = 0;
    gMsgWork.unk16 = 0;
    gMsgWork.unk18 = 0;
    gMsgWork.unk1C = 0;
    gMsgWork.unk20 = 0;
    gMsgWork.unk22 = 0;
    gMsgWork.unk2E = 0;
#else
    D_0023BD70 = 0;
    gMsgWork.unk14 = 0;
    D_0023BD64 = 0;
    gMsgWork.unk16 = 0;
    D_0023BD60 = 0;
    gMsgWork.unk18 = 0;
    D_0023BD5C = 0;
    gMsgWork.unk1C = 0;
    D_0023BD58 = 0;
    gMsgWork.unk20 = 0;
    D_0023BD54 = 0;
    gMsgWork.unk22 = 0;
    D_0023BD40 = 0;
    gMsgWork.unk2E = 0;
#endif
    gMsgWork.n2 = acc.n2;
    gMsgWork.n3 = acc.n3;
    gMsgWork.count = acc.unk0;
    if (mode == 0) {
        gMsgData = p = gOptions.unk68 + 0x40000;
        memset(p, 0, 0x18000);
    } else {
        gMsgData = p = gOptions.unk6C;
        memset(p, 0, 0x18000);
    }
    flMemcpy(p, acc.t1, acc.n1 * 0x18);
    if (acc.n1 != 0) {
        gNextMsgCue = (MsgCue *)p;
    } else {
        gNextMsgCue = NULL;
    }
    D_0023BD6C = (MsgAction *)(q = (u8 *)(((u32)p + acc.n1 * 0x60 + 3) & ~3));
    flMemcpy(q, acc.t2, acc.n2 * 0x28);
    p = (u8 *)(((u32)q + acc.n2 * 0xA0 + 3) & ~3);
    flMemcpy(p, acc.t3, acc.n3 * 0x28);
    if (acc.n3 != 0) {
        D_0023BD68 = (MsgCall *)p;
    } else {
        D_0023BD68 = NULL;
    }
    load_scenario_dm_event_file(mode);
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/event_messages_f2.c. */
/* Empties the message queue and clears the message work.
   File 1 only. */
void Msg_ClearQueue(void) {
    gMsgQueueWritePos = 0;
    gMsgQueueReadPos = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(&gMsgWork, 0, sizeof(gMsgWork));
}

typedef struct {
    u16 unk0;
    u16 time;
    s16 kind;
    s16 param;
    s16 unk8;
    s16 flag;
    u8 padC[0x14 - 0xC];
    s32 unk14;
    s32 mask;
} MsgActorInit;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[0x34 - 4];
    void *model;
    u8 pad38[0xB4 - 0x38];
    f32 scale[3];
    u8 padC0[0xF4 - 0xC0];
    u8 unkF4[32];
    u8 pad114[0x1E2 - 0x114];
    u16 room;
    u8 pad1E4[VER(0x54D, 0x549) - 0x1E4];
    u8 form;
    u8 pad54E[CHR_VER(0xB8B, 0xBA3) - VER(0x54D, 0x549) - 1];
    u8 unkB8B;
    u8 padB8C[CHR_VER(0xB98, 0xBB0) - CHR_VER(0xB8B, 0xBA3) - 1];
    u8 unkB98;
    u8 padB99[ENM_VER(0xBA6, 0xBBE) - CHR_VER(0xB98, 0xBB0) - 1];
    u8 unkBA6;
    u8 padBA7[CHR_VER(0xBB4, 0xBC8) - ENM_VER(0xBA6, 0xBBE) - 1];
    u16 set;
} MsgCharView;

extern MsgActorInit *D_00360E80[16][8];
extern MsgThingMove *D_00360AE0[16][7];
extern char D_00320F50[][64];
extern char D_00320B50[][64];
extern char D_0070A270[];
extern char D_0070A2B0[];

void Msg_ReserveCharacters(void);
void Msg_ReleasePlayerModels(void);
void publish_actor_category_model_variant_and_pose_dirty_bytes(void *o, u8 chr, u8 form);
void CharModel_EnsureSlot(u8 slot, void *o);
void func_005A5FC0(void *o);
void MsgSet_LoadMoves(s32 slot);
void *construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(u16 param, u8 flag);
s32 Character_LoadDataBlock(void *o, s32 a, u16 index);
void func_00347580(void *o, u16 index);
void *Enemy_AllocModelNode(u8 slot, u8 kind, s32 def, u8 form);
MsgThing *Msg_ClaimThingSlot(void);

/* Stages all characters, auxiliary models, enemy model nodes and prop things for the active message's sets and
   builds the prop file paths.
   Both games. */
#pragma push
#pragma opt_dead_assignments off /* match: keeps the enemyType local's register slot across division temporaries */
void func_005BF950(void) {
    s32 i;
    s32 j;
    s32 enemyType;
    s32 ofs;
    s32 k;
    MsgThingMove *tm;
    s32 enemySlot;
    MsgActorInit *e;
    MsgCharView *o;
    MsgThing *t;

    Msg_ReserveCharacters();
    Msg_ReleasePlayerModels();
    enemySlot = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            o = (MsgCharView *)gMsgWork.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->room = gOptions.room;
            publish_actor_category_model_variant_and_pose_dirty_bytes(o, o->unkB98, o->form);
            CharModel_EnsureSlot(o->kind, o);
            o->unkB8B = e->unk14;
            if (o->unkB8B == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                func_005A5FC0(o);
            }
            for (j = 0; j < 32; j++) {
                if (e->mask & (1 << j)) {
                    o->unkF4[j] = 1;
                } else {
                    o->unkF4[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        case 1:
            o = construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(e->param, e->flag ^ 1);
            o->room = gOptions.room;
            for (j = 0; j < *(u16 *)((u8 *)o->model + 0x812); j++) {
                o->unkF4[j] = 1;
            }
            gMsgWork.sets[i].type = 1;
            gMsgWork.sets[i].id = (s32)o;
            o->unkB8B = e->unk14;
            if (o->unkB8B == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                func_005A5FC0(o);
            }
            if (gOptions.useArchives == 0) {
                if (Character_LoadDataBlock(o, 0, o->set) != 0) {
                    func_00347580(o, o->set);
                }
            }
            for (j = 0; j < 32; j++) {
                if (e->mask & (1 << j)) {
                    o->unkF4[j] = 1;
                } else {
                    o->unkF4[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        case 2:
            enemyType = e->param / 100;
            o = Enemy_AllocModelNode(enemySlot, enemyType, (u8)(e->param % 100), e->flag ^ 1);
            gMsgWork.sets[i].type = 2;
            gMsgWork.sets[i].id = (s32)o;
            o->unkBA6 = 1;
            o->unkB8B = e->unk14;
            enemySlot++;
            if (o->unkB8B == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
            }
            for (j = 0; j < 32; j++) {
                if (e->mask & (1 << j)) {
                    o->unkF4[j] = 1;
                } else {
                    o->unkF4[j] = 0;
                }
            }
            break;
        case 3:
            o = (MsgCharView *)gMsgWork.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->room = gOptions.room;
            if (o->unkB98 == 0xFF) {
                break;
            }
            publish_actor_category_model_variant_and_pose_dirty_bytes(o, o->unkB98, o->form);
            CharModel_EnsureSlot(o->kind, o);
            o->unkB8B = e->unk14;
            if (o->unkB8B == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                func_005A5FC0(o);
            }
            for (j = 0; j < 32; j++) {
                if (e->mask & (1 << j)) {
                    o->unkF4[j] = 1;
                } else {
                    o->unkF4[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        default:
            continue;
        }
    }
    *(s32 *)gMsgWork.unk38 = enemySlot;
    for (k = 0; k < gMsgWork.unk18; k++) {
        tm = D_00360AE0[k][2];
        if (tm->time == 0xFFFF) {
            continue;
        }
        t = Msg_ClaimThingSlot();
        if (t == NULL) {
            continue;
        }
        ofs = k << 6;
        t->unk117C = tm->a;
        *(s32 *)&t->id = tm->b;
        t->unk3[0] = 0;
        sprintf(&D_00320F50[0][ofs], D_0070A270, gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a',
                tm->b);
        sprintf(&D_00320B50[0][ofs], D_0070A2B0, gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a',
                tm->b);
    }
}
#pragma pop
