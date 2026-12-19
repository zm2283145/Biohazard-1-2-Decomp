// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_38_f2.c */
/* Player. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "model.h"
#include "enemy.h"
#include "ver.h"
#include "vu0.h"
#include "actor_f2.h"

ItemInfo *ItemSlot_GetInfo(s32 i);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
s32 Angle_TurnToward(s16 *cur, s16 to, s16 step);
Thing *func_0063E0D0(u8 slot);
void Geom_PitchAndHeadingTo(s16 *angle, f32 *from, f32 *to);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 id);
extern u8 D_0048C026[];
s32 func_00545410(void *room, void *mark, u8 a, s32 b);
s32 run_underbelly_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 run_desperate_times_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 func_005454A0(void *room, void *mark, u8 a, s32 b);
s32 func_006F2740(void *room, void *mark, u8 a, s32 b);

typedef void (*StateFn)(Thing *t);
extern StateFn D_00249750[2];
extern StateFn D_00249758[2];
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_0057A790(Thing *t, s32 down);

/* The cache view and candidate that func_0057E600 reads (File 2 offsets). */
typedef struct {
    u8 pad0[0x24];
    void *target;       /* 0x024 */
    u8 pad28[0xB35 - 0x28];
    u8 unkB35;          /* 0xB35 */
    u8 unkB36;          /* 0xB36 */
    u8 padB37[0xB3C - 0xB37];
    u8 *cached;         /* 0xB3C */
    u8 padB40[0xC42 - 0xB40];
    s8 targetClass;     /* 0xC42 */
    u8 targetKind;      /* 0xC43 */
} CacheView;

extern EnemySet gEnemySets[];
extern f32 gEnemySpeedsColumn1[];
extern void *D_0071E3D0[];
extern u32 D_0048FFF4[];

void or_primary_animation_track_flags_82(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s8 func_005D9EA0(Thing *t, f32 limit);
void PlayerFlag_Put(s32 id, s32 a, s32 b);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, u8 flag);
void func_005D8CF0(Thing *t);
void Actor_SetAction();
void Actor_ChangeMotionSlow(Thing *t, f32 start, s32 motion);
/* File 2 only. */
static inline u32 U16Val(s32 v) {
    return (u16)v;
}
extern f32 D_00239DC8;
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
u32 actor_gauge_threshold(DrawObjFull *o, f32 pct);
f32 Player_GetVirusPercent(void);
s32 is_locally_controlled_actor(DrawObjFull *o);

extern u8 D_0048C01D[];
extern u8 D_003AEF54[];
extern f32 gCameraTarget[3];
extern u16 D_006DEC10[5][2];
extern u16 D_006DEBF0[5][2];
s32 func_00346C50(const f32 *a, const f32 *b);
void *memset(void *p, s32 c, u32 n);
Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);

extern f32 D_00239CB0;

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_005AE270(f32 radius, f32 *pos, DrawObjFull *o, s32 kind);
void dispatch_first_proxy_outside_polygon(f32 *p, DrawObjFull *o, u8 area);

void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
void func_0054B4F0(f32 *pos, f32 *ref, f32 *out);

typedef struct {
    void (*fn[3])(ActorF2 *a, ActorF2 *target, u32 slot);
} CallTable;

/* A row of the actor's table at 0xC00: ten halfword values per slot. */
typedef struct {
    s16 value[10];
} SlotRow;
extern CallTable D_00720248;
void Enemy_PickNextAction(ActorF2 *a);
void func_00659200(ActorF2 *a);

s16 find_resource_id(s32 id);
void func_00627AC0(Obj250L *p, s16 kind);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);

