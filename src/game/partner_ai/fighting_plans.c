// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > fighting_plans.c */
/* SINGLE.BIN, the computer-controlled partner: the fight as a whole. By its character, its health and what it has in
   hand it follows one of several plans; each waits for a chance, picks the next kind of attack, or breaks off. */
#include "partner_ai.h"

extern PartnerOdds D_0083952C[];
extern u8 gEnemySetsDead[];         /* (GAME.BIN) per character, 0x60 bytes of flags */

#ifdef VERSION_F2   /* File 2 tests status 0x400 where File 1 tests 0x200 */
#define PARTNER_STATUS_200 0x400
#else
#define PARTNER_STATUS_200 0x200
#endif

s32 D_00839AF0[4] = { 50, 30, 0, -30 };
s32 D_00839B00[4] = { 10, 0, -10, -20 };
extern s32 D_00839B14[];
extern u32 D_00839B24[][4];
extern u32 D_00839B28[][4];
s32 Enemy_IsInterestedInPlayerTarget();
extern void (*D_00839BA0[])(DrawObjFull *obj);
void snapshot_single_actor_policy_item_status(DrawObjFull *obj);
s32 score_single_actor_policy_status(DrawObjFull *obj);
s32 bucket_policy_score(DrawObjFull *obj, u32 n);

#ifdef VERSION_F2
s32 func_007E3A20(DrawObjFull *o);
#else
void mark_policy_target_changed(DrawObjFull *obj);
#endif

void policy_cat2_bucket0_thunk(Character *obj);
void policy_cat2_bucket2_thunk(Character *obj);
void policy_cat3_bucket1_thunk(Character *obj);
void policy_cat3_bucket2_thunk(Character *obj);
void policy_cat4_bucket0_thunk(Character *obj);
void policy_cat4_bucket1_thunk(Character *obj);
void policy_cat4_bucket2_thunk(Character *obj);
void run_policy_cat0_bucket0(Character *obj);
void run_policy_cat0_bucket1(Character *obj);
void run_policy_cat0_bucket2(Character *obj);
void run_policy_cat1_bucket0(Character *obj);
void run_policy_cat1_bucket1(Character *obj);
void run_policy_cat1_random(Character *obj);
void run_policy_cat2_bucket1(Character *obj);
void run_policy_cat3_bucket0(Character *obj);
void run_policy_cat5_bucket0(Character *obj);
void run_policy_cat5_bucket1(Character *obj);
void run_policy_cat5_bucket2(Character *obj);
void run_policy_cat6_bucket0(Character *obj);
void run_policy_cat6_bucket1(Character *obj);
void run_policy_cat6_bucket2(Character *obj);
void run_policy_fallback_bucket3(Character *obj);

#ifdef VERSION_F2
u8 D_00839AB0[80] = {
    2, 1, 2, 1, 1, 0, 0, 1, 1, 4, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 6, 6, 1, 2, 2,
    1, 1, 4, 3, 1, 5, 0, 1, 1, 1, 1, 1,
    2, 1, 1, 1, 1, 5, 5, 5, 1, 1, 1, 1,
    1, 0, 1, 1, 1, 1, 1, 0, 6, 1, 1, 1,
    1, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
#else
u8 D_00839AB0[64] = {
    2, 1, 2, 1, 1, 0, 0, 1, 1, 4, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 6, 6, 1, 2, 2,
    1, 1, 4, 3, 1, 5, 0, 1, 1, 1, 1, 1,
    2, 1, 1, 1, 5, 5, 5, 5, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 0, 6, 1, 1, 1,
    1, 1, 0, 0,
};
#endif

s32 D_00839B10[4] = {
    -50, -10, 0, 0,
};

u32 D_00839B20[8][4] = {
    { 200, 61, 31, 0 },
    { 200, 81, 41, 0 },
    { 200, 91, 61, 0 },
    { 200, 81, 31, 0 },
    { 200, 71, 41, 0 },
    { 200, 81, 31, 0 },
    { 200, 91, 61, 0 },
    { 200, 81, 41, 0 },
};

void (*D_00839BA0[28])(Character *obj) = {
    (void (*)(Character *obj))run_policy_cat0_bucket0, (void (*)(Character *obj))run_policy_cat0_bucket1,
    (void (*)(Character *obj))run_policy_cat0_bucket2, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))run_policy_cat1_bucket0, (void (*)(Character *obj))run_policy_cat1_bucket1,
    (void (*)(Character *obj))run_policy_cat1_random, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))policy_cat2_bucket0_thunk, (void (*)(Character *obj))run_policy_cat2_bucket1,
    (void (*)(Character *obj))policy_cat2_bucket2_thunk, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))run_policy_cat3_bucket0, (void (*)(Character *obj))policy_cat3_bucket1_thunk,
    (void (*)(Character *obj))policy_cat3_bucket2_thunk, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))policy_cat4_bucket0_thunk, (void (*)(Character *obj))policy_cat4_bucket1_thunk,
    (void (*)(Character *obj))policy_cat4_bucket2_thunk, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))run_policy_cat5_bucket0, (void (*)(Character *obj))run_policy_cat5_bucket1,
    (void (*)(Character *obj))run_policy_cat5_bucket2, (void (*)(Character *obj))run_policy_fallback_bucket3,
    (void (*)(Character *obj))run_policy_cat6_bucket0, (void (*)(Character *obj))run_policy_cat6_bucket1,
    (void (*)(Character *obj))run_policy_cat6_bucket2, (void (*)(Character *obj))run_policy_fallback_bucket3,
};

