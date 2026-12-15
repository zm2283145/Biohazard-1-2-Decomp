/* FILE 2 ONLY | game > enemies > licker > licker_12_f2.c */
/* Licker (type 0).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_0071D860: 1 moving
 * (steps in D_0071D880), 2 attacking, 3 hurt (steps in jtbl_0071D8D0), 4 down or
 * dead (steps in jtbl_0071D8F0), 5 hidden until its enemy set may start (steps in jtbl_0071D920). */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"

/* The licker's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[0xC60 - 0xCC];
    f32 route[3];            /* 0xC60: the route point it heads for: thing.h's unkC44 */
    u8 padC6C[0xD18 - 0xC6C];
    f32 normal[3];           /* 0xD18: the normal of the surface it holds on to */
    u8 padD0C[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to that surface */
    f32 unkD28;              /* 0xD40 */
} Licker;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern f32 D_2491B4; /* 2 pi */
extern u32 D_0048AD90[]; /* the event flags */
extern Vec3 D_006DBDA0;
extern SpeedRow D_006F4DC0[];
extern void (*D_0071D880[])(Thing *); /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
s8 func_005FE090(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion,
                                                                                     f32 start);
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 Thing_PickTarget(Thing *t, s32 a);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.) */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Action 1. Looks at the players and the enemies (further and all round from the ceiling), picks a target in steps 4 to
   11, shows the licker without its part unkBAC[0] on the first frame of a step and runs the step. */
void func_005F8810(Thing *t) {
    f32 x;
    f32 y;
    s32 c;

    if (t->unkBA3 == 2) {
        y = 200.0f + ((Licker *)t)->unkD28;
        c = 0xFFFF;
    } else {
        y = t->unkBD0;
        c = t->unkC8C;
    }
    x = t->unkBCC;
    func_00604750(t, x, c, y, 0x10);
    if (t->act[1] >= 4 && t->act[1] <= 0xB) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->unkBAC[0]] = 0;
    }
    D_0071D880[t->act[1]](t);
    if ((t->act[1] >= 0 && t->act[1] <= 2) || t->act[1] == 0xA) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 5. Chases its target (motion 6) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action. */
void func_005F90A0(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 5) {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        } else {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        }
        break;
    case 1:
        left = t->unkE - 1;
        t->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else if (t->unkBD4 < 130.0f) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            if (func_005FE090(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((Licker *)t)->route) - t->rot[1], t->unkBDA);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Action 1, step 6. Chases its target (motion 7) along the route points, steering clear of edges and walls, until its
   wait is over or the target is within 130. Then picks the next action. */
void func_005F9240(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 6) {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        } else {
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        }
        break;
    case 1:
        left = t->unkE - 1;
        t->unkE = left;
        if (left < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else if (t->unkBD4 < 130.0f) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            if (func_005FE090(t) == 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((Licker *)t)->route) - t->rot[1], t->unkBDC);
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].unk4);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Action 3, step 1. Plays motion 0x22, then gets over the hit or goes down. */
void func_005FAC20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(t);
        }
        break;
    }
}

/* Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or
   ceiling it holds on to. */
void f2_func_005FD210(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (t->unkBA3 == 0) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
    } else if (t->act[0] == 1 && t->act[1] == 0xC) {
        flmatCopy(rot, t->mtx);
    } else if (t->unkBA3 == 1) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    } else if (t->unkBA3 == 2) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(licker->tilt, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(t->unk54A & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(&licker->vel.x, t->unk4E4, rot);
    licker->vel.x *= t->unkF0;
    licker->vel.y *= t->unkF0;
    licker->vel.z *= t->unkF0;
    t->pos[0] += licker->vel.x;
    t->pos[1] = IdF32(t->pos[1] + licker->vel.y);
    t->pos[2] = IdF32(t->pos[2] + licker->vel.z);
}

/* Keeps it on its surface: looks 50 out from it and 100 into it and moves the licker onto the point hit, when that has
   bits 0 and 20 of its kind set. */
void snap_actor_to_surface(Thing *t) {
    Licker *licker = (Licker *)t;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];

    from[0] = t->pos[0] + 50.0f * licker->normal[0];
    from[1] = t->pos[1] + licker->normal[1];
    from[2] = t->pos[2] + 50.0f * licker->normal[2];
    to[0] = t->pos[0] - 100.0f * licker->normal[0];
    to[1] = t->pos[1] - licker->normal[1];
    to[2] = t->pos[2] - 100.0f * licker->normal[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, licker->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set. */
void func_005FF790(Thing *t) {
    u16 room = D_00306590.scenario;

    if (room < 0x15 || room > 0x17) {
        return;
    }
    if (FlagTest(D_0048AD90, D_00306590.unk1C)) {
        t->visible = 0;
    }
}

/* Which way it faces: its heading, or on the ceiling a fixed direction (D_006DBDA0) turned by its heading and its
   tilt. */
s16 get_oriented_heading(Thing *t) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (t->unkBA3) {
    case 2:
        flvecRotY((f32 *)&dir, D_2491B4 * (s32)(u16)t->rot[1] / 65536.0f);
        flQuatCnv(((Licker *)t)->tilt, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return t->rot[1];
}
