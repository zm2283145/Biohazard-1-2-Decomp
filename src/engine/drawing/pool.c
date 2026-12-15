/* BOTH GAMES | engine > drawing > pool.c */
/* Free lists the game rebuilds every frame: the draw callbacks, sorted by depth, and the id stack they come from. */
#include "common.h"
#include "sce.h"
#include "drawcb.h"
#include "camera.h"
#include "vu0.h"

void plplInit(s32 count, u32 *items);   /* ordering_table.c */

extern u32 D_002FAAE0[0xA0];
extern u8 D_0023BB7C;
extern u16 *D_0023BB70;          /* top of the id stack */
extern DrawCb D_002F8AE0[0x100]; /* the callbacks; the id stack grows down from here */
extern s16 D_0023BB78;           /* ids on the stack */

extern s32 D_0023BB30;           /* per-frame callbacks registered */
extern void (*D_0029B0D0[])(void);
extern s16 D_0023BB74;
u32 plplNext(u32 *list);  /* ordering_table.c */
void plplAdd(u32 *item, u32 *list);  /* ordering_table.c */
extern f32 D_00239CD0;
DrawCb *take_callback_from_pool(void);
void return_callback_to_pool(void);
void insert_callback_by_distance(DrawCb *e, u32 *head);

typedef struct {
    f32 v[4];
} F4;

/* Fills the free list of 0x100 callback ids (from 0xFF down) and starts the pool. */
void func_001B1360(void) {
    s32 id;
    s32 i;

    plplInit(0xA0, D_002FAAE0);
    D_0023BB7C = 1;
    D_0023BB70 = (u16 *)D_002F8AE0;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--D_0023BB70 = id;
    }
    D_0023BB78 = 0x100;
}

/* Resets the callback pool, then runs every registered render callback. */
void reset_render_work_run_callbacks(void) {
    void (**cb)(void);
    s32 n;

    func_001B1360();
    n = D_0023BB30;
    cb = D_0029B0D0;
    while (n != 0) {
        (*cb)();
        n--;
        cb++;
    }
}

/* Fills the free list of callback ids as func_001B1360 does, and clears the callbacks.
   @bug: it clears the first callback 256 times and leaves the other 255 as they were. */
void func_001B13D0(void) {
    s32 i;
    u16 id;

    for (i = 0; i < 256; i++) {
        memset(D_002F8AE0, 0, sizeof(DrawCb));
    }
    D_0023BB70 = (u16 *)D_002F8AE0;
    for (id = 255, i = 0; i < 256; i++, id--) {
        *--D_0023BB70 = id;
    }
    D_0023BB74 = 0;
    D_0023BB78 = 0x100;
}

/* Depth-sorted draw callbacks: 0xA0 buckets threaded into one list (D_002FAAE0); an entry is
   linked in after its bucket (plplAdd), so walking the list visits them far to near. */

/* Queues fn(arg) in bucket 0x9F - depth: depth, or -1 when depth is 0x100 or more or the pool is empty.
   @bug: depths 0xA0-0xFF pass the check and index before the buckets. */
s32 enqueue_callback_work_by_explicit_order(void *fn, void *arg, s32 depth) {
    DrawCb *e;

    if ((e = take_callback_from_pool()) == NULL) {
        return -1;
    }
    if (depth >= 0x100) {
        return_callback_to_pool();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->depth = depth;
    e->pos[2] = D_00239CD0;
    plplAdd((u32 *)e, &D_002FAAE0[0x9F - depth]);
    return depth;
}

/* Queues fn(arg) at distance dist (0 to 50000) from the camera: its bucket, or -1. */
s32 enqueue_callback_by_distance(void *fn, void *arg, f32 dist) {
    DrawCb *e;
    s32 far = 50000;

    if ((e = take_callback_from_pool()) == NULL) {
        return -1;
    }
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    if (!(dist <= (f32)far)) {
        return_callback_to_pool();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    e->pos[2] = dist;
    e->depth = 128.0f * (dist / (f32)far);
    insert_callback_by_distance(e, &D_002FAAE0[127 - e->depth]);
    return e->depth;
}

/* Runs this frame's draw callbacks. */
void drain_ordering_table_callback_work(void) {
    u32 p = (u32)D_002FAAE0;

    for (;;) {
        p = plplNext(&p);
        if (p == 0) {
            break;
        }
        ((DrawCb *)p)->fn((DrawCb *)p);
    }
}

/* Takes a callback from the pool (cleared), NULL when none is left. */
DrawCb *take_callback_from_pool(void) {
    DrawCb *e;
    u16 id;

    if (D_0023BB78 == 0) {
        return NULL;
    }
    id = *D_0023BB70++;
    D_0023BB78--;
    e = &D_002F8AE0[id];
    memset(e, 0, sizeof(DrawCb));
    return e;
}

/* Gives back the one just taken. */
void return_callback_to_pool(void) {
    if (D_0023BB78 < 0x100) {
        D_0023BB70--;
        D_0023BB78++;
    }
}

/* Links e into the list at head, before the first farther-or-equal one. */
void insert_callback_by_distance(DrawCb *e, u32 *head) {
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

/* Queues fn(arg) to be drawn back to front by the distance of pos from the camera (within
   50000): its bucket, or -1. */
s32 enqueue_callback_work_by_camera_distance(void *fn, void *arg, f32 *pos) {
    F4 d;
    f32 c[3];
    f32 p[3];
    DrawCb *e;
    s32 far = 50000;

    if ((e = take_callback_from_pool()) == NULL) {
        return -1;
    }
    c[0] = D_00306320.pos.x;
    c[1] = D_00306320.pos.y;
    c[2] = D_00306320.pos.z;
    p[0] = pos[0];
    p[1] = pos[1];
    p[2] = pos[2];
    d.v[2] = flvecCalcDistance(c, p);
    if (d.v[2] < 0.0f) {
        d.v[2] = 0.0f;
    }
    if (!(d.v[2] <= (f32)far)) {
        return_callback_to_pool();
        return -1;
    }
    e->fn = (void (*)(DrawCb *))fn;
    e->arg = arg;
    *(F4 *)e->pos = d;
    e->depth = 128.0f * (d.v[2] / (f32)far);
    insert_callback_by_distance(e, &D_002FAAE0[127 - e->depth]);
    return e->depth;
}
