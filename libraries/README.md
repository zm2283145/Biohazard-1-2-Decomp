# Libraries: other companies' code

The games were built with this code, but nobody at Capcom wrote it for them. You can ignore it to work on the games:
their own code is in [src/](../src).

Folders go by company, then by library.

| Folder | What it is |
|---|---|
| [sony/](sony) | Sony: the PlayStation 2 libraries, its web pages library (libhttp), the disc check (DNAS), Medius, the network settings screens and configuration library |
| [rsa/](rsa) | RSA Security: SSL-C (secure connections, derived from SSLeay and OpenSSL) and RCOM (encryption and certificates) |
| [cri/](cri) | CRI: sound and video playback |
| [access/](access) | ACCESS: turning typed kana into kanji |
| [open_source/](open_source) | Free software: the C library (newlib), the compiler's helpers (libgcc), zlib |
| [unidentified/](unidentified) | Library functions whose maker is not known |

A file is filed by what it holds: its function names, then its opening comment and what it includes. A folder called
`not_identified/` holds a company's code whose library nobody has worked out. A name like `func_002B5F98` says nothing yet.

## Copies in several programs

Several programs carry their own copy of a library, from a different version of it. The usual program's files are in the
library's folder. A copy built into another program is in a folder named `copy_in_` and that program's name on the disc:
`copy_in_main/` (the main executable), `copy_in_netwk/`, `copy_in_nethttp/`, `copy_in_netdnas/` or `copy_in_insdnas/`. So
`rsa/rcom/copy_in_netdnas/` is the disc check's own copy of RCOM.

`rsa/rcom/lent_to_disc_check/` is neither: RCOM files listed with the secure web program, from which the disc check
also builds.

A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.
The files in a `copy_in_insdnas/` folder have no suffix, but only File 2 has that program.

The authors' notices are in the files and in [THIRD_PARTY.md](../THIRD_PARTY.md).

The other pages here are made by `python -I tools/signs.py`.
