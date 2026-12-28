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
extern u8 D_00360001[];
extern u8 D_0035FFFF[];

extern s8 D_00755BA0[];
s32 func_006B4BC0(u8 a, char *s);
extern f32 gCharacterScales[][3];
extern f32 D_00724148[][5];
extern u8 D_00360000[];

/* The ids of gMsgWork's message sets, one every 0x8C bytes. */
typedef struct SetId {
    s32 id; /* 0x00 */
    u8 rest[0x8C - 4];
} SetId;
/* match: the jump table is found by the addresses the C does not name, so this one is named. */
extern SetId D_0036010C[];

char D_00751EE0[32] = "VO%03d%02d%02d_%01d.adx";

char D_00751F90[16] = "%02d_%02d";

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
        sprintf(name, D_00751EE0, *(u16 *)&gOptionsScenario, D_00360000[0], c->w[0].h.hi, (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(1, name);
        Char_BindFaceMotionSlot(o, c->w[1].h.lo, D_00360000[0], c->w[0].h.hi);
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

/* Online, looks up the name made from the bytes at 0x361810 and 0x361811 in the group the byte at 0x36180F names, and
   keeps that entry's D_00755BA0 value in unk3D[1] (message use is a guess; it is cleared when a message ends).
   File 2 only. */
void Msg_LoadAckFlags(void) {
    char buf[0x80];
    s32 n;

    if (is_session_offline() == 0) {
        sprintf(buf, D_00751F90, (*(u8 *)&D_00360000), (*(u8 *)D_00360001));
        n = func_006B4BC0((*(u8 *)D_0035FFFF), buf);
        if (n >= 0) {
            gGame.unk3D[1] = D_00755BA0[n];
        }
    }
}
