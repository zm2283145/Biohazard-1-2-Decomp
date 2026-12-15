/* FILE 2 ONLY | game > player > player_32_f2.c */
/* Player. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "gamecond.h"
#include "rwork.h"
#include "motionm.h"
#include "thing.h"
#include "job.h"
#include "vu0.h"

extern u8 D_003FFCA0[][0xDB0];      /* the room's things, as large as File 2 has them */
extern DrawObjFull D_00476DD0[];
extern u8 D_0048AE20[0x10];
extern u8 D_0048AE30[0x10];
extern u8 D_0048AE50[0x10];
extern u8 D_0048AE70[0x10];
extern EnemySet D_0071A030[];
s32 is_session_submode_1_or_2(void);
void func_00562600(ActorF2 *a);
void func_0056A380(ActorF2 *a);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void func_0058D640(ActorF2 *a);
void func_005D98B0(ActorF2 *a);
void func_0062ECA0(Actor6c *a);
void *func_00634C00(s32 n, s32 a);
void Char_SaveStart(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind);
void func_00659200(ActorF2 *a);
void *memset(void *dst, s32 c, u32 n);

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);

typedef struct {
    u8 pad0[0xCBC];
    f32 savedPos[3];    /* 0xCBC */
    f32 delta[3];       /* 0xCC8 */
    s16 count;          /* 0xCD4 */
    s16 savedYaw;       /* 0xCD6 */
    s16 turn;           /* 0xCD8 */
    u8 saved[4];        /* 0xCDA */
    s16 savedC;         /* 0xCDE */
    s16 savedE;         /* 0xCE0 */
    u8 flag;            /* 0xCE2 */
} ActorLerp;
void func_0058D9D0(DrawObjFull *o, s32 id, f32 blend);

void func_0062E170(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);
extern u8 D_004912BD[];

/* Per weapon, 0x44 bytes; flag 8 of the first word is tested by the actor code. */
typedef struct WeaponRow {
    u32 flags; /* 0x00 */
    u8 pad4[0x40];
} WeaponRow;
extern WeaponRow D_006E5940[];
extern u8 D_004912BD[];
s32 get_first_room_owner(u16 room);

/* The actor's byte at 0xBCD, the third key of its relocation record. */
/* match: read through an inline, which keeps the original's order of the argument loads. */
static inline s32 RelocKey(ActorD *a) {
    return a->unkBCD;
}
#ifdef NON_MATCHING /* pointer registers: the original keeps the addresses of delta[1], delta[2], from[1] and from[2] in s3 to s6; 81 words off */
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
#endif
#ifdef NON_MATCHING /* delay slots: the original leaves the chance constants out of the bc1t delay slots; 54 words off */
extern f32 D_249238;
extern f32 D_2492C8;
extern f32 D_2491B0;
s32 get_first_room_owner(u16 room);
void func_006290E0(ActorD *a, s32 act, s32 step);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
#endif

extern Vec3 D_006DE7B0;
extern f32 D_24928C;
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_006290E0(ActorD *a, s32 act, s32 step);

/* The motion fields of an actor using an item: the event frame and the track flags. */
typedef struct {
    u8 pad0[0x20C];
    f32 eventFrame; /* 0x20C */
    u8 pad210;
    s8 trackFlags; /* 0x211: 0x40 once the motion has played out */
} UseMotionView;

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s32 holder);
ItemInfo *ItemSlot_GetInfo(u8 i);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void func_00648FB0(DrawObjFull *o, ItemSlot *it, s8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void func_006490D0(DrawObjFull *o, ItemSlot *it, s8 nextAct);

/* Advances an item use: uses the item when the motion's event frame is crossed and moves on to the next action once
   the motion has played out and the stack is used up or the local player lets go. */
void func_006491F0(DrawObjFull *o, ItemSlot *it, s8 nextAct);

extern void (*D_0074EC50[])(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);

extern void (*D_0074EC88[])(Thing *);

void func_006F4DE0(Thing *t);
void func_006F4E50(Thing *t);
void func_006F4F30(Thing *t);
void func_006F50A0(Thing *t);
void func_006F52C0(Thing *t);
void func_006F5390(Thing *t);
extern void (*jtbl_0074ECB0[])(Thing *);
extern void (*jtbl_0074FFD0[])(Thing *);
void func_005B29C0(Thing *t, s32 a);
extern void (*jtbl_24A408[2])(Thing *t);
extern void (*jtbl_007501B0[])(Thing *t);
extern void (*jtbl_0074ECD0[])(Thing *t);
extern void (*jtbl_0074FF60[])(Thing *t);
extern void (*jtbl_0074FFB0[])(Thing *t);
extern void (*jtbl_00750140[])(Thing *t);
extern void (*jtbl_00750170[])(Thing *t);

void func_006F6CE0(Thing *t);
void func_006F70D0(Thing *t);

/* An NPC's retry sequence work, at 0x10C0. */
typedef struct NpcCycle NpcCycle;
#define NPC_CYCLE(n) ((NpcCycle *)((u8 *)(n) + 0x10C0))

void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *c);
void publish_actor_pending_interaction_code_candidate(Thing *t, s32 code);

