/* FILE 1 ONLY | game > game flow > messages > message_actors_f1.c */
/* The actors of a message in File 1: choosing the characters its set entries ask for (a draft, under NON_MATCHING, with
   the line on what differs) and applying one command to an actor. The actor record (CueActor) is in message_cue.h; File
   2's code is in message_actors_f2.c. */

#include "common.h"
#include "message_cue.h"
#include "game_setup.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
extern u16 gOptionsScenario[];        /* the scenario */

extern CastEntry *D_00360E80[16][8];
DrawObjFull *Players_FindFreeSlot(void);
void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s32 flag);
#ifdef NON_MATCHING /* draft, same behaviour: the original writes the free-character search out four times (188 against 308 instructions) */
/* Takes a player slot for the character, reserves it and sets it up from the message's set i.
   File 1 only. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    DrawObjFull *actor = Players_FindFreeSlot();

    actor->character = chr;
    Msg_AddReservedCharacter(actor->character);
    configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e.
   File 1 only. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < gMsgWork.n; k++) {
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
            ReserveListedCharacter(e, i, gMsgWork.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken.
   File 1 only. */
void Msg_ReserveCharacters(void) {
    s8 ids[0x20];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = Players_FindFreeSlot();
            actor->character = e->param;
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(actor->character);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (gMsgWork.owner != 0 && Msg_IsCharacterReserved(gMsgWork.chr[gMsgWork.owner - 1]) == 0) {
                    ReserveListedCharacter(e, i, gMsgWork.chr[gMsgWork.owner - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (gMsgWork.n - (used + 1) >= 0 && placed != 0) {
                if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            }
            break;
        }
    }
}
#endif

typedef struct {
    f32 v[3];
} CueScale;

typedef struct {
    u8 pad0[0x8];
    f32 scale;              /* 0x8 */
    u8 padC[0x4];
} CueDef;

typedef struct {
    CueDef *defs;
    u32 unk4;
} CueKind;

extern CueKind gThingKinds[];
extern f32 D_006E2498[][5];
extern char D_0070A230[];

/* Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3
   binds a face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values.
   File 1 only. */
void Msg_ApplyActorCommand(CueActor *o, CueCommand *c) {
    char name[0x80];
    f32 size;

    if (o == NULL) {
        return;
    }
    o->active = 1;
    o->act[0] = 6;
    o->cueState = 2;
    o->cueKinds |= 1 << c->kind;
    switch (c->kind) {
    case 0:
        o->pos.x = c->w[0].f;
        o->pos.y = c->w[1].f;
        o->pos.z = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        break;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB40 = 1;
            o->unkB43 = c->w[1].i;
            o->unkB44 = c->w[5].i;
            if (c->w[4].i != 0 && o->unkB99 != 0) {
                o->unkB43 += 0x64;
            }
        } else {
            o->unkB40 = 0;
            o->unkB43 = o->character + c->w[1].i * 8;
            o->unkB41 = c->w[2].i;
            o->unkB42 = c->w[3].i;
            o->unkB44 = c->w[5].i;
        }
        o->unkB8B = c->w[6].i;
        if (o->unkB8B == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            func_005A5FC0(o);
        } else {
            if (o->variant == 0) {
                *(CueScale *)o->scale = *(CueScale *)gCharacterScales[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_006E2498[o->unkBB4][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = gThingKinds[o->unk3].defs[o->unk54D].scale;
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                }
            }
            func_005A5FC0(o);
        }
        o->cueState = 1;
        break;
    case 2:
        o->unkB48 = c->w[0].h.lo;
        o->unkB50 = c->w[1].i;
        *(CueScale *)o->aim = *(CueScale *)&c->w[2];
        o->unkB60 = c->w[5].i;
        o->unkB4C = gMsgWork.sets[c->w[0].h.hi].id;
        break;
    case 3:
        sprintf(name, D_0070A230, gOptionsScenario[0], gMsgWork.a, c->w[0].h.hi,
                (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(2, name);
        Char_BindFaceMotionSlot(o, c->w[1].h.lo, gMsgWork.a, c->w[0].h.hi);
        break;
    case 4:
        o->castsShadow = c->w[4].i;
        break;
    case 5:
        o->unkB64 = c->w[0].h.lo;
        o->unkB66 = c->w[0].h.hi;
        o->unkB68 = c->w[1].h.lo;
        o->unkC50 = o->unkB64;
        break;
    case 6:
        o->unkB70 = c->w[0].f;
        o->unkB6C = c->w[2].f;
        o->unkB6E = c->w[1].f;
        o->unkB74 = c->w[4].i;
        o->unkB78 = c->w[5].i;
        break;
    default:
        o->cueState = 0;
        break;
    }
}
