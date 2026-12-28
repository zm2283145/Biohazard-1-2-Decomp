/* BOTH GAMES | engine > models and animation > anim.c */
/* The skeletal animation library: playing motions (memory handles) on a model's bones, each bone in a layer. */

#include "common.h"
#include "model.h"
#include "vu0.h"

/* A motion (the memory block a handle gives). */
typedef struct {
    u16 flags;                  /* 0x0: 0x8000 has unkC */
    u8 unk2[6];
    f32 length;                 /* 0x8: in frames */
    f32 unkC;                   /* 0xC */
    s32 tracks;                 /* 0x10: offset of its node tracks */
} AnimMotion;

/* A node's track in a motion: its channels' keys (8 bytes each, byte 1 the channel). */
typedef struct {
    u16 flags;          /* 0x0: & 0xF000: 0x1000 channels as stored, 0x2000 packed (angles in 0x10000 a turn, the rest
                           in 16ths) */
    s16 n;              /* 0x2: channels */
    s32 keys;           /* 0x4: offset from the motion */
} AnimTrack;

extern AnimMotion *gMotionBase;  /* the motion being set */
extern s32 gCurrentMotionHandle;          /* its handle */
extern f32 gFixedAngleToRadian;          /* 2 pi / 0x10000 */

AnimMotion *flPS2GetSystemBuffAdrs(s32 handle);
void flFCVSetBaseAddress(void *p);
f32 flFCVGetValue2(f32 time, u8 *chan, u16 *last);
s32 flGetFcurveValue(AnimTrack *track, f32 *bind, f32 *cur, f32 frame, u16 *state);
s32 flGetMatrixWithoutScale(f32 *m, f32 *v);

s32 flBlendMotionExSub(FlBone *n, FlBone *m, f32 a, f32 b, u16 id);
s32 clear_anim_links_in_subtree(FlBone *n, u16 id);
s32 flSetMotionExSub(FlBone *n, u32 *data, u16 id);
FlBone *flFindGroupRoot(FlBone *n, u16 id);
s32 pose_layer_bones_at_frame(f32 frame, FlBone *b, u16 id);
s32 compute_node_matrix_at_time(AnimTrack *t, f32 *bind, f32 time, f32 *v, f32 *m, u16 *last);
s32 pose_all_bones_at_frame(FlBone *b, f32 frame);
s32 bind_sequential_motion_offsets(FlBone *n, u32 *data);

#ifndef VERSION_F2
u32 kTwoPiWalk67[2] = {
    0x40C90FDBU, 0x39C90FDBU,
};
#endif

/* flMotionSetBaseAddress: Capcom's low-level library, motion set base address.
   Makes motion the current one.
   Both games. */
// src: MH1 0x00173A50
void flMotionSetBaseAddress(s32 motion) {
    gMotionBase = flPS2GetSystemBuffAdrs(motion);
    flFCVSetBaseAddress(gMotionBase);
}

/* How far bone b's own motion moves it from time t0 to time t1 (its matrices' translations).
   Both games. */
// src: MH1 0x00173BD0
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b) {
    f32 m0[16];
    f32 m1[16];
    f32 tmp[12];
    AnimTrack *track;

    flMotionSetBaseAddress(b->motion);
    track = (AnimTrack *)(b->track + (u32)gMotionBase);
    compute_node_matrix_at_time(track, b->bind[0], t0, tmp, m0, b->lastKey);
    compute_node_matrix_at_time(track, b->bind[0], t1, tmp, m1, b->lastKey);
    out[0] = m1[12] - m0[12];
    out[1] = m1[13] - m0[13];
    out[2] = m1[14] - m0[14];
    return 1;
}

/* Blends the pose of layer id of tree src into tree dst: dst's by weight a, src's by weight b.
   Both games. */
// src: MH1 0x00173CA0
s32 flBlendMotionEx(FlBone *dst, FlBone *src, u16 id, f32 a, f32 b) {
    flBlendMotionExSub(flFindGroupRoot(dst, id), flFindGroupRoot(src, id), a, b, id);
    return 1;
}

/* n = n * a + m * b over the nodes of layer id from n on (and m's matching ones): their scales
   and local matrices.
   Both games. */
