// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 ONLY | libraries > rsa > sslc > sslc_extra_tables_f1.c */
/* NETHTTP.BIN: remaining RSA SSL-C, RCOM, and libhttp method and parameter tables. */
// src: OPENBN ref/sslc-2.1.0 SSL-C / RCOM / libhttp tables

extern unsigned int D_00715370[];
extern unsigned int D_007153A0[];
extern unsigned int D_007153A8[];
extern unsigned int D_00718600[];
extern unsigned int D_00718608[];
extern unsigned int D_007186B0[];
extern unsigned int D_007186B8[];
extern unsigned int D_00718720[];
extern unsigned int D_00718728[];
extern unsigned int D_00718B60[];
extern unsigned char D_007191B0[];
extern unsigned int D_00719208[];
extern unsigned int D_00719948[];
extern unsigned char D_007199C8[];
extern unsigned int D_00719AB0[];
extern unsigned int D_00719AB8[];
extern unsigned int D_00719AE0[];
extern unsigned int D_0071A098[];
extern unsigned int D_0071B2D0[];
extern unsigned int D_0071B500[];
extern unsigned int D_0071D590[];
extern unsigned int SSLv23_data[];
extern unsigned int TLSv1_data[];
extern unsigned int Write_dump_buf_len[];
extern unsigned char X509_free[];
extern unsigned char X509_new[];
extern unsigned char d2i_X509[];
extern unsigned char i2d_X509[];
extern unsigned int meth[];
extern unsigned int sceHTTPLibCListSema[];
extern unsigned char ssl23_default_timeout[];
extern unsigned char ssl23_get_cipher[];
extern unsigned char ssl23_get_cipher_by_char[];
extern unsigned char ssl23_num_ciphers[];
extern unsigned char ssl23_put_cipher_by_char[];
extern unsigned char ssl23_read[];
extern unsigned char ssl23_write[];
extern unsigned char ssl2_clear[];
extern unsigned char ssl2_ctrl[];
extern unsigned char ssl2_ctx_ctrl[];
extern unsigned char ssl2_default_timeout[];
extern unsigned char ssl2_free[];
extern unsigned char ssl2_get_cipher[];
extern unsigned char ssl2_get_cipher_by_char[];
extern unsigned char ssl2_new[];
extern unsigned char ssl2_num_ciphers[];
extern unsigned char ssl2_peek[];
extern unsigned char ssl2_pending[];
extern unsigned char ssl2_put_cipher_by_char[];
extern unsigned char ssl2_read[];
extern unsigned char ssl2_shutdown[];
extern unsigned char ssl2_write[];
extern unsigned char ssl3_clear[];
extern unsigned char ssl3_ctrl[];
extern unsigned char ssl3_ctx_ctrl[];
extern unsigned char ssl3_default_timeout[];
extern unsigned char ssl3_free[];
extern unsigned char ssl3_get_cipher[];
extern unsigned char ssl3_get_cipher_by_char[];
extern unsigned char ssl3_new[];
extern unsigned char ssl3_num_ciphers[];
extern unsigned char ssl3_peek[];
extern unsigned char ssl3_pending[];
extern unsigned char ssl3_put_cipher_by_char[];
extern unsigned char ssl3_read[];
extern unsigned char ssl3_renegotiate[];
extern unsigned char ssl3_renegotiate_check[];
extern unsigned char ssl3_shutdown[];
extern unsigned char ssl3_write[];
extern unsigned char ssl_bad_method[];
extern unsigned char ssl_ok[];
extern unsigned char ssl_return_zero[];
extern unsigned char ssl_undefined_function[];
extern unsigned int time_func[];
extern unsigned char tls1_clear[];
extern unsigned char tls1_default_timeout[];
extern unsigned char tls1_free[];
extern unsigned char tls1_new[];
extern unsigned int user_cert_X509[];
extern unsigned int x509_list[];

unsigned int sceHTTPLibCListSema[2] = { 0 };

unsigned int x509_list[2] = { 0 };

unsigned int Write_dump_buf_len[2] = { 0 };

unsigned int meth[2] = { 0 };

unsigned int user_cert_X509[2] = { 0 };

unsigned int D_00715370[2] = { 0 };

unsigned int D_007153A0[2] = { 0 };

unsigned int D_007153A8[2] = { 0 };

unsigned int time_func[2] = { 0 };

unsigned int D_00718600[2] = { 0 };

unsigned int D_00718608[2] = { 0 };

unsigned int D_007186B0[2] = { 0 };

