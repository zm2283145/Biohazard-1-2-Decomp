// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_hits_bleeding_and_head_turn_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters: guarding, hits by kind, bleeding and poison, and how the head turns. */

#include "common.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"
#include "enums/character.h"
#include "char_hits_bleeding_and_head_turn_f2.h"

/* Mark in his guard: a hit from the front does a third of the damage and does not throw him, or does not move him at
   all.
   Runs when Char_TakePendingHit calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_GuardBlockFrontHit(GuardingChar *o) {
    Vec3 dir = gGuardAheadDir;
    GuardingChar *hitter;

    if (o->type == ACTOR_TYPE_PLAYER && o->character == CHARACTER_MARK &&
        (o->motionKind == 0x41 || o->motion == 0x1049)) {
        switch (o->hitterType) {
        case 9:
            switch (o->hitterOwnerType) {
            case 0:
            case 1:
                hitter = Char_Get(o->hitterOwnerType, o->hitterOwnerIndex);
                break;
            default:
                hitter = o->hitter;
                break;
            }
            break;
        default:
            hitter = Char_Get(o->hitterType, o->hitterIndex);
            break;
        }
        if (o->hitWay != 0xC && flAbs(o->hitDir[1]) < 1.0f) {
            if (hitter == NULL) {
                dir = *(Vec3 *)o->hitDir;
            } else if (o->hitTurn == 0) {
                dir.x = o->pos[0] - hitter->pos[0];
                dir.y = o->pos[1] - hitter->pos[1];
                dir.z = o->pos[2] - hitter->pos[2];
                flvecNormalize(&dir);
            } else {
                flvecRotY(&dir, D_00239CB0 * (s32)(u16)(hitter->rot[1] + ((s16)o->hitTurn << 8)) / 65536.0f);
            }
            if (!(flvecInnerProduct(o->forward, &dir) <= 0.0f)) {
                return;
            }
        }
        if (o->damage > 0) {
            if (o->hp > 1) {
                o->damage /= 3;
            } else {
                o->damage = 0;
            }
        }
        if (o->strength == 2) {
            o->strength = 1;
            o->hitWay = 0;
        } else {
            o->hitFlags |= 1;
        }
    }
}

/* Applies hit kind `kind` to the character: health and virus from tables by difficulty, twice as much when rule bit 8
   is set, and perhaps poison unless it carries item 0x1A2.
   Runs when Char_HeldAndDragged, Char_HeldAndTakenAway, Char_HeldAtBoneF2 and 13 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_TakeHitByKind(ActorF2 *o, u8 kind) {
    u16 dmg;
    u32 dmg2;
    f32 chance;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGamePlayerNo[0]) {
            return;
        }
        if (is_locally_controlled_actor(o) == 1) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            if (disabled_feature_query_zero(0xAD) == 0) {
                show_virus_meter();
            }
        }
        break;
    case ACTOR_TYPE_NPC:
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(gGamePlayerNo[0])) {
            return;
        }
        break;
    }
    if (o->unkBB8 & 0x10000000) {
        return;
    }
    dmg = D_0073A710[D_0073C110[kind][0]][gGameDifficulty[0] & 3][random_number(1) & 7];
    dmg2 = D_0073B410[D_0073C110[kind][1]][gGameDifficulty[0] & 3][random_number(1) & 7];
    chance = (u32)D_0073C110[kind][2];
    if (D_491366[0] & 8) {
        dmg = 2.0f * dmg;
        dmg2 = (u16)(2.0f * dmg2);
    }
    /* match: Char_ChangeHealthIfOurs has no prototype here: the original takes its result as a full int. */
    if (gate_actor_health_adjustment_and_refresh_remote_class_candidate((DrawObjFull *)o, (s16)dmg, 0)) {
        o->hp = 1;
    }
    Char_ChangeVirusGauge((DrawObjFull *)o, dmg2, 0);
    if (Char_FindItemSlot(o, ITEM_TOURNIQUET) == 0) {
        if ((f32)(random_number(1) % 100) < chance) {
            set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
        }
    }
}

