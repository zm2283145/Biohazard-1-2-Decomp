/* BOTH GAMES | game > not sorted yet > not_sorted_yet_16.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "vu0.h"
#include "actor_step.h"

#define OUR_ACTOR (&D_00476DD0[D_0048BF60.unk1D])

/* Two event flags. */
typedef struct {
    u16 flag[2];
} FlagPair;

typedef struct {
    s8 live;            /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 unk2[0x38 - 2];
    f32 x;              /* 0x38 */
} XLink;

typedef struct {
    u8 unk0[0x30];
    f32 x;              /* 0x30 */
    u8 unk34[0x64 - 0x34];
    XLink *link;        /* 0x64 */
} XBound;

typedef struct {
    u8 unk0[6];
    u8 index;           /* 0x06 */
    u8 unk7[0xD8 - 7];
    f32 dx;             /* 0xD8 */
    u8 unkDC[0xC40 - 0xDC];
    XBound *bound;      /* 0xC40 */
} XMover;
extern f32 D_00239EA0;
extern f32 D_00239EA4;
extern f32 D_00239EA8;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull D_00476DD0[];
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];
extern FlagPair D_0023A7B4;
extern f32 D_00239E1C;
extern s32 D_00387650[];
extern u8 D_006DE4DC[];
void queue_actor_command_secondary_selector_byte_candidate(void *o, u8 sel);
void Job_Clear(void *j);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void EvFlag_PutAsOurs(u32 flag, s32 on);
void integrate_slider_velocity(void *t);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(XMover *o);
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color);
void *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id,
                                                                            s32 variant, s32 flags);
void spawn_table_counted_directional_type19_effect_burst_candidate(f32 *pos, s32 yaw, s32 n);
void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);

typedef struct Obj250L Obj250L;

void release_render_work_child_matrix_records_candidate(Obj250L *p);
s32 func_00620530(Obj250L *p);

/* In scenario 0x1C, room 0x21, sets the event flag that goes with object 0 or 1 of kind 0x13. */
void func_005457D0(s32 kind, s32 i) {
    FlagPair ids = D_0023A7B4;

    if (kind == 0x13 && D_00306590.scenario == 0x1C && D_00306590.unk1C == 0x21 && (i == 0 || i == 1)) {
        EvFlag_PutAsOurs(ids.flag[i], 1);
    }
}

/* Releases an effect's matrix records and returns its slot to the pool. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void release_room_gated_effect_resources(Obj250L *p) {
    release_render_work_child_matrix_records_candidate(p);
    func_00620530(p);
}

/* Sends the first live kind-0x6A entity its command, then frees the calling task. */
void activate_first_linked_entity_kind6a_then_recycle_task_candidate(void *job) {
    DrawObjFull *p;

    for (p = D_0023BE04; p != NULL; p = p->next) {
        if (p->active != 0 && p->unkBB4 == 0x6A) {
            queue_actor_command_secondary_selector_byte_candidate(p, 1);
            break;
        }
    }
    Job_Clear(job);
}

/* NOT USED BY FILE 2: its own is in game/rooms/rooms_9_f2.c. */
/* When hook 0 is set, draws one of two boxes by its job's halfword at 0xC, and clears the hook. */
void func_00575030(void) {
    u8 *e = (u8 *)D_00387650[1];

    if (e != NULL && D_00387650[0] != 0) {
        if (FIELD(e, s16, 0xC) == 0) {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
        D_00387650[0] = 0;
    }
}

/* Lets the sliding model go on until its wait is over, then sends it back along x with a growing speed (from -1, at
   most -9) for 180 frames. */
void begin_negative_x_acceleration_after_signed_timer_expiry_candidate(DrawObjFull *o) {
    s16 timer = o->unkC - 1;

    o->unkC = timer;
    if (timer < 0) {
        o->act[1]++;
        o->unkC0[0] = -1.0f;
        o->unkCC[0] = D_00239E1C;
        o->unkF0 = -9.0f;
        o->unkD8[0] = 0;
        o->unkC = 0xB4;
    } else {
        integrate_slider_velocity(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate((XMover *)o);
    }
}

/* Copies the sliding model's matrix from the room, moved along x by dx, and gives dx to the thing linked to it when
   that one is shown. */
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(XMover *o) {
    flmatCopy((Mat44 *)o->bound, &D_00470090.partMtx[o->index]);
    o->bound->x += o->dx;
    if (o->bound->link != NULL && o->bound->link->live != 0 && o->bound->link->shown != 0) {
        o->bound->link->x = o->dx;
    }
}

/* Stops camera n when it is the one in use and takes back our player's pending interaction. */
void clear_matching_notification_and_reset_selected_player_request_candidate(u8 n) {
    if (D_003AEF55[0] == n) {
        D_003AEF56[0] = 0;
        D_003AEF84[D_003AEF55[0]].used = 0;
    }
    publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
}

/* The full angle of view for x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 * x), times
   D_00239EA8. */
f32 func_00590AE0(f32 x) {
    f32 a;
    if (x == 0.0f) {
        x = 1.0f;
    }
    a = 2.0f * flArcTan(D_00239EA4 / (D_00239EA0 * x));
    return a * D_00239EA8;
}

/* Puts effect 0x5C at pos, turned to yaw, and a burst of effect 0x19 the same way. */
void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(f32 *pos, s32 yaw) {
    Mat44 m;

    flmatInit((f32 *)&m);
    func_00340210(0, yaw, 0, &m);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193);
    spawn_table_counted_directional_type19_effect_burst_candidate(pos, yaw, 5);
}

#ifndef VERSION_F2
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(
    Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

/* Spawns effect 0x5C at pos turned by yaw, three rotated pairs of effects 0x3C and 0x3D, and optional sound sfx. */
void Eff_SpawnTurned5cPairs(void *pos, s32 yaw, s32 sfx) {
    Vec3 world;
    Mat44 m;
    ThreeOffsetVecs offsets = D_006D7D70;
    Obj250L *e;
    s32 i;

    flmatInit((f32 *)&m);
    func_00340310(0, (s16)yaw, 0, &m);
    e = create_child_render_work_and_optional_parent_matrix_candidate(
        &m, pos, D_006DE4DC[0], 0x5C, 0, 0x1A193, update_effect_with_random_yaw);
    if (e != NULL) {
        e->unk23E = 0x100;
        e->scale = 0.5f;
    }
    for (i = 0; i < 3; i++) {
        flvecApplyMat33(&world.x, &offsets.v[i].x, (f32 *)&m);
        func_003404F0(&world.x, pos, &world.x);
        create_child_render_work_with_default_callback_tail_adapter_candidate(&m, &world.x, -1, 0x3C, 1, 0x1A193);
        create_child_render_work_with_default_callback_tail_adapter_candidate(&m, &world.x, -1, 0x3D, 1, 0x1A193);
    }
    if (sfx != -1) {
        request_bank2_sound_remapped(pos, sfx);
    }
}
#endif
