/* FILE 2 ONLY | game > scripts > scripts_23_f2.c */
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
#include "vu0.h"
#ifdef NON_MATCHING

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2
#endif
#ifdef NON_MATCHING
extern s16 D_0023BD88; /* how many scene records */
void EvFlag_PutAsOurs(s32 id, s32 on);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void publish_actor_pending_interaction_code_candidate(void *o, s32 code);

/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */
typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x38 - 0x0];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB8 - 0x94];
    s8 placed;              /* 0xAB8 */
    u8 action;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    f32 unkACC;             /* 0xACC */
    u8 padAD0[0xBB1 - 0xAD0];
    u8 unkBB1;              /* 0xBB1 */
} PlacedActor;

extern SceneRec *D_0023BD90;
extern u8 D_006D6D70[];
extern Vec3 D_006D7720[];
extern Vec3 D_006D7780[];

/* REWRITE | 85 words off (185 vs 227) | confidence high | next: the original writes the similar cases (0, 7, 2 to 5) out instead of sharing the tail.
   Places an actor where the last scene record of a category says (position, facing, action and timer by the record's
   kind) and sets the record's event flag; kind 6 also publishes interaction 0xB. */
void place_actor_from_last_matching_category_one_scene_record_candidate(PlacedActor *o, s32 category) {
    SceneRec *rec;
    SceneRec *last = NULL;
    f32 mat[16];
    f32 dir[3];

    if (D_0023BD88 == 0x80) {
        return;
    }
    for (rec = D_0023BD90; rec != NULL; rec = rec->next) {
        if (rec->type == 1 && rec->category == (u8)category) {
            last = rec;
        }
    }
    if (last == NULL) {
        return;
    }
    o->action = D_006D6D70[last->kind];
    if (last->flag != 0xFFFF) {
        EvFlag_PutAsOurs(last->flag, 1);
        o->action = 0x31;
    }
    switch (last->kind) {
    case 0:
    case 7:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        o->unkACC = last->timer;
        break;
    case 1:
        o->unkAC8 = last->yaw - 0x8000;
        o->yaw = last->yaw - 0x8000;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7720[o->unkBB1].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = 0.0f;
        o->unkABB = last->pose;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkBB1].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case 6:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        publish_actor_pending_interaction_code_candidate(o, 0xB);
        return;
    }
    o->placed = 1;
}
#endif
#ifdef NON_MATCHING
#include "message.h"
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif
