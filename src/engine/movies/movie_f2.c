/* FILE 2 ONLY | engine > movies > movie_f2.c */
/* SUBMAIN.BIN, File 2: its own movie starts, as File 1's start_movie_once (src/engine/movies/movie.c). */
#include "common.h"
#include "cri.h"
#include "game.h"

/* The player (movie.c's Movie), as far as these use it. */
typedef struct {
    MwPly *ply;
    u8 unk4[0x91 - 4];
    u8 unk91;           /* 0x91: held while the files are queued */
    u8 unk92[0x98 - 0x92];
} Movie;

extern Movie D_003209B0;
extern Movie *D_0024AEB0;       /* the player in use */
extern u8 D_003137DC[];         /* movie kind (File 1's D_003065CC) */
extern char D_0035F720[], D_0035F890[], D_0035F8A0[], D_0035F8B0[], D_0035F8C8[], D_0035F8E0[], D_0035F938[];

s32 lookup_sound_archive_name(const char *name);
s32 disabled_feature_query_zero(s32 slot);
void start_named_AFS_member(s32 a, const char *name);
void pause_ADXT_channel(s32 n);
void set_palette_entry_opaque(s32 a);
void create_movie_player(s32 w, s32 h);
void func_00349E20(void);

/* Plays the game-over movie (PS2youdead.sfd) once, full screen, with its sound (Died.adx). */
void play_game_over_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003137DC[0] = 0;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F890);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        start_named_AFS_member(0, D_0035F8A0);
        pause_ADXT_channel(0);
        set_palette_entry_opaque(0);
    }
}

/* Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx). */
void play_continue_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003137DC[0] = 0;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F720);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        start_named_AFS_member(0, D_0035F8B0);
        pause_ADXT_channel(0);
        set_palette_entry_opaque(0);
    }
}

/* Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx). */
void play_survivor_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003137DC[0] = 2;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (D_0024AEB0->ply == NULL) {
                return;
            }
        }
        fid = lookup_sound_archive_name(D_0035F8C8);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
            mwPlySetLpFlg(D_0024AEB0->ply, 0);
            mwPlyStartSeamless(D_0024AEB0->ply);
            mwPlyReleaseSeamless(D_0024AEB0->ply);
        }
        start_named_AFS_member(0, D_0035F8E0);
        pause_ADXT_channel(0);
        set_palette_entry_opaque(0);
    }
}

/* As File 1's func_0034AB10, without looping. */
void func_0034E310(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        D_003137DC[0] = 2;
        D_0024AEB0 = &D_003209B0;
        if (D_0024AEB0->ply == NULL) {
            create_movie_player(0x200, 0x170);
            if (D_0024AEB0->ply == NULL) {
                D_003137DC[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035F938)) == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
        mwPlySetLpFlg(D_0024AEB0->ply, 0);
        mwPlyStartSeamless(D_0024AEB0->ply);
    }
}

extern char D_0035F900[], D_0035BC38[], D_0035F730[];
extern char D_0035D350[];
extern u8 D_003137A0[];
extern u16 D_003137BA[];        /* the stage */
extern s32 D_00249690;
s32 get_stage_list_value(char *name);
s32 sprintf(char *buf, const char *fmt, ...);
void func_0034CFD0(s32 first, s32 n);
void func_0034D0F0(s32 first, s32 n);

/* Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, without looping. */
void play_title_movie(void) {
    s32 first;
    s32 rest;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    D_003137DC[0] = 2;
    D_0024AEB0 = &D_003209B0;
    if (D_0024AEB0->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (D_0024AEB0->ply == NULL) {
            D_003137DC[0] = 0;
            return;
        }
    }
    first = lookup_sound_archive_name(D_0035F900);
    rest = lookup_sound_archive_name(D_0035BC38);
    if (first == -1 || rest == -1) {
        func_00349E20();
        return;
    }
    mwPlyEntryAfs(D_0024AEB0->ply, 3, first);
    mwPlyEntryAfs(D_0024AEB0->ply, 3, rest);
    mwPlyEntryAfs(D_0024AEB0->ply, 3, rest);
    mwPlyEntryAfs(D_0024AEB0->ply, 3, rest);
    mwPlyEntryAfs(D_0024AEB0->ply, 3, rest);
    mwPlyEntryAfs(D_0024AEB0->ply, 3, rest);
    mwPlySetLpFlg(D_0024AEB0->ply, 0);
    mwPlyStartSeamless(D_0024AEB0->ply);
}

