/* FILE 2 ONLY | engine > movies > movie_f2.c */
/* SUBMAIN.BIN, File 2: its own movie starts, as File 1's Movie_PlayGameOver (src/engine/movies/movie.c). */
#include "common.h"
#include "cri.h"
#include "options.h"
#include "game.h"

/* The player (movie.c's Movie), as far as these use it. */
typedef struct {
    MwPly *ply;
    u8 unk4[0x91 - 4];
    u8 unk91;           /* 0x91: held while the files are queued */
    u8 unk92[0x98 - 0x92];
} Movie;

extern Movie gMovieWork;
extern Movie *gMovie;       /* the player in use */
extern u8 gOptionsMovieKind[];         /* movie kind (File 1's gOptionsMovieKind) */
extern char D_0035F720[], D_0035F890[], D_0035F8A0[], D_0035F8B0[], D_0035F8E0[];
#ifdef VERSION_F2_PAL
extern u8 gOptionsPictureRate[];    /* 1: the player chose the 60 Hz picture */
extern u8 gOptionsLanguage[];
extern u8 D_0034363F[];
extern s32 D_007C4FE8;
extern s32 gRestartFrames;
extern char gMovieFileName[];
s32 is_overlay_loaded(s32 n, s32 a);
#endif

char D_0035F8C8[] = "PS2ys.sfd";
char D_0035F938[] = "PS2opening.sfd";

s32 lookup_sound_archive_name(const char *name);
s32 sprintf(char *buf, const char *fmt, ...);
s32 disabled_feature_query_zero(s32 slot);
void start_named_AFS_member(s32 a, const char *name);
void pause_ADXT_channel(s32 n);
void set_background_colour(s32 a);
void create_movie_player(s32 w, s32 h);
void Movie_Destroy(void);

char D_0035F720[16] = "PS2continue.sfd";

char D_0035F730[16] = "%02d_%d_%d";

char D_0035F890[16] = "PS2youdead.sfd";

char D_0035F8A0[16] = "demo\\Died.adx";

char D_0035F8B0[24] = "demo/continue.adx";

char D_0035F8E0[32] = "demo/Survive.adx";

char D_0035F900[32] = "PS2title1_jpn.sfd";

char D_0035BC38[24] = "PS2title2_jpn.sfd";

/* Plays the game-over movie (PS2youdead.sfd) once, full screen, with its sound (Died.adx).
   File 2 only. */
void play_game_over_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
#ifdef VERSION_F2_PAL
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 0;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(gMovieFileName, D_0035F890, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(gMovieFileName);
#else
        fid = lookup_sound_archive_name(D_0035F890);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8A0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx).
   File 2 only. */
void play_continue_movie(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
#ifdef VERSION_F2_PAL
        gOptionsMovieKind[0] = 2;
#else
        gOptionsMovieKind[0] = 0;
#endif
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x140);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(gMovieFileName, D_0035F720, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(gMovieFileName);
#else
        fid = lookup_sound_archive_name(D_0035F720);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8B0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx).
   File 2 only. */
void play_survivor_movie(void) {
    s32 fid;
#ifdef VERSION_F2_PAL
    char name[0x30];
#endif

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x1C0);
            if (gMovie->ply == NULL) {
                return;
            }
        }
#ifdef VERSION_F2_PAL    /* one film per language */
        sprintf(name, D_0035F8C8, gOptionsLanguage[0]);
        fid = lookup_sound_archive_name(name);
#else
        fid = lookup_sound_archive_name(D_0035F8C8);
#endif
        if (fid == -1) {
            Movie_Destroy();
        } else {
            mwPlyEntryAfs(gMovie->ply, 3, fid);
            mwPlySetLpFlg(gMovie->ply, 0);
            mwPlyStartSeamless(gMovie->ply);
            mwPlyReleaseSeamless(gMovie->ply);
        }
        start_named_AFS_member(0, D_0035F8E0);
        pause_ADXT_channel(0);
        set_background_colour(0);
    }
}

/* As File 1's Movie_StartOptionsLoop, without looping.
   File 2 only. */
void func_0034E310(void) {
    s32 fid;

    if (disabled_feature_query_zero(0xE) == 0) {
        gOptionsMovieKind[0] = 2;
        gMovie = &gMovieWork;
        if (gMovie->ply == NULL) {
            create_movie_player(0x200, 0x170);
            if (gMovie->ply == NULL) {
                gOptionsMovieKind[0] = 0;
                return;
            }
        }
        if ((fid = lookup_sound_archive_name(D_0035F938)) == -1) {
            Movie_Destroy();
            return;
        }
        mwPlyEntryAfs(gMovie->ply, 3, fid);
        mwPlySetLpFlg(gMovie->ply, 0);
        mwPlyStartSeamless(gMovie->ply);
    }
}

extern char D_0035F900[], D_0035BC38[], D_0035F730[];
extern char gMovieFileName[];
extern u16 gOptionsScenario[];        /* the stage */
extern s32 D_00249690;
s32 get_stage_list_value(char *name);
extern s32 D_0024B044;

/* Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, without looping.
   File 2 only. */
void play_title_movie(void) {
    s32 first;
    s32 rest;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
            return;
        }
    }
    first = lookup_sound_archive_name(D_0035F900);
    rest = lookup_sound_archive_name(D_0035BC38);
    if (first == -1 || rest == -1) {
        Movie_Destroy();
        return;
    }
    mwPlyEntryAfs(gMovie->ply, 3, first);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlyEntryAfs(gMovie->ply, 3, rest);
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
}

