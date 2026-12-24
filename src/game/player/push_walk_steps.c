// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > push_walk_steps.c */
/* The step a character walks with while something moves it to a place. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "grabbed.h"
#include "push_walk_steps.h"

/* Starts a step of action 1 if it is not in that step already; the second when it may be in another action by now.
   Both games. */
#define START_NEW_STEP(step)                                                  \
    if (o->act[1] != step) {                                                  \
        start_step(o, 1, step);                                               \
    }
#define START_OTHER_STEP(step)                                                \
    if (o->act[0] != 1 || o->act[1] != step) {                                \
        start_step(o, 1, step);                                               \
    }

/* Whether it is moved backwards: the place is behind it, but it will look there as it looks now.
   Both games. */
#define IS_BACKWARDS(o, way)                                                  \
    ((u16)((way) - (o)->rot[1] + 0x4000) >= 0x8000 && (u16)((o)->pushEndHeading - (o)->rot[1] + 0x4000) < 0x8000)

/* Picks the walking step that fits how a character is moved to a place (pushStep a frame, pushTurn for its heading):
   standing, turning on the spot, walking slowly or backwards, walking, or running. Each way to walk has its own steps:
   0 on for the usual one, 0x4A, 0x74, 0x81 and 0xCD on for the others, 0x98 on for motionKind 0x16. In File 2 one
   that has its weapon up (status bit 0x40000) keeps aiming, or walks with it (step 0x32).
   Both games. */
void Char_ChoosePushStep(DrawObjFull *o) {
    f32 dist = flvecCalcLength(o->pushStep);
    s16 heading = func_00346C50(o->pos, o->pushEnd);
    s16 way;
    s32 least;
#ifdef VERSION_F2
    u8 volleys;
#endif

    if (o->motionKind == 0x15) {
        return;
    }
#ifdef VERSION_F2
    if (o->status & 0x40000) {
        if (o->act[0] == 2) {
            switch (o->act[1]) {
            case 0x32:
                if (dist <= D_002492A4) {
                    if (o->act[2] < 0x14) {
                        start_step(o, 2, 1);
                    } else if (gWeapons[(u16)o->weaponKind][0] & 8) {
                        volleys = o->act[3];
                        o->act[0] = 2;
                        o->act[1] = 2;
                        o->act[2] = 0x1E;
                        o->act[3] = 0;
                        Char_SaveStart(o);
                        o->act[3] = volleys;
                    }
                }
                break;
            case 1:
                if (dist >= D_002492A4) {
                    start_step(o, 2, 0x32);
                }
                break;
            case 2:
                if ((gWeapons[(u16)o->weaponKind][0] & 8) && o->pushTime != 0 && dist >= D_002492A4) {
                    volleys = o->act[3];
                    o->act[0] = 2;
                    o->act[1] = 0x32;
                    o->act[2] = 0x14;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                    o->act[3] = volleys;
                }
                break;
            }
        } else {
            start_step(o, 2, 0);
        }
        return;
    }
#endif
    if (o->act[0] != 1) {
        return;
    }
    switch (o->act[1]) {
    case 0xCD:
    case 0xD0:
    case 0xD1:
        if (o->pushTime == 0) {
            START_NEW_STEP(0xCD);
        } else if (dist < 0.5f) {
            START_NEW_STEP(0xCD);
        } else if (get_shorter_turn_direction(o->rot[1], heading) == 1) {
            START_OTHER_STEP(0xD1);
        } else {
            START_OTHER_STEP(0xD0);
        }
        return;
    }
    switch (o->act[1]) {
    case 0x81:
    case 0x82:
    case 0x83:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x81);
        } else if (dist < 0.5f) {
            START_NEW_STEP(0x81);
        } else if (get_shorter_turn_direction(o->rot[1], heading) == 1) {
            START_OTHER_STEP(0x83);
        } else {
            START_OTHER_STEP(0x82);
        }
        return;
    }
    switch (o->act[1]) {
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x74);
        } else if (dist < 0.5f) {
            if (flAbs(o->pushTurn) < 128.0f) {
                START_OTHER_STEP(0x74);
            } else if (o->pushTurn >= 0) {
                START_OTHER_STEP(0x76);
            } else {
                START_OTHER_STEP(0x75);
            }
        } else {
            way = func_00346C50(o->pos, o->pushEnd);
            if (IS_BACKWARDS(o, way)) {
                START_NEW_STEP(0x7A);
            } else {
                START_NEW_STEP(0x77);
            }
        }
        return;
    }
    if (o->motionKind == 0x16) {
        if (o->pushTime == 0 || VER(0, dist < 0.5f)) {
            START_NEW_STEP(0x98);
        } else if ((u16)(func_00346C50(o->pos, o->pushEnd) - o->rot[1] + 0x4000) <= 0x8000) {
            START_NEW_STEP(0x9B);
        } else {
            START_NEW_STEP(0x9E);
        }
        return;
    }
    switch (o->act[1]) {
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
        if (o->pushTime == 0) {
            START_NEW_STEP(0x4A);
        } else if (dist < 0.5f) {
            if (flAbs(o->pushTurn) < 128.0f) {
                START_OTHER_STEP(0x4A);
            } else if (o->pushTurn >= 0) {
                START_OTHER_STEP(0x4C);
            } else {
                START_OTHER_STEP(0x4B);
            }
        } else if (dist < D_00239DFC) {
            way = func_00346C50(o->pos, o->pushEnd);
            if (IS_BACKWARDS(o, way)) {
                START_NEW_STEP(0x53);
            } else {
                START_NEW_STEP(0x4D);
            }
        } else {
            START_NEW_STEP(0x50);
        }
        return;
    }
    if (o->pushTime == 0) {
        if (o->act[0] != 1 || o->act[1] != 0) {
            stand_again(o, 10.0f);
        }
    } else if (dist < 0.5f) {
        least = o->status & VER(0x80, 0x20) ? 0x40 : 0x100;
        if (flAbs(o->pushTurn) < least) {
            if (o->act[0] != 1 || o->act[1] != 0) {
                stand_again(o, 10.0f);
            }
        } else if (o->pushTurn >= 0) {
            START_OTHER_STEP(2);
        } else {
            START_OTHER_STEP(1);
        }
    } else if (dist < 3.5f) {
        way = func_00346C50(o->pos, o->pushEnd);
        if (IS_BACKWARDS(o, way) && !(o->status & VER(0x80, 0x20))) {
            START_NEW_STEP(9);
        } else {
            START_NEW_STEP(3);
        }
    } else {
        START_NEW_STEP(6);
    }
}