/* Sets our player's gun elevation: towards the enemy it aims at (bone unk551, 80 lower for an item with flag 0x1000000)
   when the auto-aim applies, otherwise from the up and down buttons, eased when `smooth` is set.
   File 2 only. */
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    FlBone **bones;
    f32 *b;

    if (o->type == 1) {
        return;
    }
    if (o->kind != gGame.playerNo) {
        return;
    }
    if (is_session_offline() == 1 && o->isNpc && single_actor_special_reason_or_slot_flag(o)) {
        o->aimPitch = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = func_0063E0D0(o->unkCDC);
    }
    if ((is_session_offline() == 1 && o->isNpc) || (o->ctrl.cur & 0x800)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[11]->world[3];
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (FlBone **)t->model->blockTable;
                if (bones[0] != NULL) {
                    b = bones[t->unk551]->world[3];
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (ItemSlot_GetInfo(o->handItem)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            Geom_PitchAndHeadingTo(angle, from, to);
            Angle_Ease(&o->aimPitch, &o->aimPitch, angle, 1.0f, 4.0f);
            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }
            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & 3) {
        case 1:
            Angle_TurnToward(&o->aimPitch, 0x1FFF, 0x492);
            break;
        case 2:
            Angle_TurnToward(&o->aimPitch, -0x1FFF, 0x492);
            break;
        default:
            Angle_TurnToward(&o->aimPitch, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & 3) {
        case 1:
            o->aimPitch = 0x2000;
            break;
        case 2:
            o->aimPitch = -0x2000;
            break;
        default:
            o->aimPitch = 0;
            break;
        }
    }
}

/* Returns 10 for a distance up to 100 units and one more for every 10 units beyond that (40 at 400).
   File 2 only. */
s16 func_0055B610(f32 d) {
    if (d <= 100.0f) {
        return 10;
    }
    return (s16)(0x1E - (s16)((400.0f - d) / 10.0f)) + 10;
}

/* Runs the scene's own record operation for the five scenes (6, 10, 15, 26 and 40) that have one.
   File 2 only. */
s32 dispatch_scene_record_operation(void *room, void *mark, u8 a, s32 b) {
    s32 result = 0;

    switch (gOptions.scenario) {
    case 6:
        result = func_00545410(room, mark, a, b);
        break;
    case 0xA:
        result = run_underbelly_enemy_set_operation(room, mark, a, b);
        break;
    case 0xF:
        result = run_desperate_times_enemy_set_operation(room, mark, a, b);
        break;
    case 0x1A:
        result = func_005454A0(room, mark, a, b);
        break;
    case 0x28:
        result = func_006F2740(room, mark, a, b);
        break;
    }
    return result;
}

/* Updates the enemy's interest in the players, shows it in full colour on its first frame, runs the handler for its
   substate and turns model bone 3 one step further out.
   File 2 only. */
void func_00579820(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 8);
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_00249750[t->act[1]](t);
    func_0057A790(t, 0);
}

/* Shows the enemy in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step
   back.
   File 2 only. */
void func_00579BE0(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_00249758[t->act[1]](t);
    func_0057A790(t, 1);
}

/* Clears the enemy's wait; in action 4, substate 0 it gets the wait gGameDifficulty's difficulty gives for byte 0xC47.
   File 2 only.
   */
void func_0057A4D0(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == 4 && t->act[1] == 0) {
        t->timer1 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
    }
}

/* Takes the cached candidate as the target when it is a player or an enemy (class 0 or 1) and answers 1, else clears byte 0xB36 and answers 0.
   File 2 only. */
s32 func_0057E600(CacheView *o) {
    u8 *c = o->cached;
    s32 found = 0;

    if (c != NULL && (c[2] == 0 || c[2] == 1)) {
        if (c[2] == 1) {
            o->targetClass = 1;
        } else {
            o->targetClass = 0;
        }
        found = 1;
    }
    if (found != 0) {
        o->targetKind = o->unkB35;
        o->target = c;
    } else {
        o->unkB36 = 0;
    }
    return found;
}

/* Dashes ahead in motion 0xA with its contact bodies attached. The dash ends (and sets player flag 0x2C) when the way
   450 units ahead is blocked or the character passes z = 4000.
   File 2 only. */
