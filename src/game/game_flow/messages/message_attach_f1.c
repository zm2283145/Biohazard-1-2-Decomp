// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > messages > message_attach_f1.c */
/* GAME.BIN: attaching a message's thing (a prop of a cutscene) to a node of a set's or another thing's model, the
   step Msg_RunThingMoves (message_frame.c) takes for a thing move of kind 3. It sits among the player code at
   0x005417C0, away from the other message functions. */

#include "common.h"
#include "message.h"
#include "vu0.h"

extern f32 kTwoPi;

#ifdef NON_MATCHING /* right length, 10 of 129 words differ: the three angle conversions use f2 and f3 the
                       other way round (the game keeps 65536 in f2 and kTwoPi in f3) and multiply in the
                       other order. Only MW 3.0.3 gives the game's length and hazard nops; 3.0b38 and b52
                       come out 2 words short */
/* File 1 only. */
static inline f32 Msg_AngleToRadians(f32 a) {
    return a * kTwoPi / 65536.0f;
}

/* Puts a thing on node n of what it attaches to (a set's or another thing's model; category 10 keeps its node
   matrices in another list). The thing takes the node's matrix and position, is moved by the move's offset scaled by
   the target's scale, and is turned by the move's angles (0x10000 a turn).
   File 1 only. */
void Msg_AttachThing(MsgThing *t, s32 to, MsgThingMove *m, s32 n) {
    f32 rx, ry, rz;
    u16 *ang;
    u8 *mm;
    u8 *o;
    u8 *p;
    f32 rot[16];
    Vec3 v;
    Vec3 w;

    p = (u8 *)t;
    o = (u8 *)to;
    mm = (u8 *)m;
    if (o[2] != 10) {
        Mat44 **q = (Mat44 **)(*(u8 **)(o + 0x34) + 0x820) + n;
        *(Mat44 *)(p + 0x30) = **q;
        flmatGetTrans(p + 0x20, *q);
    } else {
        Mat44 *src = (*(Mat44 ***)(o + 0x70))[n];
        *(Mat44 *)(p + 0x30) = *src;
        flmatGetTrans(p + 0x20, src);
    }
    flvecNormalize(p + 0x30);
    flvecNormalize(p + 0x40);
    flvecNormalize(p + 0x50);
    v = *(Vec3 *)(mm + 0xC);
    ang = (u16 *)(mm + 0x18);
    v.x *= ((f32 *)(o + 0xB4))[0];
    v.y *= ((f32 *)(o + 0xB4))[1];
    v.z *= ((f32 *)(o + 0xB4))[2];
    flvecApplyMat33(&w, &v, p + 0x30);
    ((f32 *)(p + 0x20))[0] = ((f32 *)(p + 0x20))[0] + w.x;
    ((f32 *)(p + 0x20))[1] = w.y + ((f32 *)(p + 0x20))[1];
    ((f32 *)(p + 0x20))[2] = w.z + ((f32 *)(p + 0x20))[2];
    flmatInit(rot);
    rx = Msg_AngleToRadians((s32)ang[0]);
    ry = Msg_AngleToRadians((s32)ang[1]);
    rz = Msg_AngleToRadians((s32)ang[2]);
    flmatRotXYZ33(rot, rx, ry, rz);
    flmatMul33(p + 0x30, rot, p + 0x30);
}
#endif
