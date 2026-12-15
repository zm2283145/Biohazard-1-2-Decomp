/* FILE 2 ONLY | game > game flow > game setup > game_setup_12_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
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
#ifdef NON_MATCHING

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2
#endif

/* A cutscene's actor, as the command applier reads it. */
typedef struct CueActor {
    s8 active; /* 0x000 */
    s8 placed; /* 0x001 */
    u8 variant; /* 0x002 */
    u8 unk3; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    s8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    u16 angleX; /* 0x090 */
    u16 angleY; /* 0x092 */
    u16 angleZ; /* 0x094 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 padC0[0x54F - 0xC0];
    s8 castsShadow; /* 0x54F */
    u8 pad550[0xB50 - 0x550];
    s8 cueState; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 cueKinds; /* 0xB54: one bit per command kind seen */
    s8 unkB58; /* 0xB58 */
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    s8 unkB5B; /* 0xB5B */
    f32 unkB5C; /* 0xB5C */
    s32 unkB60; /* 0xB60 */
    s32 unkB64; /* 0xB64 */
    s32 unkB68; /* 0xB68 */
    f32 unkB6C; /* 0xB6C */
    f32 unkB70; /* 0xB70 */
    f32 unkB74; /* 0xB74 */
    s32 unkB78; /* 0xB78 */
    s16 unkB7C; /* 0xB7C */
    s16 unkB7E; /* 0xB7E */
    s16 unkB80; /* 0xB80 */
    u8 padB82[0xB84 - 0xB82];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s32 unkB8C; /* 0xB8C */
    s32 unkB90; /* 0xB90 */
    u8 padB94[0xBA3 - 0xB94];
    u8 unkBA3; /* 0xBA3: whether the actor keeps its own size */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 character; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBC8 - 0xBB2];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBD2 - 0xBCA];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC60 - 0xBD4];
    s16 unkC60; /* 0xC60 */
    u8 padC62[0x1100 - 0xC62];
} CueActor;

typedef union CueWord {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

/* One cutscene command: its kind at 0x01, then words that mean different things per kind. */
typedef struct CueCommand {
    u8 unk0;
    u8 kind; /* 0x01 */
    u8 unk2[2];
    CueWord w[7]; /* 0x04 */
} CueCommand;

extern f32 D_006E6CB0[][3];
extern f32 D_00724148[][5];
extern char D_00751EE0[];
extern u8 D_00361810[];
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0(void *o);
void start_named_AFS_member(s32 n, const char *name);
void claim_and_bind_face_motion_instance_candidate(void *o, u16 a, u8 b, u16 c);

/* The ids of D_0035FFD0's message sets, one every 0x8C bytes. */
typedef struct SetId {
    s32 id; /* 0x00 */
    u8 rest[0x8C - 4];
} SetId;
/* match: the jump table is found by the addresses the C does not name, so this one is named. */
extern SetId D_0036010C[];

/* Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a
   face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values. */
void apply_seven_cutscene_actor_command_kinds_candidate(CueActor *o, CueCommand *c) {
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
                *(Vec3 *)o->scale = *(Vec3 *)D_006E6CB0[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_00724148[o->unkBC8][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = D_00357500[o->unk3].defs[o->unkBD2].scale;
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
        claim_and_bind_face_motion_instance_candidate(o, c->w[1].h.lo, D_00361810[0], c->w[0].h.hi);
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

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

extern CastEntry *D_00360E80[16][8];
extern s16 D_003617F6; /* how many cast entries the message has */
extern s32 D_0036181C; /* the listed player that owns the item, plus 1 */
extern s32 D_0036190C; /* how many players the message lists */
ActorM *find_inactive_temporary_scene_actor(void);
void append_scene_character_reservation_unchecked(s8 v);
s32 func_005C0020(s32 v);
void configure_scene_actor(ActorM *actor, MsgSet *set, s32 flag);
void func_005BFFA0(void *src, s8 n);

/* Takes a player slot for the character, reserves it and sets it up from the message's set i. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    ActorM *actor = find_inactive_temporary_scene_actor();

    actor->unkBB0 = chr;
    append_scene_character_reservation_unchecked(actor->unkBB0);
    configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0036190C; k++) {
        if (func_005C0020(D_0035FFD0.chr[k]) == 0) {
            ReserveListedCharacter(e, i, D_0035FFD0.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* REWRITE | 213 words off (185 vs 308) | confidence high | next: the original writes the free-character search out four times (the two helpers become inline code) and reserves before configuring in one branch.
   When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken. */
void reserve_and_allocate_scene_character_instances_candidate(void) {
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
    func_005BFFA0(ids, nIds);
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = find_inactive_temporary_scene_actor();
            actor->unkBB0 = e->param;
            configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
            append_scene_character_reservation_unchecked(actor->unkBB0);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0036181C != 0 && func_005C0020(D_0035FFD0.chr[D_0036181C - 1]) == 0) {
                    ReserveListedCharacter(e, i, D_0035FFD0.chr[D_0036181C - 1]);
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
