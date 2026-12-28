// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_head_spot_and_entry_f2.c */
#define UPSTREAM_F2_PORT 1
/* Single steps of three of File 2's enemies. */

#include "common.h"
#include "enemy_head_spot_and_entry_f2.h"

/* Each entry selects a motion in D_0073C520 until the sentinel. */
u16 D_0073C910[] = {7, 8, 9, 27, 23, 24, 25, 26, 15, 0xFFFF};

/* Turns the head to the target, some way each frame; straight ahead when it goes for nobody, in some motions, and when
   the target is behind it.
   match: a goto here, as the original jumps the same way.
   Runs when Caterpillar_UpdateF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Caterpillar_TurnHeadToTarget(LookingActor *o, u8 fixed) {
    s16 ang[3];
    s16 motion;
    f32 y;
    Mat44 *head;
    Mat44 *neck;

    D_0024B1F4 = o->target;
    if (D_0024B1F4 == NULL) {
        ang[0] = ang[1] = ang[2] = 0;
    } else if ((u8)Caterpillar_CanGoForPlayer() == 0) {
        ang[0] = ang[1] = ang[2] = 0;
    } else {
        for (D_24B200 = 0;; D_24B200++) {
            if (fixed == 0) {
                if (D_0073C910[D_24B200] == 0xFFFF) {
                    break;
                }
                motion = D_0073C520[D_0073C910[D_24B200]].motion;
            }
            if (motion == o->motion) {
                ang[0] = ang[1] = ang[2] = 0;
                goto done;
            }
        }
        head = o->model->head;
        neck = D_0024B1F4->model->neck;
        y = head->m[3][1];
        head->m[3][1] = neck->m[3][1];
        neck->m[3][1] = y;
        Geom_PitchAndHeadingTo(ang, head->m[3], neck->m[3]);
        ang[1] -= o->rot[1];
        if ((u16)ang[1] < 0x8000) {
            if ((u16)ang[1] > 0x4000) {
                ang[0] = ang[1] = 0;
            } else if ((u16)ang[1] > 0x2800) {
                ang[1] = 0x2800;
            }
        } else if ((u16)ang[1] < 0xC000) {
            ang[0] = ang[1] = 0;
        } else if ((u16)ang[1] < 0xD800) {
            ang[1] = -0x2800;
        }
        if ((u16)ang[0] < 0x8000) {
            if ((u16)ang[0] > 0x1800) {
                ang[0] = 0x1800;
            }
        } else if ((u16)ang[0] < 0xEC00) {
            ang[0] = -0x1400;
        }
    }
done:
    if (o->look[1] < ang[1]) {
        o->look[1] += 0x380;
        if (o->look[1] >= ang[1]) {
            o->look[1] = ang[1];
        }
    }
    if (o->look[1] > ang[1]) {
        o->look[1] -= 0x380;
        if (o->look[1] <= ang[1]) {
            o->look[1] = ang[1];
        }
    }
    if (o->look[0] < ang[0]) {
        o->look[0] += 0x380;
        if (o->look[0] >= ang[0]) {
            o->look[0] = ang[0];
        }
    }
    if (o->look[0] > ang[0]) {
        o->look[0] -= 0x380;
        if (o->look[0] <= ang[0]) {
            o->look[0] = ang[0];
        }
    }
    o->look[2] = 0;
    apply_three_signed_angles_to_selected_model_node_matrix40((Actor *)o, 0x13, o->look);
}

/* Goes to the one of two spots whose event flag is set, the nearer one when both are, and starts the next step there.
   Runs as entry 14 of the table that func_005D4E30 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy32_StepGoToOpenSpot(Walker32 *o) {
    s32 hit;
    s32 open;
    f32 dist;
    s16 turn;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_ChangeMotionSlow((ActorD *)o, 3, 0.0f);
        activate_actor_animation_track_banks(o);
        open = 0;
        if ((gEventFlags[1] & 0x40000000) && !(gEventFlags[3] & 0x08000000)) {
            open |= 1;
        }
        if ((gEventFlags[1] & 0x80000000) && !(gEventFlags[3] & 0x10000000)) {
            open |= 2;
        }
        switch (open) {
        case 1:
            o->side = 0;
            break;
        case 2:
            o->side = 1;
            break;
        case 3:
            if (flvecCalcDistance(o->pos, &D_0071C4B0[0]) <= flvecCalcDistance(o->pos, &D_0071C4B0[1])) {
                o->side = 0;
            } else {
                o->side = 1;
            }
            break;
        default:
            Enemy32_ChooseNextAction(o);
            return;
        }
        o->goal = D_0071C4B0[o->side];
        o->timer1 = 600 / gFrameStep;
        Enemy32_SteerAlongNav(o, &o->goal, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((ActorF2 *)o, gEnemySpeeds[o->speed].speed);
        if (--o->timer1 < 0) {
            Enemy32_ChooseNextAction(o);
            break;
        }
        if (!(gEventFlags[1] & 0x40000000) && !(gEventFlags[1] & 0x80000000)) {
            Enemy32_ChooseNextAction(o);
            break;
        }
        dist = Enemy32_SteerAlongNav(o, &o->goal, 1);
        turn = (s16)func_00346C50(o->pos, &o->goal.x) - o->rot[1];
        if (dist < o->near && turn < 0x2000 && turn > -0x2000) {
            /* match: Coll_IsBlockedOnGrid0 has no prototype here: the original takes its result as a full int. */
            if (Coll_IsBlockedOnGrid0(o->pos, &o->goal.x, 0x20FFFF, 0, &hit) == 0) {
                Actor_SetAction(o, 2, 5);
                o->act[3] = o->side & 1;
            }
        }
        break;
    }
}
