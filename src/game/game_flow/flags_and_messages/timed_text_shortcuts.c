/* BOTH GAMES | game > game flow > flags and messages > timed_text_shortcuts.c */
/* The ways the game asks for a timed line of text (timed_text.c): each fixes some of TimedText_Request's arguments.
   The names say the text kind (mode 0 or 2) and which of the delay, the life in frames and the priority the caller
   gives. */

#include "common.h"

/* match: declared here with full-size arguments, as the original's callers saw it; the definition takes narrower ones
   (s16, u8), and a narrow prototype here would add conversions the original does not have. */
void TimedText_Request(s32 text, s32 mode, s32 delay, s32 life, s32 prio);

/* Shows line `text` of mode 2 for 60 frames at priority 1.
   Both games. */
void TimedText_ShowMode2For60(s32 text) {
    TimedText_Request(text, 2, 0, 60, 1);
}

/* Shows line `text` of mode 2 for `life` frames after `delay` frames, at priority 1.
   Both games. */
void TimedText_ShowMode2Delayed(s32 text, s32 delay, s32 life) {
    TimedText_Request(text, 2, delay, life, 1);
}

/* Shows line `text` of mode 2 for `life` frames at priority `prio`.
   Both games. */
void TimedText_ShowMode2WithPriority(s32 text, s32 life, s32 prio) {
    TimedText_Request(text, 2, 0, life, prio);
}

/* Shows line `text` of mode 0 for `life` frames at priority 1.
   Both games. */
void TimedText_ShowMode0(s32 text, s32 life) {
    TimedText_Request(text, 0, 0, life, 1);
}

/* Shows line `text` of mode 0 after `delay` frames for `life` frames at priority `prio`.
   Both games. */
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio) {
    TimedText_Request(text, 0, delay, life, prio);
}

/* Shows line `text` of mode 0 for `life` frames at priority `prio`.
   Both games. */
void TimedText_ShowMode0WithPriority(s32 text, s32 life, s32 prio) {
    TimedText_Request(text, 0, 0, life, prio);
}
