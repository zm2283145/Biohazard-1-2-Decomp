/* FILE 2 ONLY | game > player > player_26_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "enemy.h"
#include "enemy_splash.h"
#include "actord.h"
#include "vu0.h"
#include "motionm.h"
#include "ver.h"
#include "rwork.h"
#include "zonerec.h"
#include "sce.h"

DrawObjFull *func_0063E0D0(u8 id);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 D_0023BF7C;

extern f32 D_00239D44;

/* One entry of a character kind's motion table (12 bytes): which motion bank, and the start frames of two layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame1;         /* 0x08 */
    s16 frame0;         /* 0x0A */
} MotEntry;

extern MotEntry *D_006F4B70[];
s32 configure_actor_animation_track_candidate(Thing *t, void *ms, s32 frame, u16 layer);

extern Vec3 D_00718728;
extern Vec3 D_00718738;
void spawn_surface_effect89(f32 *pos);

extern u32 D_006E5940[][0x11];
void Char_SaveStart(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 a);

void decrement_actor_c2e_timer(Thing *t);
s32 func_00562710(Thing *t);
void func_00562600(Thing *t);
extern void (*D_00717C20[])(Thing *t);
extern u8 D_00717C58[];
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, u8 *tbl, f32 *v);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern DrawObjFull D_00476DD0[];
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);

extern u8 D_00717958[];
extern u8 D_00717968[];
extern u8 D_00717998[];
extern u8 D_007179A8[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void func_00590380(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);

void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 a);
extern void (*D_0071C400[])(Thing *);
extern u8 D_0071A052[];
extern void (*D_249738[2])(Thing *);
extern u8 D_00760669[];
extern void (*D_0071F680[])(Thing *);

void func_0057A4D0(Thing *t);

extern EnemySet D_0071A030[];

void route_six_byte_type_six_two_argument(u8 i, s8 v);
void func_0058D640(Thing *t);
extern s8 D_007530B0[][16];

void func_005D9860(Thing *t, s32 a, s32 b);

extern Vec3 D_0071C3B0[];
extern s16 D_249AC8[4];
typedef struct {
    Vec3 v;
    f32 pad;
} Vec3Pad;
extern Vec3Pad D_007530B4[];

void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_0065C9F0(s32 frame, void *t, s32 base, s32 count, f32 speed);
void func_0065CA90(s32 frame, void *t, f32 scale, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(void *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);

s32 func_00638BB0(DrawObjFull *t);

extern f32 D_00726F9C[][17];    /* per attack: [0] the chance of double damage */
s32 get_session_mode_byte(void);
u8 roll_eight_chances(DrawObjFull *o, f32 v);
s32 is_locally_controlled_actor(DrawObjFull *o);

s16 Item_GetCombineKind(u8 first, u8 second);
s8 Item_Combine(u8 first, u8 second);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
s32 Char_GetHeldWeaponKind(DrawObjFull *o);
s32 func_005C72C0(DrawObjFull *o, u8 *first, u8 *second);

extern void (*jtbl_24A580[2])(Thing *t);
extern void (*jtbl_24A5A8[2])(Thing *t);
extern void (*jtbl_24A5B8[2])(Thing *t);
extern void (*jtbl_24A578[2])(Thing *t);
extern void (*jtbl_24A5B0[2])(Thing *t);
s32 func_00702680(Thing *t, f32 range);
s32 func_00708B20(Thing *t, f32 range);
typedef struct {
    u8 pad[0xB54];
    s32 flags;
} FlagView;
extern u32 D_0048AD90[];
s32 func_0065AC00(void);
extern NpcRecord D_003614F0[];

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;
typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);

extern Npc D_003E8230[10];
extern Npc *D_00386BA0[10];
extern s32 D_0023BE00;
extern s32 D_0023BE04;
extern s32 D_0023BDF8;