/* While the leader is in action 5, sometimes (by the character's odds) start step 5 with a 100-frame timer.
   File 1 only. */
#ifdef VERSION_F2
/* File 2: the odds are 30% when D_007F1EB9[unk1077] is set or player 0's unk1075 is 5 while unk1084 runs, else
   none. */
extern s8 D_007F1EB9[];

/* File 2 only. */
s32 select_single_reference_state_five_task(DrawObjFull *obj) {
    f32 chance;
    s32 held;

    if (gPlayers[0].act[0] != 5) {
        return 0;
    }
    held = gPlayers[0].unk1075 == 5 && obj->unk1084 != 0;
    if ((f32)D_007F1EB9[obj->inDanger] + (f32)held) {
        chance = 30.0f;
    } else {
        chance = 0.0f;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < chance) {
        obj->unk103B = 5;
        obj->thinkStep[1] = 100;
        return 1;
    }
    return 0;
}
#else
s32 select_single_reference_state_five_task(DrawObjFull *obj) {
    if (gPlayers[0].act[0] != 5) {
        return 0;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < D_0083952C[obj->unk103E].chance) {
        obj->unk103B = 5;
        obj->thinkStep[1] = 100;
        return 1;
    }
    return 0;
}
#endif

/* 0 in actions 0x1A, 0xA, 0x27, 6, 0x31 or with flag 0x10000; 1 when poisoned (8), in action 0x3B, when unk1080
   is 1, unk108A is set or status 0x200; else 0 while unk1070 runs, and otherwise whether busy is 0.
   Both games. */
s32 single_actor_ready_for_policy_action_candidate(DrawObjFull *obj, s32 busy) {
    u8 a = obj->motionKind;

    if (a == 0x1A) {
        return 0;
    }
    if (a == 0x0A) {
        return 0;
    }
    if (a == 0x27) {
        return 0;
    }
    if (a == 0x06) {
        return 0;
    }
    if (a == 0x31) {
        return 0;
    }
    if (obj->flags & 0x10000) {
        return 0;
    }
    if (obj->status & 8) {
        return 1;
    }
    if (a == 0x3B) {
        return 1;
    }
    if (obj->unk1080 == 1) {
        return 1;
    }
    if (obj->unk108A != 0) {
        return 1;
    }
#ifdef VERSION_F2   /* File 2 also tests its unk10B4, and status 0x400 */
    if (obj->f2_unk10B4 != 0) {
        return 1;
    }
    if (obj->status & 0x400) {
        return 1;
    }
#else
    if (obj->status & 0x200) {
        return 1;
    }
#endif
    if (obj->holdTimer != 0) {
        return 0;
    }
    return busy == 0;
}

/* Whether any of the conditions mask asks about holds, so the partner's step should stop; 1 too
   when it watches no character. Mask 0x200000 counts the step's frames down.
   Both games. */
