// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > effects > pool > pool_4_f2.c */
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_00620530(Obj250L *p);
extern u8 func_00343030[];

/* Creates a render work for a child effect with its own offset and an optional parent matrix; a resource without a
   track header is dropped again. */
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(id)) != NULL) {
        select_render_work_resource_variant_candidate(p, id, variant);
        if ((u16)p->unk206 < 0xFF) {
            resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
            p->update = update;
            p->unk4 = 0;
            p->draw = func_00343030;
            *(Vec3 *)p->ofs = *(Vec3 *)ofs;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->unk50, m);
                p->mtx = &p->unk50;
            }
            p->flags = flags | 0xA000;
            initialize_render_work_child_matrix_records_candidate(p, def[0], def[1], mask);
            return p;
        }
        func_00620530(p);
        p = NULL;
    }
    return p;
}
