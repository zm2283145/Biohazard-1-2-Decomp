// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_apply_motion_ref_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 starts a motion by its reference. */

#include "common.h"
#include "char_apply_motion_ref_f2.h"

/* Starts a motion on layer `slot` (0 the whole body, 1 the upper one, 0xFF both): its set, how far it carries the
   body's sphere, its events and the bones that hang on it.
   File 2 only. */
void Char_ApplyMotionRefToLayers(DrawObjFull *who, MotRef *m, f32 a, f32 b, s32 which) {
    MotionChar *o = (MotionChar *)who;
    u8 slot = which;
    MotionRefInfo info;
    void *set;
    s32 *t30;
    SphereMove **t50;
    u32 i;

    Char_UnpackMotionRef(o, &info, m);
    if (slot == 0 || slot == 0xFF) {
        switch (o->type) {
        case 0:
            t30 = D_006E7C30[o->character];
            t50 = D_006E7C50[o->character];
            break;
        case 1:
            t30 = D_006E7C30[o->model];
            t50 = D_006E7C50[o->model];
            break;
        }
        o->sphereTable = &t30[info.moveA];
        o->move = t50[info.moveB];
        ((f32 *)&o->sphereStep)[0] = o->move->v[0] - o->sphere[0];
        ((f32 *)&o->sphereStep)[1] = o->move->v[1] - o->sphere[1];
        ((f32 *)&o->sphereStep)[2] = o->move->v[2] - o->sphere[2];
        o->sphereTime = t50[info.moveB]->frames;
        if (o->sphereTime != 0) {
            ((f32 *)&o->sphereStep)[0] /= (u32)o->sphereTime;
            ((f32 *)&o->sphereStep)[1] /= (u32)o->sphereTime;
            ((f32 *)&o->sphereStep)[2] /= (u32)o->sphereTime;
        } else {
            *(SphereRow4 *)o->sphere = *(SphereRow4 *)o->move->v;
        }
        for (i = 0; i < 2; i++) {
            if (o->track[i].event & 0x80) {
                o->track[i].event &= 0x7F;
            } else {
                switch (i) {
                case 0:
                    if (info.frame0 != 0) {
                        o->track[i].event = 0;
                    }
                    break;
                case 1:
                    if (info.frame1 != 0) {
                        o->track[i].event = 0;
                    }
                    break;
                default:
                    o->track[i].event = 0;
                    break;
                }
            }
        }
        if (info.events != 0) {
            Char_OrMotionTrackEvents(o, info.events);
        }
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == 0 && (o->motionPassed & 0x20)) {
        b += D_002497C8;
    }
    if (o->flags & 2) {
        b = 0.0f;
    }
    switch (slot) {
    case 0:
        a = info.frame0 != 0 ? a : o->track[0].frame;
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame0, a, b, 0);
        o->track[0].motion = info.frame0;
        break;
    default:
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame0,
                               info.frame0 != 0 ? a : o->track[0].frame, b, 0);
        o->track[0].motion = info.frame0;
    case 1:
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame1,
                               info.frame1 != 0 ? a : o->track[1].frame, b, 1);
        o->track[1].motion = info.frame1;
        find_and_clear_animation_track_links(o->body->root, 2);
        find_and_clear_animation_track_links(o->body->root, 3);
        find_and_clear_animation_track_links(o->body->root, 4);
        memset(&o->track[2], 0, 0x20);
        memset(&o->track[3], 0, 0x20);
        memset(&o->track[4], 0, 0x20);
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame1, a, b, 2);
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame1, a, b, 3);
        Actor_StartMotionTrack((DrawObjFull *)o, (MotionSet *)set, info.frame1, a, b, 4);
        if (o->type == 0) {
            o->motionMark = o->slot != 0 ? info.markB : info.markA;
            o->motionPassed = 0;
            if (o->flags & 2) {
                Char_ResetHeadLook(o);
            }
        }
        break;
    }
    o->flags &= ~2;
}
