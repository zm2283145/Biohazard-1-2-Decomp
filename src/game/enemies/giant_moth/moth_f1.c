/* FILE 1 ONLY | game > enemies > giant moth > moth_f1.c */
/* GAME.BIN: the giant moth (enemy type 9, model E09).
 *
 * It clings to a wall or flies. t->unkBA3 says which: 0 on the wall, 1 in the air. t->act[0] is its action, t->act[1]
 * the step of that action and t->act[2] where in the step it is:
 *
 *   action 0  Moth_Init
 *   action 1  Moth_Move    step 0 Moth_Idle, 1 Moth_LeaveWall, 2 func_005C9A80, 3 func_005C9FC0, 4 Moth_Glide
 *   action 2  Moth_Attack  (its step, func_005CA8B0, is not decompiled yet)
 *   action 3  Moth_Hurt    steps 0 to 2 hit on the wall, 3 to 5 hit in the air, 6 func_005CB470, 7 Moth_DieOnWall
 *   action 4  Moth_Gone
 *
 * The functions are in the game's order. The ones still missing are marked where they belong. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Vec4s;

/* A thing as the moth uses it: its own fields start at 0xCD8. */
typedef struct {
    u8 thing[0xCD8];
    u8 slots[0x10];    /* 0xCD8 */
    s8 unkCE8;         /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;         /* 0xCFC */
    u8 padCFD[3];
    f32 wallNormal[3]; /* 0xD00 */
    f32 wallPoint[3];  /* 0xD0C */
    u8 padD18[0xD24 - 0xD18];
    Vec3 lastPos;      /* 0xD24 */
    u8 padD30;
    s8 effectTimer;    /* 0xD31 */
} Moth;

/* A point or direction. */
typedef struct {
    f32 x, y, z, w;
} V4;

/* Three walls of four corners each. */
typedef struct {
    f32 v[3][12];
} QuadSet;

/* Where a colour comes from: two pointers to four floats. */
typedef struct {
    Vec4f *unk0;
    Vec4f *unk4;
} ColorSource;

extern void *D_0023AB50[];
extern void *D_0023AB58[];
extern void *D_0023AB5C[];
extern u8 D_0023BF7C; /* frames per game frame */
extern u16 D_003065AA[]; /* the scenario, then the room */
extern u8 D_006D8B50[];
extern void (*D_006D8B60[])(Thing *t); /* its actions */
extern void (*D_006D8B80[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_23A968)(Thing *t);  /* the steps of action 2 */
extern void (*jtbl_006D8C20[])(Thing *t); /* the steps of action 3 */
extern void (*jtbl_23A96C)(Thing *t);  /* the steps of action 4 */
extern s32 D_006D8C40[];
extern ColorSource *D_006F4CA4[];
extern QuadSet D_006D8C60;
extern EnemySet D_0071A030[];

void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_003406C0(const f32 *a, const f32 *b, const f32 *c, f32 *n);
u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
void *memset(void *p, s32 c, u32 n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s32 Thing_PickTarget(Thing *t, s32 range);
void activate_actor_animation_track_banks(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 a, s32 b, f32 range);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, s32 a, s32 *kind);
void spawn_actor_effect82_with_mode_selected_multiplicity_candidate(Thing *t, s32 mode);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
f32 func_3400C0(s16 angle);
f32 func_340100(s16 angle);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *from, f32 *to);
s32 func_346C50(f32 *from, f32 *to);
void func_005524F0(Thing *t, f32 *mtx, f32 *pos, s16 *rot, s32 a, s32 b);
void func_00577870(Thing *t, u8 *a, u8 *slots);
s16 func_00603480(void);
void func_00604750(Thing *t, f32 a, s32 b, f32 c, s32 d);

s32 func_005CC280(Thing *t);
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
void Moth_StayOutsideWalls(Thing *t);
void Moth_ChangeAction(Thing *t);
void Moth_FinishIdle(void *t);
void Moth_KeepMotion(Thing *t, s32 motion);
void Moth_SetAction(Thing *t, s32 act, s32 step);
void Moth_SetMotion(Thing *t, s32 motion);
void Moth_SideStep(Thing *t, s32 falling);
void Moth_StartTimers(Thing *t);
void Moth_TickEffect(Thing *t);
s32 Moth_HurtMotion(Thing *t);