unsigned int D_007186B8[2] = { 0 };

unsigned int D_00718720[2] = { 0 };

unsigned int D_00718728[2] = { 0 };

unsigned int SSLv23_data[24] = {
    0x00000301U, (unsigned int)tls1_new, (unsigned int)tls1_clear, (unsigned int)tls1_free,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl_undefined_function, (unsigned int)ssl23_read,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl23_write, (unsigned int)ssl_undefined_function,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl_ok, (unsigned int)ssl3_ctrl,
    (unsigned int)ssl3_ctx_ctrl, (unsigned int)ssl23_get_cipher_by_char,
    (unsigned int)ssl23_put_cipher_by_char, (unsigned int)ssl_return_zero, (unsigned int)ssl23_num_ciphers,
    (unsigned int)ssl23_get_cipher, (unsigned int)ssl_bad_method, (unsigned int)ssl23_default_timeout,
    0x00000000U, 0x00000000U, 0x00000000U,
};

unsigned int D_00718B60[24] = {
    0x00000002U, (unsigned int)ssl2_new, (unsigned int)ssl2_clear, (unsigned int)ssl2_free,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl_undefined_function, (unsigned int)ssl2_read,
    (unsigned int)ssl2_peek, (unsigned int)ssl2_write, (unsigned int)ssl2_shutdown, (unsigned int)ssl_ok,
    (unsigned int)ssl_ok, (unsigned int)ssl2_ctrl, (unsigned int)ssl2_ctx_ctrl,
    (unsigned int)ssl2_get_cipher_by_char, (unsigned int)ssl2_put_cipher_by_char,
    (unsigned int)ssl2_pending, (unsigned int)ssl2_num_ciphers, (unsigned int)ssl2_get_cipher,
    (unsigned int)ssl_bad_method, (unsigned int)ssl2_default_timeout, 0x00000000U, 0x00000000U, 0x00000001U,
};

unsigned int D_00719208[24] = {
    0x00000300U, (unsigned int)ssl3_new, (unsigned int)ssl3_clear, (unsigned int)ssl3_free,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl_undefined_function, (unsigned int)ssl3_read,
    (unsigned int)ssl3_peek, (unsigned int)ssl3_write, (unsigned int)ssl3_shutdown,
    (unsigned int)ssl3_renegotiate, (unsigned int)ssl3_renegotiate_check, (unsigned int)ssl3_ctrl,
    (unsigned int)ssl3_ctx_ctrl, (unsigned int)ssl3_get_cipher_by_char,
    (unsigned int)ssl3_put_cipher_by_char, (unsigned int)ssl3_pending, (unsigned int)ssl3_num_ciphers,
    (unsigned int)ssl3_get_cipher, (unsigned int)ssl_bad_method, (unsigned int)ssl3_default_timeout,
    (unsigned int)D_007191B0, 0x00000000U, 0x00000001U,
};

unsigned int D_00719948[2] = { 0 };

unsigned int TLSv1_data[24] = {
    0x00000301U, (unsigned int)tls1_new, (unsigned int)tls1_clear, (unsigned int)tls1_free,
    (unsigned int)ssl_undefined_function, (unsigned int)ssl_undefined_function, (unsigned int)ssl3_read,
    (unsigned int)ssl3_peek, (unsigned int)ssl3_write, (unsigned int)ssl3_shutdown,
    (unsigned int)ssl3_renegotiate, (unsigned int)ssl3_renegotiate_check, (unsigned int)ssl3_ctrl,
    (unsigned int)ssl3_ctx_ctrl, (unsigned int)ssl3_get_cipher_by_char,
    (unsigned int)ssl3_put_cipher_by_char, (unsigned int)ssl3_pending, (unsigned int)ssl3_num_ciphers,
    (unsigned int)ssl3_get_cipher, (unsigned int)ssl_bad_method, (unsigned int)tls1_default_timeout,
    (unsigned int)D_007199C8, 0x00000000U, 0x00000000U,
};

unsigned int D_00719AB0[2] = { 0 };

unsigned int D_00719AB8[2] = { 0 };

unsigned int D_00719AE0[4] = {
    (unsigned int)i2d_X509, (unsigned int)d2i_X509, (unsigned int)X509_new, (unsigned int)X509_free,
};

unsigned int D_0071A098[2] = { 0 };

unsigned int D_0071B2D0[2] = { 0 };

unsigned int D_0071B500[4] = { 0 };

unsigned int D_0071D590[2] = { 0 };
