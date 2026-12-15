/* BOTH GAMES | engine > sound > enemysnd.c */
/* The enemy sound bank: enemy.tq/enemy.tsb, then the sounds of up to four of the room's enemy
   types, one step a call. */
#include "common.h"
#include "options.h"

void *memset(void *p, s32 c, u32 n);
s32 sprintf(char *dst, const char *fmt, ...);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
u16 random_number(s32 n);
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2);
void flSndJointInit(u8 *seqs, u8 *waves);
void flSndJointSet(u8 *snd);

extern s8 D_0023BB48[5];    /* [0]: the step */
extern char D_00231ED8[];   /* "%senemy.tq" */
extern char D_00231EF0[];   /* "data\\rom\\sound\\ps2\\snd\\" */
extern char D_00231F08[];   /* "%senemy.tsb" */
extern char D_00231F18[];   /* "%s%s" */
extern char *D_00358254[];  /* by type (from 0x3A) */
extern char *D_0035831C[];  /* by type */
extern char *D_00358324[];  /* type 3: one of two */
extern char *D_0035832C[];  /* type 4 */
extern char *D_00358334[];  /* type 2 */

/* Clears the enemy sound state table. */
void clear_enemy_sound_state(void) {
    memset(D_0023BB48, 0, sizeof(D_0023BB48));
}

/* Loads the sounds of the enemy types in types (four at most, 0 for none), one step a call: the common bank first.
   Returns 0 while there is more to do, 1 when done, -1 when a file is missing or there are no types. */
s32 load_enemy_sounds_step(u8 *types) {
    char name[0x100];
    s32 tsbSize;
    u32 type;
    s32 r = 0;
    char *p;
    s32 tqSize;
    u8 *buf;

    switch (D_0023BB48[0]) {
    case 0:
        if (types[0] == 0) {
            return -1;
        }
        flSndJointInit((u8 *)((u32)((u8 *)D_00306590.unk4C + 0x80000) + 0x3F & ~0x3F),
                       (u8 *)((u32)((u8 *)D_00306590.unk4C + 0xC0000) + 0x3F & ~0x3F));
        sprintf(name, D_00231ED8, D_00231EF0);
        buf = (u8 *)((u32)((u8 *)D_00306590.unk4C + 0x4000) + 0x3F & ~0x3F);
        p = name;
        tqSize = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (tqSize <= 0) {
            return -1;
        }
        sprintf(p, D_00231F08, D_00231EF0);
        tsbSize = gfx_decode_image_dispatch(p, buf + tqSize, 1, 0);
        if (tsbSize <= 0) {
            return -1;
        }
        stage_enemy_sound_bank_data(buf, tqSize, tsbSize);
        D_0023BB48[0]++;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        type = types[D_0023BB48[0] - 1];
        if (type == 0) {
            D_0023BB48[0]++;
            break;
        }
        if (type >= 0x3A) {
            sprintf(name, D_00231F18, D_00231EF0, D_00358254[type]);
        } else if (type == 2) {
            sprintf(name, D_00231F18, D_00231EF0, D_00358334[random_number(1) & 1]);
        } else if (type == 3) {
            sprintf(name, D_00231F18, D_00231EF0, D_00358324[random_number(1) & 1]);
        } else if (type == 4) {
            sprintf(name, D_00231F18, D_00231EF0, D_0035832C[random_number(1) & 1]);
        } else {
            sprintf(name, D_00231F18, D_00231EF0, D_0035831C[type]);
        }
        buf = (u8 *)D_00306590.unk4C + 0x4000;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            return -1;
        }
        flSndJointSet(buf);
        D_0023BB48[0]++;
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