void Thing_RunDash(Thing *t) {
    u8 anim;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_ChangeMotionSlow(t, 0.0f, 0xA);
        activate_actor_animation_track_banks(t);
        t->parts[33] &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x33, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x34, 1);
        request_spatial_actor_sound_bank12(t, 0x33, 0);
        return;
    case 1:
        if (func_005D9EA0(t, 450.0f) != 0 || !(t->pos[2] <= 4000.0f)) {
            t->parts[33] |= 1;
            PlayerFlag_Put(0x2C, 1, 0);
            Actor_SetAction(t, 1, 0xD);
        }
        anim = t->speedRow;
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[anim * 3]);
        return;
    }
}

/* Strikes with the contact bodies attached for the length of the motion; when the hit lands it goes to
   action 1, substate 0xF (before frame 60 of the motion) or 0x10, and when the motion ends to its next state.
   File 2 only. */
void Thing_RunStrike(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0.0f, 0xE);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x35, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x49, 1);
        t->parts[39] = 0;
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
            return;
        }
        if (t->parts[39] & 1) {
            t->parts[33] |= 1;
            if (t->layers[0].frame < 60.0f) {
                Actor_SetAction(t, 1, 0xF);
            } else {
                Actor_SetAction(t, 1, 0x10);
            }
        }
        break;
    }
}

/* Collapses: on entering it clears the health, sets the room flag 0x34 (outside room 27) and the reaction settings,
   then waits out the motion.
   File 2 only. */
void Thing_RunCollapse(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        or_primary_animation_track_flags_82(t);
        Actor_ChangeMotionSlow(t, 0.0f, 0x17);
        activate_actor_animation_track_banks(t);
        if (t->scenario != 0x1B && !(D_0048FFF4[0] & 0x100000)) {
            EvFlag_PutAsOurs(0x34, 1);
        }
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        gEnemySets[t->set].dead = 1;
        return;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    case 5:
        t->act[2] = 1;
        Actor_ChangeMotionSlow(t, 0.0f, 0x17);
        activate_actor_animation_track_banks(t);
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        return;
    }
}

/* Changes a character's health by delta: mode 0 hurts (returns 1 when it reaches 0), mode 1 heals up to the maximum.
   A status bit scales the change to three quarters. match: scale keeps the scale in its own float register.
   File 2 only. */
s32 adjust_actor_signed_health_with_mode_clamp_and_zero_result_candidate(DrawObjFull *o, s32 delta, s32 mode) {
    f32 scale = 0.75f;

    switch ((s8)mode) {
    case 0:
        if (o->status & 0x10000000) {
            return 0;
        }
        if ((D_0048C026[0] & 8) && (s16)delta < 0) {
            delta = (s16)((f32)delta * scale);
        }
        o->hp = o->hp - delta;
        if (o->hp <= 0) {
            o->hp = 0;
            return 1;
        }
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    case 1:
        if (D_0048C026[0] & 8) {
            delta = (s16)((f32)delta * scale);
        }
        o->hp = o->hp + delta;
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    }
    return 0;
}

/* Adds (mode 0) or removes (mode 1) virus gauge for the player character being updated; a type 1 character is ignored.
   Adding returns 1 once the gauge reaches the cap of the character's stage, and does nothing while the character is
   busy or flagged. match: the first use of the amount is masked through U16Val and the second through & 0xFFFF so each use keeps its own mask.
   File 2 only. */