extern u8 D_00491192[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *t);

s32 func_00346C50(const f32 *a, const f32 *b);
extern u8 D_24B1D0;
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);

/* Saves the actor's action and step, starts the given ones with their timers (func_00562600) and sets its message
   number (0xC54) to 0x18. */
void func_005625B0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_00562600(a);
    a->unkC54 = 0x18;
}

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_005628D0(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Saves the actor's action and step, starts the given ones with their timers (func_0056A380) and sets its message
   number (0xC54) to 0x18. */
void func_0056A330(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0056A380(a);
    a->unkC54 = 0x18;
}

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_0057A6E0(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

void func_0058C3C0(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    FIELD(o, s16, 0x546) = 5;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            func_0058D9D0(o, 2, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            func_0058D9D0(o, 1, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}

/* Saves the actor's action and step, starts the given ones with their timers (func_0058D640) and sets its message
   number (0xC54) to 1. */
void func_0058D5F0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_0058D640(a);
    a->unkC54 = 1;
}

/* Saves the actor's action and step, starts the given ones with their timers (func_005D98B0) and sets its message
   number (0xC54) to 1. */
void func_005D9860(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_005D98B0(a);
    a->unkC54 = 1;
}

/* Puts the actor in action 1, step 0, with flag 0x1000 and its byte at 0xBE8 set, and sends its state to the other
   players. */
void func_00601BB0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
    serialize_actor_state_message_candidate(a, 1);
}

/* Plays reaction motion 0x20 and, when it ends, picks the recovery that matches the actor's health. */
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x20);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_0062E170(o);
        }
        break;
    }
}
#ifdef NON_MATCHING /* delay slots: the original leaves the chance constants out of the bc1t delay slots; 54 words off */

/* Rolls a chance from the actor's health fraction (4, 8, 20 or 80 per cent); on success the actor starts action 1 step 9 or 4 (and phase 2 in two states), otherwise it picks a response to its target. */
void func_0062E1D0(ActorD *a) {
    f32 ratio;
    u16 chance;
    u8 owner;

    if ((a->unkC56 & 1) && a->unkBB8.byte[3] == 0) {
        ratio = (f32)a->unk540 / (f32)a->unk542;
        if (!(ratio < D_249238)) {
            chance = 4;
        } else if (!(ratio < D_2492C8)) {
            chance = 8;
        } else {
            chance = 0x50;
            if (!(ratio < D_2491B0)) {
                chance = 0x14;
            }
        }
        if (random_number(1) % 100 < chance) {
            owner = *(u8 *)0x4912BD;
            if (owner == get_first_room_owner(a->unk1E2)) {
                func_006290E0(a, 1, 9);
                switch (a->unk520) {
                case 0x1F:
                case 0x1E:
                    a->act[2] = 2;
                    break;
                }
            } else {
                func_006290E0(a, 1, 4);
            }
            return;
        }
    }
    select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
}
#endif

/* Traces a segment of the preset length sideways from the actor (to the left or right of `yaw` by a quarter turn); when it hits something, turns the actor (action 1 step 3, or
   8 in steps 4 to 8) and returns 1. */
