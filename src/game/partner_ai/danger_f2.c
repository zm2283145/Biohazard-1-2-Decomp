/* FILE 2 ONLY | game > partner ai > danger_f2.c */
/* SINGLE.BIN, File 2: which characters count as in danger. Every frame Players_UpdateDanger looks at the eight players
   and sets two flags in each: whether the lead player is in danger as this character sees it, and whether this
   character itself is. Partner_RollObeyAdLib (talking_f2.c) reads them. File 1's twin is in danger_f1.c. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus
   level, and sets its two danger flags. Flag 0 says the lead player (player 0) is in danger, by the rules for the
   lead's character as seen by this one; flag 1 says this character itself is. A character is in danger by its health
   level, by its virus level, or by being poisoned or bleeding.
   File 2 only. */
void Players_UpdateDanger(void) {
    s32 i;
    DrawObjFull *p;
    DrawObjFull *lead = gPlayers;
    DangerRule *rule;

    for (i = 0; i < PLAYER_COUNT; i++) {
        p = &gPlayers[i];
        p->unk1082 = 0;
        p->f2_unk1094[1] = 0;
        p->f2_unk1094[0] = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->prevMotionKind = p->motionKind;
        p->prevHealthLevel = p->healthLevel;
        p->prevVirusLevel = p->virusLevel;
        p->healthLevel = Player_GetHealthLevel(i);
        p->virusLevel = Player_GetVirusLevel(i);
        /* match: the table is indexed by adding the lead's character times 9 and this one's times 72, in this order. */
        rule = (DangerRule *)((u8 *)gPlayerDangerRules + (lead->character * 9 + p->character * 72));
        if (rule->byHealthLevel[lead->healthLevel] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (rule->byVirusLevel[lead->virusLevel] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (((lead->status & PARTNER_STATUS_ANTIDOTE) || (lead->status & PARTNER_STATUS_HEMOSTAT)) &&
            rule->whenHurt != 0) {
            p->f2_unk1094[0] = 1;
        }
        rule = &gOwnDangerRules[p->character];
        if (rule->byHealthLevel[p->healthLevel] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (rule->byVirusLevel[p->virusLevel] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (((p->status & PARTNER_STATUS_ANTIDOTE) || (p->status & PARTNER_STATUS_HEMOSTAT)) && rule->whenHurt != 0) {
            p->f2_unk1094[1] = 1;
        }
    }
}

DangerRule gPlayerDangerRules[8][8] = {
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
    },
    {
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    },
};

DangerRule gOwnDangerRules[8] = {
    { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 1 },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 0, 1 }, 1 },
};
