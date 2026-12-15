// cc: ee-gcc2.9-991111+as210 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > rsa > sslc > ssl > s3_pkt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (s3_pkt.c).
   The SSL 3 and TLS record layer: reading, checking and decrypting records, building and sending them, applying a
   change of cipher, and sending alerts. */

/* ssl/s3_pkt.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */
#include <stdio.h>
#include <errno.h>
#include "nethttp/sslc-2.1.0/crypto/evp/evp.h"
#include "ssl/crypto/buffer/buffer.h"
#include "nethttp/sslc-2.1.0/ssl/ssl_locl.h"
#ifndef NOPROTO

int ssl3_write_pending(SSL *s, int type, char *buf, unsigned int len);

int do_change_cipher_spec(SSL *ssl);

#else

int ssl3_write_pending();

int do_change_cipher_spec();

#endif

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_read_n
#line 99

/* @bug: both branches of the final test add n to packet_length, where a read that does not extend should set it;
   harmless while the caller clears it. */
int ssl3_read_n(s, n, max, extend)
SSL *s;
int n;
int max;
int extend;
{
    int i, off, newb;

    /* if there is stuff still in the buffer from a previous read,
     * and there is more than we want, take some. */
    if (s->s3->rbuf.left >= (int)n) {
        if (extend) {
            s->packet_length += n;
        } else {
            s->packet = &(s->s3->rbuf.buf[s->s3->rbuf.offset]);
            s->packet_length = n;
        }
        s->s3->rbuf.left -= n;
        s->s3->rbuf.offset += n;
        return (n);
    }

    /* else we need to read more data */
    if (!s->read_ahead) {
        max = n;
    }
    /* RCOM: clamp on the size actually allocated (ssl3_alloc_read_buf) */
    if (max > s->s3->rbuf.alloc_size) {
        max = s->s3->rbuf.alloc_size;
    }

    /* First check if there is some left or we want to extend */
    off = 0;
    if ((s->s3->rbuf.left != 0) || ((s->packet_length != 0) && extend)) {
        newb = s->s3->rbuf.left;
        if (extend) {
            /* Copy bytes back to the front of the buffer
             * Take the bytes already pointed to by 'packet'
             * and take the extra ones on the end. */
            off = s->packet_length;
            if (s->packet != s->s3->rbuf.buf) {
                memcpy(s->s3->rbuf.buf, s->packet, newb + off);
            }
        } else if (s->s3->rbuf.offset != 0) { /* so the data is not at the start of the buffer */
            memcpy(s->s3->rbuf.buf, &(s->s3->rbuf.buf[s->s3->rbuf.offset]), newb);
            s->s3->rbuf.offset = 0;
        }

        s->s3->rbuf.left = 0;
    } else {
        newb = 0;
    }

    /* So we now have 'newb' bytes at the front of
     * s->s3->rbuf.buf and need to read some more in on the end
     * We start reading into the buffer at 's->s3->rbuf.offset'
     */
    s->packet = s->s3->rbuf.buf;

    while (newb < n) {
        clear_sys_error();
        if (s->rbio != NULL) {
            s->rwstate = SSL_READING;
            i = BIO_read(s->rbio, (char *)&(s->s3->rbuf.buf[off + newb]), max - newb);
        } else {
#line 149 /* the line number is part of the binary */
            SSLerr(150, 211);
            i = -1;
        }

        if (i <= 0) {
            s->s3->rbuf.left += newb;
            return (i);
        }
        newb += i;
    }

    /* record used data read */
    if (newb > n) {
        s->s3->rbuf.offset = n + off;
        s->s3->rbuf.left = newb - n;
    } else {
        s->s3->rbuf.offset = 0;
        s->s3->rbuf.left = 0;
    }

    if (extend) {
        s->packet_length += n;
    } else {
        s->packet_length += n;
    }
    s->rwstate = SSL_NOTHING;
    return (n);
}

/* Call this to get a new input record.
 * It will return <= 0 if more data is needed, normally due to an error
 * or non-blocking IO.
 * When it finishes, one packet has been decoded and can be found in
 * ssl->s3->rrec.type   - is the type of record
 * ssl->s3->rrec.data,  - data
 * ssl->s3->rrec.length, - number of bytes
 */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_get_record
#line 190