// src: MH1 0x00173D20
s32 flBlendMotionExSub(FlBone *n, FlBone *m, f32 a, f32 b, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->cur[0][0] = n->cur[0][0] * a + m->cur[0][0] * b;
        n->cur[0][1] = n->cur[0][1] * a + m->cur[0][1] * b;
        n->cur[0][2] = n->cur[0][2] * a + m->cur[0][2] * b;
        flmatBlend(n->local[0], n->local[0], m->local[0], a, b);
        if (n->child != NULL) {
            m = m->child;
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        m = m->next;
        n = n->next;
        goto top;
    }
    while (n != root) {
        while (n->next != NULL) {
            n = n->next;
            m = m->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
        m = m->parent;
    }
    return 1;
}

/* Takes the motions off all of root's tree.
   Both games. */
s32 clear_motion_links_over_node_tree(FlBone *n) {
    FlBone *root = n;

top:
    n->motion = 0;
    n->track = 0;
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return 1;
}

/* Takes the motions off layer id of root's tree.
   Both games. */
s32 find_and_clear_animation_track_links(FlBone *root, u16 id) {
    FlBone *n = flFindGroupRoot(root, id);

    if (n != NULL) {
        clear_anim_links_in_subtree(n, id);
    }
    return 1;
}

/* Takes the motion off the nodes of layer id from root on (descending only into those).
   Both games. */
s32 clear_anim_links_in_subtree(FlBone *n, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->motion = 0;
        n->track = 0;
        if (n->child != NULL) {
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
    }
    return 1;
}

/* Puts motion on root's nodes in layer id.
   Both games. */
// src: MH1 0x001740F0
s32 flSetMotionEx(FlBone *root, s32 motion, u16 id) {
    u32 *data;
    FlBone *n;
    AnimMotion *m;

    gMotionBase = m = flPS2GetSystemBuffAdrs(motion);
    data = (u32 *)(m->tracks + (u32)gMotionBase);
    gCurrentMotionHandle = motion;
    n = flFindGroupRoot(root, id);
    if (n != NULL) {
        flSetMotionExSub(n, data, id);
    }
    return 1;
}

/* Gives the nodes of layer id from root on (descending only into those) the current motion and
   its tracks, in order.
   Both games. */
// src: MH1 0x00174170
s32 flSetMotionExSub(FlBone *n, u32 *data, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        n->motion = gCurrentMotionHandle;
        n->track = *data++;
        if (n->child != NULL) {
            n = n->child;
            goto top;
        }
    }
    if (n->next != NULL && n != root) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        while (n->next != NULL) {
            n = n->next;
            if (n->layer == id) {
                goto top;
            }
        }
        n = n->parent;
    }
    return 1;
}

/* flFindGroupRoot: Capcom's low-level library, find group root.
   The first node in layer id under root (depth first), or NULL.
   Both games. */
// src: MH1 0x00174210
FlBone *flFindGroupRoot(FlBone *n, u16 id) {
    FlBone *root = n;

top:
    if (n->layer == id) {
        return n;
    }
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return NULL;
}

/* flGetMotionSetTime: Capcom's low-level library, get motion set time.
   A motion's length in frames.
   Both games. */
// src: MH1 0x00174290
f32 flGetMotionSetTime(s32 motion) {
    return flPS2GetSystemBuffAdrs(motion)->length;
}

/* A motion's unkC (and 1), or 0 when it has none.
   Both games. */
// src: MH1 0x001742B0
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out) {
    AnimMotion *m = flPS2GetSystemBuffAdrs(motion);

    if (m->flags & 0x8000) {
        *out = m->unkC;
        return 1;
    }
    *out = 0.0f;
    return 0;
}

/* Poses root's layer id at frame.
   Both games. */
// src: MH1 0x00174550
s32 flPlayMotionExSI(FlBone *root, u16 id, f32 frame) {
    FlBone *b = flFindGroupRoot(root, id);

    pose_layer_bones_at_frame(frame, b, id);
    return 1;
}

/* Poses the bones of layer id from b on (its later siblings and their children too) from their motions at frame.
   Both games. */
