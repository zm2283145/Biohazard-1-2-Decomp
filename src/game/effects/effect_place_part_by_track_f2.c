// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_place_part_by_track_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Where File 2 puts a part of an effect in a frame. */

#include "common.h"
#include "effect_place_part_by_track_f2.h"

/* Reads a part's colours from their channels.
   File 2 only. */
static inline void sample_piece(Obj250L *e, PieceScalePart *st) {
    PieceTrackSets *sets = e->unk1F4;
    PieceTrackSetA *a;
    u32 i;
    PieceTrackSetB *b;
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

/* Places a part of an effect by its motion for this frame: place, turn, size and picture. Returns whether there was a
   part.
   File 2 only. */
u8 Effect_PlacePartByTrack(Obj250L *e, ChildXform *part, s32 id, s32 how) {
    Vec3 at;
    SampledXform x;

    if (id != 0) {
        if (part != NULL) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            sample_piece(e, (PieceScalePart *)part);
            if (e->unk23C & 0x200) {
                Effect_SampleTextureOffsets(e, part, (u16)e->unk206, id - 1);
            } else {
                part->unk1C = part->unk20 = 0;
            }
            if (how & 4) {
                x.trans.x *= e->velocity[0];
                x.trans.y *= e->velocity[1];
                x.trans.z *= e->velocity[2];
                x.scale.x *= e->velocity[0];
                x.scale.y *= e->velocity[1];
                x.scale.z *= e->velocity[2];
            }
            if (e->mtx != NULL) {
                flvecApplyMat33(&at, &x.trans, e->mtx);
            } else {
                at = x.trans;
            }
            part->pos[0] = e->ofs[0] + at.x;
            part->pos[1] = e->ofs[1] + at.y;
            part->pos[2] = e->ofs[2] + at.z;
            part->rot = x.rot;
            part->scale = x.scale;
            part->origin[0] = part->origin[1] = part->origin[2] = 1.0f;
            if (e->unk23C & 0x400) {
                part->pos[0] += e->mtxCopy.m[3][0];
                part->pos[1] += e->mtxCopy.m[3][1];
                part->pos[2] += e->mtxCopy.m[3][2];
                Effect_PushPartTowardCamera(e, (EffectPart *)part, (f32)e->timer3);
                part->pos[0] -= e->mtxCopy.m[3][0];
                part->pos[1] -= e->mtxCopy.m[3][1];
                part->pos[2] -= e->mtxCopy.m[3][2];
            }
            return 1;
        }
    }
    return 0;
}
