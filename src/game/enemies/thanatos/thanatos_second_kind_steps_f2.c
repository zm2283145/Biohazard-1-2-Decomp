// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_second_kind_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* The second kind of Thanatos in File 2: how he picks an action, walks about and goes after his target. */

#include "common.h"
#include "thanatos_second_kind_steps_f2.h"

u8 D_007092F0[2][2][16][4] = {
    {
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
        },
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {5, 0, 0, 1},
            {5, 1, 0, 1},
        },
    },
    {
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
        },
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
        },
    },
};

s16 D_007094F0[8] = {
    120, 180, 240, 240, 300, 480, 0, 0,
};

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 frame;
} ThingMotion6;

/* The motion ID is the final short. D_00709540, D_0070956A and
   D_0070958E name that field in rows 10, 17 and 23. */
ThingMotion6 D_00709500[36] = {
    { 0, 0, 110 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 210 },
    { 0, 0, 211 }, { 0, 0, 202 }, { 0, 0, 112 }, { 0, 0, 120 },
    { 0, 0, 121 }, { 0, 0, 122 }, { 0, 0, 204 }, { 0, 0, 402 },
    { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 }, { 0, 0, 403 },
    { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 }, { 0, 0, 102 },
    { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 409 }, { 0, 0, 321 },
    { 0, 0, 330 }, { 1, 0, 320 }, { 2, 0, 203 }, { 0, 0, 407 },
    { 0, 0, 408 },
};

