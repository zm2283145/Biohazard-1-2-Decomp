// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > eff_sample_piece_channels.c */
/* Effects: choosing their model and colour, the splashes a character makes in water, and the steps some of them share.
   */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "effect_parts.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

struct EffectPart {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0xC: its effect's */
};

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} EffectPartTab;

void Effect_Free(Obj250L *p);

#ifndef VERSION_F2
Vec3 D_006DE5B0 = {
    0.0f,
    0.0f,
    1.0f,
};
#endif

/* Samples every type-11 channel of a piece's track list at the effect's frame as 1 - value / 16 into scale.
   Both games. */
void Eff_SamplePieceChannels(Obj250L *e, PieceScalePart *st) {
    PieceTrackSets *sets = e->unk1F4;
    PieceTrackSetB *b;
    PieceTrackSetA *a;
    u32 i;
    s32 off;

    a = sets->a;
    b = sets->b;
    off = a->table[st->block][st->row] * 0x98;
    for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
        PieceTrackChan *ch = (PieceTrackChan *)((u8 *)b + b->channelBase);
        u8 *keys;

        ch += ((PieceChanList *)(off + (s32)a->lists))->channel[i];
        keys = (u8 *)b + ch->keys;
        switch (ch->type) {
        case 11:
            st->scale[i] = 1.0f - Key_Interpolate((LightKey *)keys, e->timer2, ch->count) / 16.0f;
            break;
        }
    }
}

/* Frees a facing effect when its lifetime ends, otherwise samples its parts and offsets their yaw by camera angle.
   Both games. */
void Eff_StepFacingParts(Obj250L *e) {
    Vec3 v = D_006DE5B0;
    f32 l1;
    EffectPartTab *tab;
    ChildPartYaw *part;
    s32 i;
    s32 ang;
    s16 raw;
    s16 add;
    f32 l2;
    f32 len;

    if (e->act[0] == 0) {
        e->act[0]++;
        e->kind = 0x33;
        e->visible = 1;
        *(f32 *)&e->unkC0[8] = 1.0f;
        flvecApplyMat33_2((f32 *)e->unkC0, (f32 *)&e->mtxCopy);
        *(f32 *)&e->unkC0[4] = 0.0f;
    }
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    flvecApplyMat33_2(&v.x, (f32 *)&gViewMatrix);
    v.y = 0.0f;
    l1 = flvecCalcLength((f32 *)e->unkC0);
    l2 = flvecCalcLength(&v.x);
    len = l2 * l1;
    if (len != 0.0f) {
        raw = 0.5f + 65536.0f * flArcCos(flvecInnerProduct(&v.x, (f32 *)e->unkC0) / len) / D_00239D30;
        ang = (u16)raw;
    }
    if (ang > 0x4000) {
        ang = 0x8000 - ang;
    }
    add = ang * 5 / 9;
    tab = (EffectPartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        part = (ChildPartYaw *)tab->parts[i];
        if ((e->unkF4[i] = Effect_SamplePartPose(e, part, tab->ids[i])) != 0) {
            part->yaw += add;
        }
    }
    e->timer2 += 2;
}