/* match: gives its argument back, so that it is loaded first (Moth_Glide). */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Runs the moth for one frame. */
void Moth_Update(Thing *t) {
    Moth *moth = (Moth *)t;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Vec4s *)t->prevRot = *(Vec4s *)t->rot;
    t->unk54A = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0 && func_005CC280(t) != 0) {
        Moth_StartTimers(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->unkBA3;
    t->unk1D8 = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    D_006D8B60[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    Moth_StayOutsideWalls(t);
    moth->lastPos = *(Vec3 *)t->pos;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~1;
        t->unkC94 &= ~0x200;
    }
    Moth_TickEffect(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006D8B50, moth->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Action 0. Places the moth: hidden and dead when its record says so, else 300 above the floor, and on the wall ahead
   of it when there is one within 5000. */
void Moth_Init(Thing *t) {
    Moth *moth = (Moth *)t;
    u8 floorKind;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC89 = 0;
    t->unkC8A = 7;
    t->unkC94 |= 0x201;
    t->unk1A8 = D_0023AB50[0];
    t->unk1D8 = D_0023AB58[0];
    t->unkC70 = *D_006F4CA4[0]->unk0;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    moth->unkCE8 = 0;
    moth->unkCFC = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (D_0071A030[t->set].unk45 & 3) {
        Moth_SetMotion(t, 0x1E);
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->hp = 0;
        return;
    }
    t->act[0] = 1;
    if (t->unkBA3 == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 2;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    if (D_003065AA[0] == 0x23 && D_003065AA[1] == 0x18) {
        t->pos[1] = -900.0f;
    } else {
        t->pos[1] = 300.0f + Coll_GetFloorHeight(t->pos, &floorKind, 0xFF);
    }
    if (t->unkBA3 == 0) {
        if (Moth_ProbeWall(t, moth->wallNormal, moth->wallPoint, 0, 5000.0f) != 0) {
            t->unk54A |= 1;
            func_3404F0(t->pos, moth->wallPoint, moth->wallNormal);
        }
    }
    t->unk552 = 0x16;
    t->unk551 = 0x19;
    moth->effectTimer = 15;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Action 1. Looks at its target and runs the step. */
void Moth_Move(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x16);
    D_006D8B80[t->act[1]](t);
}

/* Action 1, step 0. Rests on the wall until its timer runs out, and looks for someone to attack meanwhile. */
void Moth_Idle(Thing *t) {
    t->unk54A |= 5;
    t->unk1D8 = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                Moth_ChangeAction(t);
            }
        }
        break;
    case 2:
        if (--*(s16 *)t->unkC < 0) {
            if (Thing_PickTarget(t, 250) != 0) {
                Moth_FinishIdle(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1. Drops sideways off the wall, turns round and starts to fly. */
void Moth_LeaveWall(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SideStep(t, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            /* match: written as a plain sum; += compiles to one add of -0x8000. */
            t->rot[1] = t->rot[1] + 0x8000;
            t->unkBA3 = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Not decompiled yet: func_005C9A80 and func_005C9FC0 (action 1, steps 2 and 3). */

/* Action 1, step 4. Glides to a stored place and heading over 20 frames, then goes back to what it was doing. */
void Moth_Glide(Thing *t) {
    s32 frames;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCBC = 20;
        t->unkCB0[0] = t->unkCB0[0] / (f32)t->unkCBC;
        t->unkCB0[1] = t->unkCB0[1] / (f32)t->unkCBC;
        t->unkCB0[2] = t->unkCB0[2] / (f32)t->unkCBC;
        t->unkCC0 = t->unkCC0 / IdS32(t->unkCBC);
        Moth_SetMotion(t, 5);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_3404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        frames = t->unkCBC - 1;
        t->unkCBC = frames;
        if ((s16)frames <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}

/* Action 2. Attacks. */
void Moth_Attack(Thing *t) {
    (&jtbl_23A968)[t->act[1]](t);
}

/* Not decompiled yet: func_005CA8B0 (action 2, step 0). */

/* Action 3. Answers a hit. */
void Moth_Hurt(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_006D8C20[t->act[1]](t);
}

/* Action 3, step 0. A light hit on the wall: flinches away from the attacker, drops off and flies. */
void Moth_HurtOnWall(Thing *t) {
    Thing *attacker = t->attacker;
    s16 side;

    t->unk1D8 = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        side = (s16)func_00346C50(t->pos, attacker->pos) - t->rot[1];
        if (side >= 0) {
            Moth_SetMotion(t, 8);
        } else {
            Moth_SetMotion(t, 9);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 0);
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->unkBA3 = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 1. A harder hit on the wall: slides down it, then drops off and flies, or dies. */
void Moth_KnockedOffWall(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 4.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->unkBA3 = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2. The hardest hit on the wall: as Moth_KnockedOffWall, sliding twice as fast. */
void Moth_KnockedOffWallFast(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        t->pos[1] = t->pos[1] - 8.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                t->act[2]++;
                Moth_SideStep(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->unkBA3 = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            Moth_SetAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 3. A light hit in the air: reels, then flies on or dies. */
void Moth_HurtInAir(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 4. The game has a separate, identical function for a harder hit in the air. */
void Moth_HurtInAir2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Action 3, step 5. And another for the hardest. */
void Moth_HurtInAir3(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, Moth_HurtMotion(t));
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp < 0) {
                Moth_SetAction(t, 3, 6);
            } else {
                Moth_SetMotion(t, 5);
                activate_actor_animation_track_banks(t);
                Moth_SetAction(t, 1, 2);
            }
        }
        break;
    }
}

/* Not decompiled yet: func_005CB470 (action 3, step 6: it dies in the air). */

/* Action 3, step 7. Dies on the wall: slides down, drops off, then dies as it does in the air. */
void Moth_DieOnWall(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    t->unkC70 = *D_006F4CA4[0]->unk4;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Moth_SetMotion(t, 0xA);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SetMotion(t, 0xC);
        }
        break;
    case 2:
        t->pos[1] -= 4.0f;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Moth_SideStep(t, 1);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x7FFF + 1;
            t->unkBA3 = 1;
            Moth_KeepMotion(t, 5);
            activate_actor_animation_track_banks(t);
            t->act[0] = 3;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 4. Dead and gone. */
void Moth_Gone(Thing *t) {
    (&jtbl_23A96C)[t->act[1]](t);
}

/* Action 4, step 0. Hides the moth and takes it out of play. */
void Moth_Hide(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* Remembers the action and starts action 1: leaving the wall if it was idle, else idling. */
void Moth_ChangeAction(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBE8[1] == 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Moth_ChangeAction, once it has seen a target. */
void Moth_FinishIdle(void *t) {
    Moth_ChangeAction(t);
}

/* Chooses what a flying moth does next: attacks a target in reach, else flies on (step 2 or 3, at random). */
void Moth_ChooseAction(Thing *t) {
    Thing *target = t->target;
    s32 code;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (target == NULL || t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        if (!(random_number(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else {
            t->act[0] = 1;
            t->act[1] = 2;
        }
    } else {
        code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x2AA8, 0x16, 400.0f);
        switch (code) {
        case 1:
        case 2:
            if (random_number(1) & 3) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 1;
                t->act[1] = 3;
            }
            break;
        case 3:
            if ((((DrawObjFull *)target)->unkBA0 & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else if (t->hp <= t->maxHp / 5) {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        case 4:
            if ((((DrawObjFull *)target)->unkBA0 & 0x02000178) || target->act[0] == 5) {
                t->act[0] = 1;
                t->act[1] = 2;
            } else {
                t->act[0] = 2;
                t->act[1] = 0;
            }
            break;
        }
    }
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Starts an action at a step. */
void Moth_SetAction(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Moth_StartTimers(t);
    t->unkC36 = 1;
}

/* Does nothing: what is left of it only reads t->act[2]. */
/* match: volatile keeps the read; an empty switch or if on the step compiles to nothing. */
static void Moth_Unused(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers for the action it is starting: idling and leaving the wall take a random time. */
void Moth_StartTimers(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = D_006D8C40[random_number(1) & 7];
            break;
        case 1:
            t->unkE = func_00603480();
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Moth_Unused(t);
}

/* Not decompiled yet: func_005CC280 (takes a hit; not 0 when the action changed). */

/* Chooses the step of action 3 for a hit it survives, by how hard it was (parts2[0], 0 to 2). Returns 0. */
s32 Moth_ChooseHurtStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->parts2[0]) {
    case 0:
        if (t->unkBA3 == 1) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA3 == 1) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA3 == 1) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
    return 0;
}

/* Chooses the step of action 3 for a hit that kills it: in the air or on the wall. */
void Moth_ChooseDeathStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 1:
        t->act[1] = 6;
        break;
    case 0:
        t->act[1] = 7;
        break;
    }
}

/* Starts a motion unless it is playing already, blending into it when moving or gone. */
void Moth_SetMotion(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f * D_0023BF7C;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
    }
}

/* Starts a motion without blending, or plays it on when it is playing already. */
void Moth_KeepMotion(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* The motion for a hit in the air: by how hard it was, where it landed and which side the attacker is on. */
s32 Moth_HurtMotion(Thing *t) {
    Thing *attacker = t->attacker;
    s32 angle;
    s32 side;

    angle = ((u16)func_346C50(t->pos, attacker->pos) - t->rot[1]) & 0xFFFF;
    if (angle >= 0x1555 && angle < 0x6AAC) {
        side = 1;
    } else if (angle >= 0x9555 && angle < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (t->parts2[0]) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (t->unkB1F & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (t->unkB1F & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}

/* Drops off the wall to whichever side has more room (other motions when it is falling already). */
void Moth_SideStep(Thing *t, s32 falling) {
    f32 rightHit[3];
    f32 leftHit[3];
    f32 normal[3];
    f32 right;
    f32 left;
    f32 dx;
    f32 dz;

    right = left = 1000.0f;
    if (Moth_ProbeWall(t, normal, rightHit, 0x4000, 1000.0f) != 0) {
        dx = rightHit[0] - t->pos[0];
        dz = rightHit[2] - t->pos[2];
        right = func_00341860(dx * dx + dz * dz);
    }
    if (Moth_ProbeWall(t, normal, leftHit, -0x4000, 1000.0f) != 0) {
        dx = leftHit[0] - t->pos[0];
        dz = leftHit[2] - t->pos[2];
        left = func_00341860(dx * dx + dz * dz);
    }
    if (!(right < left)) {
        if (falling != 0) {
            Moth_SetMotion(t, 0xD);
        } else {
            Moth_SetMotion(t, 2);
        }
        activate_actor_animation_track_banks(t);
        return;
    }
    if (falling != 0) {
        Moth_SetMotion(t, 0xE);
    } else {
        Moth_SetMotion(t, 3);
    }
    activate_actor_animation_track_banks(t);
}

/* Looks for a wall within reach, at an angle to its heading. Returns 1 and where it is when there is one. */
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = t->rot[1] + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* In scenario 0x23, room 0x18, pushes the moth back out when its step crossed one of three fixed walls. */
#ifdef NON_MATCHING /* 178 instructions, not 195: the original keeps its vectors' y and z addresses in registers */
void Moth_StayOutsideWalls(Thing *t) {
    QuadSet quads;
    V4 normal;
    V4 start;
    V4 hit;
    V4 rel;
    V4 dir;
    f32 at;
    f32 along;
    f32 den;
    u16 i;
    f32 *q;

    quads = D_006D8C60;
    if ((D_003065AA[0] != 0x23) || (D_003065AA[1] != 0x18)) {
        return;
    }
    start.x = ((Moth *)t)->lastPos.x;
    start.y = ((Moth *)t)->lastPos.y;
    start.z = ((Moth *)t)->lastPos.z;
    func_00340560(&dir.x, t->pos, &start.x);
    for (i = 0; i < 3; i++) {
        q = quads.v[i];
        if (func_003406C0(q, q + 3, q + 6, &normal.x) != 1) {
            continue;
        }
        if (!(flvecInnerProduct(&normal.x, &dir.x) < 0.0f)) {
            continue;
        }
        func_00340560(&rel.x, q, &start.x);
        along = flvecInnerProduct(&rel.x, &normal.x);
        den = flvecInnerProduct(&dir.x, &normal.x);
        hit.x = start.x + dir.x * along / den;
        hit.y = start.y + dir.y * along / den;
        hit.z = start.z + dir.z * along / den;
        if (dir.x != 0.0f) {
            at = (hit.x - start.x) / dir.x;
        } else if (!(dir.y != 0.0f)) {
            at = (hit.z - start.z) / dir.z;
        } else {
            at = (hit.y - start.y) / dir.y;
        }
        if (at <= 0.0f || !(at <= 1.0f)) {
            continue;
        }
        if (func_00340AE0(q, q + 3, q + 6, &hit.x) != 0 || func_00340AE0(q + 3, q + 9, q + 6, &hit.x) != 0) {
            func_003405D0(&normal.x, &normal.x, 20.0f);
            func_003404F0(t->pos, &hit.x, &normal.x);
            return;
        }
    }
}
#endif

/* Gives off an effect and a sound every so often: every 60 frames while idle, every 15 otherwise. */
void Moth_TickEffect(Thing *t) {
    Moth *moth = (Moth *)t;
    s32 mode;
    s32 timer;

    timer = t->act[0];
    switch (timer) {
    case 1:
        if (t->act[1] > 0) {
            mode = 0;
            timer = 15;
        } else {
            mode = 0;
            timer = 60;
        }
        break;
    case 2:
    case 3:
        mode = 1;
        timer = 15;
        break;
    default:
        return;
    }
    if (--moth->effectTimer <= 0) {
        moth->effectTimer = timer;
        spawn_actor_effect82_with_mode_selected_multiplicity_candidate(t, mode);
        func_005524F0(t, t->mtx, ((Mat44 **)t->model->unk820)[3]->m[3], t->rot, 5, 0);
        request_spatial_actor_sound_bank12(t, 8, 0);
    }
}
