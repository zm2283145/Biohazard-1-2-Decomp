/* FILE 1 ONLY | game > not sorted yet > linked_sequence_actor_f1.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
extern EnemySet gEnemySets[];
extern u32 gEventFlags[];
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(DrawObjFull *o, s32 a);
void set_seven_sequence_part_visibility_bytes_from_mask_38(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_bank2_sound_remapped(f32 *pos, s32 a);

/* A linked sequence actor that follows the actor in unk24. While that one is in action 1, step 0xD7 or 0xD8, it
   waits for event flag 0x1B and then plays motion 2 (the second branch, with a wait of 0x88 frames and 0x41 in its
   halfword at 0x10); at step 0xD9 it plays motion 1, shows its parts, sets event flag 0x1C and fades. With the actor
   in any other state it ends.
   File 1 only. */
void follow_linked_sequence_actor(DrawObjFull *o) {
    DrawObjFull *parent = (DrawObjFull *)o->unk24;

    if (o->act[2] == 0) {
        if (parent->act[0] == 1) {
            switch (parent->act[1]) {
            case 0xD8:
                tick_actor_animation_tracks_candidate(o, 1.0f);
            case 0xD7:
                if (gEventFlags[0] & 0x8000000) {
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->timer1 = 0x88;
                    *(s16 *)o->unk10 = 0x41;
                    select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 2);
                }
                break;
            case 0xD9:
                select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(o, 1);
                set_seven_sequence_part_visibility_bytes_from_mask_38(o);
                EvFlag_PutAsOurs(0x1C, 1);
                request_bank2_sound_remapped(o->pos, 0x67);
                gEnemySets[o->character].posture = 1;
                o->act[2] = 1;
                break;
            default:
                o->act[0] = 3;
                break;
            }
        } else {
            o->act[0] = 3;
        }
    } else {
        tick_fade_linked_sequence(o);
    }
}
