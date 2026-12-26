// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_doors_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 41 at doors: it walks to the spot before one, opens it, and comes in through one. And what
   spills from it and its like. */

#include "common.h"
#include "enemy_type_41_doors_f2.h"

/* Makes an effect as big as the enemy, when that is not of the usual size.
   File 2 only. */
static inline void Effect_CopyScale(Obj250L *e, ActorF2 *o) {
    if (e != NULL && (1.0 != o->scaleX || 1.0 != o->scaleY || 1.0 != o->scaleZ)) {
        *(Vec3 *)e->velocity = *(Vec3 *)&o->scaleX;
        e->unk23E = 4;
    }
}

/* Spawns an effect of what spills from something: one at a spot, three that follow each other, or one on the floor, as
   big as the thing is.
   match: it stands here because the compiler picks other registers in the first function of a file that uses a double,
   and the walk below is not the first in the original.
   Runs when Enemy44_StepSendParts and Enemy44_StepThrownPart call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_SpawnSpill(ActorF2 *o, Vec3 *at, s32 kind) {
    Obj250L *e;
    Vec3 pos;
    s32 i;

    if (o == NULL) {
        return;
    }
    switch (kind) {
    case 0:
        Effect_Spawn(NULL, at, D_0071F5D3[0], 0x93, 0, 0x1A193, Effect_UpdateStandard);
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            e = Effect_Spawn(NULL, at, D_0071F5D4[0], 0x94, 0, 0x1A193, func_0055FC40);
            if (e != NULL) {
                e->unk5 = i;
                e->target = o;
                *(Vec3 *)&e->pos = *at;
                *(Vec3 *)&e->unk_C0 = *(Vec3 *)o->velocity;
                *(Vec3 *)&e->unkCC = *(Vec3 *)&o->unkCC;
                e->timer0 = i * 3;
                Effect_CopyScale(e, o);
            }
        }
        break;
    case 2:
        pos = *at;
        pos.y = o->floorY;
        e = Effect_Spawn(NULL, &pos, D_0071F5D5[0], 0x95, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            e->unk23E = 0x20;
            e->unkEC = 20.0f;
            if (1.0 != o->scaleX || 1.0 != o->scaleY || 1.0 != o->scaleZ) {
                *(Vec3 *)e->velocity = *(Vec3 *)&o->scaleX;
                e->unk23E |= 4;
            }
        }
        break;
    }
}

/* Goes to the saved point and turns to the heading it is to have there, on the way when that is near; then goes on with
   step 3.
   Runs as entry 2 of the table that func_00700190 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepGoToSpot(ActorF2 *o) {
    TrackBlend *w = (TrackBlend *)o;
    u32 want;
    u32 now;
    u32 d;
    s32 n;
    s16 left;
    f32 f;

    D_0024B2BC = o->unkD20[0] - o->pos[0];
    D_0024B2B8 = o->unkD20[2] - o->pos[2];
    D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
    switch (o->act[2]) {
    case 0:
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 3;
            return;
        }
        if (D_0024B2B4 < 130.0f) {
            switch ((u8)Enemy_TestViewAndHeadingA(o)) {
            case 0:
                o->act[2] = 2;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                d = want - now;
                d = (u16)d;
                if (d > 0x8000) {
                    d = 0x10000 - d;
                }
                n = gFrameStep * 182;
                d /= n;
                o->timer0 = d;
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -n;
                    func_00701F10((Thing *)o, 6, 0, 0.0f, 10.0f);
                } else {
                    o->unk9A = n;
                    func_00701F10((Thing *)o, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                o->act[2] = 3;
                if ((u8)Npc_IsInSpecialMotion(o) == 0) {
                    func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                o->act[2] = 4;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -(gFrameStep * 182);
                } else {
                    o->unk9A = gFrameStep * 182;
                }
                func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
                break;
            }
        } else if (Thing_IsInView((Actor *)o, o->unkD20, 0x6AA4) != 0) {
            o->act[2] = 3;
            if ((u8)Npc_IsInSpecialMotion(o) == 0) {
                func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
            }
        } else {
            o->act[2] = 1;
            want = (u16)func_00346C50(o->pos, o->unkD20);
            now = (u16)o->rot[1];
            if (want < now) {
                want += 0x10000;
            }
            want -= now;
            if (want > 0x8000) {
                o->unk9A = -(gFrameStep * 182);
                func_00701F10((Thing *)o, 6, 0, 0.0f, 10.0f);
            } else {
                o->unk9A = gFrameStep * 182;
                func_00701F10((Thing *)o, 7, 0, 0.0f, 10.0f);
            }
            return;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (Thing_IsInView((Actor *)o, o->unkD20, 0x71C) != 0) {
            o->act[2] = 3;
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (--o->timer0 <= 0) {
            o->act[2] = 3;
            o->rot[1] = o->standHeading;
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(w->blend < w->full)) {
            func_00701F10((Thing *)o, 5, 0, o->motionTracks, 10.0f);
        }
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 3;
            o->act[2] = 0;
            o->act[3] = 0;
            return;
        }
        if (D_0024B2B4 <= 250.0f) {
            o->act[2]++;
            o->unk96 = o->rot[1];
            left = o->standHeading - o->rot[1];
            D_0024B2B4 -= 40.0f;
            f = D_0024B2B4 / D_00249108;
            f /= (u32)gFrameStep;
            o->unk9A = left / f;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        D_0024B2B0 = 1;
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        o->rot[1] += o->unk9A;
        o->targetAngle = func_00346C50(o->unkD20, o->pos);
        if (o->unkC9F != 0) {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF8, 0xE38, 0, o->unk96);
        } else {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0, o->unk96);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Enemy41_StepGoToSpot at a door: it goes on with step 6.
   Runs as entry 5 of the table that func_00700190 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepGoToDoorSpot(ActorF2 *o) {
    TrackBlend *w = (TrackBlend *)o;
    u32 want;
    u32 now;
    u32 d;
    s32 n;
    s16 left;
    f32 f;

    D_0024B2BC = o->unkD20[0] - o->pos[0];
    D_0024B2B8 = o->unkD20[2] - o->pos[2];
    D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
    switch (o->act[2]) {
    case 0:
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 6;
            return;
        }
        if (D_0024B2B4 < 130.0f) {
            switch ((u8)Enemy_TestViewAndHeadingA(o)) {
            case 0:
                o->act[2] = 2;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                d = want - now;
                d = (u16)d;
                if (d > 0x8000) {
                    d = 0x10000 - d;
                }
                n = gFrameStep * 182;
                d /= n;
                o->timer0 = d;
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -n;
                    func_00701F10((Thing *)o, 6, 0, 0.0f, 10.0f);
                } else {
                    o->unk9A = n;
                    func_00701F10((Thing *)o, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                o->act[2] = 3;
                if ((u8)Npc_IsInSpecialMotion(o) == 0) {
                    func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                o->act[2] = 4;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -(gFrameStep * 182);
                } else {
                    o->unk9A = gFrameStep * 182;
                }
                func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
                break;
            }
        } else if (Thing_IsInView((Actor *)o, o->unkD20, 0x6AA4) != 0) {
            o->act[2] = 3;
            if ((u8)Npc_IsInSpecialMotion(o) == 0) {
                func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
            }
        } else {
            o->act[2] = 1;
            want = (u16)func_00346C50(o->pos, o->unkD20);
            now = (u16)o->rot[1];
            if (want < now) {
                want += 0x10000;
            }
            want -= now;
            if (want > 0x8000) {
                o->unk9A = -(gFrameStep * 182);
                func_00701F10((Thing *)o, 6, 0, 0.0f, 10.0f);
            } else {
                o->unk9A = gFrameStep * 182;
                func_00701F10((Thing *)o, 7, 0, 0.0f, 10.0f);
            }
            return;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (Thing_IsInView((Actor *)o, o->unkD20, 0x71C) != 0) {
            o->act[2] = 3;
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (--o->timer0 <= 0) {
            o->act[2] = 3;
            o->rot[1] = o->standHeading;
            func_00701F10((Thing *)o, 5, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(w->blend < w->full)) {
            func_00701F10((Thing *)o, 5, 0, o->motionTracks, 10.0f);
        }
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            return;
        }
        if (D_0024B2B4 <= 250.0f) {
            o->act[2]++;
            o->unk96 = o->rot[1];
            left = o->standHeading - o->rot[1];
            D_0024B2B4 -= 40.0f;
            f = D_0024B2B4 / D_00249108;
            f /= (u32)gFrameStep;
            o->unk9A = left / f;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        D_0024B2B0 = 1;
        if (D_0024B2B4 <= 40.0f) {
            o->act[1] = 6;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        o->rot[1] += o->unk9A;
        o->targetAngle = func_00346C50(o->unkD20, o->pos);
        if (o->unkC9F != 0) {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF8, 0xE38, 0, o->unk96);
        } else {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0, o->unk96);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Enemy41_StepGoToSpot for the second kind.
   Runs as entry 2 of the table that Enemy_StepAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepGoToSpotB(ActorF2 *o) {
    TrackBlend *w = (TrackBlend *)o;
    u32 want;
    u32 now;
    u32 d;
    s32 n;
    s16 left;
    f32 f;

    D_0024B2E4 = o->unkD20[0] - o->pos[0];
    D_0024B2E0 = o->unkD20[2] - o->pos[2];
    D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
    switch (o->act[2]) {
    case 0:
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 3;
            return;
        }
        if (D_0024B2DC < 130.0f) {
            switch ((u8)Enemy_TestViewAndHeadingB(o)) {
            case 0:
                o->act[2] = 2;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                d = want - now;
                d = (u16)d;
                if (d > 0x8000) {
                    d = 0x10000 - d;
                }
                n = gFrameStep * 182;
                d /= n;
                o->timer0 = d;
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -n;
                    func_00708360((Thing *)o, 6, 0, 0.0f, 10.0f);
                } else {
                    o->unk9A = n;
                    func_00708360((Thing *)o, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                o->act[2] = 3;
                if ((u8)Npc_IsInSpecialMotion2(o) == 0) {
                    func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                o->act[2] = 4;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -(gFrameStep * 182);
                } else {
                    o->unk9A = gFrameStep * 182;
                }
                func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
                break;
            }
        } else if (Thing_IsInView((Actor *)o, o->unkD20, 0x6AA4) != 0) {
            o->act[2] = 3;
            if ((u8)Npc_IsInSpecialMotion2(o) == 0) {
                func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
            }
        } else {
            o->act[2] = 1;
            want = (u16)func_00346C50(o->pos, o->unkD20);
            now = (u16)o->rot[1];
            if (want < now) {
                want += 0x10000;
            }
            want -= now;
            if (want > 0x8000) {
                o->unk9A = -(gFrameStep * 182);
                func_00708360((Thing *)o, 6, 0, 0.0f, 10.0f);
            } else {
                o->unk9A = gFrameStep * 182;
                func_00708360((Thing *)o, 7, 0, 0.0f, 10.0f);
            }
            return;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (Thing_IsInView((Actor *)o, o->unkD20, 0x71C) != 0) {
            o->act[2] = 3;
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (--o->timer0 <= 0) {
            o->act[2] = 3;
            o->rot[1] = o->standHeading;
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(w->blend < w->full)) {
            func_00708360((Thing *)o, 3, 0, o->motionTracks, 10.0f);
        }
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 3;
            o->act[2] = 0;
            o->act[3] = 0;
            return;
        }
        if (D_0024B2DC <= 250.0f) {
            o->act[2]++;
            o->unk96 = o->rot[1];
            left = o->standHeading - o->rot[1];
            D_0024B2DC -= 40.0f;
            f = D_0024B2DC / D_00249108;
            f /= (u32)gFrameStep;
            o->unk9A = left / f;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        D_0024B2D8 = 1;
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        o->rot[1] += o->unk9A;
        o->targetAngle = func_00346C50(o->unkD20, o->pos);
        if (o->unkC9F != 0) {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF8, 0xE38, 0, o->unk96);
        } else {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0, o->unk96);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Enemy41_StepGoToDoorSpot for the second kind.
   Runs as entry 5 of the table that Enemy_StepAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepGoToDoorSpotB(ActorF2 *o) {
    TrackBlend *w = (TrackBlend *)o;
    u32 want;
    u32 now;
    u32 d;
    s32 n;
    s16 left;
    f32 f;

    D_0024B2E4 = o->unkD20[0] - o->pos[0];
    D_0024B2E0 = o->unkD20[2] - o->pos[2];
    D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
    switch (o->act[2]) {
    case 0:
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 6;
            return;
        }
        if (D_0024B2DC < 130.0f) {
            switch ((u8)Enemy_TestViewAndHeadingB(o)) {
            case 0:
                o->act[2] = 2;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                d = want - now;
                d = (u16)d;
                if (d > 0x8000) {
                    d = 0x10000 - d;
                }
                n = gFrameStep * 182;
                d /= n;
                o->timer0 = d;
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -n;
                    func_00708360((Thing *)o, 6, 0, 0.0f, 10.0f);
                } else {
                    o->unk9A = n;
                    func_00708360((Thing *)o, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                o->act[2] = 3;
                if ((u8)Npc_IsInSpecialMotion2(o) == 0) {
                    func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                o->act[2] = 4;
                want = (u16)o->standHeading;
                now = (u16)o->rot[1];
                if (want < now) {
                    want += 0x10000;
                }
                want -= now;
                if (want > 0x8000) {
                    o->unk9A = -(gFrameStep * 182);
                } else {
                    o->unk9A = gFrameStep * 182;
                }
                func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
                break;
            }
        } else if (Thing_IsInView((Actor *)o, o->unkD20, 0x6AA4) != 0) {
            o->act[2] = 3;
            if ((u8)Npc_IsInSpecialMotion2(o) == 0) {
                func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
            }
        } else {
            o->act[2] = 1;
            want = (u16)func_00346C50(o->pos, o->unkD20);
            now = (u16)o->rot[1];
            if (want < now) {
                want += 0x10000;
            }
            want -= now;
            if (want > 0x8000) {
                o->unk9A = -(gFrameStep * 182);
                func_00708360((Thing *)o, 6, 0, 0.0f, 10.0f);
            } else {
                o->unk9A = gFrameStep * 182;
                func_00708360((Thing *)o, 7, 0, 0.0f, 10.0f);
            }
            return;
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (Thing_IsInView((Actor *)o, o->unkD20, 0x71C) != 0) {
            o->act[2] = 3;
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        o->rot[1] += o->unk9A;
        if (--o->timer0 <= 0) {
            o->act[2] = 3;
            o->rot[1] = o->standHeading;
            func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        if (o->unk1F2 != o->unk212 && !(w->blend < w->full)) {
            func_00708360((Thing *)o, 3, 0, o->motionTracks, 10.0f);
        }
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            return;
        }
        if (D_0024B2DC <= 250.0f) {
            o->act[2]++;
            o->unk96 = o->rot[1];
            left = o->standHeading - o->rot[1];
            D_0024B2DC -= 40.0f;
            f = D_0024B2DC / D_00249108;
            f /= (u32)gFrameStep;
            o->unk9A = left / f;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, gEnemySpeeds[((ActorAltF2 *)o)->unkBB9].speed);
        D_0024B2D8 = 1;
        if (D_0024B2DC <= 40.0f) {
            o->act[1] = 6;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        o->rot[1] += o->unk9A;
        o->targetAngle = func_00346C50(o->unkD20, o->pos);
        if (o->unkC9F != 0) {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF8, 0xE38, 0, o->unk96);
        } else {
            o->unk96 += step_actor_heading_to_point(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0, o->unk96);
        }
        return;
    }
    if (o->unkC9F != 0) {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF8, 0xE38, 0);
    } else {
        o->rot[1] += Enemy_TurnTowardPosF2(o, o->unkD20, o->unkBF6, 0x6AA4, o->unkCA0);
    }
}

/* Opens the door it stands at and goes through it, or on in this room when the door leads nowhere; it waits while
   someone else uses the door.
   Runs as entry 3 of the table that Enemy_StepAction reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepOpenDoorB(ActorF2 *o) {
    u8 kind;
    u8 room;
    u8 bit;
    Vec3 pos;
    ShortVec4 rot;
    WalkThroughDoor walk;
    u8 door;
    DoorUser *w = (DoorUser *)o;

    o->moveFlags = 0xF;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    o->unkC4A = 0;
    switch (o->act[2]) {
    case 0xFF:
        o->unkC54 = 60;
    case 0:
        if (o->doorAction == 26 || o->doorAction == 41) {
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId)) {
            case 1:
            case 6:
                o->act[2] = 3;
                o->act[3] = 0;
                func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(o, o->doorId);
                break;
            case 5:
                if (D_0071A0A4[0].v != o->unk1F2) {
                    func_00708360((Thing *)o, 0, 0, 0.0f, 20.0f);
                    activate_actor_animation_track_banks(o);
                } else {
                    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
                }
                break;
            case 4:
                o->act[2] = 1;
                o->act[3] = 0;
                o->timer0 = 60 / gFrameStep;
                func_00708360((Thing *)o, 0, 0, 0.0f, 20.0f);
                activate_actor_animation_track_banks(o);
                walk = w->walk;
                pos = *(Vec3 *)o->pos;
                rot = *(ShortVec4 *)o->rot;
                dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, o->doorId, o);
                door = w->walk.door;
                w->walk = walk;
                w->walk.door = door;
                *(Vec3 *)o->pos = pos;
                *(ShortVec4 *)o->rot = rot;
                Actor_StartDoorModelProgram(o, w->walk.door);
                break;
            }
        } else {
            o->act[2] = 2;
            func_00708360((Thing *)o, 12, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 3;
            func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(o->doorId, &kind, &room, &bit) != 0) {
                if (kind == 0) {
                    Enemy_ResetShapesAndDecide(o);
                } else {
                    o->act[2]++;
                    o->timer0 = 120 / gFrameStep;
                    func_00708360((Thing *)o, 3, 0, 0.0f, 10.0f);
                }
            }
        }
        break;
    case 4:
        if (--o->timer0 < 0) {
            o->unkC55 = 0xFF;
            if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(o->doorId, &kind, &room, &bit) != 0) {
                if (kind == 0) {
                    Enemy_ResetShapesAndDecide(o);
                } else {
                    o->act[0] = 9;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    o->visible = 0;
                    func_00707740(o, room, o->doorId);
                    o->unkC54 = 72;
                }
            }
        }
        break;
    }
    Enemy41_GlideToDoorB(o, o->unkD20, ((ActorAltF2 *)o)->unkAC8);
}

/* Comes in through the door that its set names, and waits when that one is in use; a number from 16 on is a zone it
   appears at.
   Runs as entry 8 of the table that Enemy41_UpdateB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy41_StepComeThroughDoorB(ActorF2 *o) {
    s32 door;

    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        o->doorPending = 0;
        o->doorAction = 0;
        door = D_0071A054[o->set].v;
        o->doorId = door;
        o->unkC55 = 0;
        if (door < 16) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, o->doorId, o);
            if (o->doorAction == 26 || o->doorAction == 41) {
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(o->doorId)) {
                case 1:
                case 6:
                    o->act[1] = 0;
                    o->act[2] = 2;
                    o->act[3] = 0;
                    func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
                    clear_active_byte_zero_for_both_actor_animation_track_banks(o);
                    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(o, o->doorId);
                    break;
                case 5:
                    if (D_0071A0A4[0].v != o->unk1F2) {
                        func_00708360((Thing *)o, 0, 0, 0.0f, 0.0f);
                        activate_actor_animation_track_banks(o);
                    } else {
                        o->act[2] = 0;
                        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
                    }
                    break;
                case 4:
                    o->act[1] = 0;
                    o->act[2] = 3;
                    o->act[3] = 0;
                    o->timer0 = 90 / gFrameStep;
                    func_00708360((Thing *)o, 0, 0, 0.0f, 0.0f);
                    activate_actor_animation_track_banks(o);
                    Actor_StartDoorModelProgram(o, ((DoorUser *)o)->walk.door);
                    break;
                }
                return;
            }
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)door)) {
            case 0:
                break;
            case 2:
            case 3:
            case 4:
                o->timer0 = 60 / gFrameStep;
                func_00708360((Thing *)o, 12, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                o->act[2] = 2;
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(o, door);
                func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(o);
                break;
            case 1:
                o->timer0 = 1;
                break;
            }
        } else {
            o->timer1 = 120 / gFrameStep;
            func_00707E90(o, door);
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00708360((Thing *)o, 3, 0, 0.0f, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        o->rot[1] = o->standHeading;
        *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
        }
        o->unkC9E = 1;
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f)) {
            Enemy_ResetShapesAndDecide(o);
            Enemy_ForgetTargets(o);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2] = 2;
            func_00708360((Thing *)o, 17, 0, 0.0f, 10.0f);
        }
        break;
    }
}