int ssl3_get_record(s)
SSL *s;
{
    int ssl_major, ssl_minor, al;
    int n, i, ret = -1;
    SSL3_BUFFER *rb;
    SSL3_RECORD *rr;
    SSL_SESSION *sess;
    unsigned char *p;
    unsigned char md[EVP_MAX_MD_SIZE];
    short version;
    unsigned int mac_size;
    int clear = 0, extra;

    rr = &(s->s3->rrec);
    rb = &(s->s3->rbuf);
    sess = s->session;

    if (s->options & SSL_OP_MICROSOFT_BIG_SSLV3_BUFFER) {
        extra = SSL3_RT_MAX_EXTRA;
    } else {
        extra = 0;
    }

again:
    /* check if we have the header */
    if ((s->rstate != SSL_ST_READ_BODY) || (s->packet_length < SSL3_RT_HEADER_LENGTH)) {
        n = ssl3_read_n(s, SSL3_RT_HEADER_LENGTH, SSL3_RT_MAX_PACKET_SIZE, 0);
        if (n <= 0) {
            return (n); /* error or non-blocking */
        }
        s->rstate = SSL_ST_READ_BODY;

        p = s->packet;

        /* Pull apart the header into the SSL3_RECORD */
        rr->type = *(p++);
        ssl_major = *(p++);
        ssl_minor = *(p++);
        version = (ssl_major << 8) | ssl_minor;
        rr->length = (((unsigned int)p[0]) << 8) | ((unsigned int)p[1]);
        p += 2;

        /* Lets check version */
        if (s->first_packet) {
            s->first_packet = 0;
        } else {
            if (version != s->version) {
#line 243 /* the line number is part of the binary */
                SSLerr(143, 267);
                /* Send back error using their
                 * version number :-) */
                s->version = version;
                al = SSL_AD_PROTOCOL_VERSION;
                goto f_err;
            }
        }

        if ((version >> 8) != SSL3_VERSION_MAJOR) {
            SSLerr(143, 267);
            goto err;
        }

        if (rr->length > (unsigned int)SSL3_RT_MAX_ENCRYPTED_LENGTH + extra) {
            al = SSL_AD_RECORD_OVERFLOW;
            SSLerr(143, 198);
            goto f_err;
        }

        if (rr->length > (unsigned int)(s->s3->rbuf.alloc_size - SSL3_RT_HEADER_LENGTH)) {
            if (!ssl3_alloc_read_buf(s, rr->length + SSL3_RT_HEADER_LENGTH)) {
                SSLerr(143, 33);
                al = SSL_AD_INTERNAL_ERROR;
                goto f_err;
            }
        }

        s->rstate = SSL_ST_READ_BODY;
    }

    /* get and decode the data */
    if (s->rstate == SSL_ST_READ_BODY) {
        if (rr->length > (s->packet_length - SSL3_RT_HEADER_LENGTH)) {
            i = rr->length;
            /*-(s->packet_length-SSL3_RT_HEADER_LENGTH); */
            n = ssl3_read_n(s, i, i, 1);
            if (n <= 0) {
                return (n); /* error or non-blocking io */
            }
        }
        s->rstate = SSL_ST_READ_HEADER;
    }

    /* At this point, we have the data in s->packet and there should be
     * s->packet_length bytes, we must not 'overrun' this buffer :-)
     * One of the following functions will copy the data from the
     * s->packet buffer */

    rr->input = &(s->packet[SSL3_RT_HEADER_LENGTH]);

    /* ok, we can now read from 's->packet' data into 'rr'
     * rr->input points at rr->length bytes, which
     * need to be copied into rr->data by either
     * the decryption or by the decompression
     * When the data is 'copied' into the rr->data buffer,
     * rr->input will be pointed at the new buffer */

    /* Set the state for the following operations */
    s->rstate = SSL_ST_READ_HEADER;

    /* We now have - encrypted [ MAC [ compressed [ plain ] ] ]
     * rr->length bytes of encrypted compressed stuff. */

    /* check is not needed I belive */
    if (rr->length > (unsigned int)SSL3_RT_MAX_ENCRYPTED_LENGTH + extra) {
        al = SSL_AD_RECORD_OVERFLOW;
        SSLerr(143, 150);
        goto f_err;
    }

    /* decrypt in place in 'rr->input' */
    rr->data = rr->input;

    if (!s->method->ssl3_enc->enc(s, 0)) {
        al = SSL_AD_DECRYPT_ERROR;
        goto f_err;
    }
#ifdef TLS_DEBUG
    printf("dec %d\n", rr->length);
    {
        int z;
        for (z = 0; z < rr->length; z++) {
            printf("%02X%c", rr->data[z], ((z + 1) % 16) ? ' ' : '\n');
        }
    }
    printf("\n");
#endif
    /* r->length is now the compressed data plus mac */
    if ((sess == NULL) || (s->enc_read_ctx == NULL) || (s->read_hash == NULL)) {
        clear = 1;
    }

    if (!clear) {
        mac_size = s->read_hash_size;

        if (rr->length > SSL3_RT_MAX_COMPRESSED_LENGTH + extra + mac_size) {
            al = SSL_AD_RECORD_OVERFLOW;
            SSLerr(143, 205);
            goto f_err;
        }
        /* check MAC for rr->input' */
        if (rr->length < mac_size) {
            al = SSL_AD_DECODE_ERROR;
            SSLerr(143, 160);
            goto f_err;
        }
        rr->length -= mac_size;
        i = s->method->ssl3_enc->mac(s, md, 0);
        if (memcmp(md, &(rr->data[rr->length]), mac_size) != 0) {
            al = SSL_AD_BAD_RECORD_MAC;
            SSLerr(143, 113);
            ret = -1;
            goto f_err;
        }
    }

    /* r->length is now just compressed */

    if (rr->length > (unsigned int)SSL3_RT_MAX_PLAIN_LENGTH + extra) {
        al = SSL_AD_RECORD_OVERFLOW;
        SSLerr(143, 146);
        goto f_err;
    }

    rr->off = 0;
    /* So at this point the following is true
     * ssl->s3->rrec.type   is the type of record
     * ssl->s3->rrec.length == number of bytes in record
     * ssl->s3->rrec.off    == offset to first valid byte
     * ssl->s3->rrec.data   == where to take bytes from, increment
     *             after use :-).
     */

    /* we have pulled in a full packet so zero things */
    s->packet_length = 0;

    /* just read a 0 length packet */
    if (rr->length == 0) {
        goto again;
    }

    return (1);
f_err:
    ssl3_send_alert(s, SSL3_AL_FATAL, al);
err:
    return (ret);
}

