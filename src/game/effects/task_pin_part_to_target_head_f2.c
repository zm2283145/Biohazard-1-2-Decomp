// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > task_pin_part_to_target_head_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A part of an enemy that stays on its target's head in File 2. */

#include "common.h"
#include "task_pin_part_to_target_head_f2.h"

Vec3 D_00715CB0 = {
    0.0f, 8.0f, -7.0f,
};

/* A bone of a model.
   File 2 only. */
static inline BonePlace *part_of(TargetHeadModel *m, s32 n) {
    return m->parts[n];
}

/* Puts a bone of a model at a place.
   File 2 only. */
static inline void set_part_pos(TargetHeadModel *m, s32 n, Vec3 *from) {
    m->parts[n]->pos = *from;
}

/* Keeps a part of an enemy on the head of the one it holds, as long as motion 0x15F runs.
   File 2 only. */
void Task_PinPartToTargetHead(ActorF2 *o) {
    Vec3 at = D_00715CB0;
    ActorF2 *who = o->owner;
    DrawObjFull *by = who->target;

    if (who->unk1F2 != 0x15F) {
        who->unkC55 = 1;
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        flmatScaleFactor33(part_of(who->model, o->kind), by->scale[0],
                           by->scale[1], by->scale[2]);
        set_part_pos(who->model, o->kind, &((TargetHeadModel *)by->model)->head->pos);
        flvecRotY(&at, 6.2831855f * (f32)(s32)(u16)by->rot[1] / 65536.0f);
        part_of(who->model, o->kind)->pos.x += at.x * by->scale[0];
        part_of(who->model, o->kind)->pos.y += at.y * by->scale[1];
        part_of(who->model, o->kind)->pos.z += at.z * by->scale[2];
        if (who->unkC55 != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        Task_Free(o);
    }
}
