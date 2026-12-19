// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > effects > pool > pool_reset_free_and_queue.c */
/* The pool of effects: emptying it, putting an effect back, and drawing its two lists. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"

extern Obj250L D_003CE5B0[168]; /* the effects */
extern Obj250L D_003E67E0;      /* the last of them */
extern Obj250L *D_0023BDC8;     /* the free list: its first */
extern Obj250L *D_0023BDC4;     /* its last */
extern Obj250L *gRenderWorkTail[2];  /* each list's last */
extern Obj250L *gRenderWorkHead[2];  /* each list's first */
extern u8 D_00343330[];         /* (SUBMAIN.BIN) draws one effect */

void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
s32 DrawCb_AddByDepth(void *fn, void *arg, s32 depth);
void Eff_QueueParts(Obj250L *o);
s32 Camera_IsPointOnScreen();
void Effect_QueuePictureDraw(Obj250L *o);

/* Empties the pool: links the 168 effects into the free list, clears both lists and frees the effect parts.
   Both games. */
void Effect_ResetPool(void) {
    s32 i;
    Obj250L *p;
    u8 *q;

    D_0023BDC8 = D_003CE5B0;
    D_0023BDC4 = &D_003E67E0;
    for (i = 0; i < 168; i++) {
        p = &D_003CE5B0[i];
        memset(p, 0, sizeof(Obj250L));
        if (i + 1 != 168) {
            p->prev = &D_003CE5B0[i + 1];
        }
    }
    for (i = 1; i >= 0; i--) {
        gRenderWorkHead[i] = NULL;
        gRenderWorkTail[i] = NULL;
        D_0023BDCC[i] = 0;
    }
    D_0023BDC0 = 168;
    Effect_FreeAllInList(0);
    Effect_FreeAllInList(1);
#ifdef VERSION_F2
    q = FIELD(&gOptions, u8 *, 0x90);
#else
    q = gOptions.unk84;
#endif
    D_0023BDBC = 256;
    /* @bug: 256 parts are counted as free, but the loop clears only as many as there are effects. */
    for (i = 0; i < 168; i++) {
        *q = 0;
        q += 0x70;
    }
}

/* Takes an effect out of its list and puts it last in the free list; always returns 1.
   Both games. */
s32 Effect_Free(Obj250L *p) {
    Obj250L *prev;
    Obj250L *next;

    p->visible = 0;
    p->active = 0;
    prev = p->prev;
    if (prev == NULL) {
        next = p->next;
        gRenderWorkHead[p->list] = next;
        if (next == NULL) {
            gRenderWorkTail[p->list] = NULL;
        } else {
            next->prev = NULL;
        }
    } else if (p->next == NULL) {
        gRenderWorkTail[p->list] = prev;
        prev->next = NULL;
    } else {
        prev->next = p->next;
        p->next->prev = p->prev;
    }
    D_0023BDCC[p->list]--;
    if (D_0023BDC4 != NULL) {
        D_0023BDC4->prev = p;
    } else {
        D_0023BDC8 = p;
    }
    p->prev = NULL;
    D_0023BDC4 = p;
    D_0023BDC0++;
    return 1;
}

/* Frees every effect of a list.
   Both games. */
void Effect_FreeAllInList(u8 list) {
    Obj250L *p;

    for (p = gRenderWorkHead[list]; p != NULL; p = p->next) {
        Effect_Free(p);
    }
    gRenderWorkHead[list] = NULL;
    gRenderWorkTail[list] = NULL;
    D_0023BDCC[list] = 0;
}

#pragma push
#pragma optimize_for_size off

/* Queues the visible effects of list 0 for drawing, by their distance from the camera; one with flag 0x2000 queues its
   parts instead, and one without flag 0x8000 is drawn its own way when it is in view. Effects whose owner is not drawn
   are left out.
   match: built for speed (-O4,p), so the addresses of v's elements stay in registers.
   File 1 only. */
void Effect_QueueList0(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = gRenderWorkHead[0]; o != NULL; o = o->next) {
        if ((o->owner != NULL && (u8)o->owner->drawn == 0) || o->active == 0 || o->visible == 0) {
            continue;
        }
        if (o->flags & 0x8000) {
            if (o->flags & 0x2000) {
                Eff_QueueParts(o);
            } else {
                if (o->mtx != NULL) {
                    flmatCopy(&m, o->mtx);
                    add_matrix_translation_xyz(&m, o->pos.x, o->pos.y, o->pos.z);
                    v[0] = m.m[3][0];
                    v[1] = m.m[3][1];
                    v[2] = m.m[3][2];
                } else {
                    v[0] = o->pos.x;
                    v[1] = o->pos.y;
                    v[2] = o->pos.z;
                }
                v[3] = 1.0f;
                DrawCb_AddByCameraDistance(D_00343330, o, v);
            }
        } else if (Camera_IsPointOnScreen(&o->pos) == 1) {
            Effect_QueuePictureDraw(o);
        }
    }
}

#pragma pop

#pragma push
#pragma optimize_for_size off

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_f2.c. */
/* Queues the visible effects of list 1 for drawing: by their distance from the camera, or in a fixed order with flag
   0x10000.
   match: built for speed, as above.
   File 1 only. */
void Effect_QueueList1(void) {
    Obj250L *o;
    f32 v[4];
    Mat44 m;

    for (o = gRenderWorkHead[1]; o != NULL; o = o->next) {
        if (o->active == 0 || o->visible == 0) {
            continue;
        }
        if (o->mtx != NULL) {
            flmatCopy(&m, o->mtx);
            add_matrix_translation_xyz(&m, o->pos.x, o->pos.y, o->pos.z);
            v[0] = m.m[3][0];
            v[1] = m.m[3][1];
            v[2] = m.m[3][2];
        } else {
            v[0] = o->pos.x;
            v[1] = o->pos.y;
            v[2] = o->pos.z;
        }
        v[3] = 1.0f;
        if (o->flags & 0x10000) {
            DrawCb_AddByDepth(D_00343330, o, NULL);
        } else {
            DrawCb_AddByCameraDistance(D_00343330, o, v);
        }
    }
}

#pragma pop

/* Queues both lists of effects for drawing.
   File 1 only. */
void Effect_QueueBothLists(void) {
    Effect_QueueList0();
    Effect_QueueList1();
}