/* Call this to write data
 * It will return <= 0 if not all data has been sent or non-blocking IO.
 */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_write_bytes
#line 425

int ssl3_write_bytes(s, type, buf, len)
SSL *s;
int type;
char *buf;
int len;
{
    unsigned int tot, n, nw;
    int i;
    void (*cb)() = NULL;
    void *cbarg = NULL;

    s->rwstate = SSL_NOTHING;
    tot = s->s3->wnum;
    s->s3->wnum = 0;

    if (SSL_state(s) & SSL_ST_INIT) {
        if (!s->in_handshake) {
            if (s->handshake_func == NULL) {
#line 478 /* the line number is part of the binary */
                SSLerr(159, 1101);
                return (-1);
            }
            i = s->handshake_func(s);
            if (i < 0) {
                return (i);
            }
            if (i == 0) {
                SSLerr(159, 229);
                return (-1);
            }
        }
    }

    n = (len - tot);
    for (;;) {
        if (n > s->wbuf_size) {
            nw = s->wbuf_size;
        } else {
            nw = n;
        }

        i = ssl3_lwrite(s, type, &(buf[tot]), nw);
        if (!s->in_handshake) {
            if (s->app_data_cb != NULL) {
                cb = s->app_data_cb;
                cbarg = s->app_data_cb_arg;
            } else if (s->ctx->ctx_app_data_cb != NULL) {
                cb = s->ctx->ctx_app_data_cb;
                cbarg = s->ctx->ctx_app_data_cb_arg;
            }
            if (cb != NULL) {
                cb(s, 8, cbarg);
            }
        }
        if (i <= 0) {
            s->s3->wnum = tot;
            return (i);
        }

        if (type == SSL3_RT_HANDSHAKE) {
            ssl3_finish_mac(s, (unsigned char *)&(buf[tot]), i);
        }

        if (i == (int)n) {
            return (tot + i);
        }

        n -= i;
        tot += i;
    }
}

