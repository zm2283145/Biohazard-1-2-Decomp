/* FILE 2 ONLY | game > scripts > scripts_12_f2.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "script.h"
#include "actor_f2.h"
#include "ver.h"
#include "options.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "enemy.h"
#include "motionm.h"

s8 func_0058AC30(u8 room, u16 id);
extern s8 D_397B20[][4];    /* per id: [3] its room object, -1 for none */
extern RoomObjRec gRoomObjects[];
extern u32 D_24AFCC;
extern DrawObjFull gPlayers[];

typedef struct {
    s32 packed; /* 0x00: a base flag in the low byte and a random span in the high byte */
    s32 want; /* 0x04 */
} FlagRandOp;
extern u8 D_0048AE10[];
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
extern u8 D_47C804[];
#undef D_47C805
#define D_47C805 ((u8 *)(((u8 *)D_47C804) + 0x1))
extern u8 D_47C806[];
void destroy_first_matching_inventory_content(DrawObjFull *player, u16 item);

s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RecoverFromHit(Thing *t);
void Thanatos_PickActionFromTable(Thing *t);
void Thanatos_PickSpottedAction(Thing *t);

extern void (*D_0074DA90[])(Thing *);
extern void (*D_0074C878[])(Thing *);

extern EnemySet gEnemySets[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(Thing *t, void *b, s32 c, s16 d);
extern u32 gEventFlags[];
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
extern s16 D_0070951C[];
extern Thing *D_0023C028;
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006C4410(Thing *t);
void Enemy_ForgetTargets(Thing *t);

extern u8 gFrameStep;
s32 func_006D57E0();
void Char_DropHeldItems(DrawObjFull *p, s32 a);

extern s16 D_0024B2A4;
extern u8 D_0024B29C;
extern s16 D_0023B3D0[4];
extern u8 gFrameStep;

s32 func_006D4380(Thing *t);
s8 func_006DE4B0(Thing *t);

s32 func_006DE5A0(Thing *t);

/* The code menu's work: which digit is selected, and the digits. */
typedef struct {
    u8 unk0[0x12];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
} CodeMenu;

extern u8 *D_0070E2A4[];
extern u8 D_24A388[2];
extern u8 D_24A38C[2];

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler
   each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;
void Job_Clear(void *j);
void f2_func_005521B0(s32 a, f32 *m, Vec3 *pos, s32 id);

void func_006DB550();

void (*D_0074DA90[4])(Enemy *) = {
    (void (*)(Enemy *))func_006DB550, (void (*)(Enemy *))func_006DB550, (void (*)(Enemy *))func_006DB550, NULL,
};

u8 D_0074DB10[16][4] = {
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 1, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 0, 0, 0 },
    { 2, 3, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 5, 1, 0, 0 },
};

Vec3 D_0074E0C0 = {
    4387.0f, 100.0f, 8254.0f,
};

extern unsigned char func_006D0A70[];

/* Waiting. */
void (*D_0074C878[3])(Enemy *) = {
    (void (*)(Enemy *))func_006D0A70, (void (*)(Enemy *))func_006D0A70, (void (*)(Enemy *))func_006D0A70,
};

/* Script condition: skips the following block unless a coin toss with random stream args[0] comes up 1 (0 when args[1]
   is 0); returns 2 when it skips.
   File 2 only. */
