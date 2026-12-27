// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttps.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttps.c).
   HTTPS debug traces: the SSL state and alert callbacks, which print one character per step, the BIO byte capture
   and the layer's shutdown. */

/* the donor headers' and sources' names for these */
#define g_https_acc1 Read_dump_buf
#define g_https_acc1_len Read_dump_buf_len
#define g_https_acc2 Write_dump_buf
#define g_https_acc2_len Write_dump_buf_len
#define g_https_buf Out_buf
#define g_https_buf_len Out_buf_len
#define g_https_alert_flag htnocert
#define g_https_last_state htsslstate
#define https_alert_cb ssl_alert_cb
#define g_https_msg alert_buf
#define g_https_msg_len alert_buf_len
#define g_https_sslver ssl_version
#define g_https_trace_level debug
#define https_busy_wait signal_output
#define https_trace flowpoint_output
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "http/scehttp_2.h"
#include "rcom/r_com.h"
#include "ssl/crypto/err/err_2.h"
#include "ssl/crypto/pem/pem_2.h"
#include "rcom/sslcert_2.h"

extern int g_https_acc1_len;

extern int g_https_acc2_len;

extern int g_https_msg_len;

extern int g_https_alert_flag;

extern int g_https_buf_len;

extern int g_https_trace_level;

extern int g_https_sslver;

extern char g_https_acc1[256];

extern char g_https_acc2[256];

extern int g_https_last_state;

extern char g_https_msg[50];

extern char g_https_buf[256];

void https_trace(int c);

void https_busy_wait(void);

void ssl_info_cb(SSL *ssl, int where, int ret);

void https_alert_cb(SSL *ssl, int where, int ret);

int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret);

/* SSL info callback: records the protocol version, traces each client
   state change with one character and flushes the trace buffers. */

extern char D_0071AC98[];

char D_0071AC90[16] =
    "SSLv2\0\0\0"
    "SSLv3";

char D_0071ACA0[16] = "TLSv1";

X509 **x509_list = 0;

int Read_dump_buf_len = 0;

int Write_dump_buf_len = 0;

int htnocert = 0;

X509 *user_cert_X509 = 0;

EVP_PKEY *user_pkey = 0;

unsigned int meth[2] = { 0 };

