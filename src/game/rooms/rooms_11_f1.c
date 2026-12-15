/* FILE 1 ONLY | game > rooms > rooms_11_f1.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[4];
    s16 unk16;
} PlaceView;
u16 random_number(s32 n);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, s8 *seq);
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *pos, s32 to, s8 from);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s32 to, u8 *next);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s32 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s32 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer(u8 *rec, void *place);
void send_type3a_record_state_auxiliary_position_event_candidate(void *e, s32 to, s32 edge, s16 r);
void write_record40_and_optionally_send_type39_event_candidate(u8 *rec, u8 value);

extern Vec3 D_006FD788;
extern u32 D_0048AD90[];

void request_bank1_sound_at_pos(f32 *pos, s32 id);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void func_005436F0(void *task);

/* Steps a record's route to the next node for the target, samples the next route point into the place (first and
   then jittered endpoint), restarts its work timer and publishes the type 3A and 39 state events; returns 0 when no
   neighbour exists. */
s32 advance_record_route_segment(u8 *rec, PlaceView *place, s32 to, s8 *seq) {
    u8 edge;
    f32 pos[3];
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec[0x22], to, &edge) < 0) {
        return 0;
    }
    advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(rec, seq);
    a = seq[rec[0x40] + 1];
    from = rec[0x22];
    if (a < 0) {
        a = seq[0];
    }
    place->unk16 = sample_first_route_point_with_unrestricted_following_node_candidate(pos, to, from);
    if (place->unk16 >= 0) {
        place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, a, from);
        place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, to, a, from, (s8)place->unk10);
    }
    seed_record_route_work_timer(rec, place);
    send_type3a_record_state_auxiliary_position_event_candidate(rec, (u8)to, edge, random_number(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec[0x40]);
    return 1;
}

/* Task step: plays sound 8 of bank 1 at a fixed position and ends the task. */
void task_request_fixed_position_bank_one(void *task) {
    Vec3 p = D_006FD788;

    request_bank1_sound_at_pos(&p.x, 8);
    func_005436F0(task);
}

/* Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task. */
void task_wait_flag100000(void *task) {
    if (D_0048AD90[0] & 0x100000) {
        request_bank1_sound_no_owner(NULL, 0x20);
        func_005436F0(task);
    }
}
