/* GAME.BIN: drift of the state-one actors. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xC0];
    f32 velocity[3];
} DriftView;

void flmatInit(f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

/* match: the y and z additions load position before velocity. */
static inline f32 F32Val(f32 v) {
    return v;
}

/* Action 3/5 uses only yaw. Flag 8 suppresses horizontal scaling for this step. */
void func_00658630(Thing *t) {
    DriftView *v = (DriftView *)t;
    f32 m[16];
    f32 s[16];
    f32 py;
    f32 pz;

    flmatInit(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (!(t->unk54A & 8)) {
        flmatMakeScale(t->scale[0], 1.0f, t->scale[2], s);
        flmatMul33_2(m, s);
    }
    t->unk54A &= 0xFFF7;
    flvecApplyMat33(v->velocity, t->unk4E4, m);
    v->velocity[0] *= t->unkF0;
    v->velocity[1] *= t->unkF0;
    v->velocity[2] *= t->unkF0;
    t->pos[0] += v->velocity[0];
    py = F32Val(t->pos[1]);
    t->pos[1] = py + v->velocity[1];
    pz = F32Val(t->pos[2]);
    t->pos[2] = pz + v->velocity[2];
}
