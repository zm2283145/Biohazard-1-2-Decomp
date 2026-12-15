/* GAME.BIN, File 2: small actor and script-condition functions between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "gamedecl.h"
#include "options.h"

extern u8 D_24B144;
extern u8 D_24B148;
extern u8 D_00760631[];
extern s16 D_477700[][32];
extern u16 D_00475078[];
extern void (*D_0071ED30[])(ActorD *);

void func_005D9860(ActorD *a, s32 x, s32 y);
s32 func_006BBCB0(void);
s32 func_006BBD10(void);
void func_006290E0(ActorD *a, s32 act, s32 step);
void func_0062E1D0(ActorD *a);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
void flvecNormalize(f32 *v);
s32 func_0063E590(f32 *p);
void func_00631CE0(void);
f32 func_00341860(f32 x);

/* An object with a position at 0x30, and a list of them reached from an actor's link at 0x34. */
typedef struct Located {
    u8 pad0[0x30];
    Vec3 pos; /* 0x30 */
} Located;

typedef struct LocatedList {
    u8 pad0[0x820];
    Located *item[1]; /* 0x820 */
} LocatedList;

/* Does nothing for this kind of actor. */
void func_005C8A00(ActorD *a) {
    /* match: the one-case switch is what leaves the original's unused read of the kind byte. */
    switch (a->type) {
    case 0:
        return;
    }
}

/* Tests the current id (low 16 bits of the word func_006BBD10 returns) against the record; fails when there is none. */
s32 func_005CDD50(CondRecord *r) {
    s32 id = func_006BBD10();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)id == r->value;
        } else {
            ok = (u16)id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Same test on the high 16 bits of the word. */
s32 func_005CDC10(CondRecord *r) {
    s32 id = func_006BBD10();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)((u32)id >> 16) == r->value;
        } else {
            ok = (u16)((u32)id >> 16) != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Tests the value func_006BBCB0 returns against the record; fails when it is negative. */
s32 func_005CDC80(CondRecord *r) {
    s32 id = func_006BBCB0();
    s32 ok;

    if (id >= 0) {
        if (r->invert == 0) {
            ok = id == r->value;
        } else {
            ok = id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Calls func_005D9860 with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD. */
void func_005D9440(ActorD *a) {
    if (a->pos[2] < 3900) {
        func_005D9860(a, 2, 4);
    } else {
        func_005D9860(a, 1, 0xD);
    }
}

/* Reads the 4-bit value in bits 24 to 27 of the flags and, when the current room variant's table has a positive entry
   for it, returns the matching 2-bit field of a bitmask; 0 otherwise. */
s32 func_005F3370(u32 flags) {
    if (flags & 0x4000) {
        u32 n = ((flags >> 16) & 0xF00) >> 8;

        if (D_477700[D_00306590.unk1C][n] > 0) {
            return (D_00475078[0] >> (n * 2)) & 3;
        }
    }
    return 0;
}

/* Tells whether the point is within `range` of the actor on the ground plane (X and Z). */
s32 func_00615C30(f32 *a, f32 *b, f32 range) {
    f32 dx = a[0] - b[0];
    f32 dz = a[2] - b[2];

    /* match: the callee sign-extends the byte result. Callers test the returned word directly. */
    return (s8)(func_00341860(dx * dx + dz * dz) <= range);
}

/* Runs the actor's per-step handler (the table entry for its second action byte) unless flag 4 of its status is set. */
void func_006200B0(ActorD *a) {
    if (!(a->unkBBC.word & 4)) {
        func_00631CE0();
        D_0071ED30[a->act[1]](a);
    }
}

/* Raises two options flags when the actor's counter at 0xC28 is above `limit`: sets a byte to 2 and a second from the
   table row of the actor's byte at 0xC43. */
void func_00612870(ActorD *a, s16 limit) {
    if (a->unkC28 > limit) {
        D_24B144 = 2;
        D_24B148 = D_00760631[a->unkC43 * 0x60];
    }
}

/* Gets the yaw from the actor to the point and tells whether `range` reaches the yaw plus half of itself (16 bit). */
s32 func_00613CA0(ActorD *a, f32 *to, u32 range) {
    s16 ang[4];

    func_00346CD0(ang, a->pos, to);
    return range >= (u16)((u16)ang[1] + (u16)(range >> 1));
}

/* Picks the actor's next step: while its counter at 0x540 is positive, restarts action 1 or hands over to
   func_0062E1D0 by its second action byte; otherwise starts action 4, step 2. */
void func_0062E170(ActorD *a) {
    if (a->unk540 > 0) {
        if (a->act[1] == 1) {
            func_006290E0(a, 1, 0);
        } else {
            func_0062E1D0(a);
        }
    } else {
        func_006290E0(a, 4, 2);
    }
}

/* Copies the position of the object the actor's link lists at `idx` into `out`, or the actor's own position when it
   has no link or the list is empty. */
void func_00634EE0(ActorD *a, u8 idx, Vec3 *out) {
    LocatedList *list = a->unk34;
    Located **tbl = list->item;
    Vec3 *p;

    if (list == NULL) {
        p = (Vec3 *)a->pos;
    } else if (list->item[0] != NULL) {
        p = &tbl[idx]->pos;
    } else {
        p = (Vec3 *)a->pos;
    }
    *out = *p;
}
