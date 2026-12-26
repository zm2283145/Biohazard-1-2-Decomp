// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > actor_start_motion_track_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2 starts a motion on one track of a character. */

#include "common.h"
#include "actor_start_motion_track_f2.h"

/* Starts motion `id` of a set on one track, in the first or the second set of tracks: its length, where it starts over,
   and its first pose. A layer without a motion in a set of kind 1 is taken off.
   Runs when Char_BlendTwoMotions, initialize_animation_channel, func_005A7050 and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Actor_StartTrackOfBank(f32 start, DrawObjFull *o, void *motions, s32 id, s32 track, s32 bank) {
    MotionIdSet *set = motions;
    void ***blocks = (void ***)o->model;
    s32 first = !bank;
    void *node;
    MotionTrack *t;
    u32 m;
    void **skel;

    if (first) {
        node = *blocks[0];
    } else {
        node = *blocks[1];
    }
    if (first) {
        t = &((TrackRows *)o)->main[(u16)track];
    } else {
        t = &((TrackRows *)o)->other[(u16)track];
    }
    skel = blocks[0];
    switch (set->kind) {
    case 0:
    case 2:
        m = set->id[(u16)track - set->first + ((u32)id / 100 * 200 + (u32)id % 100 * set->count)];
        break;
    case 1:
        m = set->id[(((MotionIdSetTail *)&set->id[id & 0x7FFF])->at & 0x7FFF) + (u16)track];
        if (m == 0 && (u16)track == 2) {
            find_and_clear_animation_track_links(*skel, track);
            memset(t, 0, sizeof(MotionTrack));
            return;
        }
        break;
    }
    if (node != NULL && m != 0) {
        memset(t, 0, sizeof(MotionTrack));
        m &= 0xFFFF;
        t->motion = id;
        t->frame = start;
        t->endFrame = flGetMotionSetTime(m);
        t->restart = flGetMotionSetLoopInfo(m, &t->unk8);
        if (t->unk8 < 0.0f) {
            t->unk8 = 0.0f;
        }
        if ((s32)t->endFrame % 2 != 0) {
            t->endFrame -= 1.0f;
        }
        if (t->restart % 2 != 0) {
            t->restart -= 1.0f;
        }
        flSetMotionEx(node, m, track);
        Anim_PoseLayer(start, node, track);
    }
}