s32 evaluate_single_policy_interruption_mask(DrawObjFull *obj, u32 mask) {
    /* match: item (mask 0x4000) read into an s32, then masked again, as the original does. */
    s32 r = 0;
    DrawObjFull *p = obj->watched;
    s32 item;

    if (p == NULL) {
        return 1;
    }
    if (mask == 0) {
        return 0;
    }
    if ((mask & 4) && (obj->status & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 8) && obj->prevCondition < 2 && obj->condition == 2) {
        r = 1;
    }
    if ((mask & 0x10) && obj->prevCondition == 2 && obj->condition < 2) {
        r = 1;
    }
    if ((mask & 0x20) && (obj->status & 8)) {
        r = 1;
    }
    if ((mask & 0x40) && (obj->status & 2)) {
        r = 1;
    }
    if ((mask & 0x80) && obj->poisonTime == 1) {
        r = 1;
    }
    if ((mask & 0x100) && (gPlayers[0].status & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 0x200) && gPlayers[0].prevCondition < 2 && gPlayers[0].condition == 2) {
        r = 1;
    }
    if ((mask & 0x400) && (gPlayers[0].status & 2)) {
        r = 1;
    }
    if ((mask & 0x800) && (gPlayers[0].status & 8)) {
        r = 1;
    }
    if (mask & 0x1000) {
        if (gPlayers[0].status & PARTNER_STATUS_200) {
            r = 1;
        }
        if (gPlayers[0].prevCondition < 2 && gPlayers[0].condition == 2) {
            r = 1;
        }
        if (gPlayers[0].status & 2) {
            r = 1;
        }
        if (gPlayers[0].status & 8) {
            r = 1;
        }
    }
    if ((mask & 0x2000) && obj->unk104C[5] != get_item_priority_no_actor(obj->handItem)) {
        r = 1;
    }
    if ((mask & 0x4000) && (item = obj->handItem) != 0 && gRoomItems[(u8)item].count == 0) {
        r = 1;
    }
    if ((mask & 0x8000) && (obj->aiFlags & 1) && obj->handItem == 0) {
        r = 1;
    }
    if ((mask & 0x10000) && (obj->status & 2)) {
        r = 1;
    }
    if ((mask & 0x20000) && (gEnemySetsDead[p->character * 0x60] & 1)) {
        r = 1;
    }
    if ((mask & 0x40000) && (gEnemySetsDead[p->character * 0x60] & 0x10)) {
        r = 1;
    }
    if ((mask & 0x80000) && obj->unk103B != 4 && (gEnemySetsDead[p->character * 0x60] & 2)) {
        r = 1;
    }
    if ((mask & 0x100000) && test_single_actor_goal_interruption_mask(obj, 1)) {
        r = 1;
    }
    if (mask & 0x200000) {
        if (obj->stepLimit != 0) {
            obj->stepLimit--;
        } else {
            r = 1;
        }
    }
    if ((mask & 0x400000) && test_single_actor_goal_interruption_mask(obj, 0x20)) {
        r = 1;
    }
    if ((mask & 0x800000) && test_single_actor_goal_interruption_mask(obj, 0x40)) {
        r = 1;
    }
    if ((mask & 0x1000000) && gPlayers[0].act[0] != 5) {
        r = 1;
    }
    if ((mask & 0x2000000) && obj->unk1080 == 1) {
        r = 1;
    }
#ifdef VERSION_F2
    if (mask & 0x4000000) {
        if (obj->unk108A != 0) {
            r = 1;
        }
        if (obj->f2_unk10B4 != 0) {
            r = 1;
        }
    }
#else
    if ((mask & 0x4000000) && obj->unk108A != 0) {
        r = 1;
    }
#endif
    if ((mask & 0x8000000) && obj->motionKind == 0x3B) {
        r = 1;
    }
    return r;
}

/* Picks the partner's next step by its character's odds, when the character it watches allows it.
   Both games. */
s32 select_flag_policy_task(DrawObjFull *obj) {
    PartnerPlan *p = &D_00839500[obj->unk103E];
    f32 r;

    if (!(gEnemySetsDead[obj->watched->character * 0x60] & 2)) {
        return 0;
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < p->lead) {
        obj->unk103B = 2;
        obj->thinkStep[1] = 0xD2;
    } else {
        r = (f32)((random_number(1) & 0xFFFF) % 100);
        if (r < p->near) {
            obj->unk103B = 4;
            obj->thinkStep[1] = 0x96;
        } else if (r < p->near + p->nearer) {
            obj->unk103B = 4;
            obj->thinkStep[1] = 0xA0;
        } else {
            obj->unk103B = 2;
            obj->thinkStep[1] = 0xD2;
        }
    }
    return 1;
}

