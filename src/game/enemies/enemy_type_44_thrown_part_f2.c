// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_thrown_part_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 44: the parts it throws. */

#include "common.h"
#include "enemy_type_44_thrown_part_f2.h"

const SixPartSizes D_007503E0 = {
    {-5.0f, 0.0f, 5.0f, -6.0f, 0.0f, 6.0f},
};

const SixPartSizes D_00750400 = {
    {-3.0f, 0.0f, -3.0f, 0.0f, -3.0f, 0.0f},
};

const SixPartSizes D_00750420 = {
    {500.0f, 600.0f, 700.0f, 450.0f, 600.0f, 750.0f},
};

const Vec3 D_00750360[3] = {
    { -27.0f, 22.0f, -65.0f },
    { -18.0f, -7.0f, -52.0f },
    { -45.0f, 9.0f, -46.0f },
};

/* An angle in radians as the game keeps it, 0x10000 for a whole turn.
   File 2 only. */
static inline s16 Angle_FromRadians(f32 a) {
    return 0.5f + 65536.0f * a / 6.2831855f;
}

/* How fast something has to go up (`out`) to rise `height` units, in whole frames, which it returns.
   Runs when Enemy44_StepThrownPart calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s16 Enemy44_AimThrow(ActorF2 *o, f32 *out, f32 dist) {
    f32 k = gOptions.halfRate ? 2.0f : 1.0f;
    s16 n;

    o->unkD0 = -k;
    n = Math_SafeSqrt(2.0f * k * dist) / k;
    *out = (dist + 0.5f * k * ((f32)n * (f32)n)) / n;
    return n;
}

/* A part that is thrown at a target: it flies there, turned the way it goes, splashes on the floor and fades out.
   Runs as entry 2 of the table that Enemy_RunFrameSavingPlace reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy44_StepThrownPart(ActorF2 *o) {
    ActorF2 *by = o->target;
    u8 kind;
    f32 speed;
    f32 goal[3];

    if (by == NULL || o->timer1 < 0) {
        o->act[1] = 0xFF;
    }
    switch (o->act[1]) {
    case 0:
        o->act[1]++;
        o->visible = 1;
        o->castsShadow = 1;
        o->unkCE7 = 0xFF;
        if (by->act[0] == 2 && by->act[1] == 3) {
            ThreePartSizes sizes = D_007503C8;
            Vec3 step;
            SixPartSizes sides = D_007503E0;
            SixPartSizes lengths = D_00750400;
            SixPartSizes heights = D_00750420;
            f32 far;
            s16 frames;

            o->scaleX = o->scaleY = o->scaleZ = sizes.v[o->unk4 % 3];
            flvecApplyMat33(goal, (void *)&D_00750360[o->unk4 % 3], ((ModelHead *)by->model)->head);
            func_003404F0(o->pos, goal, &((ModelHead *)by->model)->head->pos.x);
            *(Vec3 *)goal = *(Vec3 *)o->unkC60;
            if (goal[0] < 5800.0f) {
                goal[0] = 5800.0f;
            }
            if (goal[0] > 7300.0f) {
                goal[0] = 7300.0f;
            }
            if (goal[2] < 6100.0f) {
                goal[2] = 6100.0f;
            }
            if (goal[2] > 8600.0f) {
                goal[2] = 8600.0f;
            }
            far = flvecCalcDistance(by->pos, goal);
            frames = Enemy44_AimThrow(o, &speed, heights.v[o->unk4 % 6]) * 2;
            step.x = sides.v[o->unk4 % 6];
            step.y = speed;
            step.z = far / frames + lengths.v[o->unk4 % 6];
            o->rot[2] = 0;
            o->rot[0] = 0;
            o->rot[1] = func_00346C50(o->pos, goal);
            flvecRotY(&step, 6.2831855f * (s32)(u16)o->rot[1] / 65536.0f);
            *(Vec3 *)o->velocity = step;
            o->unk9C = gFrameStep * 1092;
            select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 0x64, 0.0f, 0.0f);
            activate_actor_animation_track_banks(o);
            Effect_SpawnSpill(o, (Vec3 *)o->pos, 1);
            o->contactFlags |= 1;
        } else {
            o->act[1] = 0xFF;
        }
        break;
    case 1:
        o->act[1]++;
        o->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x20, 1);
    case 2: {
        f32 flat;
        f32 len;

        func_003404F0(o->pos, o->pos, o->velocity);
        o->velocity[1] += o->unkD0;
        if (o->velocity[1] == 0.0f) {
            o->rot[0] = 0;
        } else {
            Vec3_Sub(goal, o->pos, o->prevPos);
            flat = Math_SafeSqrt(goal[0] * goal[0] + goal[2] * goal[2]);
            len = flvecCalcLength(goal);
            if (len == 0.0f) {
                len = 0.0001f;
            }
            len = flArcCos(flat / len);
            if (goal[1] < 0.0f) {
                o->rot[0] = Angle_FromRadians(len);
            } else {
                o->rot[0] = -(s16)(u16)(s16)(s32)Angle_FromRadians(len);
            }
            Vec3_Sub(goal, o->pos, o->prevPos);
        }
        o->rot[2] += o->unk9C;
        o->floorY = Coll_GetFloorHeight(o->pos, &kind, 0xFF);
        len = o->floorY + 120.0f * o->scaleY;
        if (o->pos[1] < len) {
            o->act[1]++;
            o->rot[0] = -0x4000;
            o->pos[1] = len;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x21, 1);
            select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740((DrawObjFull *)o, 0x65, 0.0f, 0.0f);
            o->timer0 = o->timer1 = (s16)(o->unk1E8 - 20.0f) / gFrameStep;
        } else {
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        break;
    }
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[1]++;
            o->unkCE7 = 0;
            o->contactFlags |= 1;
        } else if (o->motionTracks == 8.0f) {
            o->castsShadow = 0;
            request_spatial_actor_sound_bank12(o, 7, 0);
        } else if (o->motionTracks == 10.0f) {
            Effect_SpawnSpill(o, (Vec3 *)o->pos, 2);
        } else if (!(o->motionTracks <= 20.0f)) {
            if (--o->timer1 >= 0) {
                o->unkCE7 = o->timer1 * 255 / o->timer0;
            }
        }
        break;
    default:
        o->visible = 0;
        o->contactFlags |= 1;
        o->act[0] = 1;
        o->act[3] = 0;
        o->act[2] = 0;
        o->act[1] = 0;
        break;
    }
}
