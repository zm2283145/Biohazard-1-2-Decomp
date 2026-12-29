/* BOTH GAMES | game > not sorted yet > not_sorted_yet_16.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "sliding_model_f1.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

/* Two event flags. */
typedef struct {
    u16 flag[2];
} FlagPair;

extern f32 D_00239EA0;
extern f32 D_00239EA4;
extern f32 D_00239EA8;
extern DrawObjFull *gNpcList;
extern DrawObjFull gPlayers[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];
extern FlagPair D_0023A7B4;
extern f32 D_00239E1C;
extern s32 gJobHooks[];
extern u8 D_006DE4DC[];
void queue_actor_command_secondary_selector_byte_candidate(void *o, u8 sel);
void Job_Clear(void *j);
void Actor_QueueReaction(void *o, u8 code);
void EvFlag_PutAsOurs(u32 flag, s32 on);
void integrate_slider_velocity(void *t);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(SlidingModel *o);
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
void *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id,
                                                                            s32 variant, s32 flags);
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);
void Mtx_RotAngles(s16 rx, s16 ry, s16 rz, Mat44 *m);

typedef struct Obj250L Obj250L;

void Effect_ReleaseParts(Obj250L *p);
s32 Effect_Free(Obj250L *p);

/* In scenario 0x1C, room 0x21, sets the event flag that goes with object 0 or 1 of kind 0x13.
   File 1 only. */
void func_005457D0(s32 kind, s32 i) {
    FlagPair ids = D_0023A7B4;

    if (kind == 0x13 && gOptions.scenario == 0x1C && gOptions.room == 0x21 && (i == 0 || i == 1)) {
        EvFlag_PutAsOurs(ids.flag[i], 1);
    }
}

/* Releases an effect's matrix records and returns its slot to the pool.
   Both games. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Sends the first live kind-0x6A entity its command, then frees the calling task.
   File 1 only. */
void activate_first_linked_entity_kind6a_then_recycle_task_candidate(void *job) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0 && p->npcModel == 0x6A) {
            queue_actor_command_secondary_selector_byte_candidate(p, 1);
            break;
        }
    }
    Job_Clear(job);
}

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US_200)
/* SLES_515.89 and SLUS_207.65 v2.00: the widths of the choice cursor on its two words, per language. */
extern s8 gChoiceCursorWidths[][2];
#endif

/* NOT USED BY FILE 2: its own is in game/rooms/script_job_hooks_f2.c. */
/* When hook 0 is set, draws one of two boxes by its job's halfword at 0xC, and clears the hook.
   File 1 only. */
void draw_choice_cursor(void) {
    u8 *e = (u8 *)gJobHooks[1];
#ifdef VERSION_F1_PAL
    s16 width;
#endif

    if (e != NULL && gJobHooks[0] != 0) {
#ifdef VERSION_F1_PAL
        /* SLES_515.89: each language has its own widths for the two words, as in File 2. */
        if (FIELD(e, s16, 0xC) == 0) {
            width = gChoiceCursorWidths[gOptions.language][0];
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, width, 1, 0xC0C00000);
        } else {
            width = gChoiceCursorWidths[gOptions.language][1];
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, width, 1, 0xC0C00000);
        }
#elif defined(VERSION_F1_US_200)
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, gChoiceCursorWidths[gOptions.language][0], 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, gChoiceCursorWidths[gOptions.language][1], 1, 0xC0C00000);
        }
#elif defined(VERSION_F1_US)
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, 3, 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, 2, 1, 0xC0C00000);
        }
#else
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
#endif
        gJobHooks[0] = 0;
    }
}

/* Lets the sliding model go on until its wait is over, then sends it back along x with a growing speed (from -1, at
   most -9) for 180 frames.
   File 1 only. */
void begin_negative_x_acceleration_after_signed_timer_expiry_candidate(DrawObjFull *o) {
    s16 timer = o->timer0 - 1;

    o->timer0 = timer;
    if (timer < 0) {
        o->act[1]++;
        o->vel[0] = -1.0f;
        o->accel[0] = D_00239E1C;
        o->moveScale = -9.0f;
        o->pushLocal[0] = 0;
        o->timer0 = 0xB4;
    } else {
        integrate_slider_velocity(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate((SlidingModel *)o);
    }
}

/* Copies the sliding model's matrix from the room, moved along x by dx, and gives dx to the thing linked to it when
   that one is shown.
   File 1 only. */
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(SlidingModel *o) {
    flmatCopy(&o->bound->matrix, &D_00470090.partMtx[o->index]);
    o->bound->matrix.m[3][0] += o->dx;
    if (o->bound->link != NULL && o->bound->link->live != 0 && o->bound->link->shown != 0) {
        o->bound->link->x = o->dx;
    }
}

/* Stops camera n when it is the one in use and takes back our player's pending interaction.
   File 1 only. */
void clear_matching_notification_and_reset_selected_player_request_candidate(u8 n) {
    if (gRoomCamerasCurrent[0] == n) {
        D_003AEF56[0] = 0;
        D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
    }
    Actor_QueueReaction(OUR_ACTOR, 0);
}

/* The full angle of view for x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 * x), times
   D_00239EA8.
   Both games. */
f32 func_00590AE0(f32 x) {
    f32 a;
    if (x == 0.0f) {
        x = 1.0f;
    }
    a = 2.0f * flArcTan(D_00239EA4 / (D_00239EA0 * x));
    return a * D_00239EA8;
}

/* Puts effect 0x5C at pos, turned to yaw, and a burst of effect 0x19 the same way.
   Both games. */
void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(f32 *pos, s32 yaw) {
    Mat44 m;

    flmatInit((f32 *)&m);
    Mtx_RotAngles(0, yaw, 0, &m);
    Effect_SpawnStandard(&m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193);
    spawn_table_counted_directional_type19_effect_burst_candidate(pos, yaw, 5);
}