static void func_0034CFD0(s32 first, s32 n) {
    u8 rest[16][3];
    s32 i;
    s32 j;
    u8 who;

    for (j = 0, i = first + 1; i < n; i++, j++) {
        rest[j][0] = gGame.msgs[i][0];
        rest[j][1] = gGame.msgs[i][1];
        rest[j][2] = gGame.msgs[i][2];
    }
    who = gGame.msgs[first][2];
    gGame.msgs[0][0] = 0x1E;
    gGame.msgs[0][1] = 0;
    gGame.msgs[0][2] = 0;
    gGame.msgs[1][0] = 0x16;
    gGame.msgs[1][1] = 0;
    gGame.msgs[1][2] = who;
    for (i = 0; i < j + 1; i++) {
        gGame.msgs[i + 2][0] = rest[i][0];
        gGame.msgs[i + 2][1] = rest[i][1];
        gGame.msgs[i + 2][2] = rest[i][2];
    }
    gGame.msgCount = 2;
    D_0024B044 = 1;
}

static void func_0034D0F0(s32 first, s32 n) {
    u8 rest[16][3];
    s32 i;
    s32 j;
    u8 who;

    for (j = 0, i = first + 1; i < n; i++, j++) {
        rest[j][0] = gGame.msgs[i][0];
        rest[j][1] = gGame.msgs[i][1];
        rest[j][2] = gGame.msgs[i][2];
    }
    who = gGame.msgs[first][2];
    gGame.msgs[0][0] = 0x1E;
    gGame.msgs[0][1] = 0;
    gGame.msgs[0][2] = 0;
    gGame.msgs[1][0] = 0x16;
    gGame.msgs[1][1] = 0;
    gGame.msgs[1][2] = who;
    gGame.msgs[2][0] = 0x1E;
    gGame.msgs[2][1] = 1;
    gGame.msgs[2][2] = 0;
    /* @bug: the same extra copy of the unset rest[j] as in Msg_InsertTwoHeaders, and a count of 3 below that leaves
       the moved messages out. */
    for (i = 0; i < j + 1; i++) {
        gGame.msgs[i + 3][0] = rest[i][0];
        gGame.msgs[i + 3][1] = rest[i][1];
        gGame.msgs[i + 3][2] = rest[i][2];
    }
    D_0024B044 = 0;
    gGame.msgCount = 3;
}

static inline s32 IsInGame(void) { return gOptions.inGame != 0; }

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
    if (gOptions.inGame != 0 && gOptionsMovieKind[0] == 2) {
        resumed = 1;
        gOptionsMovieKind[0] = 1;
    }
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
#ifdef VERSION_F2_PAL
        create_movie_player(0x180, 0xF0);
#else
        create_movie_player(0x200, 0x140);
#endif
        if (gMovie->ply == NULL) {
            return;
        }
    }
#ifdef VERSION_F2_PAL
    if (resumed) {
        goto end;
    }
#else
    if (resumed) {
        return;
    }
#endif
    gMovie->unk91 = 1;
    queued = 0;
    replaced = 0;
again:
    if (!(IsInGame() ^ 1)) {
        for (i = 0; i < gGame.msgCount; i++) {
            text = gGame.msgs[i][0];
            number = gGame.msgs[i][1];
            speaker = gGame.msgs[i][2];
            if (!replaced && gOptionsScenario[0] == 6) {
                if (text == 0x16 && number == 0) {
                    func_0034CFD0(i, gGame.msgCount);
                    replaced = 1;
                    goto again;
                }
                if (text == 0x17 && number == 0) {
                    func_0034D0F0(i, gGame.msgCount);
                    replaced = 1;
                    goto again;
                }
            }
            sprintf(gMovieFileName, D_0035F730, text, number, speaker);
            fid = get_stage_list_value(gMovieFileName);
            if (fid != -1) {
                D_00249690 = fid;
                mwPlyEntryAfs(gMovie->ply, 2, fid);
                queued++;
            }
        }
        if (queued == 0) {
            Movie_Destroy();
            return;
        }
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
#ifdef VERSION_F2_PAL
end:
    if (is_overlay_loaded(2, 0) && gOptionsPictureRate[0] == 1 && D_0034363F[0] == 4 && D_007C4FE8 == 0) {
        D_007C4FE8 = 1;
    }
    gRestartFrames = 1;
#endif
}

extern char D_0035F860[], D_0035F880[];
extern const char D_0035F878[];
extern s32 D_0024B044;

/* Plays an ending movie once, full size: n picks PS2end02NN.sfd by number (9 after D_0024B044 is set), 0 the
   default PS2ending.sfd.
   File 2 only. */
void play_ending_movie(s32 n) {
    char path[0x100];
    s32 fid;

    if (disabled_feature_query_zero(0xE) != 0) {
        return;
    }
    gOptionsMovieKind[0] = 2;
    gMovie = &gMovieWork;
    if (gMovie->ply == NULL) {
        create_movie_player(0x200, 0x1C0);
        if (gMovie->ply == NULL) {
            gOptionsMovieKind[0] = 0;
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
        Movie_Destroy();
    } else {
        mwPlyEntryAfs(gMovie->ply, 3, fid);
    }
    mwPlySetLpFlg(gMovie->ply, 0);
    mwPlyStartSeamless(gMovie->ply);
    mwPlyReleaseSeamless(gMovie->ply);
    gMovie->unk91 = 0;
    set_background_colour(0);
    if (n != 0) {
        D_0024B044 = 0;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char D_0035F860[24] = "%sPS2end02%02d.sfd";

const char D_0035F878[1] = "";

char D_0035F880[16] = "PS2ending.sfd";
