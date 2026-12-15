#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"

/* Memory the symbol lists do not name, read by absolute address. */
#define D_003137BC (*(u16 *)0x3137BC)
#define D_003137BA (*(u16 *)0x3137BA)
#define D_0048FFF4 (*(s32 *)0x48FFF4)

extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern u8 D_24B1D0;
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_004912BD[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00659EA0(ActorF2 *a, s32 motion, f32 start);
void activate_actor_animation_track_banks(ActorF2 *a);
s32 get_first_room_owner(u16 room);
u16 func_001ADEF0(s32 n);
void func_0069E9E0(ActorF2 *a, s32 x);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F7A0(ActorF2 *a, f32 range);
void EvFlag_PutAsOurs();
void or_primary_animation_track_flags_82(ActorF2 *a);
s32 Char_TakeMotionChange(ActorF2 *a);
void Char_SaveStart(ActorF2 *a);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, s32 node);
/* match: the original caller also passes two zero floats; the definition in the shared code takes three arguments. */
void initialize_each_bank_track_and_store_motion_selector_candidate(ActorF2 *a, s32 sel, s32 motion, f32 x, f32 y);

/* Action handler: step 0 clears the value at 0x540 and marks the actor's row, and on the stage 0xA room 0x20 puts the actor at its fixed spot and raises event flag 0x2E for the room owner; step 1 waits for the animation and raises event flag 0x2F for the room owner; step 2 runs the animation; step 5 repeats the placement and starts motion 0x16 at frame 350. */
void func_00657D70(ActorF2 *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        a->unk54F = 0;
        D_0071A075[a->unkBB0 * 0x60] = 1;
        if (D_003137BA == 0xA && D_003137BC == 0x20) {
            if (D_004912BD[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2)) {
                if (!(D_0048FFF4 & 0x4000)) {
                    EvFlag_PutAsOurs(0x2E, 1);
                }
            }
            a->pos[0] = 0x2D82;
            a->pos[1] = -0xA8C;
            a->pos[2] = 0x866;
            *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
            a->rot[1] = -0x4000;
        }
        func_00659EA0(a, 0x16, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            if (D_004912BD[0] == get_first_room_owner(((ActorFlagsF2 *)a)->unk1E2) && !(D_0048FFF4 & 0x8000)) {
                EvFlag_PutAsOurs(0x2F, 1);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        if (D_003137BA == 0xA) {
            if (D_003137BC == 0x20) {
                a->pos[0] = 0x2D82;
                a->pos[1] = -0xA8C;
                a->pos[2] = 0x866;
                *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
                a->rot[1] = -0x4000;
            }
        }
        func_00659EA0(a, 0x16, 350.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action handler: step 0xFF waits for the row flag, then sets the timer from the row, clears the row's byte, looks up the nearest route node for the actor's position and sends the update; step 0 sets the timer and clears the row's byte; step 1 counts the timer down and starts motion 0xA; step 2 runs the animation and starts motion 0x10 when bit 0x40 of the byte at 0x1F1 is set; step 3 ends the action when the animation finishes or the actor is within range 24. */
void func_00698D70(ActorF2 *a) {
    s16 left;
    s32 who;

    a->unk546 = 7;
    a->unkCB0 |= 0x201;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
            a->act[2] = 1;
            a->unkC = 0x3C / D_24B1D0 * D_0071A071[a->unkBB0 * 0x60];
            who = a->unkBB0;
            D_0071A05A[who * 0x60] = 0;
            a->unkC48 = 0;
            Nav_GetNodePos(a->unkC60, flGetHierarchySI(a->pos, -1) & 0xFF);
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x5A);
        }
        break;
    case 0:
        a->act[2]++;
        a->unkC = 0x3C / D_24B1D0 * D_0071A071[a->unkBB0 * 0x60];
        D_0071A05A[a->unkBB0 * 0x60] = 0;
        a->unkC48 = 0;
        break;
    case 1:
        left = a->unkC - 1;
        a->unkC = left;
        if (left < 0) {
            a->act[2]++;
            func_0069F480(a, 0xA, 0, 0.0f, 10.0f);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (((ActorAltF2 *)a)->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action handler: steps 0 and 1 pick the motion by the actor's step byte at 9 (0x48 or 0x49, the second possibly swapped for the value at 0xFF2 and with a random wait of 5 to 14), set the bytes at 0xCE8 and 0xCE9 and start the motion; step 2 runs the animation, then either counts the byte at 0xFD4 up or counts the wait down and returns to step 1. */
void func_0064B9D0(ActorF2 *a) {
    s32 motion;

    if (Char_TakeMotionChange(a)) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x20;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unkBC0 = 1.0f;
        a->act[2]++;
    case 1:
        a->act[2]++;
        motion = a->unkFF0;
        switch (a->act[1]) {
        case 0x48:
            a->unkCE8 = 0;
            a->unkCE9 = a->unkBB1 != 0;
            or_primary_animation_track_flags_82(a);
            initialize_each_bank_track_and_store_motion_selector_candidate(a, a->unk518, motion, 0.0f, 0.0f);
            break;
        case 0x49:
            if (a->unkFF2 != 0) {
                motion = (s16)(a->unk1F2 == motion ? a->unkFF2 : motion);
                a->unk12 = func_001ADEF0(1) % 10 + 5;
            }
            a->unkCE8 = 0;
            a->unkCE9 = 0xA;
            or_primary_animation_track_flags_82(a);
            initialize_each_bank_track_and_store_motion_selector_candidate(a, (s32)a->unk51C, motion, 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            if (a->unk1F0 == 0) {
                a->unkFD4++;
            } else if (a->act[1] == 0x49 && a->unkFF2 != 0) {
                if (a->unk12 != 0) {
                    a->unk12--;
                } else {
                    a->act[2] = 1;
                }
            }
        }
        break;
    }
}
