// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > controllers and keyboard > ps2PAD.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names. The rest of the donor's file is not part of the game: only its
   declarations are kept here, and most of them are not used. */
#include "capcom/ps2PAD.h"
#include "cri/common_11.h"
#include "capcom/mlPAD.h"
#include "capcom/flPADUSR.h"
#include "capcom/flps2etc.h"
#include "capcom/structs_3.h"

#include "capcom/libdbc.h"
#include "capcom/libpad2_2.h"
#include "capcom/libvib.h"

#include "capcom/math_3.h"

#define PI 3.14159275f

extern s32 MtapPort;
extern u32 ps2pad_hard_to_soft_ds2[16][2];

extern u32 ps2pad_hard_to_soft_dg[16][2];

extern u8 ps2pad_an_rm_map[12];
extern PS2PAD_CONFIG ps2PadShotConf_Basic;
extern u8 etclever_wrong_data[16];

extern u32 ps2pad_hard_to_soft[2][16][2];
extern __int128 pad_dma_buf[2][16];

extern TARPAD tarpad_root[2];
extern PS2Slot ps2slot[2];
extern PS2PAD_CONFIG ps2pad_config[2];
extern PS2PAD_STATE ps2pad_state[2];
extern PS2PAD_STATE ps2pad_backup[2];
extern PS2PAD_STATE ps2pad_clear;
extern u8 flPadFixedAnalogSelectSwitch[2];
extern u8 flPadFASS[2];
extern s32 MtapSlotMax;

s32 PADRead_for_PS2(s32 i);
void update_pad_stick_dir(PAD_STICK* st, s16 depth);
u8 lever_analog_to_digital(PAD_STICK* st);
void PADReadSub(s32 i);
s32 flPADShockSet(s32 pad_id, u32 level, u32 time);
s32 PADDeviceInit();
void ps2PADWorkClear();
void PADPortOpen(s32 port, s32 slot, PS2Slot* adrs);
void PADDeviceDestroy();

s32 flPS2PADModuleInit();

s32 tarPADInit();

void tarPADDestroy();

void flPADConfigSetACRtoXX(s32 padnum, s16 a, s16 b, s16 c);

void tarPADRead();

void ps2PADWorkClear();

s32 PADRead_for_PS2(s32 i);

void update_pad_stick_dir(PAD_STICK* st, s16 depth);

u8 lever_analog_to_digital(PAD_STICK* st);

s32 PADDeviceInit();

void PADPortOpen(s32 port, s32 slot, PS2Slot* adrs);

void PADDeviceDestroy();

void PADReadSub(s32 i);


/* flPADShockSet: Capcom's low-level library, controller shock set.
   Starts or stops the rumble of pad pad_id: level 0 to 7 is the strength, time the number of frames; time 0 stops it.
   @bug: `ps2slot[pad_id].vprofile = 3` is an assignment inside the if, so the pad's vibration profile is overwritten
   with 3 on every call and the else branch (profile 2) never runs.
   Both games. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/ps2PAD.c flPADShockSet
s32 flPADShockSet(s32 pad_id, u32 level, u32 time) {
    s32 vib_data_size;
    u8 vib_data[2];
    u8 profile;
    u8 big;
    u8 small;

    if (ps2slot[pad_id].vprofile == 0) {
        return 0;
    }

    ps2slot[pad_id].vib_timer = time;

    if (time == 0) {
        if ((ps2slot[pad_id].vprofile = 3) != 0) {
            profile = 3;
            vib_data_size = 2;
            vib_data[0] = 0;
            vib_data[1] = 0;
        } else {
            profile = 2;
            vib_data_size = 1;
            vib_data[0] = 0;
        }
    } else {
        level &= 7;
        small = 1;
        big = (level << 5) | 0xF;

        if ((ps2slot[pad_id].vprofile = 3) != 0) {
            profile = 3;
            vib_data_size = 2;
            vib_data[0] = ((big & 0x7F) << 1) | (small & 1);
            vib_data[1] = (big & 0x80) >> 7;
        } else {
            profile = 2;
            vib_data_size = 1;
            vib_data[0] = big;
        }
    }

    sceVibSetActParam(ps2slot[pad_id].socket_id, 1, &profile, vib_data_size, vib_data);
    return 1;
}
