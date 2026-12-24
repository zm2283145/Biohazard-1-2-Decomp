/* BOTH GAMES | include > parser_decls.h */
#ifndef PARSER_DECLS_H
#define PARSER_DECLS_H

#include "common.h"
#include "capcom/html.h"

extern char gStrEquals[]; /* "=" */
extern char gStrOn[]; /* "ON" */
extern char gStrSemicolon[]; /* ";" */
extern char gStrFlagPass[]; /* "MMBB-FLAG-PASS" */
extern char gStrFlagPassEnd[]; /* "<!--/MMBB-FLAG-PASS-->" */
extern char gStrCommentEnd[]; /* "-->" */
extern char gStrGameStyle[]; /* "<GAME-STYLE>" */
extern char gStrCsv[]; /* "<CSV>" */
extern char gStrBlack[]; /* "#000000" */
extern char gStrBlue[]; /* "#0000FF" */
extern char gStrWhite[]; /* "#FFFFFF" */
extern char gStrNoBackground[]; /* "" */
extern u8 gHtmlParseStep;
extern HtmlTagSet gHtmlModeTags[];
typedef struct HtmlLabel {
char s[7];
} HtmlLabel;
extern HtmlLabel gHtmlLabelInit;

#endif
