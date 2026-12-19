/* FILE 2 ONLY | game > game flow > messages > message_actors_f2.c */
/* The actors of a message in File 2: choosing the characters its set entries ask for (a draft, under NON_MATCHING) and
   applying one command to an actor. The actor record (CueActor) is in message_cue.h; File 1's code is in
   message_actors_f1.c. The last function, Msg_LoadAckFlags, keeps an online value that a message clears when it ends.
   */
#include "common.h"
#include "message_cue.h"
#include "game_setup.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"

extern char D_00751F90[];
extern s8 D_00755BA0[];
s32 func_006B4BC0(u8 a, char *s);
extern f32 gCharacterScales[][3];
extern f32 D_00724148[][5];
extern char D_00751EE0[];
extern u8 D_00361810[];

/* The ids of gMsgWork's message sets, one every 0x8C bytes. */
typedef struct SetId {
    s32 id; /* 0x00 */
    u8 rest[0x8C - 4];
} SetId;
/* match: the jump table is found by the addresses the C does not name, so this one is named. */
extern SetId D_0036010C[];

/* Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a
   face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values.
   File 2 only. */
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
        o->pos[0] = c->w[0].f;
        o->pos[1] = c->w[1].f;
        o->pos[2] = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        break;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB58 = 1;
            o->unkB5B = c->w[1].i;
            o->unkB5C = c->w[5].i;
            if (c->w[4].i != 0 && o->unkBB1 != 0) {
                o->unkB5B += 0x64;
            }
        } else {
            o->unkB58 = 0;
            o->unkB5B = o->character + c->w[1].i * 8;
            o->unkB59 = c->w[2].i;
            o->unkB5A = c->w[3].i;
            o->unkB5C = c->w[5].i;
        }
        o->unkBA3 = c->w[6].i;
        if (o->unkBA3 == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            func_005A5FC0(o);
        } else {
            if (o->variant == 0) {
                *(Vec3 *)o->scale = *(Vec3 *)gCharacterScales[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_00724148[o->unkBC8][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = gThingKinds[o->unk3].defs[o->unkBD2].scale;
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
        o->unkB60 = c->w[0].h.lo;
        o->unkB68 = c->w[1].i;
        *(Vec3 *)&o->unkB6C = *(Vec3 *)&c->w[2];
        o->unkB78 = c->w[5].i;
        o->unkB64 = D_0036010C[c->w[0].h.hi].id;
        break;
    case 3:
        sprintf(name, D_00751EE0, *(u16 *)0x3137BA, D_00361810[0], c->w[0].h.hi, (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(1, name);
        Char_BindFaceMotionSlot(o, c->w[1].h.lo, D_00361810[0], c->w[0].h.hi);
        break;
    case 4:
        o->castsShadow = c->w[4].i;
        break;
    case 5:
        o->unkB7C = c->w[0].h.lo;
        o->unkB7E = c->w[0].h.hi;
        o->unkB80 = c->w[1].h.lo;
        o->unkC60 = o->unkB7C;
        break;
    case 6:
        o->unkB88 = c->w[0].f;
        o->unkB84 = c->w[2].f;
        o->unkB86 = c->w[1].f;
        o->unkB8C = c->w[4].i;
        o->unkB90 = c->w[5].i;
        break;
    default:
        o->cueState = 0;
        break;
    }
}
#ifdef NON_MATCHING
#include "message.h"

extern CastEntry *D_00360E80[16][8];
extern s16 D_003617F6; /* how many cast entries the message has */
extern s32 D_0036181C; /* the listed player that owns the item, plus 1 */
extern s32 D_0036190C; /* how many players the message lists */
ActorM *Players_FindFreeSlot(void);
void configure_scene_actor(ActorM *actor, MsgSet *set, s32 flag);

/* Takes a player slot for the character, reserves it and sets it up from the message's set i.
   File 2 only. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    ActorM *actor = Players_FindFreeSlot();

    actor->unkBB0 = chr;
    Msg_AddReservedCharacter(actor->unkBB0);
    configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e.
   File 2 only. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0036190C; k++) {
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
            ReserveListedCharacter(e, i, gMsgWork.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* Draft (185 against 308 instructions): the original writes the free-character search out four times, where the two
   helpers here would become inline code, and reserves before configuring in one branch.
   When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken.
   File 2 only. */
void Msg_ReserveCharacters(void) {
    s8 ids[0x20];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    ActorM *actor;

    for (i = 0; i < D_003617F6; i++) {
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
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = Players_FindFreeSlot();
            actor->unkBB0 = e->param;
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(actor->unkBB0);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0036181C != 0 && Msg_IsCharacterReserved(gMsgWork.chr[D_0036181C - 1]) == 0) {
                    ReserveListedCharacter(e, i, gMsgWork.chr[D_0036181C - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (D_0036190C - (used + 1) >= 0 && placed != 0) {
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

/* Online, looks up the name made from the bytes at 0x361810 and 0x361811 in the group the byte at 0x36180F names, and
   keeps that entry's D_00755BA0 value in unk3D[1] (message use is a guess; it is cleared when a message ends).
   File 2 only. */
void Msg_LoadAckFlags(void) {
    char buf[0x80];
    s32 n;

    if (is_session_offline() == 0) {
        sprintf(buf, D_00751F90, (*(u8 *)0x361810), (*(u8 *)0x361811));
        n = func_006B4BC0((*(u8 *)0x36180F), buf);
        if (n >= 0) {
            gGame.unk3D[1] = D_00755BA0[n];
        }
    }
}
