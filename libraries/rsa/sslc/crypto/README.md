# Crypto

**You are in:** [start](../../../README.md) > [libraries](../../..) > [rsa](../..) > [sslc](..) > **crypto**

**This folder:** SSL-C's cryptography: the extra data slots here, and a folder for each other part.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [asn1/](asn1) | ASN.1: encoding and decoding certificates and keys | 1 |
| [bio/](bio) | BIO: SSL-C's input and output streams | 7 |
| [bn/](bn) | Arithmetic on big numbers | 0 |
| [des/](des) | DES encryption | 0 |
| [dh/](dh) | Diffie-Hellman key exchange | 6 |
| [dsa/](dsa) | DSA signatures | 1 |
| [err/](err) | Reporting errors | 1 |
| [evp/](evp) | EVP: one interface to the ciphers and digests | 7 |
| [hmac/](hmac) | HMAC message authentication | 0 |
| [lhash/](lhash) | Hash tables | 0 |
| [md5/](md5) | MD5 digests | 5 |
| [objects/](objects) | Object identifiers and their names | 1 |
| [pem/](pem) | PEM: keys and certificates as text | 0 |
| [rc2/](rc2) | RC2 encryption | 0 |
| [rc4/](rc4) | RC4 encryption | 1 |
| [rsa/](rsa) | RSA keys and signatures, and the default RSA and Diffie-Hellman methods | 17 |
| [sha/](sha) | SHA digests | 0 |
| [stack/](stack) | Stacks: SSL-C's growable lists | 0 |
| [x509/](x509) | X.509 certificates: finding, reading and checking them | 3 |

## Files here

| File | Game | Functions |
|---|---|---|
| [ex_data.c](ex_data.c) | Both games |  |
| [ex_data_crypto_get_ex_new_index.c](ex_data_crypto_get_ex_new_index.c) | Both games |  |

Made by `tools/signs.py`.
