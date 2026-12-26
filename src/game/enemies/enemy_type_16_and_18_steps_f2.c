// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_16_and_18_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* Steps of File 2's enemy types 16 and 18. */

#include "common.h"
#include "enemy_type_16_and_18_steps_f2.h"

/* How far apart two places are, without the height.
   File 2 only. */
static inline f32 Geom_FlatDistance(const f32 *a, const f32 *b) {
    f32 x = a[0] - b[0];
    f32 z = a[2] - b[2];

    return Math_SafeSqrt(x * x + z * z);
}

/* Holds its target and bites it until that one gets free or dies, then goes back into the water.
   Runs as entry 4 of the table that func_0058C570 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy16_StepBiteHeldTarget(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (who == NULL) {
        return;
    }
    o->moveFlags |= 0xD;
    o->enemyFlags |= 0x2000;
    switch (o->act[2]) {
    case 0:
        if (who->motionKind != 0xB0) {
            Enemy16_ChooseStep(o);
            return;
        }
        o->act[2]++;
        Char_StartMotionIfNew((DrawObjFull *)o, 0xB, 0.0f);
        activate_actor_animation_track_banks(o);
        o->timer1 = 4;
        o->timer0 = 62 / gFrameStep;
        o->unkBBB = 0;
        break;
    case 1:
        o->moveFlags |= 1;
        if (test_actor_and_related_flag176_bit_zero_candidate(o) == 0) {
            o->act[2] = 3;
            who->unkB36 = 0x63;
            Char_StartMotionIfNew((DrawObjFull *)o, 0xD, 0.0f);
            break;
        }
        if (o->unkB36 == 4 || who->motionKind != 0xB0) {
            o->act[2] = 3;
            Char_StartMotionIfNew((DrawObjFull *)o, 0xD, 0.0f);
            break;
        }
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->timer1 <= 0) {
                o->act[2] = 2;
                who->unkB36 = 0x63;
            }
        }
        break;
    case 2:
        if (who->hp < 2) {
            o->act[2] = 5;
            o->unkC9E = 1;
            Char_StartMotionIfNew((DrawObjFull *)o, 0xC, 0.0f);
        } else {
            o->act[2] = 3;
            Char_StartMotionIfNew((DrawObjFull *)o, 0xD, 0.0f);
        }
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            if (o->hp > 0) {
                func_0058D5F0(o, 1, 2);
            } else {
                func_0058D5F0(o, 3, 1);
            }
        }
        break;
    case 5:
        o->noHitTimer = 0xFF;
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            o->timer1 = 150 / gFrameStep;
            o->unkBBB = 1;
            o->pos[1] = o->waterY - 158.0f;
        }
        break;
    case 6:
        o->unkC9E = 1;
        if (--o->timer1 < 0) {
            func_0058D5F0(o, 1, 6);
        }
        break;
    }
}

/* Goes to the nearest item in the room, by the nav points on the way, to eat it.
   Runs as entry 8 of the table that Enemy_Update reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_StepGoToItem(ActorF2 *o) {
    u8 item;

    switch (o->act[2]) {
    case 0:
        o->unkC56 = ItemObj_FindNearestPickup(o->pos, o->unkD54);
        if (o->unkC56 == 0) {
            hand_actor_over_to_target(o);
            break;
        }
        o->act[2]++;
        Actor_ChangeMotion(o, 2, 0.0f);
        activate_actor_animation_track_banks(o);
        *(Vec3 *)o->unkD54 = D_003967D8[o->unkC56].at;
        o->unkCB6 = 0xFF;
        o->unkCB7 = Nav_NextPoint(o->unkC60, o->unkD54, o->pos);
        if (o->unkCB7 != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x38);
        }
        break;
    case 1:
        item = ItemObj_FindNearestPickup(o->pos, o->unkD54);
        if (item == 0) {
            o->act[2]++;
            break;
        }
        if (o->unkC56 != item) {
            o->unkC56 = item;
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->unkBB8_bytes[1]].speed);
        if (Geom_FlatDistance(o->unkD54, o->pos) < 50.0f) {
            Enemy_ChangeAction(o, 1, 9);
            o->act[3] = o->unkC56;
            break;
        }
        if (o->unkCB7 != 0xFF && o->unkCB6 != o->unkCB7) {
            if (Geom_FlatDistance(o->unkC60, o->pos) < 50.0f) {
                o->unkCB6 = o->unkCB7;
                o->unkCB7 = Nav_NextPoint(o->unkC60, o->unkD54, o->pos);
                if (o->unkCB7 != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x38);
                }
            }
        } else {
            *(Vec3 *)o->unkC60 = *(Vec3 *)o->unkD54;
        }
        o->rot[1] += S16_ClampAbs((s16)func_00346C50(o->pos, o->unkC60) - o->rot[1], o->unkBF8);
        break;
    case 2:
        if (--o->timer1 < 0) {
            hand_actor_over_to_target(o);
        }
        tick_actor_animation_tracks_candidate(o, gEnemySpeeds[o->unkBB8_bytes[1]].speed);
        break;
    }
}
