#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > avatar_scene_f1_decls.h */
#ifndef AVATAR_SCENE_F1_DECLS_H
#define AVATAR_SCENE_F1_DECLS_H

#include "common.h"

extern Vec3 D_005DE368;
extern char D_005F2800[];
extern char D_005F2808[];
void func_34AAE0(void);
void load_avatar_model_resources(u8 *w);
void load_mp80_motion_table(u8 *w);
extern char D_005ED840[]; /* "%sPL\\HP%02d.NBD" */
extern char D_005ED850[]; /* "COMMON\\" */
extern char D_005ED860[]; /* "%sNPC\\N%02d.NBD" */
extern char D_005ED870[]; /* "%sNPC\\N%d.NBD" */
extern char D_005ED880[]; /* "%sPL\\P%02d_%02d.NBD" */
extern char D_005ED8A0[]; /* "%sPL\\EP%02d_%02d.NBD" */
extern u32 D_00306500[];
extern u32 D_00306508[];
void Avatar_StartMotionTrack(u8 *avatar, u8 *motion, u16 track, f32 frame, s32 layer, f32 blend);
void play_actor_sound_unless_dialog();
s16 func_00346C50(const f32 *a, const f32 *b);
extern f32 gCameraTarget[];
extern u16 D_005D61C0[][2];
void latch_anim_target_frame_cross(u8 *o, f32 a);
void set_avatar_action(s8 *w, s32 kind);
void stop_music(void);
void fade_screen_in(s32 a, s32 b);
void fade_screen_out(s32 a, s32 b);
extern s32 D_003065F4[];
extern u8 gAvatarMotions[][0x1F44]; /* per avatar slot: its motion rows */
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
extern f32 gCameraPos[], D_0030633C[], D_00306340[], gCameraTarget[], D_00306348[], D_0030634C[];
extern f32 D_00306350[], D_00306354[], D_00306358[];
extern f32 D_00306368[], D_0030636C[], D_00306370[], D_00306374[], D_00306378[], D_00306380[];
typedef struct {
s32 type;
s32 count;
s32 offset;
} NetSceneFogHead;
typedef struct {
u8 pad0[0x80];
u32 buttons;
} DebugCameraPad;
typedef struct { char *text; s16 frames; s16 last; } LobbyTextLine;
typedef struct { u8 pad0[8]; f32 *unk8; s32 unkC; LobbyTextLine **unk10; } LobbyTextSet; /* unk8: the scene's points */
extern NetSceneFogHead *gOptionsWorkMemory[];
extern DebugCameraPad *gPadInputPorts;
extern LobbyTextSet *D_0062EAF8[];

u16 func_005469A0(const f32 *a, const f32 *b);
void request_avatar_hold(s32 a);
void change_avatar_anim(u8 *o, s32 mot, f32 a, f32 b);
f32 distance_between_points_ignoring_y(f32 *a, f32 *b);
void Avatar_WalkToPlace();

#endif

#else
/* BOTH GAMES | include > avatar_scene_f1_decls.h */
#ifndef AVATAR_SCENE_F1_DECLS_H
#define AVATAR_SCENE_F1_DECLS_H

#include "common.h"

extern Vec3 D_005DE368;
extern char D_005F2800[];
extern char D_005F2808[];
void func_34AAE0(void);
void load_avatar_model_resources(u8 *w);
void load_mp80_motion_table(u8 *w);
extern char D_005ED840[]; /* "%sPL\\HP%02d.NBD" */
extern char D_005ED850[]; /* "COMMON\\" */
extern char D_005ED860[]; /* "%sNPC\\N%02d.NBD" */
extern char D_005ED870[]; /* "%sNPC\\N%d.NBD" */
extern char D_005ED880[]; /* "%sPL\\P%02d_%02d.NBD" */
extern char D_005ED8A0[]; /* "%sPL\\EP%02d_%02d.NBD" */
extern u32 D_00306500[];
extern u32 D_00306508[];
void Avatar_StartMotionTrack(u8 *avatar, u8 *motion, u16 track, f32 frame, s32 layer, f32 blend);
void play_actor_sound_unless_dialog();
s16 func_00346C50(const f32 *a, const f32 *b);
extern f32 gCameraTarget[];
extern u16 D_005D61C0[][2];
void latch_anim_target_frame_cross(u8 *o, f32 a);
void set_avatar_action(s8 *w, s32 kind);
void stop_music(void);
void fade_screen_in(s32 a, s32 b);
void fade_screen_out(s32 a, s32 b);
extern s32 gScreenWorkMem[];
extern u8 gAvatarMotions[][0x1F44]; /* per avatar slot: its motion rows */
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
extern f32 gCameraPos[], D_0030633C[], D_00306340[], gCameraTarget[], D_00306348[], D_0030634C[];
extern f32 D_00306350[], D_00306354[], D_00306358[];
extern f32 D_00306368[], D_0030636C[], D_00306370[], D_00306374[], D_00306378[], D_00306380[];
typedef struct {
s32 type;
s32 count;
s32 offset;
} NetSceneFogHead;
typedef struct {
u8 pad0[0x80];
u32 buttons;
} DebugCameraPad;
typedef struct { char *text; s16 frames; s16 last; } LobbyTextLine;
typedef struct { u8 pad0[8]; f32 *unk8; s32 unkC; LobbyTextLine **unk10; } LobbyTextSet; /* unk8: the scene's points */
extern NetSceneFogHead *gOptionsWorkMemory[];
extern DebugCameraPad *gPadInputPorts;
extern LobbyTextSet *D_0062EAF8[];

u16 func_005469A0(const f32 *a, const f32 *b);
void request_avatar_hold(s32 a);
void change_avatar_anim(u8 *o, s32 mot, f32 a, f32 b);
f32 distance_between_points_ignoring_y(f32 *a, f32 *b);
void Avatar_WalkToPlace();

#endif

#endif