s32 probe_sideways_and_turn(ActorD *a, s16 yaw, s8 side) {
    s32 kind;
    Vec3 to = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s32 angle;

    func_003405D0(&to.x, &to.x, a->unkBC);
    if (side == 0) {
        angle = (s16)(yaw + 0x4000);
    } else {
        angle = (s16)(yaw - 0x4000);
    }
    flvecRotY(&to.x, D_24928C * (s32)(u16)(s16)angle / 65536.0f);
    func_003404F0(&to.x, &to.x, a->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(a->pos, &to.x, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        if (a->act[1] >= 4 && a->act[1] < 9) {
            func_006290E0(a, 1, 8);
        } else {
            func_006290E0(a, 1, 3);
            a->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}

/* In action 1, step 0xB, takes the actor's position as that of the last frame; then builds its tilt (the quaternion
   at 0xD30) from the vector at 0xD18 and commits its matrix. */
void func_00630E60(Actor6c *a) {
    if (a->act[0] == 1 && a->act[1] == 0xB) {
        a->pos80[0] = a->pos[0];
        a->pos80[1] = a->pos[1];
        a->pos80[2] = a->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate((f32 *)a->unkD30, (f32 *)a->unkD18, a->unkBBB);
    func_0062ECA0(a);
}

/* Puts the actor in action 1, step 0xC. */
void func_00630FE0(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xC;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* For a player-kind actor, counts a point at 0xFCA up to 255 while its weapon has flag 8; otherwise copies the actor's
   byte at 0xC8C to 0xC8F, sets bit 0x20 of 0xD96 and records the kind in 0xDA6. */
void func_00631C50(ActorD *a) {
    if (a->type == 0 && a->kind == D_004912BD[0]) {
        if (D_006E5940[a->unkCB8].flags & 8) {
            if (a->unkFCA < 0xFF) {
                a->unkFCA++;
            }
            return;
        }
        a->unkC8F = a->unkC8C;
        a->unkD96 |= 0x20;
        a->unkDA6 = a->kind;
    }
}

/* Tells whether an action state may be left: true for the listed kinds in byte 0x54B, for kind 0x1A unless step 0x34 is current, and for action 2 step 0x32. */
s32 func_00633B30(ActorD *a) {
    if (!(a->unkBB8.word & 2)) {
        return 0;
    }
    if (a->unkBBC.word & 0x10000) {
        return 0;
    }
    switch (a->unk54B) {
    case 0x1A:
        if (a->act[1] == 0x34) {
            break;
        }
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    }
    if (a->act[0] == 2 && a->act[1] == 0x32) {
        return 1;
    }
    return 0;
}

/* Stops a character's head look: clears its mode, its turn, its angles, the one it looks at and the wait before it
   looks for another. */
void func_00635240(DrawObjFull *o) {
    o->unkBD8[1] = 0;
    o->unkBD8[0] = 0;
    o->unkBD4[1] = 0;
    o->unkBD4[0] = 0;
    o->unkBD1 = 0;
    o->unkBD2 = 0;
    o->unkC30 = 0;
    o->unkBE0 = NULL;
}

/* Tells whether the actor in action 2 is in step 1, 0x32, or step 2 with flag 8 on its weapon. */
s32 func_00638E50(ActorD *a) {
    if (a->act[0] != 2) {
        return 0;
    }
    switch (a->act[1]) {
    case 1:
    case 0x32:
        return 1;
    case 2:
        if (D_006E5940[a->unkCB8].flags & 8) {
            return 1;
        }
        break;
    }
    return 0;
}
#ifdef NON_MATCHING /* pointer registers: the original keeps the addresses of delta[1], delta[2], from[1] and from[2] in s3 to s6; 81 words off */

/* Moves from `from` toward `to` along the straight line by the fraction x / y of the distance, eased by a Hermite curve. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}

/* The same movement with another Hermite curve (start slope 0, end slope 3). */
void func_00639CF0(f32 *out, f32 *from, f32 *to, f32 x, f32 y) {
    f32 delta[3];
    f32 t;
    f32 scale;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    scale = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    scale *= flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= scale;
    delta[1] *= scale;
    delta[2] *= scale;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

/* Clears flag 0x08000000 of the actor. */
void func_0063A420(ActorF2 *a) {
    a->unkBB8 &= ~0x08000000;
}

/* Clears a player's frame count at 0xD2C. */
void func_0063AAE0(DrawObjFull *p) {
    if (p != NULL && p->type == 0) {
        p->unkD28 = 0;
    }
}

/* Finds an actor by its number: 0xFF is none, 0x80 to 0x87 the players, from 0x88 the actors func_00634C00 finds, and
   below 0x80 the thing of that enemy set. */
void *func_0063E0D0(u8 id) {
    u32 n;
    u8 obj;

    if (id == 0xFF) {
        return NULL;
    }
    n = id & 0x7F;
    if (id & 0x80) {
        if (n < 8) {
            return &D_00476DD0[n];
        }
        return func_00634C00(n - 8, 0xFF);
    }
    obj = D_0071A030[n].obj;
    if (obj == 0xFF) {
        return NULL;
    }
    return D_003FFCA0[obj];
}

void func_00648FB0(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->trackFlags & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == D_0048BF7D[0] && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return; /* match: keeps the branch into this arm with an empty delay slot */
        }
    }
}

void func_006490D0(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->trackFlags & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == D_0048BF7D[0] && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return; /* match: keeps the branch into this arm with an empty delay slot */
        }
    }
}

void func_006491F0(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->eventFrame, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->trackFlags & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == D_0048BF7D[0] && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            return; /* match: keeps the branch into this arm with an empty delay slot */
        }
    }
}