/* Picks his next action from a table, by chance, by his variant and by whether his target is within 300 units.
   Runs when Thanatos_ScriptedPatrolWalkStep and func_006DB4C0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_PickActionFromTable(ActorF2 *o) {
    u8 side;
    f32 d;

    if (func_006D4380(o) == 0) {
        D_0024B29C = random_number(1) & 0xF;
        side = (o->targetDist <= 300.0f) ^ 1;
        for (D_0024B2A4 = 0; D_0024B2A4 < 3; D_0024B2A4++) {
            o->act[D_0024B2A4] = D_007092F0[o->unk4][side][D_0024B29C][D_0024B2A4];
        }
        o->act[2] = 0xFF;
        o->act[3] = 0;
        if (o->act[0] == 2 && o->act[1] == 3 && o->unkD68 != 0) {
            o->act[0] = 6;
            o->act[1] = 1;
        }
        o->timer0 = D_007094F0[random_number(1) & 7];
        o->timer0 /= gFrameStep;
        if (o->timer0 == 0) {
            o->unkD87 = 1;
        } else {
            o->unkD87 = 0;
        }
        if ((o->unkD81 = D_007092F0[o->unk4][side][D_0024B29C][3]) != 0) {
            *(s16 *)&o->unkD60 = 60 / gFrameStep;
        } else {
            *(s16 *)&o->unkD60 = 0;
            if (o->act[0] == 6 && o->act[1] == 1) {
                d = (u32)func_006D2B30(o);
                if (d) {
                    or_primary_animation_track_flags_82(o);
                    func_006D36F0((Thing *)o, 4, 0, d, 10.0f);
                } else {
                    o->act[1] = 0;
                }
            }
        }
        return;
    }
}

/* Walks from nav point to nav point; every 30 frames he looks for a target, and picks an action when there is one.
   Runs as entry 0 of the table that func_006D0360 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_ScriptedPatrolWalkStep(ActorF2 *o) {
    f32 d;

    o->contactFlags |= 1;
    if (o->act[2] != 0xFF && o->act[2] != 0 && o->unkD81 == 0 && Thing_PickTarget((Thing *)o, 250) != 0) {
        Thanatos_PickActionFromTable(o);
        if (o->act[0] == 1 && o->act[1] == 0) {
            d = (u32)func_006D2B30(o);
            if (d) {
                o->act[1] = 1;
                o->contactFlags = 0;
                or_primary_animation_track_flags_82(o);
                func_006D36F0((Thing *)o, 4, 0, d, 10.0f);
                return;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (o->unkCB7 == 0xFF) {
            Enemy_RecoverFromHit(o);
            return;
        }
        if (D_0074DD76[0] != o->unk1F2) {
            func_006D36F0((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        if (Thing_IsInView(o, o->unkC60, 0xAAA0) == 0) {
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[2] = 1;
            o->act[3] = 0;
        }
        o->timer1 = D_24A370[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        o->unkD81 = 1;
        o->unkD70 = 30 / gFrameStep;
        o->timer1 += (s16)(120 / gFrameStep);
        if (D_0074DD76[0] != o->unk1F2) {
            func_006D36F0((Thing *)o, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        o->timer0 = 60 / gFrameStep;
        break;
    case 1:
        if (Thanatos_ScriptedTryRetarget(o) != 0) {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
            return;
        }
        D_0023C020 = o->unkC60[0] - o->pos[0];
        D_0023C01C = o->unkC60[2] - o->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (--o->timer0 <= 0) {
            o->timer0 = 0;
            if (D_0023C018 <= 100.0f) {
                o->unkCB6 = o->unkCB7;
                if (Thanatos_ScriptedTryRetarget(o) != 0) {
                    return;
                }
                o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
                if (o->unkCB7 == 0xFF) {
                    Enemy_RecoverFromHit(o);
                    return;
                }
                o->unkC54 = 0x44;
                if (Thing_IsInView(o, o->unkC60, 0x71C) == 0) {
                    return;
                }
                o->act[2] = 1;
                o->timer1 = D_24A370[random_number(1) & 3];
                o->timer1 /= gFrameStep;
            }
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        break;
    }
    if (--o->timer1 <= 0) {
        Enemy_RecoverFromHit(o);
    }
    if (--o->unkD70 <= 0) {
        o->unkD81 = 0;
    } else {
        o->unkD81 = 1;
    }
}
#endif

/* Runs from nav point to nav point until his time is up.
   Runs as entry 3 of the table that func_006D0360 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_ScriptedRouteAheadStep(ActorF2 *o) {
    *(FourFloats *)o->unkC8C = *D_007350EC[0][2];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    if (o->unkD81 == 0) {
        Thing_PickTarget((Thing *)o, 250);
    }
    switch (o->act[2]) {
    case 0xFF:
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
        if (D_0070951C[0] != o->unk1F2) {
            func_006D36F0((Thing *)o, 4, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        if (Thing_IsInView(o, o->unkC60, 0xAAA0) == 0) {
            o->act[0] = 1;
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        } else {
            o->act[2] = 1;
            o->act[3] = 0;
        }
        o->timer1 = D_24A370[random_number(1) & 3];
        o->timer1 /= gFrameStep;
        o->unkC54 = 0x3B;
        return;
    case 0:
        o->act[2]++;
        o->timer1 += (s16)(120 / gFrameStep);
        if (o->unk1F2 != 0x6E) {
            or_primary_animation_track_flags_82(o);
            func_006D36F0((Thing *)o, 4, 0, 0.0f, 10.0f);
            o->contactFlags = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x70, 1);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        }
        o->timer0 = 90 / gFrameStep;
        break;
    case 1:
        if (--o->timer0 <= 0) {
            o->timer0 = 0;
            if (o->targetDist <= 100.0f) {
                o->unkCB6 = o->unkCB7;
                o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, o->unkBB5, o->rot[1]);
                if (o->unkCB7 == 0xFF) {
                    Enemy_RecoverFromHit(o);
                    return;
                }
                o->unkC54 = 0x44;
                if (Thing_IsInView(o, o->unkC60, 0x71C) == 0) {
                    return;
                }
                o->act[2] = 1;
                o->timer1 = D_24A370[random_number(1) & 3];
                o->timer1 /= gFrameStep;
            }
        }
        if (o->unkC9F != 0) {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6 * 2, 0xE38, 0);
        } else {
            o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6 * 2, 0x6AA4, o->unkCA0);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            Enemy_RecoverFromHit(o);
        }
        return;
    }
    if (--o->timer1 <= 0) {
        Enemy_RecoverFromHit(o);
    }
}
#endif

/* Goes after his target, along the nav points while something is between them, and strikes in reach. He may begin to
   run.
   Runs as entry 0 of the table that func_006DC4F0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Thanatos_ScriptedChaseWalkStep(ActorF2 *o) {
    f32 d;

    o->contactFlags |= 1;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        if (func_006DE5A0(o) != 0 && Thing_IsInView(o, o->unkC60, 0xAAA0) == 0) {
            o->act[2] = 2;
            func_006D36F0((Thing *)o, 10, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        if (D_0074DD76[0] != o->unk1F2) {
            func_006D36F0((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (o->unkD81 == 0 && func_006DE5A0(o) != 0) {
            d = (u32)func_006D2B30(o);
            if (d) {
                o->act[1] = 1;
                o->act[2] = 0xFF;
                or_primary_animation_track_flags_82(o);
                func_006D36F0((Thing *)o, 4, 0, d, 10.0f);
                return;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (((s16 *)&o->unkD60)[0] == 0) {
            if (Thanatos_ScriptedTryRetarget(o) != 0) {
                return;
            }
            if (gate_related_actor_admission_by_room_owner_authority_candidate((Thing *)o, D_0024B298, 0x4718, 13, 500.0f) &&
                Scr_PickRangeAction(o) != 0) {
                return;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 4 / gFrameStep;
            func_006D36F0((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
        }
        return;
    }
    if (func_006D4040(o, D_0024B298->kind)) {
        D_0023C020 = o->unkC60[0] - o->pos[0];
        D_0023C01C = o->unkC60[2] - o->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0) {
                o->targetDist = 0.0f;
            }
        } else {
            o->targetDist = 0.0f;
        }
        if (D_0023C018 <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B298->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        o->unkC60[0] = D_0024B298->pos[0];
        o->unkC60[2] = D_0024B298->pos[2];
    }
    if (o->unkC00[D_0024B298->kind] == 0) {
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}
#endif

/* Runs after his target for 240 frames, or until he is close to it.
   Runs as entry 1 of the table that func_006DC4F0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Thanatos_StepRunAfterTargetB(ActorF2 *o) {
    *(FourFloats *)o->unkC8C = *D_007350EC[0][2];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 0x40;
    case 0:
        o->act[2] = 1;
        o->timer1 = 240 / gFrameStep;
        if (func_006DE5A0(o) != 0 && Thing_IsInView(o, o->unkC60, 0xAAA0) == 0) {
            o->act[2] = 3;
            o->contactFlags |= 1;
            func_006D36F0((Thing *)o, 10, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(o);
            return;
        }
        if (D_0070951C[0] != o->unk1F2) {
            or_primary_animation_track_flags_82(o);
            func_006D36F0((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        o->contactFlags = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x70, 1);
        break;
    case 1:
        o->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if ((u8)func_006DE5A0(o) != 0) {
            if (--o->timer1 <= 0) {
                o->act[0] = 2;
                o->act[1] = 3;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                return;
            }
            if (--o->timer0 <= 0) {
                o->timer0 = 0;
                if (func_006D2C20(o) != 0) {
                    o->act[1] = 2;
                    o->act[2] = 0xFF;
                    o->act[3] = 0;
                    return;
                }
            } else if (o->targetDist <= 150.0f) {
                o->act[1] = 2;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                return;
            }
            if (o->unkC00[D_0024B298->kind] == 0) {
                o->act[1] = 2;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                return;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
        return;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer3 = 4 / gFrameStep;
            func_006D36F0((Thing *)o, 4, 0, 0.0f, 10.0f);
        }
        return;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer3 <= 0) {
            o->act[2] = 1;
            o->rot[1] ^= -0x8000;
            o->contactFlags = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x70, 1);
        }
        return;
    case 5:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[0] = 5;
            o->act[1] = 0;
            o->act[2] = 0xFF;
            o->act[3] = 0;
        }
        return;
    }
    if (func_006D4040(o, D_0024B298->kind)) {
        if (o->unkD84 != 0) {
            if (--o->timer1 <= 0) {
                o->targetDist = 0.0f;
            }
        } else {
            o->targetDist = 0.0f;
        }
        D_0023C020 = o->unkC60[0] - o->pos[0];
        D_0023C01C = o->unkC60[2] - o->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        if (D_0023C018 <= 100.0f) {
            o->unkCB6 = o->unkCB7;
            o->unkCB7 = Nav_NextPoint(o->unkC60, D_0024B298->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD84 = 1;
    } else {
        o->unkD84 = 0;
        o->unkC60[0] = D_0024B298->pos[0];
        o->unkC60[2] = D_0024B298->pos[2];
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF8 * 4, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->unkC60, o->unkBF6 * 4, 0x6AA4, 1);
    }
}
