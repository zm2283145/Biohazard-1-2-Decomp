/* BOTH GAMES | engine > drawing > pool.c */
/* Free lists the game rebuilds every frame: the draw callbacks, sorted by depth, and the id stack they come from. */
#include "common.h"
#include "sce.h"
#include "drawcb.h"
#include "camera.h"
#include "vu0.h"

void plplInit(s32 count, u32 *items);   /* ordering_table.c */

extern u32 gDrawCallbackBuckets[0xA0];
extern u8 D_0023BB7C;
extern u16 *gCallbackIdTop;          /* top of the id stack */
extern DrawCb gDrawCallbackPool[0x100]; /* the callbacks; the id stack grows down from here */
extern s16 gCallbackIdCount;           /* ids on the stack */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern u16 gCallbackIdsEnd[];          /* the US and PAL games keep other variables between the ids and the pool */
#else
#define gCallbackIdsEnd ((u16 *)gDrawCallbackPool)
#endif

extern s32 D_0023BB30;           /* per-frame callbacks registered */
extern void (*D_0029B0D0[])(void);
extern s16 D_0023BB74;
u32 plplNext(u32 *list);  /* ordering_table.c */
void plplAdd(u32 *item, u32 *list);  /* ordering_table.c */
extern f32 D_00239CD0;
DrawCb *DrawCb_Take(void);
void DrawCb_Return(void);
void DrawCb_InsertByDistance(DrawCb *e, u32 *head);

typedef struct {
    f32 v[4];
} F4;

#ifdef VERSION_F2
u32 kTinyX[4] = {
    0x38D1B717U, 0x3DCCCCCDU, 0x3F666666U, 0x4195999AU,
};
#endif

/* DrawCb_Init: draw callback, set up.
   Fills the free list of 0x100 callback ids (from 0xFF down) and starts the pool.
   Both games. */
void DrawCb_Init(void) {
    s32 id;
    s32 i;

    plplInit(0xA0, gDrawCallbackBuckets);
    D_0023BB7C = 1;
    gCallbackIdTop = gCallbackIdsEnd;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--gCallbackIdTop = id;
    }
    gCallbackIdCount = 0x100;
}

/* DrawCb_ResetAndRun: draw callback, reset and run.
   Resets the callback pool, then runs every registered render callback.
   Both games. */
void DrawCb_ResetAndRun(void) {
    void (**cb)(void);
    s32 n;

    DrawCb_Init();
    n = D_0023BB30;
    cb = D_0029B0D0;
    while (n != 0) {
        (*cb)();
        n--;
        cb++;
    }
}

/* DrawCb_Reset: draw callback, reset.
   Fills the free list of callback ids as DrawCb_Init does, and clears the callbacks.
   @bug: it clears the first callback 256 times and leaves the other 255 as they were.
   Both games. */
void DrawCb_Reset(void) {
    s32 i;
    u16 id;

    for (i = 0; i < 256; i++) {
        memset(gDrawCallbackPool, 0, sizeof(DrawCb));
    }
    gCallbackIdTop = gCallbackIdsEnd;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--gCallbackIdTop = id;
    }
    D_0023BB74 = 0;
    gCallbackIdCount = 0x100;
}

/* Depth-sorted draw callbacks: 0xA0 buckets threaded into one list (gDrawCallbackBuckets); an entry is
   linked in after its bucket (plplAdd), so walking the list visits them far to near. */

/* DrawCb_AddByDepth: draw callback, add by depth.
   Queues fn(arg) in bucket 0x9F - depth: depth, or -1 when depth is 0x100 or more or the pool is empty.
   @bug: depths 0xA0-0xFF pass the check and index before the buckets.
   Both games. */
s32 DrawCb_AddByDepth(void *fn, void *arg, s32 depth) {
    DrawCb *e;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    if (depth >= 0x100) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->depth = depth;
    e->pos[2] = D_00239CD0;
    plplAdd((u32 *)e, &gDrawCallbackBuckets[0x9F - depth]);
    return depth;
}

