# Secure web

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **secure web**

**This folder:** Fetching secure web pages: the game's side of it. The rest of it is in libraries/.

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cp_http.c](cp_http.c)

| Function | What it does |
|---|---|
| `HttpTaskInitialize` | Clears the header lists and the first transfer slot, starts libhttp with the browser's allocator and loads the one CA certificate for libhttps |
| `HttpTaskPull` | Hands out a free transfer slot (there is one), cleared and set to run the state table; 0 when none is free |
| `HttpTaskPullCheck` | Returns 1 when a transfer slot is free |
| `http_test_proc` | A transfer's `run`: calls the handler of its state |
| `func_00712A80` |  |
| `func_00712A90` |  |
| `is_sjis` |  |
| `http_test_09` | State 9: frees what the request made, the libhttp client and the URLs, and steps on |
| `http_test_18` | State 18: has read_room_file_by_number fill the buffer for the number at url + 9, and steps on |
| `http_test_10` | States 10 and 12: the transfer is over; turns the interface-problem checks back on |
| `http_test_12` |  |
| `http_test_15` | States 15 and 17: the transfer is over |
| `http_test_17` |  |
| `http_test_11` | State 11, after an error: releases as much as error_stage says was set up (each case falls into the next), turns libhttp's error into the number left in ... |
| `http_test_00` | State 0: picks by the URL's scheme what to do: a file, one of the three pages built into memory, a request to the lobby server, or a request over the network |
| `http_test_07` | State 7: closes the connection and goes by the status code: follows a redirection, asks for the user's name and password on 401 and 407, notes other errors, ... |
| `http_test_08` | State 8: answers the server's or the proxy's authentication challenge (Basic or Digest) and sends the request again |
| `http_test_03` | State 3: sets the request's options, step 0, and the Referer and no-cache headers, step 1 |
| `http_test_13` | State 13: sends the request through the lobby server instead: the URL, or for a POST the URL and each form field encoded |
| `http_test_14` | State 14: when the first word of D_0062EB70 is negative or the caller set abort, marks the request as failed (unk_D 2, error 0x11, nothing to release) and goes ... |
| `func_00714A40` | Takes in a part of the lobby server's reply (the size is the rest of the announced length, 0x600 while more parts follow, and always leaves a byte for the ... |
| `http_test_04` | State 4: opens the connection, step 0, and waits for libhttp to answer, step 1; steps 10 and 11 leave the error |
| `http_test_05` | State 5: sends the request, step 0, and waits for libhttp to answer, step 1; steps 10 and 11 leave the error |

### [lb_dr2.c](lb_dr2.c)

| Function | What it does |
|---|---|
| `http_test_06` | State 6: copies the response body into the transfer's buffer, converted to Shift-JIS when asked and the page is not already in it |
| `http_test_01` | State 1: parses the request's URL, and the proxy URLs the flags ask for |

### [lb_t.c](lb_t.c)

| Function | What it does |
|---|---|
| `get_CA_size` |  |

### [lb_z07.c](lb_z07.c)

| Function | What it does |
|---|---|
| `HttpTaskCleanup` |  |

### [lb_z08.c](lb_z08.c)

| Function | What it does |
|---|---|
| `http_test_02` |  |

### [lb_z09.c](lb_z09.c)

| Function | What it does |
|---|---|
| `http_test_16` |  |

### [lb_z10.c](lb_z10.c)

| Function | What it does |
|---|---|
| `http_test_19` |  |
| `http_test_20` |  |

### [lb_z121.c](lb_z121.c)

| Function | What it does |
|---|---|
| `HttpTaskPush` |  |

### [nethttp_table_data_f1.c](nethttp_table_data_f1.c)

**File 1 only.**

### [nethttp_table_data_f2.c](nethttp_table_data_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
