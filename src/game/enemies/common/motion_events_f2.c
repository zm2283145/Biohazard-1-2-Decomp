/* FILE 2 ONLY | game > enemies > common > motion_events_f2.c */
#include "common.h"
/* Enemy_RunMotionEvents skips hidden enemies and types with no callback. */
#include "enemy_motion_events_f2.h"
#include "enemy_types.h"

EnemyMotionEvent D_00718320[66] = {
    [ENEMY_LICKER] = (EnemyMotionEvent)func_00625FE0,
    [ENEMY_ZOMBIE] = Zombie_PlayMotionEvents,
    [ENEMY_DOG] = (EnemyMotionEvent)func_00625620,
    [ENEMY_RAT] = dispatch_motion66_audio_with_520_duplicate_marker_candidate,
    [ENEMY_CROW] = (EnemyMotionEvent)request_sound_crossings_for_fourteen_primary_clip_ids_candidate,
    [ENEMY_GIANT_BEE] = (EnemyMotionEvent)func_006AC260,
    [ENEMY_GIANT_SPIDER] = (EnemyMotionEvent)dispatch_actor_6d_motion_primary_track_sound_crossings_candidate,
    [12] = (EnemyMotionEvent)func_00557F30,
    [13] = func_005DAAA0,
    [16] = (EnemyMotionEvent)func_00601050,
    [18] = (EnemyMotionEvent)func_0065BE00,
    [ENEMY_QUEEN_LEECH] = (EnemyMotionEvent)dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate,
    [ENEMY_REGIS_LICKER] = (EnemyMotionEvent)dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate,
    [ENEMY_ALPHA_HUNTER] = (EnemyMotionEvent)func_005E05A0,
    [ENEMY_GAMMA_HUNTER] = GammaHunter_PlayMotionEvents,
    [ENEMY_G_MUTANT] = (EnemyMotionEvent)func_0065B730,
    [30] = (EnemyMotionEvent)dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate,
    [32] = (EnemyMotionEvent)Enemy32_PlayMotionEvents,
    [33] = (EnemyMotionEvent)MotionEvents_00697BA0,
    [34] = Enemy_PlayWaitMotionSounds,
    [35] = func_0057A850,
    [ENEMY_SCISSORTAIL] = (EnemyMotionEvent)func_00631000,
    [41] = (EnemyMotionEvent)Enemy41_PlayMotionEvents,
    [ENEMY_THANATOS] = MotionEvents_006C5480,
    [44] = (EnemyMotionEvent)MotionEvents_007102B0,
    [45] = func_005DFD50,
    [48] = func_006F08A0,
    [49] = (EnemyMotionEvent)func_006F2810,
    [ENEMY_TENTACLE_TIP] = func_005EA8B0,
    [ENEMY_SEVERED_ARMS] = dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate,
    [64] = (EnemyMotionEvent)func_0065C450,
    [65] = (EnemyMotionEvent)func_00625620,
};