#ifdef NON_MATCHING   /* the file number is not moved to a2 before it is tested (6) */
static inline s32 IsOnline(void) {
    return D_003137A0[0] != 0;
}

/* Queues the voice file of every shown message (D_0035F730 names it from the message's bytes) and starts
   them; online, in stage 6, a message 0x16 or 0x17 without a number is first replaced (func_0034CFD0,
   func_0034D0F0). */
void func_0034D220(void) {
    u8 number;
    s32 i;
    u8 text;
    s32 queued;
    s32 fid;
    s32 resumed;
    u8 speaker;
    s32 replaced;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    resumed = 0;
    if (D_003137A0[0] != 0 && D_003137DC[0] == 2) {
        resumed = 1;
        D_003137DC[0] = 1;
    }
    D_0024AEB0 = &D_003209B0;
    if (D_0024AEB0->ply == NULL) {
        create_movie_player(0x200, 0x140);
        if (D_0024AEB0->ply == NULL) {
            return;
        }
    }
    if (resumed) {
        return;
    }
    D_0024AEB0->unk91 = 1;
    queued = 0;
    replaced = 0;
again:
    if (!(IsOnline() ^ 1)) {
        for (i = 0; i < D_0048BF60.unk3B; i++) {
            text = D_0048BF60.msgs[i][0];
            number = D_0048BF60.msgs[i][1];
            speaker = D_0048BF60.msgs[i][2];
            if (!replaced && D_003137BA[0] == 6) {
                if (text == 0x16 && number == 0) {
                    func_0034CFD0(i, D_0048BF60.unk3B);
                    replaced = 1;
                    goto again;
                }
                if (text == 0x17 && number == 0) {
                    func_0034D0F0(i, D_0048BF60.unk3B);
                    replaced = 1;
                    goto again;
                }
            }
            sprintf(D_0035D350, D_0035F730, text, number, speaker);
            fid = get_stage_list_value(D_0035D350);
            if (fid != -1) {
                D_00249690 = fid;
                mwPlyEntryAfs(D_0024AEB0->ply, 2, fid);
                queued++;
            }
        }
        if (queued == 0) {
            func_00349E20();
            return;
        }
    }
    mwPlySetLpFlg(D_0024AEB0->ply, 0);
    mwPlyStartSeamless(D_0024AEB0->ply);
    mwPlyReleaseSeamless(D_0024AEB0->ply);
    D_0024AEB0->unk91 = 0;
    set_palette_entry_opaque(0);
}
#endif

extern char D_0035F860[], D_0035F878[], D_0035F880[];
extern s32 D_0024B044;

/* Plays an ending movie once, full size: n picks PS2end02NN.sfd by number (9 after D_0024B044 is set), 0 the
   default PS2ending.sfd. */
void play_ending_movie(s32 n) {
    char path[0x100];
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    D_003137DC[0] = 2;
    D_0024AEB0 = &D_003209B0;
    if (D_0024AEB0->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (D_0024AEB0->ply == NULL) {
            D_003137DC[0] = 0;
            return;
        }
    }
    if (n != 0 && D_0024B044 != 0) {
        n = 9;
    }
    if (n != 0) {
        sprintf(path, D_0035F860, D_0035F878, n - 1);
        fid = lookup_sound_archive_name(path);
    } else {
        fid = lookup_sound_archive_name(D_0035F880);
    }
    if (fid == -1) {
        func_00349E20();
    } else {
        mwPlyEntryAfs(D_0024AEB0->ply, 3, fid);
    }
    mwPlySetLpFlg(D_0024AEB0->ply, 0);
    mwPlyStartSeamless(D_0024AEB0->ply);
    mwPlyReleaseSeamless(D_0024AEB0->ply);
    D_0024AEB0->unk91 = 0;
    set_palette_entry_opaque(0);
    if (n != 0) {
        D_0024B044 = 0;
    }
}
