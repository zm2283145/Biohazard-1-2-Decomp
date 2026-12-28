/* US FILE 1 ONLY | online > result_records_us_f1.c */
/* NETAQ.BIN: the text of a result record on the US discs, whose English sentences are put together differently from
   the Japanese ones in src/online/game_session/aq_leaf.c. */
#include "common.h"
#include "online_game_session_decls.h"

int sprintf(char *, const char *, ...);
char *func_599D00(u16 item);
char *get_default_character_name_unchecked(u16 character);
void copy_record_label_one_line(char *out, u16 label);
s32 MatchPlayer_IsCoded(u8 id);

extern char gRecordUsedName[];
extern char gRecordPlaceLine[];
extern char gRecordEmptyLine[];
extern char gRecordCuredPoison[];
extern char gRecordStoppedBloodLoss[];
extern char gRecordShoulderedNpcUp[];
extern char gRecordShoulderedNameUp[];
extern char gRecordShoulderedUpByNpc[];
extern char gRecordShoulderedUpByName[];
extern char gRecordSavedNpc[];
extern char gRecordSavedName[];
extern char gRecordFromEnemiesLine[];
extern char gRecordSavedFromEnemies[];
extern char gRecordByNpcLine[];
extern char gRecordByNameLine[];
extern char gRecordFromAlmostDyingLine[];
extern char gRecordGaveName[];
extern char gRecordToNpcLine[];
extern char gRecordToNameLine[];
extern char gRecordGotName[];
extern char gRecordFromNpcLine[];
extern char gRecordFromNameLine[];
extern char gRecordSavedByNpc[];
extern char gRecordSavedByName[];
extern char gRecordWhenNearDeathLine[];
extern char gRecordHidUnderABed[];
extern char gRecordHidInALocker[];
extern char gRecordPulledOutFromTheLocker[];
extern char gRecordPickedALockWithALockpick[];
extern char gRecordCreatedRecoveryMedicine[];
extern char gRecordCreatedAntidote[];
extern char gRecordCreatedHemostat[];
extern char gRecordCreatedRecoveryMedicineLarge[];
extern char gRecordCreatedAntiVirus[];
extern char gRecordCreatedAntiVirusLarge[];
extern char gRecordCreatedMolotovCocktail[];
extern char gRecordCreatedSpear[];
extern char gRecordCreatedFlameSpray[];
extern char gRecordCreatedHammer[];
extern char gRecordFixedHandgun[];
extern char gRecordFixedShotgun[];
extern char gRecordTreatedNpc[];
extern char gRecordTreatedName[];
extern char gRecordPickedUpName[];
extern char gRecordInfectionRateReached50[];
extern char gRecordInfectionRateReached70[];
extern char gRecordInfectionRateReached90[];
extern char gRecordInfectionRate100Zombified[];
extern char gRecordAttackedByZombifiedNpc[];
extern char gRecordAttackedByZombifiedName[];
extern char gRecordDied[];

/* Writes the three lines of text of result record r: the time and what happened, then the place.
   US File 1 only. */
void Result_FormatRecordLines(AQRESULT *r, char *line1, char *line2, char *line3) {
    char label[64];
    u16 h;
    u16 min;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    min = t / 1800;
    switch (r->id) {
    case 1:
        sprintf(line1, gRecordUsedName, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 2:
        sprintf(line1, gRecordUsedName, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 3:
        sprintf(line1, gRecordCuredPoison, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 4:
        sprintf(line1, gRecordStoppedBloodLoss, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 5:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordShoulderedNpcUp, h, min);
        } else {
            sprintf(line1, gRecordShoulderedNameUp, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 6:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordShoulderedUpByNpc, h, min);
        } else {
            sprintf(line1, gRecordShoulderedUpByName, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 7:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordSavedNpc, h, min);
        } else {
            sprintf(line1, gRecordSavedName, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, gRecordFromEnemiesLine);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 8:
        sprintf(line1, gRecordSavedFromEnemies, h, min);
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line2, gRecordByNpcLine);
        } else {
            sprintf(line2, gRecordByNameLine, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 9:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordSavedNpc, h, min);
        } else {
            sprintf(line1, gRecordSavedName, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, gRecordFromAlmostDyingLine);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 10:
        sprintf(line1, gRecordGaveName, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, gRecordToNpcLine);
        } else {
            sprintf(line2, gRecordToNameLine, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 11:
        sprintf(line1, gRecordGotName, h, min, func_599D00(r->who));
        if (MatchPlayer_IsCoded(r->other) != 0) {
            sprintf(line2, gRecordFromNpcLine);
        } else {
            sprintf(line2, gRecordFromNameLine, get_default_character_name_unchecked(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 14:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordSavedByNpc, h, min);
        } else {
            sprintf(line1, gRecordSavedByName, h, min, get_default_character_name_unchecked(r->who));
        }
        sprintf(line2, gRecordWhenNearDeathLine);
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 15:
        sprintf(line1, gRecordHidUnderABed, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 16:
        sprintf(line1, gRecordHidInALocker, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 17:
        sprintf(line1, gRecordPulledOutFromTheLocker, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 18:
        sprintf(line1, gRecordPickedALockWithALockpick, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 19:
        sprintf(line1, gRecordCreatedRecoveryMedicine, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 20:
        sprintf(line1, gRecordCreatedAntidote, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 21:
        sprintf(line1, gRecordCreatedHemostat, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 22:
        sprintf(line1, gRecordCreatedRecoveryMedicineLarge, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 23:
        sprintf(line1, gRecordCreatedAntiVirus, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 24:
        sprintf(line1, gRecordCreatedAntiVirusLarge, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 25:
        sprintf(line1, gRecordCreatedMolotovCocktail, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 26:
        sprintf(line1, gRecordCreatedSpear, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 27:
        sprintf(line1, gRecordCreatedFlameSpray, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 28:
        sprintf(line1, gRecordCreatedHammer, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 29:
        sprintf(line1, gRecordFixedHandgun, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 30:
        sprintf(line1, gRecordFixedShotgun, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 31:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordTreatedNpc, h, min);
        } else {
            sprintf(line1, gRecordTreatedName, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 32:
        sprintf(line1, gRecordPickedUpName, h, min, func_599D00(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 33:
        sprintf(line1, gRecordInfectionRateReached50, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 34:
        sprintf(line1, gRecordInfectionRateReached70, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 35:
        sprintf(line1, gRecordInfectionRateReached90, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 36:
        sprintf(line1, gRecordInfectionRate100Zombified, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 37:
        if (MatchPlayer_IsCoded(r->who) != 0) {
            sprintf(line1, gRecordAttackedByZombifiedNpc, h, min);
        } else {
            sprintf(line1, gRecordAttackedByZombifiedName, h, min, get_default_character_name_unchecked(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 38:
        sprintf(line1, gRecordDied, h, min);
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
    }
}