s32 func_0066C340(s32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((random_number(n) & 1) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (random_number(n) & 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script op: tests an event flag, picked by the low byte plus a random part within the high byte's mask, against the
   setting at +4; skips the next block and returns 2 when they differ.
   File 2 only. */
s32 func_0066D8C0(FlagRandOp *op) {
    s32 packed;
    s32 roll;
    s32 want;
    u32 flag;

    packed = op->packed;
    roll = random_number(0) & 0xFFFF;
    want = op->want;
    flag = (packed & 0xFF) + (((u32)(packed & 0xFF000000) >> 24) & roll);
    gScript.ifDepth[(u8)gScript.cur]++;
    if (want != 0) {
        if (!(D_0048AE10[flag >> 3] & (1 << (flag & 7)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (D_0048AE10[flag >> 3] & (1 << (flag & 7))) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Script condition: skips the following block unless the room object of id args[0] exists, has args[4] as its unk2 and
   is without flag 2; returns 2 when it skips.
   File 2 only. */
s32 func_00670100(s8 *args) {
    s32 x;
    s32 a = args[0];
    s8 k = args[4];

    gScript.ifDepth[(u8)gScript.cur]++;
    x = D_397B20[a][3];
    if (x < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (k != gRoomObjects[x].unk2 || (gRoomObjects[x].flags & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Script condition: skips the following block when the id args[0] has no room object; when args[4] is 0, when it has
   one without flag 2; returns 2 when it skips.
   File 2 only. */
s32 func_006701C0(s8 *args) {
    s32 x;
    s32 a = args[0];
    u8 v = args[4];

    gScript.ifDepth[(u8)gScript.cur]++;
    x = D_397B20[a][3];
    if (v != 0) {
        if ((s8)x < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((s8)x >= 0 && !(gRoomObjects[(s8)x].flags & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_IfKindInGame: room script command if kind in game.
   Script condition: skips the following block unless character args[0] is in the game (when args[4] is 0: unless it is
   not); returns 2 when it skips.
   File 2 only. */
s32 Scr_IfKindInGame(u8 *args) {
    u8 kind = args[0];
    u32 i;
    u8 want = args[4];
    u8 found = 0;

    gScript.ifDepth[(u8)gScript.cur]++;
    for (i = 0; i < D_24AFCC; i++) {
        if (kind == gPlayers[i].character) {
            found = 1;
            break;
        }
    }
    if ((want == 1 && found == 0) || (want == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Script op: gives the local player a pending reaction (0xAD4) of kind args[0] with the value args[1].
   File 2 only. */
s32 func_00671D60(s32 *args) {
    s32 owner = args[0];
    s32 off = gGamePlayerNo[0] * 0x1100;

    D_47C804[off] = 1;
    D_47C805[off] = owner;
    *(s16 *)&D_47C806[off] = args[1];
    return 0;
}

/* Script op: goes on when every player is in the game (args[0] set) or when some player is out of it (args[0] 0);
   otherwise skips the next block and returns 2.
   File 2 only. */
s32 func_00672E50(s32 *op) {
    s32 i;
    s32 any;

    any = *op;
    gScript.ifDepth[(u8)gScript.cur]++;
    if (any != 0) {
        for (i = 0; i < (s32)D_24AFCC; i++) {
            if (Char_IsOutOfGame((ActorF2 *)&gPlayers[i], 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < (s32)D_24AFCC; i++) {
        if (Char_IsOutOfGame((ActorF2 *)&gPlayers[i], 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Scr_IfOurKind: room script command if our kind.
   Script condition: skips the following block unless we play character args[0] (when args[1] is 0: unless we do not);
   returns 2 when it skips.
   File 2 only. */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (kind != gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless our character has status 0x20 (when args[0] is 0: unless it has
   not); returns 2 when it skips.
   File 2 only. */
s32 func_006736A0(s32 *args) {
    s32 v = args[0];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (!(gPlayers[gGame.playerNo].status & 0x20)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gPlayers[gGame.playerNo].status & 0x20) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless an item args[4] lies in room args[0] (when args[8] is 0: unless
   none does); returns 2 when it skips.
   File 2 only. */
s32 func_006741B0(u8 *args) {
#ifdef VERSION_F2_PAL
    s32 *p = (s32 *)args;
    u8 room = SCR_NEXT(p, 0);
    u16 id = SCR_NEXT(p, 1);
    s32 v = SCR_NEXT(p, 2);
#else
    u8 room = args[0];
    u16 id = *(u16 *)(args + 4);
    s32 v = *(s32 *)(args + 8);
#endif
    s8 n;

    gScript.ifDepth[(u8)gScript.cur]++;
    n = func_0058AC30(room, id);
    if (v != 0) {
        if (n <= 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (n > 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script op: takes item args[1] from the inventory of player args[0] (the local player when it is 4).
   File 2 only. */
s32 f2_func_00674260(s32 *args) {
    s32 who = args[0];
    s32 item = args[1];

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    destroy_first_matching_inventory_content(&gPlayers[who], (u16)item);
    return 0;
}

/* Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickSpottedAction; otherwise runs
   the handler for its substate and, outside scenes 0x15 to 0x17, sets player flag 0x50.
   File 2 only. */
void func_006D09B0(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074C878[t->act[1]](t);
    if (gOptions.scenario < 0x15 || gOptions.scenario > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Moves the actor's record along its route to the next point and updates its position.
   File 2 only. */
void func_006D35A0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&gEnemySets[t->set]);
    if (seq != NULL) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->scenario);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23,
        (s16)(random_number(1) & 7));
}

/* Puts the actor at the fixed position and heading of scenarios 0x51, 0x53, 0x56 and 0x5B (two of them by an event
   flag) and returns 0 or 1; any other scenario dispatches the interaction update and returns 2.
   File 2 only. */
s32 Thanatos_PlaceAtRoomEntry(Thing *t, u8 id) {
    switch (t->scenario) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (gEventFlags[1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (gEventFlags[3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Waits 180 frames (scaled by the frame rate), then sets the actor up again; outside scenes 0x15 to 0x17 it keeps
   player flag 0x50 set.
   File 2 only. */
void func_006D3F40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer0 = 0xB4 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            func_006C4410(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (gOptions.scenario < 0x15 || gOptions.scenario > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* When func_006D57E0 allows it, measures the way from the actor to the saved position (0xCBC) and the turn to the saved
   heading. Returns 1 when the position is within 500, with byte 0xCE2 set to 0 up to 200 and to 1 beyond.
   File 2 only. */
s32 func_006D5740(ActorF2 *a) {
    f32 len;

    if (func_006D57E0() != 0) {
        Vec3_Sub(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Script op: for each computer-controlled partner sets the word at 0x1050 to 1 when args[0] is 1, else to 0.
   File 2 only. */
s32 func_006D9610(s32 *args) {
    ActorF2 *row;
    s32 i;
    s32 mode = args[0];

    for (i = 0; i < 8; i++) {
        row = (ActorF2 *)&gPlayers[i];
        if (row->active != 0 && row->unkBB4 != 0) {
            if (mode != 1) {
                row->unk1050 = 0;
            } else {
                row->unk1050 = 1;
            }
        }
    }
    return 0;
}

/* Script command: takes partner args[0] out of the game, leaving behind what it holds; nothing for a person's
   character. Returns 0.
   File 2 only. */
s32 func_006D9870(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->status |= 0x1F0;
    Char_DropHeldItems(p, 0);
    p->active = 0;
    p->visible = 0;
    return 0;
}

/* Waits out the actor's timer in its current motion, then runs Enemy_RecoverFromHit.
   File 2 only. */
void func_006DA580(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            Enemy_RecoverFromHit(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickActionFromTable; otherwise sets
   bit 0 of the byte at 0x115 and runs the handler for its substate.
   File 2 only. */
void func_006DB4C0(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        Thanatos_PickActionFromTable(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074DA90[t->act[1]](t);
}

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the motion now playing and act[1], waits for the
   animation and the view check, then hands over to Enemy_RecoverFromHit.
   File 2 only. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            ((ActorF2 *)t)->contactFlags |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        ((ActorF2 *)t)->contactFlags |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Thing_IsInView(t, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            ((ActorF2 *)t)->timer0 = -1;
        }
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* Starts motion 5 on the actor and ticks it until its animation ends, then runs the next step.
   File 2 only. */
void func_006DCF50(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x43;
    case 0:
        t->act[2] = 1;
        t->parts[33] |= 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's
   state check refuses.
   File 2 only. */
void func_006DDFB0(Thing *t) {
    s32 i;

    if (func_006D4380(t) == 0) {
        func_006DE4B0(t);
        D_0024B29C = random_number(1) & 0xF;
        /* match: the index is copied in the condition; using the counter itself loads it again */
        for (D_0024B2A4 = 0; (i = D_0024B2A4) < 4; D_0024B2A4++) {
            t->act[i] = D_0074DB10[D_0024B29C][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* Sends an enemy whose room another machine owns to action 5 with a random wait; returns 1 when it did.
   File 2 only. */
s32 func_006D4380(Thing *t) {
    if ((u8)func_006DE5A0(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Motion events of the other variants of things of kind 0x2B (MotionEvents_006C5480): the sounds and attacks of each
   motion as its listed frames pass.
   File 2 only. */
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xD2:
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
        Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        Enemy_PlayVariedSoundAtFrame(0, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 2, 0, speed);
        break;
    case 0x140:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x70, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2E, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7C, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xFE, t, 4, 0, speed);
        break;
    }
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit.
   File 2 only. */
void func_006DFF00(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A388[0] << 8) | D_24A388[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A38C[0] << 8) | D_24A38C[1];
            g = base + (u8)(v - 10);
        }
        /* match: the casts mask the 16-bit sum again for each store, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}

/* Starts effect 3 at the position chosen by the job's first value, then ends the job.
   File 2 only. */
void func_006E4480(EffectJob *job) {
    f32 m[16];
    Vec3 pos[1];

    pos[0] = D_0074E0C0;
    flmatInit(m);
    /* @bug: the copy holds one position, so any value but 0 reads past it. */
    f2_func_005521B0(0, m, &pos[job->w[0]], 3);
    Job_Clear(job);
}
