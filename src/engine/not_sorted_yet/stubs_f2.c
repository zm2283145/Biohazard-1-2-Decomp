/* FILE 2 ONLY | engine > not sorted yet > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"
#include "options.h"

extern s32 D_0021EC20[];
extern s32 D_0021EC40[];
extern s32 D_0021ED60[];
extern s32 D_0021ED80[];
extern s32 D_0021EDA0[];
extern s32 D_0021EDC0[];
extern s32 D_0021EDE0[];
extern s32 D_0021EE40[];
extern char **D_0021EE60[];     /* per language: the characters' names */
extern char **D_0021EE80[];     /* per language: the extras' names */
extern s32 D_0021EEA0[];
extern s32 D_0021EEC0[];
extern s32 D_0021EEE0[];
extern s32 D_0021EF00[];
extern s32 D_0021EF20[];
extern s32 D_0021EF40[];
extern s32 D_0021EF60[];
extern s32 D_0021EFA0[];
extern s32 D_0021EFC0[];
extern s32 D_0021EFE0[];
extern s32 D_0021F000[];
extern s32 D_0021F060[];
extern s32 gClays;
extern s32 D_00281E08[];
extern s32 f2_D_0021EE00[];
extern s32 f2_D_0021EE20[];
extern s32 f2_D_0021EF80[];
extern u8 D_00307FD0[];
s32 f2_func_001AD420();
s32 SdrSendReq();
s32 func_001AD1B0();
s32 boot_sequence_step();
void reset_front_end_counters();

/* Stores how many vertical blanks each frame waits for. */
void set_frame_wait(s32 x) {
    D_00281E08[0] = x;
}

/* Stores a value in a graphics state word. */
void func_001A0990(s32 x) {
    gClays = x;
}

/* Returns 1. */
s32 func_001A8A90(void) {
    return 1;
}

/* Returns 0. */
s32 func_001AC0A0(void) {
    return 0;
}

/* Empty function. */
void func_001AC0B0(void) {
}

/* Empty function. */
void func_001AC0C0(void) {
}

/* Empty function. */
void func_001AC0D0(void) {
}

/* Empty function. */
void func_001AC0E0(void) {
}

/* Empty function. */
void func_001AC0F0(void) {
}

/* Sends the queued sound commands to the driver (calls SdrSendReq). */
s32 func_001AC140(s32 arg0) {
    return SdrSendReq(arg0);
}

/* Calls func_001AD1B0 and returns its result. */
s32 func_001AC9C0(void) {
    return func_001AD1B0();
}

/* Clears byte 0xD of the options. */
void func_001AEDF0(void) {
    D_00306590.unkD = 0;
}

/* Empty function. */
void func_001AF180(void) {
}

/* Returns byte 0xB of the options. */
u8 func_001B0420(void) {
    return D_00306590.unkB;
}

/* Empty function. */
void func_001B3450(void) {
}

/* Empty function. */
void func_001B3800(void) {
}

/* Empty function. */
void func_001B3810(void) {
}

/* Returns 0. */
s32 func_001B3820(void) {
    return 0;
}

/* Empty function. */
void func_001B7A80(void) {
}

/* Calls File 2's stop_stream_channel with the same arguments. */
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

/* Empty function. */
void func_001BA950(void) {
}

/* Returns a boot state byte. */
u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

/* Calls reset_front_end_counters. */
void func_001BC1A0(void) {
    reset_front_end_counters();
}

/* Runs one step of the boot sequence. */
s32 func_001BC6C0(s32 arg0) {
    return boot_sequence_step(arg0);
}

/* Empty function. */
void func_001BFBE0(void) {
}

/* Returns the current language's entry of the table at 0x0021ED60. */
s32 func_001C1BC0(void) {
    return D_0021ED60[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021ED80. */
s32 func_001C1BE0(void) {
    return D_0021ED80[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EDA0. */
s32 func_001C1C00(void) {
    return D_0021EDA0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EDC0. */
s32 func_001C1C20(void) {
    return D_0021EDC0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EDE0. */
s32 func_001C1C40(void) {
    return D_0021EDE0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EE00. */
s32 func_001C1C60(void) {
    return f2_D_0021EE00[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EE20. */
s32 func_001C1C80(void) {
    return f2_D_0021EE20[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EE40. */
s32 func_001C1CA0(void) {
    return D_0021EE40[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EC20. */
s32 func_001C1CC0(void) {
    return D_0021EC20[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EC40. */
s32 func_001C1CE0(void) {
    return D_0021EC40[D_00306590.unk3D];
}

/* Returns the characters' names in the current language (the save summary shows the saved one). */
char **get_character_names(void) {
    return D_0021EE60[D_00306590.unk3D];
}

/* Returns the names of the extras a save can hold, in the current language (the save summary lists them). */
char **get_extra_names(void) {
    return D_0021EE80[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EEA0. */
s32 func_001C1D40(void) {
    return D_0021EEA0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EEC0. */
s32 func_001C1D60(void) {
    return D_0021EEC0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EEE0. */
s32 func_001C1D80(void) {
    return D_0021EEE0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EF00. */
s32 func_001C1DA0(void) {
    return D_0021EF00[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EF20. */
s32 func_001C1DC0(void) {
    return D_0021EF20[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EF40. */
s32 func_001C1DE0(void) {
    return D_0021EF40[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EF60. */
s32 func_001C1E00(void) {
    return D_0021EF60[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EF80. */
s32 func_001C1E20(void) {
    return f2_D_0021EF80[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EFA0. */
s32 func_001C1E40(void) {
    return D_0021EFA0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EFC0. */
s32 func_001C1E60(void) {
    return D_0021EFC0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021EFE0. */
s32 func_001C1E80(void) {
    return D_0021EFE0[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021F000. */
s32 func_001C1EA0(void) {
    return D_0021F000[D_00306590.unk3D];
}

/* Returns the current language's entry of the table at 0x0021F060. */
s32 func_001C1F20(void) {
    return D_0021F060[D_00306590.unk3D];
}

/* Returns 0. */
s32 func_001C50A0(void) {
    return 0;
}

/* Empty function. */
void func_001CCB60(void) {
}

/* Empty function. */
void func_001CCB70(void) {
}

/* Empty function. */
void CngExitSession(void) {
}

/* Empty function. */
void func_001D30E0(void) {
}