/* if s->s3->wbuf.left != 0, we need to call this */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_lwrite
int ssl3_lwrite(s, type, buf, len)
SSL *s;
int type;
char *buf;
int len;
{
    unsigned char *p, *plen;
    int i, mac_size, clear = 0;
    SSL3_RECORD *wr;
    SSL3_BUFFER *wb;
    SSL_SESSION *sess;

    if (s->s3->wbuf.left != 0) {
        return (ssl3_write_pending(s, type, buf, len));
    }

    if (s->s3->alert_dispatch) {
        i = ssl3_dispatch_alert(s);
        if (i <= 0) {
            return (i);
        }
    }

    if (len == 0) {
        return (len);
    }

    wr = &(s->s3->wrec);
    wb = &(s->s3->wbuf);
    sess = s->session;

    if ((sess == NULL) || (s->enc_write_ctx == NULL) || (s->write_hash == NULL)) {
        clear = 1;
    }

    if (clear) {
        mac_size = 0;
    } else {
        mac_size = s->write_hash_size;
    }

    p = wb->buf;

    *(p++) = type & 0xff;
    wr->type = type;

    *(p++) = (s->version >> 8);
    *(p++) = s->version & 0xff;

    plen = p;
    p += 2;

    wr->data = p;
    wr->length = (int)len;
    wr->input = (unsigned char *)buf;

    memcpy(wr->data, wr->input, wr->length);
    wr->input = wr->data;

    if (mac_size != 0) {
        if (s->method->ssl3_enc->mac(s, &(p[wr->length]), 1) <= 0) {
            goto err;
        }
        wr->length += mac_size;
        wr->input = p;
        wr->data = p;
    }

    s->method->ssl3_enc->enc(s, 1);

    /* SSL-C: the fork's s2n is the indexed form */
    plen[0] = (unsigned char)(((wr->length) >> 8) & 0xff);
    plen[1] = (unsigned char)((wr->length) & 0xff);
    plen += 2;

    wr->type = type;
    wr->length += SSL3_RT_HEADER_LENGTH;

    wb->left = wr->length;
    wb->offset = 0;

    s->s3->wpend_tot = len;
    s->s3->wpend_buf = buf;
    s->s3->wpend_type = type;
    s->s3->wpend_ret = len;

    return (ssl3_write_pending(s, type, buf, len));
err:
    return (-1);
}

#line 689 /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_write_pending
#line 690

