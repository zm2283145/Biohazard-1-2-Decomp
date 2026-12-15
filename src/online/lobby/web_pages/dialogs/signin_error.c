/* BOTH GAMES | online > lobby > web pages > dialogs > signin_error.c */
/* NETWK.BIN: the error page for a sign-in the portal turns down. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"

extern u8 *D_0023C098;              /* the account pages' texts */
extern char D_005F3290[];
extern char D_005F32A0[];
extern char D_005F32B0[];
extern char D_005F32C0[];
extern char D_005F32D0[];
extern char D_005F32E0[];
extern char D_005F32F0[];
extern char D_005F3300[];
extern char D_005F3310[];
extern char D_005F3320[];
extern char D_005F3330[];
extern char D_005F3340[];
extern char D_005F3350[];
extern char D_005F3360[];
extern char D_005F3370[];
extern char D_005F3380[];

u32 strlen(const char *);
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
char *BsStrtblGet(s32 kind, s32 idx);
void BsMakeErrorHtml(char *page, char *message, char *code, s32 flag);
void SetNextURL(char *);
void func_0056C790(void);

/* The sign-in error code the server sent ("102-0002" and so on). */
#define ERROR_CODE ((char *)(D_0023C098 + 0x21E))
#define MESSAGE ((char *)(D_0023C098 + 0x2421))

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Puts up the error page for the sign-in error code: 1 when it did, 0 on the data page modes 1 and 2, -1 when there is
   no code (under 8 characters) or the page's mode is not 4 or 5. */
s32 func_0056CCC0(void) {
    char url[0x100];
    s32 message;
    u8 flag;

    if (strlen(ERROR_CODE) < 8) {
        return -1;
    }
    switch (D_0023C090[0x30]) {
    case 1:
    case 2:
        return 0;
    case 4:
    case 5:
        if (strcmp(ERROR_CODE, D_005F3290) == 0 || strcmp(ERROR_CODE, D_005F32A0) == 0) {
            message = 0;
            flag = 1;
        } else if (strcmp(ERROR_CODE, D_005F32B0) == 0 || strcmp(ERROR_CODE, D_005F32C0) == 0) {
            message = 0;
            flag = 0;
        } else if (strcmp(ERROR_CODE, D_005F32D0) == 0 || strcmp(ERROR_CODE, D_005F32E0) == 0) {
            message = 0;
            flag = 1;
        } else if (strcmp(ERROR_CODE, D_005F32F0) == 0 || strcmp(ERROR_CODE, D_005F3300) == 0) {
            message = 1;
            flag = 1;
        } else if (strcmp(ERROR_CODE, D_005F3310) == 0 || strcmp(ERROR_CODE, D_005F3320) == 0) {
            message = 0;
            flag = 1;
        } else if (strcmp(ERROR_CODE, D_005F3330) == 0 || strcmp(ERROR_CODE, D_005F3340) == 0) {
            message = 2;
            flag = 1;
        } else if (strcmp(ERROR_CODE, D_005F3350) == 0) {
            message = 3;
            flag = 0;
        } else if (strcmp(ERROR_CODE, D_005F3360) == 0) {
            message = 4;
            flag = 0;
        } else if (strcmp(ERROR_CODE, D_005F3370) == 0) {
            message = 5;
            flag = 1;
        } else {
            message = 6;
            flag = 1;
        }
        strcpy(MESSAGE, BsStrtblGet(6, (s8)message));
        BsMakeErrorHtml(*(char **)(D_0023C08C->unk00000 + 0x4DB5C), MESSAGE, ERROR_CODE, flag);
        sprintf(url, D_005F3380, 0);
        SetNextURL(url);
        func_0056C790();
        return 1;
    }
    return -1;
}