/* Hides the actor and sets its byte at 0xC9E. */
void func_006538F0(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}

/* Hides the actor and sets its byte at 0xC9E. */
void func_00653E60(ActorF2 *a) {
    a->visible = 0;
    a->unkC9E = 1;
}

/* Saves the actor's action and step, starts the given ones with their timers (func_00659200) and sets its message
   number (0xC54) to 1. */
void func_006590A0(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    func_00659200(a);
    a->unkC54 = 1;
}

/* Puts the actor in action 1, step 0xE. */
void func_0065B640(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xE;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Online, stores the server's answer to a pick-up (0xB4C) and the request it answers (0xB4D) in player n - 1. */
void func_0065F590(s32 n, s8 answer, s8 request) {
    DrawObjFull *p;

    if (is_session_submode_1_or_2() != 0) {
        p = &D_00476DD0[n - 1];
        p->unkB34 = answer;
        p->unkB35 = request;
    }
}

/* Clears the claim owner tables (File 1's initialize_claim_owner_arrays without the pending commands). */
void func_0065FDB0(void) {
    memset(D_0048AE20, 0xFF, sizeof(D_0048AE20));
    memset(D_0048AE30, 0, sizeof(D_0048AE30));
    memset(D_0048AE70, 0, sizeof(D_0048AE70));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
}

/* Motion events of things of kind 0x21: the sounds and attacks of each motion as its listed frames pass; some
   attacks depend on the variant (0xBD2). */
void MotionEvents_00697BA0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xBC, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x134, t, 0xB, 1, speed);
        break;
    case 0x65:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x104, t, 0xA, 0, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2C, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x64, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x88, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB2, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC8, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xDE, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x118, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x13A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14A, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x166, t, 0, 1, speed);
        break;
    case 0x6F:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0xD, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        break;
    case 0x70:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        break;
    case 0x78:
    case 0x79:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0, 1, speed);
        break;
    case 0x7C:
    case 0x7D:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(2, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        /* falls through into the events of motion 0x7E */
    case 0x7E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 3, 0, speed);
        break;
    case 0x82:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0x83:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->unkBD2 + 0x8B), speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0xF, 0, speed);
        break;
    case 0xCD:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->unkBD2 + 0x95), speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0xF, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 9, 0, speed);
        break;
    case 0xCA:
        if (t->unkBD2 == 0) {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8E, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8D, speed);
            }
        } else {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x90, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8F, speed);
            }
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0x84:
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0x12, 0, speed);
        break;
    case 0xCF:
        if (t->unkBD2 == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xF, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        break;
    case 0xD0:
        if (t->unkBD2 == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xF, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        break;
    case 0xCC:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x97, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        /* falls through into the next motion's events */
    case 0x12C:
        if (t->unk8 != 4) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 5, 1, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 4, 0, speed);
        break;
    case 0x12E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 9, 1, speed);
        break;
    case 0x130:
        if (t->unk8 == 4) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 7, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x10, t, 5, 1, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 4, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x62, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x86, t, 0, 1, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x94, t, 4, 0, speed);
        break;
    }
}

/* Picks the actor's target and runs the handler for its current substate. */
void func_006F3020(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xa);
    D_0074EC50[t->act[1]](t);
}

/* Runs the handler for the actor's current substate when it has a target. */
void func_006F4D00(Thing *t) {
    if (t->target != NULL) {
        D_0074EC88[t->act[1]](t);
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_006F4D40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        func_006F52C0(t);
        break;
    case 5:
        func_006F5390(t);
        break;
    }
}

/* Runs the handler for the actor's current step (six steps). */
void func_006F5500(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_006F4DE0(t);
        break;
    case 1:
        func_006F4E50(t);
        break;
    case 2:
        func_006F4F30(t);
        break;
    case 3:
        func_006F50A0(t);
        break;
    case 4:
        func_006F52C0(t);
        break;
    case 5:
        func_006F5390(t);
        break;
    }
}