int ssl3_write_pending(s, type, buf, len)
SSL *s;
int type;
char *buf;
unsigned int len;
{
    int i;

    /* XXXX */
    if ((s->s3->wpend_tot > (int)len) || (s->s3->wpend_buf != buf) || (s->s3->wpend_type != type)) {
        SSLerr(160, SSL_R_BAD_WRITE_RETRY);
        return (-1);
    }

    for (;;) {
        clear_sys_error();
        if (s->wbio != NULL) {
            s->rwstate = SSL_WRITING;
            i = BIO_write(s->wbio, (char *)&(s->s3->wbuf.buf[s->s3->wbuf.offset]), (unsigned int)s->s3->wbuf.left);
        } else {
            SSLerr(160, SSL_R_BIO_NOT_SET);
            i = -1;
        }
        if (i == s->s3->wbuf.left) {
            s->s3->wbuf.left = 0;
            s->rwstate = SSL_NOTHING;
            return (s->s3->wpend_ret);
        } else if (i <= 0) {
            return (i);
        }
        s->s3->wbuf.offset += i;
        s->s3->wbuf.left -= i;
    }
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c do_change_cipher_spec
int do_change_cipher_spec(s)
SSL *s;
{
    int i;
    unsigned char *sender;
    int slen;
    void (*cb)() = NULL;
    int state, new_state;

    if (s->state & SSL_ST_ACCEPT) {
        i = SSL3_CHANGE_CIPHER_SERVER_READ;
        new_state = SSL3_ST_CW_CHANGE_A;
    } else {
        i = SSL3_CHANGE_CIPHER_CLIENT_READ;
        new_state = SSL3_ST_CR_CHANGE_A;
    }

    if (s->info_callback != NULL) {
        cb = s->info_callback;
    } else if (s->ctx->info_callback != NULL) {
        cb = s->ctx->info_callback;
    }

    if (cb != NULL) {
        state = s->state;
        s->state = new_state;
        cb(s, SSL_CB_CONNECT_LOOP, 1);
        s->state = state;
    }

    if (s->s3->tmp.key_block == NULL) {
        s->session->cipher = s->s3->tmp.new_cipher;
        if (!s->method->ssl3_enc->setup_key_block(s)) {
            return (0);
        }
    }

    if (!s->method->ssl3_enc->change_cipher_state(s, i)) {
        return (0);
    }

    /* we have to record the message digest at
     * this point so we can get it before we read
     * the finished message */
    if ((s->state & SSL_ST_CONNECT) || (s->s3->flags & 0x10)) {
        sender = s->method->ssl3_enc->server_finished;
        slen = s->method->ssl3_enc->server_finished_len;
    } else {
        sender = s->method->ssl3_enc->client_finished;
        slen = s->method->ssl3_enc->client_finished_len;
    }

    if (!s->method->ssl3_enc->final_finish_mac(s, (s->s3->finish_dgst1), (s->s3->finish_dgst2), sender, slen,
                                               &(s->s3->tmp.finish_md[0]))) {
        return (0);
    } else {
        return (1);
    }
}

/* SSL-C: ssl3_send_alert returns an int */
// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_send_alert
int ssl3_send_alert(s, level, desc)
SSL *s;
int level;
int desc;
{
    int ret;

    /* Map tls/ssl alert value to correct one */
    desc = s->method->ssl3_enc->alert_value(desc);
    if (desc < 0) {
        return (1);
    }
    /* If a fatal one, remove from cache */
    if ((level == 2) && (s->session != NULL)) {
        SSL_CTX_remove_session(s->ctx, s->session);
    }

    s->s3->alert_dispatch = 1;
    s->s3->send_alert[0] = level;
    s->s3->send_alert[1] = desc;
    if (s->s3->wbuf.left == 0) { /* data still being written out */
        ret = ssl3_dispatch_alert(s);
    } else {
        /* data still being written out, we will get written
         * some time in the future */
        ret = -1;
    }
    return (ret);
}

// src: OPENBN ref/sslc-2.1.0/ssl/s3_pkt.c ssl3_dispatch_alert
int ssl3_dispatch_alert(s)
SSL *s;
{
    int i, j;
    void (*cb)() = NULL;
    void *arg = NULL;
    int ret = 0;

    s->s3->alert_dispatch = 0;
    i = ssl3_lwrite(s, SSL3_RT_ALERT, &(s->s3->send_alert[0]), 2);
    if (i <= 0) {
        s->s3->alert_dispatch = 1;
    } else {
        /* If it is important, send it now.  If the message
         * does not get sent due to non-blocking IO, we will
         * not worry too much. */
        if (s->s3->send_alert[0] == SSL3_AL_FATAL) {
            BIO_flush(s->wbio);
        }

        if (s->debug) {
            s->rwstate = SSL_WRITING;
            ret = BIO_flush(s->wbio);
            if (ret < 0) {
                if (BIO_should_write(s->wbio)) {
                    s->s3->alert_dispatch = 1;
                }
                return (-1);
            }
            s->rwstate = SSL_NOTHING;
        }

        if (s->info_callback != NULL) {
            cb = s->info_callback;
        } else if (s->ctx->info_callback != NULL) {
            cb = s->ctx->info_callback;
        }

        if (cb != NULL) {
            j = (s->s3->send_alert[0] << 8) | s->s3->send_alert[1];
            cb(s, SSL_CB_WRITE_ALERT, j);
        }

        cb = NULL;
        if (s->alert_info_cb != NULL) {
            cb = s->alert_info_cb;
            arg = s->alert_info_cb_arg;
        } else if (s->ctx->ctx_alert_info_cb != NULL) {
            cb = s->ctx->ctx_alert_info_cb;
            arg = s->ctx->ctx_alert_info_cb_arg;
        }

        if (cb != NULL) {
            j = (s->s3->send_alert[0] << 8) | s->s3->send_alert[1];
            cb(s, SSL_CB_WRITE_ALERT, j, arg);
        }
    }
    return (i);
}