/* Unless it holds a loaded weapon that needs loading and the watched character is within reach: when the partner
   stands more than 50 above that character, thinking step 2 for 200 frames.
   Both games. */
void select_vertical_fallback_task(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    s32 item = obj->handItem;

    if (item != 0 && (gWeapons[(u16)obj->weaponKind].flags & 0x10) && gRoomItems[(u8)item].count != 0 &&
        single_target_within_descriptor_reach(obj)) {
        return;
    }
    if (obj->pos[1] > 50.0f + t->pos[1]) {
        obj->unk103B = 2;
        obj->thinkStep[1] = 0xC8;
    }
}

/* Moving step: in our room, goes to the nearest enemy-watching place (choose_weighted_admitted_room_node), draws
   (movement 0xE), then picks the thinking step D_00839BA0[unk103E] by its character and
   score_single_actor_policy_status's count. Outside it, gives up when unk1044 runs out. 1 when service_inventory_event_mask
   takes over.
   Both games. */
s32 run_single_actor_target_policy_cycle(DrawObjFull *obj) {
    f32 pos[4];
    DrawObjFull *p;
    s32 place;
    s32 n;

    if (obj->room != gOptionsRoom[0]) {
        if (obj->stepFrames != 0) {
            obj->stepFrames--;
            obj->thinkStep[0] = 0xFF;
            return 0;
        }
        obj->thinkStep[0] = 0;
        obj->unk103B = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        return 0;
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->thinkStep[1] = 0;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->unk103E = 0;
        obj->unk103F = 0;
        set_single_actor_action_and_clear_substates(obj, 0);
        obj->aiFlags = 0;
        *(u32 *)obj->unk104C = 0;
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 0);
        if (place == -1) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        if (obj->waitPlace == place) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        copy_single_room_node_xyz(pos, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos, obj->room) == -1) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        if ((u8)obj->dangerEnemy == 0xFF) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->watched = (DrawObjFull *)((u8 *)gEnemyPool + (u8)obj->dangerEnemy * 0xDB0);
#else
        obj->watched = (DrawObjFull *)&gEnemyPool[(u8)obj->dangerEnemy];
#endif
        obj->unk104C[4] = obj->dangerNear;
        /* fallthrough */
    case 1:
        obj->thinkStep[0]++;
        obj->inventoryEvents = 0xE;
        if (service_inventory_event_mask(obj)) {
            obj->aiFlags |= 8;
            break;
        }
        /* fallthrough */
    case 2:
        obj->thinkStep[0]++;
        p = obj->watched;
        snapshot_single_actor_policy_item_status(obj);
#ifdef VERSION_F2
        if (func_007E3A20(obj)) {
            obj->thinkStep[0] = 4;
            break;
        }
#endif
        n = score_single_actor_policy_status(obj);
        obj->unk103C[0] = D_00839AB0[p->kind];
        obj->unk103C[1] = bucket_policy_score(obj, n);
        obj->unk103E = obj->unk103C[0] * 4 + obj->unk103C[1];
        break;
    case 3:
#ifdef VERSION_F2
        mark_partner_watching_other(obj);
#else
        mark_policy_target_changed(obj);
#endif
        if (obj->watched == NULL) {
            obj->thinkStep[0] = 0xFF;
            break;
        }
        D_00839BA0[obj->unk103E](obj);
        break;
#ifdef VERSION_F2   /* File 2: after finding something by func_007E3A20, wait a random time and quit */
    case 4:
        mark_partner_watching_other(obj);
        if (dispatch_single_policy_condition_by_id(obj, 0x17)) {
            FIELD(obj, u16, 0x106E) = gOptions.halfRate ? (s32)((random_number(1) & 0xFFFF) % 420 + 180) / 2
                                                      : (random_number(1) & 0xFFFF) % 420 + 180;
            obj->thinkStep[0] = 0xFF;
            obj->thinkStep[1] = obj->thinkStep[2] = obj->thinkStep[3] = 0;
        }
        break;
#endif
    default:
        obj->thinkStep[0] = 0xFF;
        break;
    }
    if (obj->aiFlags & 8) {
        obj->aiFlags &= ~8;
        obj->unk103B = 0;
        return 1;
    }
    if (obj->thinkStep[0] == 0xFF) {
        obj->thinkStep[0] = 0;
        obj->unk103B = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
#ifdef VERSION_F2   /* File 2's source returns here too */
        return 0;
#endif
    }
    return 0;
}

