# X509

**You are in:** [start](../../../../README.md) > [libraries](../../../..) > [rsa](../../..) > [sslc](../..) > [crypto](..) > **x509**

**This folder:** X.509 certificates: finding, reading and checking them.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [by_dir.c](by_dir.c) | Both games | `X509_LOOKUP_hash_dir` |
| [by_dir_1.c](by_dir_1.c) | Both games | `X509_LOOKUP_file` |
| [by_dir_get_cert_by_subject.c](by_dir_get_cert_by_subject.c) | Both games |  |
| [x509_d2.c](x509_d2.c) | Both games |  |
| [x509_lu.c](x509_lu.c) | Both games | `X509_STORE_new` |
| [x509_lu_1.c](x509_lu_1.c) | Both games |  |
| [x509_serial_buf.c](x509_serial_buf.c) | Both games |  |
| [x509_st_ctx.c](x509_st_ctx.c) | Both games |  |
| [x509_time.c](x509_time.c) | Both games |  |
| [x509_v3.c](x509_v3.c) | Both games |  |
| [x509name.c](x509name.c) | Both games |  |

Made by `tools/signs.py`.
