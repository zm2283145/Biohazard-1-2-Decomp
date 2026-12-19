/* BOTH GAMES | online > lobby > web pages > html tags > form_tags.c */
/* NETWK.BIN: the tags of forms: <FORM>, <INPUT>, <SELECT> and <OPTION>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z112.c, src/lobby/f/lb_s02.c, src/lobby/f/lb_s10.c, src/lobby/f/lb_aq.c,
   src/lobby/f/lb_z95.c, src/lobby/f/lb_z113.c, src/lobby/f/lb_z88.c, src/lobby/f/lb_z73.c, src/lobby/f/lb_z74.c,
   src/lobby/f/lb_z65.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

void stockActionURL(u8 *action, u8 post);
void reset_input_record(void);
void add_dropdown_option_text(u8 *text);
void *memset(void *dst, s32 c, u32 n);
void Disp_Start_PullDown(void);
void Disp_End_PullDown(void);

/* </FORM>: as <DL>, but in a table only when the innermost part open is a cell.
   Both games. */
// src: MH1 0x005FE260
s32 end_form_tag(u8 **cur, u8 *text) {
    u8 depth;
    u8 kind;

    lay_out_text_and_end_nonempty_line(text);
    depth = gHtml->tableDepth;
    if (depth != 0) {
        kind = gHtml->cells[gHtml->cellStack[depth]].kind;
        if (kind == HTML_CELL_TH || kind == HTML_CELL_TD) {
            if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
                lay_out_text_and_end_line(text);
            }
        }
    } else if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        lay_out_text_and_end_line(text);
    }
    return 0;
}

/* <FORM ...>'s ">": on the drawing pass outside a frame, starts the form.
   Both games. */
// src: MH1 0x005FED80
s32 finish_form_tag(u8 **cur, u8 *text) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockActionURL((u8 *)gHtml->form.action, gHtml->form.post);
    }
    return 0;
}

/* <INPUT ...>: ends the text before it and clears the attributes.
   Both games. */
// src: MH1 0x005FE1D0 (the same code as start_image_with_attributes_tag, other symbols)
s32 start_input_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    reset_input_record();
    return 0;
}

/* <INPUT SIZE=...>: 16 characters when it is 0.
   Both games. */
// src: MH1 0x005FEEB0
s32 read_input_size_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->input.size = get_numeric_parameter2(buf);
    if (gHtml->input.size == 0) {
        gHtml->input.size = 16;
    }
    return 0;
}

/* <INPUT MAXLENGTH=n>: 256 when it is missing, 0 or more than that.
   Both games. */
/* match: n is cut to 16 bits again before the comparison.
   Both games. */
// src: MH1 0x005FEF00
s32 read_input_maxlength_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    u16 *maxLength;
    u16 n;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.maxLength = get_numeric_parameter2(value);
    maxLength = &gHtml->input.maxLength;
    n = gHtml->input.maxLength;
    if (n != 0) {
        if ((n & 0xFFFF) > 0x100) {
            *maxLength = 0x100;
        }
    } else {
        *maxLength = 0x100;
    }
    return 0;
}

/* Ends the <OPTION> that is open, if any: its text becomes an entry of the list.
   Both games. */
// src: MH1 0x005FF0A0
void Option_tag_close_check(u8 *text) {
    if (gHtml->select.inOption != 0) {
        add_dropdown_option_text(text);
        gHtml->select.inOption = 0;
    }
}

/* <OPTION>: ends the one before it and opens one without a value.
   Both games. */
