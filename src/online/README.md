# Online

**You are in:** [start](../README.md) > [src](..) > **online**

**This folder:** Everything for playing online: the lobby, the game session, the connection, the secure web and disc check.

Built into GAME.BIN, the main executable, NETWK.BIN, SUBMAIN.BIN, NETAQ.BIN, NETHTTP.BIN, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

See also:

- [libraries/sony](../../libraries/sony): Sony's libhttp, DNAS disc check, Medius and network settings screens
- [libraries/rsa](../../libraries/rsa): RSA's secure connections and certificates

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [connection/](connection) | Talking to the online servers: the network connection itself | 309 |
| [disc_check/](disc_check) | Sony's online disc check: the steps that run and set it up. The rest of it is in libraries/ | 10 |
| [game_session/](game_session) | An online game while it runs: joining it, passing messages, who owns which item | 132 |
| [lobby/](lobby) | The online lobby: logging in, rooms, chat, mail | 2,466 |
| [secure_web/](secure_web) | Fetching secure web pages: the game's side of it. The rest of it is in libraries/ | 32 |

Made by `tools/signs.py`.
