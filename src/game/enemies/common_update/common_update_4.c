/* BOTH GAMES | game > enemies > common update > common_update_4.c */
/* What every enemy shares: taking damage, its target, and finding its way along a route or to the target. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_00386310[0x100];   /* per enemy set: a timer (0xFF: off) */
extern DrawObjFull D_00476DD0[];    /* the players */
extern Npc D_003E8230[];            /* the NPCs */
extern u8 D_006F75E0[4][8][8];  /* per difficulty and kind: timers to pick from */
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Player_CountHit(void *p);
void accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(Thing *t);
void draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(Thing *t, u8 a);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
s32 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 get_collision_header_dynamic_two_bit_state_candidate(s32 hit);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_9_f2.c. */
/* Takes the damage at 0x138 off t's health, unless it can't die (0x7FFF). Returns 1 when that killed an enemy that is
   ours to run (counted for p, who hit it); one another machine runs stays at 1 health. When ours lives, the hit
   counts toward unkC2E, and 2 is returned once that reaches lim. 0 otherwise. */
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *p, s16 lim) {
    s32 r = 0;
    s32 dead = 0;
    s16 hp = t->hp;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (hp > 0 && t->hp <= 0) {
            dead = 1;
        }
    } else if (hp < 0) {
        dead = 1;
    }
    if (dead) {
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            Player_CountHit(p);
            r = 1;
        } else {
            t->hp = 1;
        }
    }
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) && t->hp > 0) {
        accumulate_actor_contact_response_score_from_damage_word_and_difficulty_candidate(t);
        if (t->unkC2E >= lim) {
            r = 2;
        }
    }
    return r;
}

/* Makes NPC who & 0x7F (bit 0x80 set) or player who the target of t. */
void bind_actor_target_from_packed_group_and_slot_byte_candidate(Thing *t, u8 who) {
    t->unkC26 = who & ~0x80;
    if (who & 0x80) {
        t->unkC25 = 1;
        t->target = &D_003E8230[t->unkC26 % 10];
    } else {
        t->unkC25 = 0;
        t->target = &D_00476DD0[t->unkC26 & 3];
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/common_update/common_update_8_f2.c. */
/* Moves t along a route of the given group (any group when unkB9A is set): from the node at its feet when restart is
   0, else on to the next node once it is within 50 of the one it walks to. Tells the other players (event 0x38). */
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->unkB9A != 0) {
        g = -1;
    } else {
        g = group;
    }
    if (restart == 0) {
        t->unkC9B = flGetHierarchySI(t->pos, g);
        t->unkC9A = t->unkC9B;
        t->unkC9B = Nav_NeighbourToward(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
        if (t->unkC9B != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
    } else {
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = Nav_NeighbourToward(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Keeps t on its way to its target. restart 0 plans a route at once. After that it looks every 4th frame, from 20
   above the floor, at the target and 55 ahead of itself: in sight, it walks straight at the target; out of sight or
   blocked, it plans a route, and plans on each time it is within 50 of the point it walks to. Tells the other players
   of a new route (event 0x38). */
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart) {
    s32 hit;
    f32 from[3];
    f32 to[3];
    f32 v[3];
    f32 off[3];
    Thing *p = t->target;
    u8 blocked;
    s32 ray;
    f32 dx;
    f32 dz;

    if (restart == 0) {
        t->unkC9D = 4;
        t->unkC39 = 0;
        t->unkC9B = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
        if (t->unkC9B == 0xFF) {
            return;
        }
        if (t->unkB9C == 1) {
            return;
        }
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        return;
    }
    if (--t->unkC9D <= 0) {
        t->unkC9D = 4;
        *(Vec3 *)from = *(Vec3 *)t->pos;
        *(Vec3 *)to = *(Vec3 *)p->pos;
        from[1] += 20.0f;
        to[1] += 20.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 55.0f;
        Thing_RotateVector(t, v, off);
        v[0] = t->pos[0] + off[0];
        v[1] = t->pos[1] + off[1];
        v[2] = t->pos[2] + off[2];
        t->unkC9C = 0;
        Zone_Trigger(50.0f, v, t, 1);
        blocked = 0;
        ray = Coll_IsBlockedOnGrid0(from, to, 0x20FFFF, 0, &hit);
        if (ray == 1) {
            if (get_collision_header_dynamic_two_bit_state_candidate(hit) != 2) {
                blocked = 1;
            }
        }
        if (blocked || t->unkC9C) {
            if (t->unkC39) {
                t->unkC39 = 0;
                t->unkC9B = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
                if (t->unkC9B == 0xFF) {
                    return;
                }
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        } else if (t->unkC39 == 0) {
            t->unkC39 = 1;
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)p->pos;
        }
    }
    if (t->unkC39 == 0) {
        dx = ((f32 *)t->unkC44)[0] - t->pos[0];
        dz = ((f32 *)t->unkC44)[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9B = Nav_NextPoint((f32 *)t->unkC44, p->pos, t->pos);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
            }
        }
    }
}

/* Sets t's set's timer (D_00386310) to a random one of the 8 for kind. */
void draw_difficulty_bucket_value_into_actor_owner_control_slot_candidate(Thing *t, u8 kind) {
    u8 r = random_number(1) & 7;

    D_00386310[t->set] = D_006F75E0[D_0048C01A[0] & 3][kind][r];
}
