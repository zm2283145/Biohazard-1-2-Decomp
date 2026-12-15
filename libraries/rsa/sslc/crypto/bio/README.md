# Bio

**You are in:** [start](../../../../README.md) > [libraries](../../../..) > [rsa](../../..) > [sslc](../..) > [crypto](..) > **bio**

**This folder:** BIO: SSL-C's input and output streams.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [b_print.c](b_print.c) | Both games | `BIO_printf` |
| [bf_buff.c](bf_buff.c) | Both games | `BIO_f_buffer` |
| [bio_acc.c](bio_acc.c) | Both games |  |
| [bio_lib_int_ctrl.c](bio_lib_int_ctrl.c) | Both games |  |
| [bio_lib_pop.c](bio_lib_pop.c) | Both games |  |
| [bss_file.c](bss_file.c) | Both games | `BN_get_default_exp_table` |
| [bss_file_1.c](bss_file_1.c) | Both games | `BIO_s_file` |
| [bss_file_file_ctrl.c](bss_file_file_ctrl.c) | Both games |  |
| [bss_file_scan.c](bss_file_scan.c) | Both games |  |
| [bss_mem.c](bss_mem.c) | Both games | `BIO_s_mem`, `BIO_new_mem` |
| [bss_mem_1.c](bss_mem_1.c) | Both games | `BIO_s_socket` |
| [bss_mem_mem_ctrl.c](bss_mem_mem_ctrl.c) | Both games |  |
| [bss_mem_scan.c](bss_mem_scan.c) | Both games |  |
| [bss_sock.c](bss_sock.c) | Both games |  |
| [bss_sock_new.c](bss_sock_new.c) | Both games |  |

Made by `tools/signs.py`.
