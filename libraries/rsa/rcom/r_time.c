// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > rsa > rcom > r_time.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time.c). The time object of RCOM (R_time_*): 12
   opaque bytes whose functions an application installs (R_time_set_*_func). Each entry point calls the installed
   function, or returns 0 when there is none. R_time_from_int and R_time_to_int convert an int through a 4-byte
   big-endian buffer and format 3. */

/* the donor headers' and sources' names for these */
#define g_cmpFunc D_007186BC
#define g_exportFunc D_007186C4
#define g_importFunc mpvhook_fn_IsDecodable
#define g_offsetFunc D_007186B8
#include "rcom/r_com.h"

extern R_TimeOffsetFunc g_offsetFunc;

extern R_TimeCmpFunc g_cmpFunc;

extern R_TimeImportFunc g_importFunc;

extern R_TimeExportFunc g_exportFunc;

R_TimeCmpFunc D_007186BC = 0;

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_get_offset_func
R_TimeOffsetFunc R_time_get_offset_func(void) {
    return g_offsetFunc;
}

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_to_int
int R_time_to_int(void *timeObj) {
    unsigned long buf;
    int result;
    unsigned char *p;

    p = (unsigned char *)&buf;
    if (R_time_export(timeObj, R_TIME_FMT_SECONDS, &buf, 4) == 0) {
        result = ((int)(*(p++))) << 24;
        result |= ((int)(*(p++))) << 16;
        result |= ((int)(*(p++))) << 8;
        result |= ((int)(*(p++)));
    } else {
        result = -1;
    }
    return result;
}

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_get_cmp_func
R_TimeCmpFunc R_time_get_cmp_func(void) {
    return g_cmpFunc;
}

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_get_import_func
R_TimeImportFunc R_time_get_import_func(void) {
    return g_importFunc;
}

// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_get_export_func
R_TimeExportFunc R_time_get_export_func(void) {
    return g_exportFunc;
}