/* loaded certificates (g_https_ncert entries) */
// src: OPENBN src/http/scehttps.c https_info_cb
void ssl_info_cb(SSL *ssl, int where, int ret) {
    int state;

    if (strcmp(SSL_get_version(ssl), D_0071AC90 /* "SSLv2" */) == 0) {
        g_https_sslver = 2;
    } else if (strcmp(SSL_get_version(ssl), D_0071AC98 /* "SSLv3" */) == 0) {
        g_https_sslver = 3;
    } else if (strcmp(SSL_get_version(ssl), D_0071ACA0 /* "TLSv1" */) == 0) {
        g_https_sslver = 1;
    } else {
        g_https_sslver = -1;
    }

    if (g_https_msg_len > 0 && g_https_trace_level == 3) {
        https_busy_wait();
        memset(g_https_msg, 0, 50);
        g_https_msg_len = 0;
    }

    state = SSL_state(ssl);
    if (g_https_last_state == state) {
        if (g_https_acc1_len != 0) {
            memset(g_https_acc1, 0, 256);
            g_https_acc1_len = 0;
        }
        return;
    }
    g_https_last_state = state;

    switch (state) {
    case 0x1110:
    case 0x1111: /* SSL3_ST_CW_CLNT_HELLO_A/B */
    case 0x1210:
    case 0x1211: /* SSL23_ST_CW_CLNT_HELLO_A/B */
        https_trace(' ');
        break;
    case 0x1120:
    case 0x1121: /* SSL3_ST_CR_SRVR_HELLO_A/B */
        https_trace('!');
        break;
    case 0x1130:
    case 0x1131: /* SSL3_ST_CR_CERT_A/B */
        https_trace('"');
        break;
    case 0x1150:
    case 0x1151: /* SSL3_ST_CR_CERT_REQ_A/B */
        https_trace('#');
        break;
    case 0x1140:
    case 0x1141: /* SSL3_ST_CR_KEY_EXCH_A/B */
        https_trace('%');
        break;
    case 0x1160:
    case 0x1161: /* SSL3_ST_CR_SRVR_DONE_A/B */
        https_trace('$');
        break;
    case 0x1170:
    case 0x1171:
    case 0x1172: /* SSL3_ST_CW_CERT_A/B/C */
        break;
    case 0x1180:
    case 0x1181: /* SSL3_ST_CW_KEY_EXCH_A/B */
        https_trace('&');
        break;
    case 0x1190:
    case 0x1191: /* SSL3_ST_CW_CERT_VRFY_A/B */
        https_trace('\'');
        break;
    case 0x11a0:
    case 0x11a1: /* SSL3_ST_CW_CHANGE_A/B */
        https_trace(0x10);
        break;
    case 0x11b0:
    case 0x11b1: /* SSL3_ST_CW_FINISHED_A/B */
        https_trace('(');
        break;
    case 0x11c0:
    case 0x11c1: /* SSL3_ST_CR_CHANGE_A/B */
        https_trace(0x11);
        break;
    case 0x11d0:
    case 0x11d1: /* SSL3_ST_CR_FINISHED_A/B */
        https_trace(')');
        break;
    case 0x1010:
    case 0x1011: /* SSL2_ST_SEND_CLIENT_HELLO_A/B */
        https_trace('0');
        break;
    case 0x1020:
    case 0x1021: /* SSL2_ST_GET_SERVER_HELLO_A/B */
        https_trace('1');
        break;
    case 0x1030:
    case 0x1031: /* SSL2_ST_SEND_CLIENT_MASTER_KEY_A/B */
        https_trace('2');
        break;
    case 0x1040:
    case 0x1041: /* SSL2_ST_SEND_CLIENT_FINISHED_A/B */
        https_trace('3');
        break;
    case 0x1050:
    case 0x1051:
    case 0x1052:
    case 0x1053:
        /* SSL2_ST_SEND_CLIENT_CERTIFICATE_A..D */
        break;
    case 0x1060:
    case 0x1061: /* SSL2_ST_GET_SERVER_VERIFY_A/B */
        https_trace('4');
        break;
    case 0x1090:   /* SSL2_ST_X509_GET_CLIENT_CERTIFICATE */
        break;
    case 0x1091:
        https_trace('6');
        break;
    case 0x1070:
    case 0x1071: /* SSL2_ST_GET_SERVER_FINISHED_A/B */
        https_trace('5');
        break;
    }

    if (g_https_acc1_len > 0) {
        if (g_https_trace_level == 3) {
            https_busy_wait();
        }
        if (g_https_acc1_len != 0) {
            memset(g_https_buf, 0, 256);
            g_https_buf_len = 0;
            memset(g_https_acc1, 0, 256);
            g_https_acc1_len = 0;
        }
    }
    if (g_https_acc2_len > 0) {
        if (g_https_trace_level == 3) {
            https_busy_wait();
        }
        if (g_https_acc2_len != 0) {
            memset(g_https_acc2, 0, 256);
            g_https_acc2_len = 0;
        }
    }
}

void https_alert_cb(SSL *ssl, int where, int ret);

/* SSL alert callback: traces each alert with one character (64 + code
   when sending, 80 + code when receiving) and flushes the trace buffers. */