/* DrawCb_AddByDistance: draw callback, add by distance.
   Queues fn(arg) at distance dist (0 to 50000) from the camera. Returns its depth 0-128 (a share of 128 of the range),
   or -1 when dist is over 50000 or the pool is empty.
   @bug: a distance of exactly 50000 gives depth 128, so its bucket (127 - depth) is -1, the word before the buckets.
   Both games. */
s32 DrawCb_AddByDistance(void *fn, void *arg, f32 dist) {
    DrawCb *e;
    s32 far = 50000;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    if (!(dist <= (f32)far)) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->pos[2] = dist;
    e->depth = 128.0f * (dist / (f32)far);
    DrawCb_InsertByDistance(e, &gDrawCallbackBuckets[127 - e->depth]);
    return e->depth;
}

/* DrawCb_RunFrame: draw callback, run frame.
   Runs this frame's draw callbacks.
   Both games. */
void DrawCb_RunFrame(void) {
    u32 p = (u32)gDrawCallbackBuckets;

    for (;;) {
        p = plplNext(&p);
        if (p == 0) {
            break;
        }
        ((DrawCb *)p)->fn((DrawCb *)p);
    }
}

/* DrawCb_Take: draw callback, take.
   Takes a callback from the pool (cleared), NULL when none is left.
   Both games. */
DrawCb *DrawCb_Take(void) {
    DrawCb *e;
    u16 id;

    if (gCallbackIdCount == 0) {
        return NULL;
    }
    id = *gCallbackIdTop++;
    gCallbackIdCount--;
    e = &gDrawCallbackPool[id];
    memset(e, 0, sizeof(DrawCb));
    return e;
}

/* DrawCb_Return: draw callback, return.
   Gives back the callback just taken: it steps the id stack back, so only the latest take can be returned.
   Both games. */
void DrawCb_Return(void) {
    if (gCallbackIdCount < 0x100) {
        gCallbackIdTop--;
        gCallbackIdCount++;
    }
}

/* DrawCb_InsertByDistance: draw callback, insert by distance.
   Links e into the list at head, before the first entry that is nearer than it or as near (the list runs far to
   near).
   Both games. */
void DrawCb_InsertByDistance(DrawCb *e, u32 *head) {
    u32 t;
    DrawCb *n;

    for (;;) {
        t = *head;
        if (t == 0 || !(t & 1)) {
            *head = (u32)e | 1;
            e->next = t;
            return;
        }
        n = (DrawCb *)(t & ~1);
        if (n->pos[2] <= e->pos[2]) {
            *head = (u32)e | 1;
            e->next = t;
            return;
        }
        head = &n->next;
    }
}

/* DrawCb_AddByCameraDistance: draw callback, add by camera distance.
   Queues fn(arg) to be drawn back to front by the distance of pos from the camera (within 50000). Returns its depth
   0-128, or -1 when it is over 50000 away or the pool is empty.
   @bug: a distance of exactly 50000 gives depth 128 and a bucket of -1, as the by-distance queue above does.
   Both games. */
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos) {
    F4 d;
    f32 c[3];
    f32 p[3];
    DrawCb *e;
    s32 far = 50000;

    if ((e = DrawCb_Take()) == NULL) {
        return -1;
    }
    c[0] = gCamera.pos.x;
    c[1] = gCamera.pos.y;
    c[2] = gCamera.pos.z;
    p[0] = pos[0];
    p[1] = pos[1];
    p[2] = pos[2];
    d.v[2] = flvecCalcDistance(c, p);
    if (d.v[2] < 0.0f) {
        d.v[2] = 0.0f;
    }
    if (!(d.v[2] <= (f32)far)) {
        DrawCb_Return();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    *(F4 *)e->pos = d;
    e->depth = 128.0f * (d.v[2] / (f32)far);
    DrawCb_InsertByDistance(e, &gDrawCallbackBuckets[127 - e->depth]);
    return e->depth;
}

#ifndef VERSION_F2
f32 D_00239CD0 = 0.1f;
#endif