s32 pose_layer_bones_at_frame(f32 frame, FlBone *b, u16 id) {
    s32 i;

    flMotionSetBaseAddress(b->motion);
    if (b->layer == id) {
        for (i = 0; i < 10; i++) {
            (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
        }
        if (b->motion != 0) {
            flGetFcurveValue((AnimTrack *)(b->track + (u32)gMotionBase), b->bind[0], b->cur[0], frame,
                             b->lastKey);
        }
        flGetMatrixWithoutScale(b->local[0], b->cur[0]);
        if (b->child != NULL) {
            pose_layer_bones_at_frame(frame, b->child, id);
        }
    }
    if (b->next != NULL) {
        pose_layer_bones_at_frame(frame, b->next, id);
    }
    return 1;
}

/* Poses b's whole tree at frame.
   Both games. */
s32 sample_whole_node_tree_tail_adapter(FlBone *b, f32 frame) {
    return pose_all_bones_at_frame(b, frame);
}

/* Poses layer id of root's tree at frame.
   Both games. */
s32 Anim_PoseLayer(FlBone *root, u16 id, f32 frame) {
    return flPlayMotionExSI(root, id, frame);
}

/* The matrix m of a node at time: v gets its scale, rotation and translation (the bind pose's,
   bind, with the channels track animates); last keeps each channel's last key.
   Both games. */
s32 compute_node_matrix_at_time(AnimTrack *t, f32 *bind, f32 time, f32 *v, f32 *m, u16 *last) {
    u16 k2;
    u8 *c;
    u8 k;
    f32 *p;
    s32 i;
    s32 j;
    u8 *c2;

    for (i = 0; i < 10; i++) {
        v[i] = bind[i];
    }
    if (t != NULL) {
        switch (t->flags & 0xF000) {
        case 0x1000:
            c = (u8 *)(t->keys + (u32)gMotionBase);
            for (i = 0; i < t->n; i++, c += 8) {
                k = c[1];
                v[k] = flFCVGetValue2(time, c, &last[k]);
            }
            break;
        case 0x2000:
            c2 = (u8 *)(t->keys + (u32)gMotionBase);
            for (j = 0; j < t->n; j++, c2 += 8) {
                k2 = c2[1];
                p = &v[k2];
                *p = flFCVGetValue2(time, c2, &last[k2]);
                switch (k2) {
                case 3:
                case 4:
                case 5:
                    *p = *p * gFixedAngleToRadian;
                    break;
                default:
                    *p = *p / 16.0f;
                    break;
                }
            }
            break;
        }
    }
    flmatMakeScale(m, v[0], v[1], v[2]);
    flmatRotXYZ33(m, v[3], v[4], v[5]);
    m[12] = v[6];
    m[13] = v[7];
    m[14] = v[8];
    return 1;
}

/* Poses b's whole tree (every bone, from its motion) at frame: pose_layer_bones_at_frame without the layer test.
   Both games. */
s32 pose_all_bones_at_frame(FlBone *b, f32 frame) {
    s32 i;

    for (i = 0; i < 10; i++) {
        (&b->cur[0][0])[i] = (&b->bind[0][0])[i];
    }
    if (b->motion != 0) {
        flMotionSetBaseAddress(b->motion);
        flGetFcurveValue((AnimTrack *)(b->track + (u32)gMotionBase), b->bind[0], b->cur[0], frame,
                         b->lastKey);
    }
    flGetMatrixWithoutScale(b->local[0], b->cur[0]);
    if (b->child != NULL) {
        pose_all_bones_at_frame(b->child, frame);
    }
    if (b->next != NULL) {
        pose_all_bones_at_frame(b->next, frame);
    }
    return 1;
}

/* Puts motion on every node of root's tree, whatever its layer.
   Both games. */
s32 bind_motion_offsets_to_nodes(FlBone *root, s32 motion) {
    u32 *data;
    AnimMotion *m;

    gMotionBase = m = flPS2GetSystemBuffAdrs(motion);
    data = (u32 *)(m->tracks + (u32)gMotionBase);
    gCurrentMotionHandle = motion;
    bind_sequential_motion_offsets(root, data);
    return 1;
}

/* Gives every node from root on the current motion and its tracks, in order (flSetMotionExSub without the
   layer test).
   Both games. */
s32 bind_sequential_motion_offsets(FlBone *n, u32 *data) {
    FlBone *root = n;

top:
    n->track = *data++;
    n->motion = gCurrentMotionHandle;
    if (n->child != NULL) {
        n = n->child;
        goto top;
    }
    if (n->next != NULL) {
        n = n->next;
        goto top;
    }
    while (n != root) {
        if (n->next != NULL) {
            n = n->next;
            goto top;
        }
        n = n->parent;
    }
    return 1;
}