/* Updates bleeding, poison and what a room does to a character: they take health now and then, and poison ends by
   itself.
   Runs when Player_Step and Char_TickGaugeFlags call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_UpdateBleedPoison(BleedingChar *o) {
    u16 bleed = gOptionsHalfRate[0] ? 10 : 20;
    u16 hurt = gOptionsHalfRate[0] ? 30 : 60;
    u16 last = gOptionsHalfRate[0] ? (random_number(1) % 0x19C8 + 0x960) / 2 : random_number(1) % 0x19C8 + 0x960;
    u16 drip = gOptionsHalfRate[0] ? (gOptionsScenario[0] == 0xF ? 6 : 12) / 2 : (gOptionsScenario[0] == 0xF ? 6 : 12);

    if (D_0048BF88[0] != 0) {
        return;
    }
    if ((o->status & 8) && o->hp != 0) {
        o->status &= ~8;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    }
    o->status &= ~4;
    if (o->status & 0x10000000) {
        return;
    }
    switch (gOptionsScenario[0]) {
    case 0xF:
        if ((((u32 *)&D_0048AC10)[(o->room + 0x60) >> 5] & (1 << ((o->room + 0x60) & 0x1F))) &&
            !(o->flags & 0x10000)) {
            set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 4);
        }
        break;
    case 0xA:
        if (o->room == 0x1F && gRoomVariant[o->room] == 1) {
            set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 4);
        }
        break;
    }
    if (o->status & 4) {
        if (D_4912B8[0] % (gOptionsHalfRate[0] ? 120 : 240) == 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        }
        if (o->hp > 1 && D_4912B8[0] % drip == 0) {
            gate_actor_health_adjustment_and_refresh_remote_class_candidate((DrawObjFull *)o, 1, 0);
        }
    }
    if ((o->status & 1) && o->hp > 1) {
        if (gGameTimeS[0] % 4 == 0 && D_0048BF93[0] == 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        }
        if (o->bleedTick > bleed) {
            o->bleedTick = bleed;
        }
        if (o->bleedTick != 0) {
            if (--o->bleedTick == 0) {
                gate_actor_health_adjustment_and_refresh_remote_class_candidate((DrawObjFull *)o, 1, 0);
            }
        } else {
            o->bleedTick = bleed;
        }
    }
    if (o->status & 2) {
        if (o->poisonTime > last) {
            o->poisonTime = last;
        }
        if (o->poisonTime == 0) {
            return;
        }
        if (o->hp > 1) {
            if (o->poisonTick > hurt) {
                o->poisonTick = hurt;
            }
            if (o->poisonTick != 0) {
                if (--o->poisonTick == 0 && func_00633B30(o)) {
                    gate_actor_health_adjustment_and_refresh_remote_class_candidate((DrawObjFull *)o, 5, 0);
                    if (o->hp == 0) {
                        o->hp = 1;
                    }
                    request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
                }
            } else {
                o->poisonTick = hurt;
            }
        }
        if (--o->poisonTime == 0 || o->hp < 2) {
            o->poisonTime = 0;
            o->poisonTick = 0;
            restore_actor_by_mode(o, 3);
        }
    }
}

/* Turns the head bone by the angles, a step a frame, within limits that are wider upwards for character 5 (Alyssa).
   Runs when Char_UpdateHeadLook calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_TurnHead(HeadBoneTurner *o, s16 *ang) {
    BoneAngles **bones = o->model->bones;
    BoneAngles *neck;
    s16 low = -0x1FFF;
    s16 high = 0x1FFF;
    s16 x;
    s16 y;
    s16 z;

    if (o->type == ACTOR_TYPE_PLAYER) {
        switch (o->character) {
        case CHARACTER_ALYSSA:
            low = -0xFFF;
            high = 0x2FFF;
            break;
        }
    }
    x = ang[0];
    y = ang[1];
    if (y > high) {
        y = high;
    }
    if (y < low) {
        y = low;
    }
    if (x > 0x17FF) {
        x = 0x17FF;
    }
    if (x < -0x23FF) {
        x = -0x23FF;
    }
    if (o->lookTime == 0) {
        o->lookTime = 1;
    }
    if (o->look[0] == 0 && o->look[1] == 0) {
        o->look[0] = BONE_ANGLE(bones[0x15]->angle[0]);
        o->look[1] = BONE_ANGLE(bones[0x15]->angle[1]);
        if (o->look[1] > high) {
            o->look[1] = high;
        }
        if (o->look[1] < low) {
            o->look[1] = low;
        }
        if (o->look[0] > 0x17FF) {
            o->look[0] = 0x17FF;
        }
        if (o->look[0] < -0x23FF) {
            o->look[0] = -0x23FF;
        }
    }
    o->step[0] = (x - o->look[0]) / o->lookTime;
    o->step[1] = (y - o->look[1]) / o->lookTime;
    o->lookTime--;
    o->look[0] += o->step[0];
    o->look[1] += o->step[1];
    if (o->look[1] > high) {
        o->look[1] = high;
    }
    if (o->look[1] < low) {
        o->look[1] = low;
    }
    if (o->look[0] > 0x17FF) {
        o->look[0] = 0x17FF;
    }
    if (o->look[0] < -0x23FF) {
        o->look[0] = -0x23FF;
    }
    z = BONE_ANGLE(bones[0x15]->angle[2]);
    x = o->look[0];
    y = o->look[1];
    o->set[0] = x;
    o->set[1] = y;
    func_00340310(x, y, (s16)(u16)z, &bones[0x15]->local);
    neck = bones[0x14];
    flCalcTransSISub((FlBone *)bones[0x15], (f32 *)neck, neck->trans[0], neck->trans[1], neck->trans[2]);
    flmatCopy(&o->headMtx, &bones[0x15]->local);
}

/* What a request for a new action does to steps 0xA2, 0xA3 and 0xAD: 3 it is refused, 1 it is taken, 0 it is about
   something else.
   Runs when Char_ReceiveUpdate calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 classify_actor_action_A2(ActorF2 *o, u8 *req) {
    s32 r = 1;

    switch (req[0]) {
    case 1:
        switch (req[1]) {
        case 0xA3:
            switch (o->act[1]) {
            case 0xA3:
            case 0xA4:
            case 0xA5:
            case 0xA6:
            case 0xA7:
            case 0xA8:
            case 0xA9:
            case 0xAA:
            case 0xAB:
                return 3;
            }
            return r;
        case 0xA2:
            if (o->motionKind != 0x16 || o->act[1] == 0xA2) {
                return 3;
            }
            return r;
        case 0xAD:
            if (o->motionKind != 0x3B || o->act[1] == 0xAD) {
                return 3;
            }
            return r;
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA1:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
            break;
        default:
            return 0;
        }
    }
    return 0;
}
