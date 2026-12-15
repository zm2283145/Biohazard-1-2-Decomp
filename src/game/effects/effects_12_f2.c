/* FILE 2 ONLY | game > effects > effects_12_f2.c */
/* Effects. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "ver.h"

void func_003404F0(f32 *out, f32 *a, f32 *b);

/* The effect's children (Obj250L.partIds and parts) as one block.
   match: the original keeps one pointer to both; read as e->partIds[i] and e->parts[i] the loop is 2 instructions
   shorter. */
typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

void func_00620530(Obj250L *e);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s16 id, s16 flags);
#define D_004912C8 (*(s8 *)0x4912C8)
#define D_003B31F5 (*(u8 *)0x3B31F5)
extern s8 D_3134E4[];
extern u8 D_3134E8[];
void func_005ABAE0(void);

typedef struct {
    u8 pad00[0x60];
    s32 w[2]; /* 0x60 */
} EffectJob;
extern Vec3 *D_24A3C8[2];
extern u8 D_24A3D0[8];
void Job_Clear(void *j);
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);

/* Moves a falling effect by its velocity and keeps its follow-up point; ends it (and its children) when its owner is
   hidden or the effect reaches the owner's floor level, otherwise samples its children and ages it by 2. */
void func_0055FD20(Obj250L *e) {
    Thing *owner = e->target;
    PartList *list;
    s32 i;

    func_003404F0((f32 *)&e->pos, (f32 *)&e->pos, &FIELD(e, f32, 0xC0));
    FIELD(e, f32, 0xC4) += FIELD(e, f32, 0xD0);
    *(Vec3 *)e->ofs = e->pos;
    if (owner->visible == 0 || e->pos.y <= owner->unk170) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    if (e->unkE >= 0) {
        list = (PartList *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            s32 id = list->id[i];

            e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, list->part[i], id,
                e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
    }
}

/* Starts the callback task of a living player's effect unless one is running: their byte at 0x3134E4 becomes 15 and the
   low two bits of `flags` go to 0x3134E8. Does nothing when the byte at 0x4912C8 or 0x3B31F5 is set. */
void func_0068FCB0(ActorF2 *a, s32 flags) {
    if (D_004912C8 == 0 && a != NULL && a->unk540 > 0) {
        switch (D_003B31F5) {
        default:
            return;
        case 0:
            break;
        }
        if (D_3134E4[a->kind] < 0 && create_callback_task(a, func_005ABAE0) != 0) {
            D_3134E4[a->kind] = 0xF;
            D_3134E8[a->kind] = flags & 3;
        }
    }
}

/* Starts effect 4 at each position of the list chosen by the job's first value, giving each the job's second value,
   then ends the job. */
void func_006E6310(EffectJob *job) {
    f32 m[16];
    Vec3 *list;
    s32 i;
    s16 *e;

    flmatInit(m);
    list = D_24A3C8[job->w[0]];
    for (i = 0; i < D_24A3D0[job->w[0]]; i++) {
        e = func_005521C0(0, m, &list[i], 4);
        if (e != NULL) {
            e[6] = job->w[1];
        }
    }
    Job_Clear(job);
}
