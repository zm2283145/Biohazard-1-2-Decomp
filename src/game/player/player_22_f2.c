// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > player > player_22_f2.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"

#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern u8 D_0048BF51[];
#define CUR D_0048BF51[0]
#else
#define CUR (*(u8 *)0x491291)
#endif

extern s32 gScriptIfDepth[];
extern u16 D_003065B2[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern DrawObjFull gPlayers[];
extern s8 D_0023BE14;

extern s16 D_24B2D0;
extern s16 D_24B2F8;
extern s16 D_0071A0A4[][3];
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

u8 D_00750000[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};

u8 D_007501F0[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};

u32 D_00719F30[16] = {
    0x00280001U, 0xFF12FF00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00719F70[16] = {
    0x00280001U, 0xFF12FF00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00719FB0[4] = {
    (u32)D_00719F30, (u32)D_00719F70, (u32)D_00719F30, (u32)D_00719F30,
};

u32 D_00719FC0[20] = {
    0x00000000U, 0x42480000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42480000U, 0x00000002U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41A00000U, 0x00000012U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 f2_D_0071A010[20] = {
    0x00000000U, 0x42480000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42480000U, 0x00000002U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41A00000U, 0x00000012U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U,
};

u32 f2_D_0071A060[4] = {
    (u32)D_00719FC0, (u32)f2_D_0071A010, (u32)D_00719FC0, (u32)D_00719FC0,
};

/* Op 0x156 (File 2): as File 1's, with one more test: 8 passes when the player is in the game and the room that
   D_003065B2 names is args[3], else it falls into test 4; test 6 reads status bit 0x40 where File 1 reads 0x20.
   File 2 only. */
s32 Scr_IfPlayerTestF2(u32 *args) {
    u32 by = args[0];
    u32 key = args[1];
    u32 test = args[2];
    s32 val = args[3];
    s32 want = args[4];
    u32 i;
    u32 idx = 0xFF;
    DrawObjFull *p;
    s32 hit;

    gScriptIfDepth[CUR]++;
    if (by == 0) {
        idx = key;
        if (key == 4) {
            idx = gGame.playerNo;
        }
    } else if (by == 1) {
        for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
            if (key == gPlayers[i].character) {
                idx = i;
                break;
            }
        }
    }
    hit = 0;
    if (idx < *(u32 *)&D_0023BE14) {
        p = &gPlayers[idx];
        switch (test) {
        case 0:
            if (val & 0x80000000) {
                if ((val & 0xF) & (1 << p->kind)) {
                    hit = 1;
                }
            } else if (p->kind == val) {
                hit = 1;
            }
            break;
        case 1:
            if (val & 0x80000000) {
                if ((val & 0xFF) & (1 << p->character)) {
                    hit = 1;
                }
            } else if (p->character == val) {
                hit = 1;
            }
            break;
        case 2:
            if ((u8)p->motionGroup == val) {
                hit = 1;
            }
            break;
        case 6:
            if (is_session_offline() == 1) {
                if (p->status & 0x40) {
                    hit = 1;
                }
            } else if (p->status & 0x100) {
                hit = 1;
            }
            break;
        case 8:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && D_003065B2[0] == val) {
                hit = 1;
                break;
            }
        case 4:
            if ((u8)Char_IsOutOfGame(p, 0) == 0 && p->room == val) {
                hit = 1;
            }
            break;
        case 5:
            if (p->kind + 1 == gEventFlagOwners[val]) {
                hit = 1;
            }
            break;
        case 3:
            if (Char_IsOutOfGame(p, 0) != 0) {
                hit = 1;
            }
            if (val == 1 && hit == 0 && (p->status & 8)) {
                hit = 1;
            }
            break;
        case 7:
            if (is_session_offline() == 1 && p->isNpc != 0) {
                hit = 1;
            }
            break;
        }
    } else {
        hit = want ^ 1;
    }
    if (hit == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as
   GMutant_SetMotion with the tables D_0071A0A4 and D_00750000.
   File 2 only. */
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2D0 = 0; D_24B2D0 < t->anims->per; D_24B2D0++) {
            t->layers[D_24B2D0].unk10[0xB] = D_00750000[set][D_24B2D0];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Same as func_00701F10 with the layer table D_007501F0.
   File 2 only. */
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2F8 = 0; D_24B2F8 < t->anims->per; D_24B2F8++) {
            t->layers[D_24B2F8].unk10[0xB] = D_007501F0[set][D_24B2F8];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

#include "actor_f2.h"

extern u32 D_00719FB0[];
extern f32 **D_007350E4[];
extern u32 f2_D_0071A060[];
void func_00701FE0(ActorF2 *a);
void func_007020D0(ActorF2 *a);
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);
s32 func_00708350(ActorF2 *a);
extern void *D_24B2EC;
s32 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 x, s32 y, f32 range);

/* Resets the thing for its next choice: clears its counters at 0xD6B and 0xD6E and its knock-down build-up, leaves
   it out of hits, runs func_007020D0, then gives it its kind's shadow, hit shape and posture (D_00719FB0,
   f2_D_0071A060, D_007350E4) and copies the posture to both hit spheres.
   File 2 only. */
void func_00701FE0(ActorF2 *a) {
    a->unkD6B = 0;
    ((ActorAltF2 *)a)->unkD6E = 0;
    a->unkC4C = 0;
    a->contactFlags |= 1;
    func_007020D0(a);
    a->shadowDef = D_00719FB0[a->unkBD2];
    a->hitShape = f2_D_0071A060[a->unkBD2];
    *(ThingVec4 *)a->unkC8C = *(ThingVec4 *)D_007350E4[0][a->unkBD2];
    *(ThingVec4 *)a->sphere = *(ThingVec4 *)a->unkC8C;
    *(ThingVec4 *)a->prevSphere = *(ThingVec4 *)a->sphere;
}

/* Whether it may head for the next door of its route: only on the machine that owns its room, not while its target
   choice is 3 or 5 or it wants any player more than 250, and only when the route has a next door (its pose is kept).
   File 2 only. */
s32 func_00708890(Thing *t) {
    s16 i;

    if ((u8)func_00708350((ActorF2 *)t) == 0) {
        return 0;
    }
    if (t->targetChoice == 5 || t->targetChoice == 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->interest[0][i] > 250) {
            return 0;
        }
    }
    return (s8)Enemy_FindNextRouteDoorPose((DrawObjFull *)t, &t->doorId, (s16 *)&t->standHeading,
                                           (Vec3 *)t->standPos) != 0;
}

/* With a target in D_24B2EC closer than 500, sets its route goal to the target and tests (turned round for the test)
   whether it notices it from behind: 1 when it does, else -1.
   File 2 only. */
s32 func_00708950(Thing *t) {
    if (D_24B2EC == NULL) {
        return -1;
    }
    if (!(t->targetDist < 500.0f)) {
        return -1;
    }
    t->rot[1] ^= 0x8000;
    *(Vec3 *)t->goalPos = *(Vec3 *)((Thing *)D_24B2EC)->pos;
    if (gate_related_actor_admission_by_room_owner_authority_candidate((ActorF2 *)t, D_24B2EC, 0x1554, 0xE, 500.0f) != 0) {
        t->rot[1] ^= 0x8000;
        return 1;
    }
    t->rot[1] ^= 0x8000;
    return -1;
}
