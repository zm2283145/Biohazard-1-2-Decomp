/* FILE 2 ONLY | game > rooms > rooms_11_f2.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "job.h"
#include "options.h"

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

extern u8 D_0048BF50[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(Job *j);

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
        place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, to, a, from,
                                                                                         (s8)place->unk10);
    }
    seed_record_route_work_timer(rec, place);
    send_type3a_record_state_auxiliary_position_event_candidate(rec, (u8)to, edge, random_number(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec[0x40]);
    return 1;
}

/* Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a
   partner also has to be in room unk22); otherwise clears its two player flags and ends. */
void func_00714370(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->unk1E2 == D_00306590.unk22) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}