s32 Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode) {
    u32 cap;

    switch (o->type) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return 0;
        }
        break;
    case 1:
        return 0;
    }
    switch (mode) {
    case 0:
        if (o->virusHold1 != 0 || o->virusHold2 != 0 || o->virusHold3 != 0) {
            return 0;
        }
        if (o->flags & 0x1000) {
            return 0;
        }
        if (o->status & 0x10000000) {
            return 0;
        }
        notify_progression_gauge_threshold_crossings_candidate(o, o->virus, o->virus + U16Val(amount));
        o->virus = o->virus + (amount & 0xFFFF);
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            o->virus = actor_gauge_threshold(o, 100.0f);
        }
        cap = gVirusMax[o->character];
        if (o->virus >= cap) {
            o->virus = cap;
            if (is_locally_controlled_actor(o) == 1) {
                if (!(o->flags & 0x10000000)) {
                    o->flags |= 0x10000000;
                    Log_EventRecordWithValues(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        if ((s32)(o->virus - U16Val(amount)) <= 0) {
            o->virus = 0;
        } else {
            o->virus = o->virus - U16Val(amount);
        }
        return 0;
    }
    return 0;
}

/* File 2's copy of Player_SetStickButtons (src/game/player/player.c has both games in one function). Its File 2
   branch reads the computer-partner flag through unkB9C, a different byte from the one File 2 reads (isNpc, 0xBB4), so
   the shared function stays out of File 2. File 2's stick-out status is bit 0x800000 and its free turn on a held back
   button is bit 0x20; the nearest-target search is File 2's own (func_006328D0); the function also waits out a floor of
   kind 3, keeps the stick's heading (unkBCE) turning with it across a camera cut, and leaves it in action 2, 0x32.
   File 2 only. */
void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
    if (o->unkBD0 || D_0048C01D[0]) {
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
        o->keepDirection = 0;
        o->cutStick = 0;
        o->status &= ~0x800000;
        if (o->floorKind != 3 && (o->status & 0x20) && (o->ctrl.cur & 2)) {
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->status |= 0x800000;
    switch (o->motionKind) {
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->character == 1 && o->motionKind == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !o->isNpc) {
        if (o->keepDirection) {
            o->stickHeading += (s16)((o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0));
        }
        o->keepDirection = 1;
        o->cutStick = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    a = (s16)((s16)func_00346C50(gCameraPos, gCameraTarget) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->unk92;
    if (!(o->keepDirection && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->stickHeading = a;
    }
    for (i = 0; i < 5; i++) {
        if (o->motionKind == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->keepDirection) {
        if ((u16)(o->cutStick - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->motionKind == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (o->isNpc) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if ((o->status & 0x20) && o->floorKind != 3) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->keepDirection) {
            hold = 1;
        }
        r = (s32)func_006328D0(o, 0, -0x8000, 0, o->motionKind == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->motionKind == 2 && o->keepDirection && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}

/* Triggers the zones around a character: what 0 at its feet, 1 in front (further for kind 6), 2 the polygon-exit proxy
   in front, 3 close in front.
   File 2 only. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 pos[3];
    f32 reach;

    switch (what) {
    case 0:
        pos[0] = o->pos[0];
        pos[1] = o->pos[1];
        pos[2] = o->pos[2];
        func_005AE270(50.0f, pos, o, kind);
        break;
    case 1:
        reach = 46.0f;
        if ((u8)kind == 6) {
            reach += 7.0f;
        }
        pos[0] = o->pos[0] + (reach + o->unk1B4[0]) * func_003400C0(o->unk92);
        pos[2] = o->pos[2] + (reach + o->unk1B4[0]) * func_00340100(o->unk92);
        pos[1] = o->pos[1];
        func_005AE270(50.0f, pos, o, kind);
        break;
    case 2:
        pos[0] = o->pos[0] + 46.0f * func_003400C0(o->unk92);
        pos[2] = o->pos[2] + 46.0f * func_00340100(o->unk92);
        pos[1] = o->pos[1];
        dispatch_first_proxy_outside_polygon(pos, o, o->unkCB0);
        break;
    case 3:
        pos[0] = o->pos[0] + o->unk1B4[0] * func_003400C0(o->unk92);
        pos[2] = o->pos[2] + o->unk1B4[0] * func_00340100(o->unk92);
        pos[1] = o->pos[1];
        func_005AE270(60.0f, pos, o, kind);
        break;
    }
}

/* Settles a character after its move: pushes it out of the walls (keeping how far it moved in unkCF4), puts it on the
   floor under it, half way there each frame on floors of kind 2 and 3 unless unkBA4 has 0x80, and hides its shadow on
   those floors. func_0054B4F0 has the last word on where it stands.
   File 2 only. */
void func_00637630(DrawObjFull *o) {
    Vec3 v;
    Vec3 v2;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (gGame.unk28 == 0 && o->room != gOptions.room) {
        return;
    }
    if (!(o->moveFlags & 1)) {
        *(Vec3 *)o->lastMove = *(Vec3 *)o->pos;
        if (o->status & 0x20) {
            o->collMask = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->lastMove[0] = o->pos[0] - o->lastMove[0];
        o->lastMove[1] = o->pos[1] - o->lastMove[1];
        o->lastMove[2] = o->pos[2] - o->lastMove[2];
    } else {
        Char_MoveCollSphere(o);
    }
    if (!(o->moveFlags & 2)) {
        if (o->motionKind != 0x14) {
            switch (o->floorKind) {
            case 1:
                break;
            case 3:
                y = o->pos[1];
                d = o->waterY - 160.0f - y;
                if (o->flags & 0x80) {
                    o->floorY = y + d;
                } else {
                    o->floorY = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->pos[1];
                d2 = o->floorY - y2;
                if (o->flags & 0x80) {
                    o->floorY = y2 + d2;
                } else {
                    o->floorY = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->pushTime == 0 || (o->moveFlags & 0x4000)) {
                o->pos[1] = o->floorY;
            }
            o->floorId = func_005445D0(o->pos);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->blockTable;
            query_floor_height_and_return_class_with_local_scratch_candidate(b[2]->world[3], &o->floorSubKind, 0xFF);
            o->floorId = func_005445D0(b[2]->world[3]);
        }
    } else {
        if ((o->status & 0x1000000) && (o->status & 0x400) && o->pos[1] < o->floorY) {
            o->pos[1] = o->floorY;
        }
    }
    switch (o->floorKind) {
    case 1:
        break;
    case 2:
        o->castsShadow = 0;
        break;
    case 3:
        o->castsShadow = 0;
        break;
    }
    if (!(o->moveFlags & 1) || ((o->moveFlags & 1) && (o->status & 0x1000000))) {
        if (!(o->moveFlags & 2)) {
            func_0054B4F0(o->pos, o->prevPos, &v.x);
            *(Vec3 *)o->pos = v;
            return;
        }
    }
    if ((o->status & 0x1000000) && (o->status & 0x400)) {
        func_0054B4F0(o->pos, o->prevPos, &v2.x);
        *(Vec3 *)o->pos = v2;
    }
}

/* Checks the floor at a point 30 units ahead of the character (behind it while it moves backwards) and 50 up: 1 when it
   is a kind-1 floor within 50 of the character's own height, 0xFF otherwise.
   File 2 only. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    f32 floorY;
    u8 kind = 0;
    u8 found = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        flvecRotY(out, D_00239CB0 * (s32)(u16)o->unk92 / 65536.0f);
    } else {
        flvecRotY(out, D_00239CB0 * (s32)((o->unk92 + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->pos[0];
    out[1] += o->pos[1];
    out[2] += o->pos[2];
    floorY = Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        if (flAbs(o->pos[1] - floorY) < 50.0f) {
            found = 1;
        }
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return found;
}

/* Hands the actor over to its target: saves its action, clears its steps and runs the handler its byte at 5 selects;
   with a score below 250 (0xC00) it calls Enemy_PickNextAction instead.
   File 2 only. */
void hand_actor_over_to_target(ActorF2 *a) {
    CallTable table;
    ActorF2 *target;
    u8 slot;

    table = D_00720248;
    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        slot = a->unkC42;
        /* match: the array member ActorAltF2.unkC00 swaps two operands. */
        if (((SlotRow *)((u8 *)a + 0xC00))[slot].value[a->targetIndex] < 0xFA) {
            Enemy_PickNextAction(a);
            return;
        }
        table.fn[a->unk5](a, target, slot);
        func_00659200(a);
        a->unkC54 = 1;
    }
}

/* Makes an effect of the kind that resource id has in the resource table; returns it, or NULL.
   File 2 only. */
Obj250L *func_00661890(s16 id) {
    Obj250L *p;
    s16 k = find_resource_id(id);

    if (k != -1) {
        if ((p = Effect_Alloc(NULL, 0, 1)) != NULL) {
            func_00627AC0(p, k);
        }
        return p;
    }
    return NULL;
}
