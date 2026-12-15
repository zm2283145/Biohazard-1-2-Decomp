/* FILE 1 ONLY | game > game flow > game setup > game_setup_10_f1.c */
/* GAME.BIN (File 1): guarded drafts of large functions that behave like the original but are not byte-matched. Each sits
   under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
extern u16 D_003065AA[];        /* the scenario */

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
DrawObjFull *find_inactive_temporary_scene_actor(void);
void append_scene_character_reservation_unchecked(u8 v);
s32 func_005C0020(s32 v);
void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s32 flag);
void func_005BFFA0(void *src, s8 n);
#ifdef NON_MATCHING /* draft, same behaviour: the original writes the free-character search out four times (188 against 308 instructions) */
/* Takes a player slot for the character, reserves it and sets it up from the message's set i. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    DrawObjFull *actor = find_inactive_temporary_scene_actor();

    actor->unkB98 = chr;
    append_scene_character_reservation_unchecked(actor->unkB98);
    configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0035FFD0.n; k++) {
        if (func_005C0020(D_0035FFD0.chr[k]) == 0) {
            ReserveListedCharacter(e, i, D_0035FFD0.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken. */
void reserve_and_allocate_scene_character_instances_candidate(void) {
    s8 ids[0x20];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    for (i = 0; i < D_0035FFD0.unk16; i++) {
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
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    func_005BFFA0(ids, nIds);
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = find_inactive_temporary_scene_actor();
            actor->unkB98 = e->param;
            configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
            append_scene_character_reservation_unchecked(actor->unkB98);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0035FFD0.owner != 0 && func_005C0020(D_0035FFD0.chr[D_0035FFD0.owner - 1]) == 0) {
                    ReserveListedCharacter(e, i, D_0035FFD0.chr[D_0035FFD0.owner - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (D_0035FFD0.n - (used + 1) >= 0 && placed != 0) {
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

/* A cutscene's actor and one command record for it (kind at 0x01; the words after it mean different things per kind). */
typedef struct {
    s8 active;              /* 0x0 */
    s8 placed;              /* 0x1 */
    u8 variant;             /* 0x2 */
    u8 unk3;                /* 0x3 */
    u8 pad4[0x8 - 0x4];
    s8 act[4];              /* 0x8 */
    u8 padC[0x38 - 0xC];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x90 - 0x44];
    u16 angleX;             /* 0x90 */
    u16 angleY;             /* 0x92 */
    u16 angleZ;             /* 0x94 */
    u8 pad96[0xB4 - 0x96];
    f32 scale[3];           /* 0xB4 */
    u8 padC0[0x54D - 0xC0];
    u8 unk54D;              /* 0x54D */
    u8 pad54E[0x553 - 0x54E];
    s8 castsShadow;         /* 0x553 */
    u8 pad554[0xB38 - 0x554];
    s8 cueState;            /* 0xB38 */
    u8 padB39[0xB3C - 0xB39];
    u32 cueKinds;           /* 0xB3C */
    s8 unkB40;              /* 0xB40 */
    s8 unkB41;              /* 0xB41 */
    s8 unkB42;              /* 0xB42 */
    s8 unkB43;              /* 0xB43 */
    f32 unkB44;             /* 0xB44 */
    s32 unkB48;             /* 0xB48 */
    s32 unkB4C;             /* 0xB4C */
    s32 unkB50;             /* 0xB50 */
    f32 aim[3];             /* 0xB54 */
    s32 unkB60;             /* 0xB60 */
    s16 unkB64;             /* 0xB64 */
    s16 unkB66;             /* 0xB66 */
    s16 unkB68;             /* 0xB68 */
    u8 padB6A[0xB6C - 0xB6A];
    s16 unkB6C;             /* 0xB6C */
    s16 unkB6E;             /* 0xB6E */
    f32 unkB70;             /* 0xB70 */
    s32 unkB74;             /* 0xB74 */
    s32 unkB78;             /* 0xB78 */
    u8 padB7C[0xB8B - 0xB7C];
    u8 unkB8B;              /* 0xB8B */
    u8 padB8C[0xB98 - 0xB8C];
    u8 character;           /* 0xB98 */
    u8 unkB99;              /* 0xB99 */
    u8 padB9A[0xBB4 - 0xB9A];
    u16 unkBB4;             /* 0xBB4 */
    u8 padBB6[0xC50 - 0xBB6];
    s16 unkC50;             /* 0xC50 */
    u8 padC52[0xC60 - 0xC52];
} CueActor;

typedef union {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

typedef struct {
    u8 unk0;
    u8 kind;            /* 0x01 */
    u8 unk2[2];
    CueWord w[7];       /* 0x04 */
} CueCommand;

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

extern CueKind D_00357500[];
extern f32 D_006E2498[][5];
extern char D_0070A230[];
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0(void *o);
void start_named_AFS_member(s32 n, const char *name);
void claim_and_bind_face_motion_instance_candidate(void *o, u16 a, u8 b, u16 c);

/* Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3
   binds a face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values. */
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
                *(CueScale *)o->scale = *(CueScale *)D_006E6CB0[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_006E2498[o->unkBB4][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = D_00357500[o->unk3].defs[o->unk54D].scale;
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
        o->unkB4C = D_0035FFD0.sets[c->w[0].h.hi].id;
        break;
    case 3:
        sprintf(name, D_0070A230, D_003065AA[0], D_0035FFD0.a, c->w[0].h.hi, (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(2, name);
        claim_and_bind_face_motion_instance_candidate(o, c->w[1].h.lo, D_0035FFD0.a, c->w[0].h.hi);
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