/* Starts action 2 of a character: substate 9 with the gun raised or lowered for our own character or an NPC whose
   D_006E5940 entry has flag 2, otherwise substate 1. */
void func_00557680(DrawObjFull *o) {
    if (o->kind == D_0048BF60.unk1D || o->type == 1) {
        if (!(D_006E5940[(u16)o->unkCA8][0] & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target. */
void func_00557760(DrawObjFull *o) {
    DrawObjFull *target;
    f32 dx;
    f32 dz;

    if (o->kind == D_0048BF60.unk1D && !(o->unkBA0 & 0x800000) && (o->ctrl.cur & 1) && o->unkCDC != 0xFF) {
        target = func_0063E0D0(o->unkCDC);
        if (target != NULL) {
            dx = target->unk38[0] - o->unk38[0];
            dz = target->unk38[2] - o->unk38[2];
            if (func_00341860(dx * dx + dz * dz) < 20.0f) {
                o->unk4E4[2] = 0;
            }
        }
    }
}

/* Decides how a wait in step 2 goes on: to step 3 once a character is in action 1, step 0xC4; no change while one is in
   0xC5, 0xC8 or 0xC9; otherwise step 0xFF. Returns 1, or 0 outside step 2. */
s32 func_0055BA70(DrawObjFull *o) {
    u8 i;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                serialize_actor_state_message_candidate(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* A character that mashes free: joins a character waiting in step 0xC3 (as 0xC4) and returns 1; otherwise step 0 sets
   the count unkCDD to 0x14, then the presses take it down, and at 0 the character goes to step 0xC6. Returns 0. */
s32 func_0055BB60(DrawObjFull *o) {
    u8 i;
    u8 old;

    for (i = 0; i < 8; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            o->act[0] = 1;
            o->act[1] = 0xC4;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        old = o->unkCDD;
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        if ((s8)o->unkCDD <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xC6;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else if ((s8)o->unkCDD != old) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* Plays one motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and motion
   0x2050; a motion change on the way ends it early. */
void f2_func_0055C520(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717958, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays another motion of action 0x30 once, runs func_00590380 and returns the actor to its standing action and
   motion 0x2050; a motion change on the way ends it early. */
void func_0055C870(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717968, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays one motion of action 0x30 and ticks its animation. */
void func_0055D440(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_00717998, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays another motion of action 0x30 and ticks its animation. */
void func_0055D830(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x1000000;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_007179A8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Runs an enemy's action for the frame: ticks its timer, answers a hit (func_00562600 for answer 1), runs the handler
   for the action, queues its drawing and passes its event on. */
void func_00561940(Thing *t) {
    u8 req;

    t->unk54A = 0x13;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        req = func_00562710(t);
        if (req != 0) {
            if (req == 1) {
                func_00562600(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    D_00717C20[t->act[0]](t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_00717C58, &FIELD(t, f32, 0xCF0));
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Updates the enemy's interest in the players and runs the handler for its current substate. */
void func_00569950(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x13);
    D_249738[t->act[1]](t);
}

/* Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin
   toss. */
void func_0056A380(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            *(s16 *)t->unkC = random_number(1) % 3 + 1;
            t->unkE = (random_number(1) % 0x78 + 0x12C) / D_0023BF7C;
            break;
        case 1:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Saves the actor's action and substate, enters a new action and substate and sets its control value to 24. */
void f2_func_0057A480(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0057A4D0(t);
    t->unkC36 = 24;
}

/* Steps the count at 0xC57 up to 10 (down 0) or down to 0 (down 1), and turns model bone 3 about Z by it. */
void func_0057A790(ActorF2 *t, s32 down) {
    FlBone *bone;

    if (down == 0) {
        if (t->unkC57 < 10) {
            t->unkC57++;
        }
        if (t->unkC57 > 10) {
            t->unkC57 = 10;
        }
    } else {
        if (t->unkC57 > 0) {
            t->unkC57--;
        }
        if (t->unkC57 == 0xFF) {
            t->unkC57 = 0;
        }
    }
    if (t->unkC57 > 0) {
        bone = ((FlBone **)((Slot1468 *)t->unk34)->unk820)[3];
        flmatRotZ33(bone->local[0], D_00239D44 * (u32)t->unkC57);
    }
}

/* Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame. */
void func_0057CD80(Thing *t, s16 idx, s8 layer) {
    MotEntry *table = D_006F4B70[t->kind];
    MotEntry *entry;
    void *bank;
    s32 frame;

    if (table != NULL) {
        entry = &table[idx];
        bank = t->motions[entry->bank];
        t->unk520 = idx;
        if (layer == 0) {
            frame = entry->frame0;
        } else {
            frame = entry->frame1;
        }
        configure_actor_animation_track_candidate(t, bank, frame, layer);
        t->layers[layer].frame = frame;
    }
}

/* Sets unk2E of the first enemy set entry of group `group` with number `sub` to v and tells the other players. */
void set_first_matching_record2e(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySet *s = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, s++) {
        if (s->flag == group && s->unk2D == sub) {
            s->unk2E = v;
            route_six_byte_type_six_two_argument(i, v);
            return;
        }
    }
}

/* Saves the enemy's action and sends it to action 1, substate 6 when unkBA3 is set, otherwise 1. */
void func_0058D260(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA3) {
        t->act[1] = 6;
    } else {
        t->act[1] = 1;
    }
    func_0058D640(t);
    t->unkC36 = 1;
}

/* Puts effect 0x89 where the point D_00718728 of model bone 12 is, unless the floor under that point moved on by
   D_00718738 is above the enemy's level (0x184). */
void func_0058DBF0(Thing *t) {
    Vec3 a = D_00718728;
    Vec3 b = D_00718738;
    u8 kind;

    flvecApplyMat33_2((f32 *)&a, ((FlBone **)t->model->unk820)[12]->world[0]);
    func_003404F0((f32 *)&a, (f32 *)&a, ((FlBone **)t->model->unk820)[12]->world[3]);
    func_003404F0((f32 *)&b, (f32 *)&b, (f32 *)&a);
    if (!(FIELD(t, f32, 0x184) < Coll_GetFloorHeight((f32 *)&b, &kind, 0xFF))) {
        spawn_surface_effect89((f32 *)&a);
    }
}

/* Updates the enemy's interest in the players, looks for a target in some phases, shows it on its first frame, runs the
   handler for its current phase and hides it when its scenario changes. */
void func_005D4E30(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xE);
    if ((t->act[1] >= 3 && t->act[1] <= 7) || t->act[1] == 9 || t->act[1] == 0xB) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[3] = 0xFF;
        t->parts[33] |= 1;
    }
    D_0071C400[t->act[1]](t);
    if (t->act[1] != 0xA && t->scenario != D_0071A052[t->set * 0x60]) {
        t->visible = 0;
        t->act[0] = 5;
        t->act[1] = 6;
        t->act[3] = 0;
        t->act[2] = 0;
    }
}

/* Keeps the enemy hidden with no motion and no movement while it waits. */
void func_005D8BC0(Thing *t) {
    t->visible = 0;
    t->unkBA5 = 1;
    t->unk54A |= 0x17;
    t->unkC94 |= 0x301;
    t->unkC82 = 1;
    t->unkBAC[0] = 0;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->unk520 = -1;
        t->unk4E4[2] = 0.0f;
        t->unk4E4[1] = 0.0f;
        t->unk4E4[0] = 0.0f;
    }
}

/* Picks the enemy's next step by the distance to its target: within 450 units action 1, substate 2, or 3 when it was in
   2; further away substate 9. */
void func_005D93C0(Thing *t) {
    if (t->unkBD4 < 450.0f) {
        if (t->act[0] == 1 && t->act[1] == 2) {
            func_005D9860(t, 1, 3);
        } else {
            func_005D9860(t, 1, 2);
        }
    } else {
        func_005D9860(t, 1, 9);
    }
}

/* Puts the actor at one of four fixed positions and facings. */
void func_005DA1D0(Thing *t, s32 i) {
    i &= 3;
    *(Vec3 *)t->pos = D_0071C3B0[i];
    t->rot[1] = D_249AC8[i];
}

/* Copies one of twelve fixed positions into the output; returns 1 when the index is valid. */
s32 func_005DA8D0(f32 *out, u8 i) {
    if (i >= 0 && i < 0xC) {
        *(Vec3 *)out = D_007530B4[i].v;
        return 1;
    }
    return 0;
}

/* Returns which of the six entries of D_007530B0 starts with a and b, or -1. */
s8 func_005DA960(u8 a, u8 b) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (a == D_007530B0[i][0] && b == D_007530B0[i][1]) {
            return i;
        }
    }
    return -1;
}

/* Motion events of things of kind 0x14: the sounds of each motion as its listed frames pass. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* Updates the enemy's interest in the players, looks for a target in phases 4 to 8, shows it on its first frame and
   runs the handler for its current phase. */
void func_0062A270(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x19);
    if (D_00760669[t->set * 0x60] == 0 && t->act[1] >= 4 && t->act[1] <= 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_0071F680[t->act[1]](t);
}

/* Same test as func_005E9B10 for nine modes, only for a visible actor, with the near limit at 10 units. */
s32 func_00630ED0(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->visible == 0) {
        return 0;
    }
    if (a->unkBB8.byte[3] == 0) {
        if (a->unkCE3 == 0) {
            if (a->unkCDA == 1) {
                switch (a->unkCDB) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00340560(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (dist <= 10.0f || dist >= 500.0f) {
                return 0;
            }
            if (dist <= 200.0f) {
                a->unkCE2 = 0;
            } else {
                a->unkCE2 = 1;
            }
            ret = 1;
            break;
        }
            }
        }
    }
    return ret;
}

/* Motion events of things of kind 0x24: the sounds of each motion as its listed frames pass. */
void func_00631000(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x84, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xCE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xFC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x10, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x10, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 8, 2, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk540 > 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 8, 2, speed);
        }
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 2, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 8, 2, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0xE, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 2, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x161:
    case 0x162:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 8, 2, speed);
        break;
    case 0x163:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA4, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xC, 0, speed);
        break;
    case 0x165:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 0xE, 0, speed);
        break;
    }
}

/* Knocks a character down (action 1, substate 0x60, status 8 in place of 0x60) and tells the others; returns 0. */
s32 func_006333B0(DrawObjFull *t) {
    t->unkBA0 &= ~0x68;
    t->unkBA0 |= 8;
    t->act[0] = 1;
    t->act[1] = 0x60;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 1);
    return 0;
}

/* Once every 30 frames, sends our character's state (message 2) to the others when func_00638BB0 asks for it. */
void func_00638EE0(DrawObjFull *t) {
    if (D_0048BF60.unk28 == 0) {
        if (D_0048BF60.timeF % 30 == 0) {
            if (t->kind == D_0048BF60.unk1D) {
                if (func_00638BB0(t) != 0) {
                    serialize_actor_state_message_candidate(t, 2);
                }
            }
        }
    }
}

/* A player's frame counter unkD28 (File 2's 0xD2C): counting unless stopped (-1). */
void func_0063AB00(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}

/* Returns the factor on an attack's damage, 1 or 2: offline by the attack's own chance, online by the next bit of the
   character's pattern unkBBF, which is turned by one each time. A 2 shakes our controller. */
f32 func_0063C390(DrawObjFull *o, u8 *item) {
    f32 f;
    u8 b;
    u32 bit;

    if (get_session_mode_byte() == 1) {
        b = o->unkBBF;
        bit = b & 1;
        if (bit != 0) {
            f = 2.0f;
        } else {
            f = 1.0f;
        }
        o->unkBBF = b >> 1;
        o->unkBBF |= (u8)((bit & 0xFF) << 7);
        if (D_00726F9C[item[0xD]][0] < 1.0f) {
            f = 1.0f;
        }
    } else {
        f32 v;

        if (item[0xD] >= 100) {
            v = 0.0f;
        } else {
            v = D_00726F9C[item[0xD]][0];
        }
        f = (roll_eight_chances(o, v) & 1) ? 2.0f : 1.0f;
    }
    if (is_locally_controlled_actor(o) == 1) {
        if (!(f <= 1.0f)) {
            request_port0_vibration_gated(8);
        }
    }
    return f;
}

/* Combines two held items (File 1's combine_items): a recipe that applies at once is done on the spot, anything else
   starts the combine action on the actor. Returns 1 when nothing further is waiting, 0 when the action started. */
s32 func_0063D070(DrawObjFull *o, u8 first, u8 second) {
    s32 kind;
    u8 pending;

    if (D_003967D0[first].active == 0) {
        return 1;
    }
    if (D_003967D0[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        switch (Item_Combine(first, second)) {
        case 3:
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, second);
            break;
        }
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = func_005C72C0(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->unk54F = 0x1C;
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->unkCAA[0] = first;
    o->unkCAA[1] = second;
    o->act[3] = pending;
    return 0;
}

/* Tells whether the item in the character's hand is item 0x13. */
s32 func_0063DF50(DrawObjFull *o) {
    return D_003967D0[o->unkC7C].unk6 == 0x13;
}

/* In scene 0x14, case 0 gives a character flag 0x10000000 and 6 minutes of frames (by the frame rate) in unkC62. */
void func_0063E070(DrawObjFull *t, s32 a) {
    if (D_00306590.scenario == 0x14) {
        switch (a) {
        case 0:
            t->unkBA0 |= 0x10000000;
            t->unkC62 = D_00306590.unkC ? 0x2A30 : 0x5460;
            break;
        }
    }
}

/* Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x. */
s32 func_0063E590(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}

/* Returns which of the sides in the actor's mask unk2B (bits as in func_0063E590) a direction points to. */
s32 func_0063E600(ActorD *t, f32 *dir) {
    Vec3 v;

    v = *(Vec3 *)dir;
    flvecNormalize(&v.x);
    return t->unk2B & func_0063E590(&v.x);
}

/* Holds motion 0x1011, turning the actor one way in substate 0x4E and the other in 0x4F; a motion change sends it to
   substate 0x4A. */
void func_0064BDD0(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4F:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x22;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1011) {
            Char_StartMotion(o, 0x1011, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Holds motion 0x1015, turning the actor one way in substate 0x51 and the other in 0x52; a motion change sends it to
   substate 0x4A. */
void func_0064BF20(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x52:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x24;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1015) {
            Char_StartMotion(o, 0x1015, 0.0f, 40.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Finishes a head-look request: when the flag at 0xB54 bit 2 is set it clears it and re-runs Char_UpdateHeadLook
   (mode 0 while 0xB48 is 2, else mode 4 and the frame counter reset to -1); with no frames left it stores the head
   angles from the 0x34 target's two floats. */
void func_0064A530(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->unkB48 == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->unkB60 == 0) {
            o->unkBD1 = 0;
            o->unkBD2 = 0;
            o->unkB60 = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->unkB60 != 0) {
        if (o->unkB60 == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->unkBD1 = 0;
        o->unkBD2 = 0;
        Char_UpdateHeadLook(o, 4);
        o->unkB60 = -1;
        return;
    }
    m = FIELD(o, u8 *, 0x34);
    o->unkBD8[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / D_00239E18;
    o->unkBD8[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / D_00239E18;
}

/* In rooms 0x15 to 0x17, when the event flag numbered by the room variant is up, hides the actor and puts it in action
   1; in room 0xA variant 0x20 it only hides the actor while the byte at 0x3B31D5 is 3. */
void func_00653F50(ActorF2 *a) {
    s32 area = D_00306590.scenario;
    u32 id;
    u32 word;

    if (area >= 0x15 && area < 0x18) {
        id = D_00306590.unk1C;
        word = D_0048AD90[(s32)id >> 5];
        if (word & (1 << (id & 0x1F))) {
            a->visible = 0;
            a->unk115 |= 1;
            a->act[0] = 1;
            a->act[3] = 0;
            a->act[2] = 0;
            a->act[1] = 0;
        }
    } else if (area == 0xA && D_00306590.unk1C == 0x20 && *(u8 *)0x3B31D5 == 3) {
        a->visible = 0;
    }
}

/* Hides the actor and keeps it flagged; its first phase also clears unk4E4. */
void func_006586C0(Thing *t) {
    t->unk54A |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->unk4E4[2] = 0;
        t->unk4E4[1] = 0;
        t->unk4E4[0] = 0;
    }
}

/* Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise. */
void func_00658B00(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Puts the actor in action 1 with substate 0 on one roll in four and substate 1 otherwise. */
void func_00658B50(Thing *t) {
    t->act[0] = 1;
    if ((random_number(1) & 3) == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 1;
    }
}

/* Sends the enemy to action 1, substate 0xD while it is more than 50 units short of x 0x2CE0, otherwise to substate 0
   once func_0065AC00 returns 0. */
void func_00658BA0(Thing *t) {
    if ((f32)0x2CE0 - t->pos[0] > 50.0f) {
        t->act[0] = 1;
        t->act[1] = 0xD;
    } else {
        if ((s8)func_0065AC00() == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    }
}

/* Throws the actor up at speed v: sets that speed and the gravity (the frame rate's factor), and the timer to the
   frames until it is h below where it started. */
void func_0065A050(Thing *t, f32 h, f32 v) {
    f32 gravity = D_0023BF7C;

    FIELD(t, f32, 0xD1C) = v;
    t->unkD0 = gravity;
    t->unkE = (v + func_00341860(v * v + 2.0f * gravity * h)) / gravity;
}

/* Motion events of things of kind 0x1D: the sounds and attacks of each motion as its listed frames pass. */
void func_0065B730(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if ((t->unk92 & 1) != 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x72, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xB8, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x112, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x170, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x5C, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2C, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x56, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x6A, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x94, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xDA, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x116, t, 0, 0xF, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x80, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xB2, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x52, t, 4, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x3C, t, 4, 0x11, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xBE, t, 4, 0x11, 0, speed);
        /* falls through: motion 0x137 also plays the sounds of motion 0x13E */
    case 0x13E:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x44, t, 4, 0x11, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xAA, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Motion events of things of kind 0x12: the sounds, attacks and effects of each motion as its listed frames pass. */
void func_0065BE00(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0x96:
        func_0065C9F0(0xA, t, 0, 2, speed);
        func_0065C9F0(0x18, t, 0, 2, speed);
        break;
    case 0x97:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x20, t, 0, 2, speed);
        func_0065C9F0(0x2A, t, 0, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 0, 2, speed);
        func_0065C9F0(0x5C, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9E:
        func_0065C9F0(1, t, 2, 0, speed);
        func_0065CA90(1, t, t->unkB8, speed);
        break;
    case 0x9D:
    case 0x9F:
        func_0065C9F0(2, t, 3, 0, speed);
        break;
    case 0xC9:
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x1A, t, 0, 2, speed);
        func_0065C9F0(0x24, t, 0, 2, speed);
        func_0065C9F0(0x2E, t, 0, 2, speed);
        func_0065C9F0(0x3C, t, 0, 2, speed);
        break;
    case 0x101:
        func_0065C9F0(0xE, t, 2, 0, speed);
        break;
    case 0x102:
        func_0065C9F0(0x32, t, 0xC, 0, speed);
        break;
    case 0x103:
        func_0065C9F0(0x2C, t, 0xF, 0, speed);
        break;
    case 0x105:
        func_0065C9F0(0x18, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 3, 0, speed);
        func_0065C9F0(0x44, t, 0xA, 0, speed);
        func_0065C9F0(0x56, t, 0, 2, speed);
        func_0065C9F0(0x58, t, 0xA, 0, speed);
        func_0065C9F0(0x66, t, 0, 2, speed);
        func_0065C9F0(0x74, t, 0, 2, speed);
        break;
    case 0x106:
        func_0065C9F0(0x18, t, 0xE, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x22, speed);
        break;
    case 0x109:
        func_0065C9F0(4, t, 2, 0, speed);
        func_0065CA90(4, t, t->unkB8, speed);
        break;
    case 0x136:
        func_0065C9F0(4, t, 4, 0, speed);
        func_0065C9F0(0x38, t, 8, 2, speed);
        break;
    case 0x137:
        func_0065C9F0(0x1A, t, 2, 0, speed);
        break;
    case 0x13A:
        func_0065C9F0(0xC, t, 8, 2, speed);
        func_0065C9F0(0x18, t, 8, 2, speed);
        break;
    case 0x13B:
        func_0065C9F0(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        func_0065C9F0(0xA, t, 7, 0, speed);
        func_0065C9F0(0x40, t, 4, 0, speed);
        func_0065C9F0(0x4C, t, 4, 0, speed);
        func_0065C9F0(0x62, t, 4, 0, speed);
        break;
    }
}

/* Motion events of a thing: the sounds, effects and camera shake of motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108
   and 0x147. Nothing in GAME.BIN calls it. */
void func_0065C450(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (random_number(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0xAF:
        func_0065C9F0(0x44, t, 0, 2, speed);
        func_0065C9F0(0x5E, t, 0, 2, speed);
        break;
    case 0xB0:
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x46, t, 0, 2, speed);
        func_0065C9F0(0x64, t, 0, 2, speed);
        break;
    case 0xB1:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        break;
    case 0x107:
        func_0065C9F0(0x1C, t, 0, 2, speed);
        func_0065C9F0(0x26, t, 8, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x48, t, 0, 2, speed);
        func_0065C9F0(0x60, t, 0, 2, speed);
        func_0065C9F0(0x70, t, 0, 2, speed);
        func_0065C9F0(0x78, t, 0, 2, speed);
        break;
    case 0x108:
        func_0065C9F0(0x2C, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0xA, 0, speed);
        func_0065C9F0(0x42, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        func_0065C9F0(0x54, t, 0, 2, speed);
        func_0065C9F0(0x88, t, 0, 2, speed);
        func_0065C9F0(0xA0, t, 0, 2, speed);
        func_0065C9F0(0xA4, t, 0xA, 0, speed);
        func_0065C9F0(0xB2, t, 0, 2, speed);
        func_0065C9F0(0xD2, t, 0, 2, speed);
        func_0065C9F0(0xEA, t, 0, 2, speed);
        break;
    case 0x147:
        func_0065C9F0(2, t, 7, 0, speed);
        func_0065C9F0(0x12, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 2, 0, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 2, 0, speed);
        func_0065C9F0(0x112, t, 4, 0, speed);
        func_0065C9F0(0x12C, t, 4, 0, speed);
        func_0065C9F0(0x148, t, 4, 0, speed);
        if (animation_event_crosses_frame_candidate_00543460(t, 0, 274.0f, speed)) {
            func_00595390(0, 0, 6, 1, 4.0f);
        }
        func_0065C9F0(0x112, t, 7, 0, speed);
        func_0065CA90(0x112, t, t->unkB8, speed);
        func_0065CA90(0x12C, t, t->unkB8, speed);
        func_0065CA90(0x148, t, t->unkB8, speed);
        break;
    }
}

/* Records which player owns a scenario flag and, in a network game, tells the other players. */
void send_or_apply_scenario_flag_owner_byte(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & 0x1B0) {
        return;
    }
    if (is_session_submode_1_or_2() == 0) {
        D_0048BBE0[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    func_001AF000(5, (NetMsg *)&m, 0, 4);
    if (D_0048BBE0[id] != 0xFF) {
        D_0048BBE0[id] = player;
    }
}

/* Empties the NPC pool and lists its ten entries as free. */
void func_00651040(void) {
    u8 i;
    Npc *p;

    memset(D_003E8230, 0, sizeof(D_003E8230));
    D_0023BE00 = 0;
    D_0023BDFC = 10;
    D_0023BE04 = 0;
    for (i = 0; i < 10; i++) {
        p = &D_003E8230[i];
        D_00386BA0[i] = p;
        p->kind = i;
    }
    memset(&D_0023BDF8, 0, 4);
}

/* Clears bit 0 of byte 7 in the non-player character record with the given unk4 and unk3; returns 1 if there is one. */
s32 func_00663960(s32 a, s32 b) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (a == D_003614F0[i].unk4 && b == D_003614F0[i].unk3) {
            D_003614F0[i].unk7 &= 0xFE;
            return 1;
        }
    }
    return 0;
}

/* Motion events of things of kind 0x13: the sounds, attacks and hit effects of each motion as its listed frames
   pass. */
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        if (t->unk9 == 6) {
            Actor_SpawnFloorSplashOnFrame(0x4E, (Enemy *)t, 4, 0, 0x10, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x82, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x30, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x40, t, 9, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0, 1, speed);
        Actor_SpawnFloorSplashOnFrame(0x42, (Enemy *)t, 4, 0, 0x10, speed);
        Actor_SpawnFloorSplashOnFrame(0x48, (Enemy *)t, 4, 0, 0x10, speed);
        Actor_SpawnFloorSplashOnFrame(0x4E, (Enemy *)t, 4, 0, 0x10, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0x46, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x72, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x86, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0x8A, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0, 1, speed);
        Actor_SpawnFloorSplashOnFrame(0x14, (Enemy *)t, 1, 0, 0x11, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x54, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->unk8 == 3) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0x10, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xEC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x11C, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x152, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x172, t, 0xF, 0, speed);
        Actor_SpawnFloorSplashOnFrame(0x172, (Enemy *)t, 0, 0, 0x11, speed);
        break;
    }
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate. */
void func_006FE5E0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A580[t->act[1]](t);
}

/* Sets flag 1 on the actor and runs the handler for its current substate. */
void func_00701BC0(Thing *t) {
    t->unkC94 |= 1;
    jtbl_24A578[t->act[1]](t);
}

/* Tells whether the check of the way 40 units ahead of the actor succeeds. */
s32 func_00702650(Thing *t) {
    return func_00702680(t, 40.0f) != 0;
}

/* Gives an NPC flag 0x4000 and puts it into state 0. */
void func_00703A00(ActorF2 *n) {
    n->unkBB8 |= 0x4000;
    ActorF2_EnterState(n, 0);
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate. */
void func_00703ED0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A5A8[t->act[1]](t);
}

/* Clears the actor's "told the others" byte and runs the handler for its current substate. */
void func_007043D0(Thing *t) {
    t->unkC2C = 0;
    jtbl_24A5B8[t->act[1]](t);
}

/* Sets flags 0x201 on the actor and runs the handler for its current substate. */
void func_00708010(Thing *t) {
    t->unkC94 |= 0x201;
    jtbl_24A5B0[t->act[1]](t);
}

/* Tells whether the check of the way 40 units ahead of the actor succeeds. */
s32 func_00708AF0(Thing *t) {
    return func_00708B20(t, 40.0f) != 0;
}