// src: OPENBN src/http/scehttps.c https_alert_cb
void https_alert_cb(SSL *ssl, int where, int ret) {
    if (!(where & 0x4000)) {
        return;
    }
    if (where & 8) {
        switch (ret & 0xff) {
        case 0:
            https_trace(64);
            break;
        case 10:
            https_trace(65);
            break;
        case 20:
            https_trace(66);
            break;
        case 30:
            https_trace(67);
            break;
        case 40:
            https_trace(68);
            break;
        case 41:
            https_trace(69);
            g_https_alert_flag = 1;
            break;
        case 42:
            https_trace(70);
            break;
        case 43:
            https_trace(71);
            break;
        case 44:
            https_trace(72);
            break;
        case 45:
            https_trace(73);
            break;
        case 46:
            https_trace(74);
            break;
        case 47:
            https_trace(75);
            break;
        case 21:
            https_trace(128);
            break;
        case 22:
            https_trace(129);
            break;
        case 48:
            https_trace(130);
            break;
        case 49:
            https_trace(131);
            break;
        case 50:
            https_trace(132);
            break;
        case 51:
            https_trace(133);
            break;
        case 60:
            https_trace(134);
            break;
        case 70:
            https_trace(135);
            break;
        case 71:
            https_trace(136);
            break;
        case 80:
            https_trace(137);
            break;
        case 90:
            https_trace(138);
            break;
        case 100:
            https_trace(139);
            break;
        case 1:
            https_trace(96);
            break;
        case 2:
            https_trace(97);
            g_https_alert_flag = 1;
            break;
        case 4:
            https_trace(98);
            break;
        case 6:
            https_trace(99);
            break;
        }
    }
    if (where & 4) {
        switch (ret & 0xff) {
        case 0:
            https_trace(80);
            break;
        case 10:
            https_trace(81);
            break;
        case 20:
            https_trace(82);
            break;
        case 30:
            https_trace(83);
            break;
        case 40:
            https_trace(84);
            break;
        case 41:
            https_trace(85);
            break;
        case 42:
            https_trace(86);
            break;
        case 43:
            https_trace(87);
            break;
        case 44:
            https_trace(88);
            break;
        case 45:
            https_trace(89);
            break;
        case 46:
            https_trace(90);
            break;
        case 47:
            https_trace(91);
            break;
        case 21:
            https_trace(144);
            break;
        case 22:
            https_trace(145);
            break;
        case 48:
            https_trace(146);
            break;
        case 49:
            https_trace(147);
            break;
        case 50:
            https_trace(148);
            break;
        case 51:
            https_trace(149);
            break;
        case 60:
            https_trace(150);
            break;
        case 70:
            https_trace(151);
            break;
        case 71:
            https_trace(152);
            break;
        case 80:
            https_trace(153);
            break;
        case 90:
            https_trace(154);
            break;
        case 100:
            https_trace(155);
            break;
        case 1:
            https_trace(112);
            break;
        case 2:
            https_trace(113);
            break;
        case 4:
            https_trace(114);
            break;
        case 6:
            https_trace(115);
            break;
        }
    }
    if (g_https_sslver == 2) {
        if (g_https_msg_len > 0) {
            if (g_https_trace_level == 3) {
                https_busy_wait();
            }
            memset(g_https_msg, 0, 50);
            g_https_msg_len = 0;
        }
        return;
    }
    if (g_https_acc1_len > 0 && (where & 4)) {
        if (g_https_trace_level == 3) {
            https_busy_wait();
        }
        memset(g_https_acc1, 0, 256);
        g_https_acc1_len = 0;
        return;
    }
    if (g_https_acc2_len > 0 && (where & 8)) {
        if (g_https_trace_level == 3) {
            https_busy_wait();
        }
        memset(g_https_acc2, 0, 256);
        g_https_acc2_len = 0;
    }
}

/* BIO callback: appends len bytes of src to accumulator 1 (type 130) or 2
   (type 131), up to 255 bytes. Does nothing if ret < 0; returns ret. */
// src: OPENBN src/http/scehttps.c https_accum
int bio_dump_cb(void *unused1, int type, const char *src, int len, int unused5, int ret) {
    int n;

    if (ret < 0) {
        return ret;
    }

    if (type == 130) {
        n = g_https_acc1_len;
        if (n >= 255) {
            return ret;
        }
        if (n + len < 255) {
            memcpy(g_https_acc1 + n, src, len);
            g_https_acc1_len = g_https_acc1_len + len;
        } else {
            memcpy(g_https_acc1 + n, src, 255 - n);
            g_https_acc1_len = 255;
        }
    } else if (type == 131) {
        n = g_https_acc2_len;
        if (n >= 255) {
            return ret;
        }
        if (n + len < 255) {
            memcpy(g_https_acc2 + n, src, len);
            g_https_acc2_len = g_https_acc2_len + len;
        } else {
            memcpy(g_https_acc2 + n, src, 255 - n);
            g_https_acc2_len = 255;
        }
    }
    return ret;
}

void https_busy_wait(void);

void https_trace(int c);

/* certificates loaded from files (ca_num entries in x509_list), the one given from memory, and the user's key */
extern X509 **x509_list;

extern int ca_num;

extern X509 *user_cert_X509;

extern EVP_PKEY *user_pkey;

extern void (*free_func)(void *);

// src: OPENBN src/http/scehttps.c sceHTTPSTerminate
int sceHTTPSTerminate(void) {
    int i;

    if (x509_list != 0) {
        for (i = 0; i < ca_num; i++) {
            if (x509_list[i] != 0) {
                X509_free(x509_list[i]);
            }
        }
        free_func(x509_list);
        x509_list = 0;
    }
    if (user_cert_X509 != 0) {
        X509_free(user_cert_X509);
        user_cert_X509 = 0;
    }
    if (user_pkey != 0) {
        EVP_PKEY_free(user_pkey);
        user_pkey = 0;
    }
    SSL_library_cleanup();
    return 0;
}
