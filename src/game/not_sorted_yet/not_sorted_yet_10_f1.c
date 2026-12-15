// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_10_f1.c */
/* File 1 game overlay: a pose effect launched in an arc at the selected actor. File 2's matched code, with File 1's offsets and ids. */
#include "effect.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 pad9[0x24 - 9];
    Thing *target;      /* 0x024 */
    void *owner;        /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} PoseFx;

extern f32 D_00239D5C;
extern f32 D_00239CCC;
extern f32 D_00476E08[];
void func_00346CD0(s16 *angle, f32 *from, f32 *to);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, u8 flag);
void func_00548520(void *owner, void *fx, s32 a, s32 b, s32 c);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void request_spatial_actor_sound_bank12(void *owner, s32 a, s32 b);
void add_rotated_local_velocity_to_pose_work_xyz(Obj250L *t);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

/* Launches a pose effect in an arc toward the selected actor (state 0), then moves it along the arc until it reaches
   the floor (state 1): there it makes a sound, emits four landing children and ends. */
void launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
    case 0:
        e->state++;
        e->vel[0] = 0;
        e->vel[1] = 15.0f;
        e->vel[2] = -9.0f;
        e->acc[0] = 0;
        e->acc[1] = D_00239D5C;
        e->acc[2] = D_00239CCC;
        func_00346CD0(angle, D_00476E08, e->pos);
        e->rot[1] = angle[1];
        e->rot[0] = 0;
        e->rot[2] = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((Thing *)e, 0x1B, 1);
        func_00548520(e->owner, e, 0, 0, 0);
        func_00548520(e->owner, e, 1, 0, 0);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz((Obj250L *)e);
        e->vel[1] += e->acc[1];
        e->vel[2] += e->acc[2];
        if (e->vel[2] > 0.0f) {
            e->vel[2] = 0.0f;
            e->acc[2] = 0.0f;
        }
        e->floor = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        if (e->pos[1] <= e->floor) {
            e->state++;
            e->pos[1] = e->floor;
            request_spatial_actor_sound_bank12(e->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                func_005524F0(e->target, e->mtx, e->pos, e->rot, 7, (u8)i);
            }
            e->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}
