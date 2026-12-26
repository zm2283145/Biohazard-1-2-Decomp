/* BOTH GAMES | include > game_effects_pool_decls.h */
#ifndef GAME_EFFECTS_POOL_DECLS_H
#define GAME_EFFECTS_POOL_DECLS_H

#include "common.h"
#include "rwork.h"
#include "effect.h"

s32 Effect_Free(Obj250L *p);
void Effect_FreePart(s8 *part);
void Effect_QueueBothLists(void);
Obj250L * Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void Effect_SpawnWithOwner(void *owner, void *update, s32 b, u8 list);

s32 DrawCb_AddByDepth(void *fn, void *arg, s32 depth);
extern RenderWork *D_24AF94;
extern char D_0070B570[];   /* the warning */
extern Obj250L D_003CE5B0[168]; /* the effects */
extern Obj250L D_003E67E0;      /* the last of them */
extern u8 D_00343330[];         /* (SUBMAIN.BIN) draws one effect */

extern void (*jtbl_007179C8[])(Obj250L *e); /* File 2: func_0055FC40's steps */

extern f32 D_002491B0; /* File 2: 0.2, in main's small data */

extern void (*jtbl_00717CE8[])(Obj250L *e); /* File 2: func_00563720's steps */
extern f32 D_00239D20;
extern f32 D_002491C0; /* File 2: 0.05, in main's small data */

#endif