/* Flags the actor's slot and runs the handler for its current substate. */
void func_006F5A10(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_0074ECB0[t->act[1]](t);
}

/* When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the
   timer. */
void func_006F64C0(Thing *t) {
    /* match: the test reads through an integer address, so the store does not share its base register. */
    if (*(s16 *)((s32)t + 0xC) != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        FIELD(t, s16, 0xC) = 0;
    }
}

/* Sets the actor's flags (4 in unk54A, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its
   current substate. */
void func_006F6510(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_24A408[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006F6830(Thing *t) {
    jtbl_0074ECD0[t->act[1]](t);
}

/* Hides the actor and sets the flags and values that keep it out of play. */
void func_006F6B80(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    FIELD(t, u8, 0xC48) = 3;
    D_0071A030[t->set].unk2A = 3;
}

/* Sends an enemy that has a target after it: action 1, substate 7, or func_006F6CE0's idle step while its interest in
   that player is under 250 and no countdown runs. */
void func_006F6E50(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25][t->unkC26] <= 249) {
        func_006F6CE0(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    func_006F70D0(t);
    t->unkC36 = 1;
}

/* Puts the actor in action 3 with substate 7 or 6, by a flag. */
void func_006F74C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Stores x, y and z in a vector. */
void func_006F76E0(f32 *p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5). */
void func_006FC0C0(Thing *t, Thing *other) {
    t->unk4 = 1;
    t->unk5 = 0;
    t->index = 0;
    t->kind = 3;
    publish_actor_pending_interaction_code_candidate(other, 5);
}

/* Job: clears the byte at 0x491192, waits until it has every bit of args[0], then sets event flag args[1] as ours and
   ends. */
void func_006FD380(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        D_00491192[0] = 0;
        j->step++;
    case 1:
        if (args[0] == (D_00491192[0] & (u8)args[0])) {
            EvFlag_PutAsOurs(args[1], 1);
            Job_Clear(j);
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void func_006FE890(Thing *t) {
    jtbl_0074FF60[t->act[1]](t);
}

/* Works out the turn step and the number of frames the actor needs to face a target point. */
void func_006FF600(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * D_24B1D0;
        t->unk9A = -speed;
        FIELD(t, s16, 0xC) = (diff - 0x8000) / speed;
    } else {
        speed = frames * D_24B1D0;
        t->unk9A = speed;
        FIELD(t, s16, 0xC) = diff / speed;
    }
}

/* Runs the handler for the actor's current substate. */
void func_00700190(Thing *t) {
    jtbl_0074FFB0[t->act[1]](t);
}

/* Flags the actor's slot and runs the handler for its current substate. */
void func_00701A70(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_0074FFD0[t->act[1]](t);
}

/* Steps the actor's retry sequence. */
void func_00703720(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, NPC_CYCLE(n));
}

/* Empty function. */
void func_00703730(void) {
}

/* Runs the handler for the actor's current substate. */
void func_007046C0(Thing *t) {
    jtbl_00750140[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00705060(Thing *t) {
    jtbl_00750170[t->act[1]](t);
}

/* Works out the turn step and the number of frames the actor needs to face a target point. */
void func_00705530(Thing *t, Vec3 *target, s16 frames) {
    Vec3 v;
    u32 diff;
    u32 cur;
    s32 speed;

    v = *target;
    diff = (u16)func_00346C50(t->pos, (f32 *)&v);
    cur = (u16)t->rot[1];
    if (diff < cur) {
        diff += 0x10000;
    }
    diff -= cur;
    if (diff > 0x8000) {
        speed = frames * D_24B1D0;
        t->unk9A = -speed;
        FIELD(t, s16, 0xC) = (diff - 0x8000) / speed;
    } else {
        speed = frames * D_24B1D0;
        t->unk9A = speed;
        FIELD(t, s16, 0xC) = diff / speed;
    }
}

/* Moves the actor's record along its route to the next point and updates its position. */
void func_00707740(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[t->set], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, a, (s8)t->scenario);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, b, 0x23,
        (s16)(random_number(1) & 7));
}

/* Flags the actor's enemy set, clears its "told the others" byte and runs the handler for its current substate. */
void func_00707EC0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    t->unkC2C = 0;
    jtbl_007501B0[t->act[1]](t);
}

/* Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same. */
s32 func_00708D00(Thing *t) {
    u8 act = FIELD(t, u8, 0xCDA);

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}