/* As run_policy_cat0_bucket1, but by the weapon in hand (unkCA8): step 0xC8 unless it is one of the weapons flagged
   0x10 whose item still has some left.
   Both games. */
void run_policy_cat0_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            if (!(gWeapons[(u16)obj->weaponKind].flags & 0x10)) {
                obj->unk103B = 2;
                obj->thinkStep[1] = 0xC8;
            } else if (gRoomItems[obj->handItem].count == 0) {
                obj->unk103B = 2;
                obj->thinkStep[1] = 0xC8;
            }
        }
        break;
    case 0x32:
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: idle until something starts it; when free and empty handed, step 0xC8.
   Both games. */
void run_policy_cat0_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0) &&
            obj->handItem == 0) {
            obj->unk103B = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The same as run_policy_cat0_bucket1.
   Both games. */
void run_policy_cat0_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0) &&
            obj->handItem == 0) {
            obj->unk103B = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_nested_cond1_0ef01004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_nested_alt_task2_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: idle (select_policy_task_random mode 1), then the sub-steps by state.
   Both games. */
void run_policy_cat1_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32:
        if (run_nested_cond6_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The same with another state 0x32.
   Both games. */
void run_policy_cat1_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32:
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The same, timed: states 0x32/0x96/0xA0 pick 0x33 or 0x34 at random.
   Both games. */
void run_policy_cat1_random(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj)) {
            select_policy_task_random(obj, 1);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if ((random_number(1) & 0xFFFF) % 3 == 0) {
            obj->thinkStep[1] = 0x33;
        } else {
            obj->thinkStep[1] = 0x34;
        }
        break;
    case 0x33:
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x34:
        if (run_nested_cond10_0ef31004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: timed; goes straight to step 0xC8 when select_single_reference_state_five_task lets it.
   Both games. */
void run_policy_fallback_bucket3(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_reference_state_five_task(obj)) {
            obj->unk103B = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: when Enemy_IsInterestedInPlayerTarget lets it at the watched character, step 0xC8.
   Both games. */
void run_policy_cat2_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 1) &&
            Enemy_IsInterestedInPlayerTarget(obj,
                    obj->watched) && obj->unk104C[4] == 0) {
            obj->unk103B = 2;
            obj->thinkStep[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_nested_cond6_0efff004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: idle (mode 0), state 0x32 by run_nested_random_cond12_16.
   Both games. */
void run_policy_cat3_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32:
        if (run_nested_random_cond12_16(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_nested_cond6_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_nested_cond2_0ef3d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: idle (mode 0), the attack states by run_nested_target_relation_conds.
   Both games. */
void run_policy_cat5_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_target_relation_conds(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The same as run_policy_cat5_bucket0.
   Both games. */
void run_policy_cat5_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj)) {
            select_policy_task_random(obj, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_target_relation_conds(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: timed; picks the attack state by unk104C[4], reach and chance.
   Both games. */
void run_policy_cat5_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_policy_task_random(obj, 0)) {
            if (obj->unk104C[4] < 2) {
                if (single_target_within_descriptor_reach(obj)) {
                    if ((random_number(1) & 0xFFFF) % 2 == 0) {
                        obj->thinkStep[1] = 0x32;
                    } else {
                        obj->thinkStep[1] = 0x33;
                    }
                } else if ((random_number(1) & 0xFFFF) % 4 == 0) {
                    obj->thinkStep[1] = 0x34;
                } else {
                    obj->thinkStep[1] = 0x33;
                }
            } else if (single_target_within_descriptor_reach(obj)) {
                obj->thinkStep[1] = 0x34;
            } else {
                obj->thinkStep[1] = 0x35;
            }
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_desc_cond3_1(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x33:
        if (run_nested_cond10_0ef31004_alt(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x34:
        if (run_nested_cond21_0ef0d004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x35:
        if (run_nested_cond10_0ef31004_alt2(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Thinking step: idle, else select_vertical_fallback_task; the attack states by run_nested_desc_random_tasks.
   Both games. */
void run_policy_cat6_bucket0(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_desc_random_tasks(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* The same with run_nested_desc_random_tasks_alt.
   Both games. */
void run_policy_cat6_bucket1(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_flag_policy_task(obj) && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_desc_random_tasks_alt(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* run_policy_cat6_bucket0, timed.
   Both games. */
void run_policy_cat6_bucket2(DrawObjFull *obj) {
    switch (obj->thinkStep[1]) {
    case 0:
        obj->thinkStep[1]++;
        obj->thinkStep[2] = 0;
        obj->thinkStep[3] = 0;
        obj->holdTimer = gOptions.halfRate ? 0x5A : 0xB4;
        obj->stepLimit = gOptions.halfRate ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task(obj) && !select_single_reference_state_five_task(obj) && !select_policy_task_random(obj, 0)) {
            select_vertical_fallback_task(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_nested_desc_random_tasks(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_nested_cond22_0efbd004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_nested_cond13_0feee004(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_nested_alt_task1_random(obj)) {
            obj->thinkStep[1] = 0xFF;
        }
        break;
    default:
        obj->thinkStep[1] = 0xFF;
        break;
    }
    if (obj->thinkStep[1] == 0xFF) {
        obj->thinkStep[0] = 0xFF;
        obj->thinkStep[1] = 0;
    }
}

/* Clears the step's flags (1 with an item in hand) and keeps get_item_priority_no_actor of it.
   Both games. */
void snapshot_single_actor_policy_item_status(DrawObjFull *obj) {
    obj->aiFlags = 0;
    *(u32 *)obj->unk104C = 0;
    if (obj->handItem != 0) {
        obj->aiFlags |= 1;
    }
    obj->unk104C[5] = get_item_priority_no_actor(obj->handItem);
}

/* Sets flag 2 when the watched thing isn't the one it chose (unk106E).
   File 1 only. */
void mark_policy_target_changed(DrawObjFull *obj) {
    if ((u8)obj->dangerEnemy == 0xFF) {
        obj->aiFlags |= 2;
    }
    if (&gEnemyPool[(u8)obj->dangerEnemy] != (Thing *)obj->watched) {
        obj->aiFlags |= 2;
    }
}

/* The partner's score: by Player_GetHealthLevel and Player_GetVirusLevel, its status bits 1 and 2 and the item in hand.
   Both games. */
s32 score_single_actor_policy_status(DrawObjFull *obj) {
    s32 v = 0;

    v += D_00839AF0[Player_GetHealthLevel(obj->kind)];
    v += D_00839B00[Player_GetVirusLevel(obj->kind)];
    if (obj->status & 2) {
        v += D_00839B10[0];
    }
    if (obj->status & 1) {
        v += D_00839B14[0];
    }
    if (obj->handItem != 0) {
        v += get_single_item_signed_policy_score(obj->handItem);
    }
    return v;
}

/* Which of the character's three thresholds n reaches (3, 0, 1; else 2).
   Both games. */
s32 bucket_policy_score(DrawObjFull *obj, u32 n) {
    s32 r;

    if (n >= D_00839B20[obj->character][0]) {
        r = 3;
    } else if (n >= D_00839B24[obj->character][0]) {
        r = 0;
    } else if (n >= D_00839B28[obj->character][0]) {
        r = 1;
    } else {
        r = 2;
    }
    return r;
}

/* Moving step 0x82C8C0.
   Both games. */
void goal5_target_policy_adapter(DrawObjFull *obj) {
    run_single_actor_target_policy_cycle(obj);
}

/* Thinking step 0x82D030.
   Both games. */
void policy_cat2_bucket0_thunk(DrawObjFull *obj) {
    run_policy_cat1_bucket0(obj);
}

/* Thinking step 0x82D350.
   Both games. */
void policy_cat2_bucket2_thunk(DrawObjFull *obj) {
    run_policy_cat1_random(obj);
}

/* Thinking step 0x82D860.
   Both games. */
void policy_cat3_bucket1_thunk(DrawObjFull *obj) {
    run_policy_cat3_bucket0(obj);
}

/* The same.
   Both games. */
void policy_cat3_bucket2_thunk(DrawObjFull *obj) {
    run_policy_cat3_bucket0(obj);
}

/* Thinking step 0x82D030.
   Both games. */
void policy_cat4_bucket0_thunk(DrawObjFull *obj) {
    run_policy_cat1_bucket0(obj);
}

/* Thinking step 0x82D690.
   Both games. */
void policy_cat4_bucket1_thunk(DrawObjFull *obj) {
    run_policy_cat2_bucket1(obj);
}

/* Thinking step 0x82D850.
   Both games. */
void policy_cat4_bucket2_thunk(DrawObjFull *obj) {
    policy_cat2_bucket2_thunk(obj);
}
