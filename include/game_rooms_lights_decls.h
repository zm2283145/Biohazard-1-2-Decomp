/* BOTH GAMES | include > game_rooms_lights_decls.h */
#ifndef GAME_ROOMS_LIGHTS_DECLS_H
#define GAME_ROOMS_LIGHTS_DECLS_H

#include "common.h"

extern u8 D_003062A4[];
extern u8 D_003062B0[];
extern u8 D_007123A0[];
void * allocate_lighting_auxiliary_record(void *src, s32 b);
void clear_thirty_two_cutscene_light_start_end_record_pairs(void);
void Light_SpawnBlueAt(f32 *pos);
void Light_StepTwoFrameFlash();
void func_0067ED70(void);
u8 * func_00680880(void);
void LightKey_Interpolate(s8 i);
void route_global_light_publication(u8 g, u8 own);
void sample_position_sector(f32 *p);
void scan_sixty_four_auxiliary_lights(f32 *p, s32 group);
void select_cached_render_pipeline_mode(s32 mode);
void select_top_two_eligible_lights(f32 *p, s32 group);
void choose_actor_auxiliary_geometry(DrawObjFull *o);
extern s8 D_003062BE[];
extern u8 D_00306290[];
extern u8 D_0030629C[];
extern Vec3 D_006EC0D8; /* the light's direction before turning */
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);

#endif