// src: MH1 0x005FF0E0
s32 start_option_tag(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* <OPTION ...>: ends the one before it, opens one and clears the attributes.
   Both games. */
// src: MH1 0x005FF140
s32 start_option_with_attributes_tag(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    return 0;
}

/* <OPTION SELECTED>
   Both games. */
// src: MH2 0x007464E0
s32 Html_AttrOptionSelected(u8 **cur, u8 *text) {
    gHtml->option.selected = 1;
    return 0;
}

/* </OPTION>: its text becomes an entry of the list.
   Both games. */
// src: MH1 0x005FF1D0
s32 end_option_tag(u8 **cur, u8 *text) {
    add_dropdown_option_text(text);
    gHtml->select.inOption = 0;
    return 0;
}

/* <SELECT>: ends the text before it and starts a list without a name.
   Both games. */
// src: MH1 0x005FF630
s32 start_select_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    Disp_Start_PullDown();
    return 0;
}

/* <SELECT ...>: ends the text before it and clears the attributes.
   Both games. */
// src: MH1 0x005FF670
s32 start_select_with_attributes_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    return 0;
}

/* Opens the drop-down list.
   Both games. */
s32 finish_select_tag(void) {
    Disp_Start_PullDown();
    return 0;
}

/* </SELECT>: ends the last option and the list.
   Both games. */
// src: MH1 0x005FF700
s32 end_select_tag(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    Disp_End_PullDown();
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* Clears <INPUT>'s attributes: 256 characters at the most, 30 by 30 dots.
   Both games. */
// src: MH1 0x00604990
void reset_input_record(void) {
    memset(&gHtml->input, 0, sizeof(gHtml->input));
    gHtml->input.maxLength = 256;
    gHtml->input.width = gHtml->input.height = 30;
}

/* <FORM ...>: ends the text before the form and clears the form's attributes.
   Both games. */
s32 start_form_with_attributes_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    memset(&gHtml->form, 0, sizeof(gHtml->form));
    return 0;
}

/* <FORM ACTION=...>: keeps the address the form is sent to.
   Both games. */
s32 read_form_action_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->form.action, sizeof(gHtml->form.action));
    return 0;
}

/* <FORM METHOD=...>: makes the form post its fields when the value starts with POST.
   Both games. */
s32 read_form_method_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter2(cur, value, HTML_ATTR_MAX);
    if (strncmp(value, &gHtmlPostWord, 4) == 0) {
        gHtml->form.post = 1;
    }
    return 0;
}

/* <INPUT TYPE=...>: looks the type up in the table of input kinds (text, password, button, radio and so on).
   Both games. */
s32 read_input_type_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.type = Html_LookupKeyword(value, input_type_dat, 72);
    return 0;
}

/* <INPUT NAME=...>: keeps the name of the input field.
   Both games. */
s32 read_input_name_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.name, sizeof(gHtml->input.name));
    return 0;
}

/* <INPUT SRC=...>: keeps the name of an image button's picture.
   Both games. */
s32 read_input_src_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.src, sizeof(gHtml->input.src));
    return 0;
}

/* <INPUT WIDTH=...>: keeps the width of an image button.
   Both games. */
s32 read_input_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.width = get_numeric_parameter2(value);
    return 0;
}

/* <INPUT HEIGHT=...>: keeps the height of an image button.
   Both games. */
s32 read_input_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.height = get_numeric_parameter2(value);
    return 0;
}

/* <OPTION VALUE=...>: keeps the value of the list entry.
   Both games. */
s32 read_option_value_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->option.value, sizeof(gHtml->option.value));
    return 0;
}

/* <SELECT NAME=...>: keeps the name of the drop-down list.
   Both games. */
s32 read_select_name_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->select.name, sizeof(gHtml->select.name));
    return 0;
}

/* <INPUT VALUE=...>: keeps the field's value, with its entities turned into characters.
   Both games. */
s32 read_input_value_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.value, sizeof(gHtml->input.value));
    check_special_character(gHtml->input.value);
    return 0;
}

/* <INPUT ALT=...>: keeps an image button's alternative text, with its entities turned into characters.
   Both games. */
s32 read_input_alt_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->input.alt, sizeof(gHtml->input.alt));
    check_special_character(gHtml->input.alt);
    return 0;
}
