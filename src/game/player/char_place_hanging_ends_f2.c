// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_place_hanging_ends_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Four parts that hang on a character in File 2. */

#include "common.h"
#include "char_place_hanging_ends_f2.h"

Vec3 D_0071D5F0[3] = {
    { 0.0f, -10.6f, 10.5f },
    { 0.0f, -31.4f, 10.5f },
    { 0.0f, 0.0f, 9.1835e-41f },
};

/* Places the ends of four parts that hang from two bones, and keeps them out of the body.
   File 2 only. */
void Char_PlaceFourHangingEnds(ActorF2 *o) {
    Vec3 way;
    Vec3 off;
    HangingEndBone *root[4];
    HangingEndBone *tip[4];
    Vec3 at[4];
    Capsule cap;
    CapsuleInfo first;
    CapsuleInfo second;
    s32 i;
    s32 k;
    HangBones *set;

    if (o->form == 1) {
        set = &D_249BE0;
    } else {
        set = &D_249BD8;
    }
    for (i = 0; i < 4; i++) {
        root[i] = ((HangingEndsModel *)o->model)->parts[set->root[i]];
        tip[i] = ((HangingEndsModel *)o->model)->parts[set->tip[i]];
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 2; k++) {
            flvecApplyMat33(&at[i * 2 + k], &D_0071D5F0[k], root[i * 2]);
            at[i * 2 + k].x += root[i * 2]->pos.x;
            at[i * 2 + k].y += root[i * 2]->pos.y;
            at[i * 2 + k].z += root[i * 2]->pos.z;
        }
    }
    cap.r = 10.5f;
    off.x = 0.0f;
    off.y = -100.0f;
    off.z = 0.0f;
    flvecCopy(cap.p0, &root[0]->pos);
    flvecCopy(cap.p1, &root[1]->pos);
    hit_cap_pk(&cap, &first);
    flvecCopy(cap.p0, &root[2]->pos);
    flvecCopy(cap.p1, &root[3]->pos);
    hit_cap_pk(&cap, &second);
    for (i = 0; i < 2; i++) {
        way.x = at[i + 2].x - at[i].x;
        way.y = at[i + 2].y - at[i].y;
        way.z = at[i + 2].z - at[i].z;
        flvecNormalize(&way);
        off.x = 4.400000095367432f * way.x;
        off.y = 4.400000095367432f * way.y;
        off.z = 4.400000095367432f * way.z;
        flmatCopy(tip[i], root[0]);
        tip[i]->pos.x = at[i].x + off.x;
        tip[i]->pos.y = at[i].y + off.y;
        tip[i]->pos.z = at[i].z + off.z;
        if (Coll_SphereCapsule(&tip[i]->pos.x, &first, &off.x, 1.0f)) {
            tip[i]->pos.x = off.x;
            tip[i]->pos.y = off.y;
            tip[i]->pos.z = off.z;
        }
        off.x = -4.400000095367432f * way.x;
        off.y = -4.400000095367432f * way.y;
        off.z = -4.400000095367432f * way.z;
        flmatCopy(tip[i + 2], root[2]);
        tip[i + 2]->pos.x = at[i + 2].x + off.x;
        tip[i + 2]->pos.y = at[i + 2].y + off.y;
        tip[i + 2]->pos.z = at[i + 2].z + off.z;
        if (Coll_SphereCapsule(&tip[i + 2]->pos.x, &second, &off.x, 1.0f)) {
            tip[i + 2]->pos.x = off.x;
            tip[i + 2]->pos.y = off.y;
            tip[i + 2]->pos.z = off.z;
        }
    }
}
