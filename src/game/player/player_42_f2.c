/* FILE 2 ONLY | game > player > player_42_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_f2.h"

extern void (*D_00720090[])(Thing *);
void func_00653E70(Thing *t);
void activate_actor_animation_track_banks(void *t);
void func_0057CC60(Thing *t, s32 m, f32 a, f32 b);

extern u8 gFrameStep;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_00346C50(f32 *from, f32 *to);
s32 Thing_IsInView(ActorF2 *a, f32 *pos, s32 range);
void func_00708430(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);

void func_006537A0();
void func_006538F0();
void func_00653900();
void func_00653E60();

void (*D_00720090[4])(Enemy *) = {
    (void (*)(Enemy *))func_006537A0,
    (void (*)(Enemy *))func_006538F0,
    (void (*)(Enemy *))func_00653900,
    (void (*)(Enemy *))func_00653E60,
};

/* Sets the actor's flags, runs the handler for its action, and then its next step when its flag byte is clear.
   File 2 only. */
void func_00653730(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->unkC82 = 0;
    D_00720090[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00653E70(t);
    }
}

/* Starts the actor's motion: motion 0x16 from frame 350 in action 4, substate 4, otherwise motion 0.
   File 2 only. */
void func_00659FD0(Thing *t) {
    if (t->act[0] == 4 && t->act[1] == 4) {
        func_0057CC60(t, 0x16, 350.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* The same steps as func_00704A70 for another enemy kind, with a one frame wait at the end, after which it goes back to
   action 1.
   File 2 only. */
void func_006FEC20(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->timer0 = 1;
        }
        break;
    case 2:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left < 4) {
            a->act[2]++;
            a->rot[1] ^= -0x8000;
            func_00701F10(a, 9, 0, 4.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->timer0 = 1;
        }
        break;
    case 4:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler: step 0 turns the actor toward the point at 0xC60 by the shorter way (motion 6 or 7), step 1 keeps
   turning until the point is in view and then returns to action 1.
   File 2 only. */
void func_006FEDF0(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = func_00346C50(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(gFrameStep * 0xB6);
            func_00701F10(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            func_00701F10(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Thing_IsInView(a, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler of a turn round: plays motion 8, waits a frame, flips the heading and plays motion 9 from frame 4,
   waits 60 ticks (over gFrameStep) and then calls func_00708430.
   File 2 only. */
void func_00704A70(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->timer0 = 1;
        }
        break;
    case 2:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left < 4) {
            a->act[2]++;
            a->rot[1] ^= -0x8000;
            func_00708360(a, 9, 0, 4.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->timer0 = 0x3C / gFrameStep;
        }
        break;
    case 4:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            func_00708430(a);
        }
        break;
    }
}

/* Same as func_006FEDF0 for another actor kind, starting the motions through func_00708360 and ending with motion 3.
   File 2 only. */
void func_00704C20(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = func_00346C50(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(gFrameStep * 0xB6);
            func_00708360(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            func_00708360(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Thing_IsInView(a, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}
