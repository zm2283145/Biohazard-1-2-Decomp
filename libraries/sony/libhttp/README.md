# Libhttp

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libhttp**

**This folder:** Sony's web pages library (HTTP).

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [func_00C0A5B0.c](func_00C0A5B0.c) | Both games | `sceHTTPLibCleanUp` |
| [func_00C0A570.c](func_00C0A570.c) | Both games | `sceHTTPLibAbortIO` |
| [func_00C0B7D0.c](func_00C0B7D0.c) | Both games | `xfree` |
| [func_00C0C3E8.c](func_00C0C3E8.c) | Both games | `sceHTTPLibTerminateMemory` |
| [func_00C0D0F0.c](func_00C0D0F0.c) | Both games | `sceHTTPSRecv` |
| [func_00C0D088.c](func_00C0D088.c) | Both games | `sceHTTPSSend` |
| [func_00C0D138.c](func_00C0D138.c) | Both games | `sceHTTPSClose` |
| [func_00C07A08.c](func_00C07A08.c) | Both games | `sceHTTPIsAbsoluteURI` |
| [func_00C07CB8.c](func_00C07CB8.c) | Both games | `sceHTTPFreeHeaderList` |
| [func_00C09FD0.c](func_00C09FD0.c) | Both games | `sceHTTPLibCleanUpThreads` |
| [func_00C04570.c](func_00C04570.c) | Both games | `search` |
| [func_00C04740.c](func_00C04740.c) | Both games | `sceHTTPDestroy` |
| [func_00C07690.c](func_00C07690.c) | Both games | `sceHTTPCloneURI` |
| [func_00C07798.c](func_00C07798.c) | Both games | `sceHTTPFreeURI` |
| [func_00C09670.c](func_00C09670.c) | Both games | `open_thread` |
| [http_access.c](http_access.c) | Both games | `lap_start`, `laptime`, `io_interrupted`, `io_aborted`, `sceHTTPGetResponse` and 2 more |
| [http_client.c](http_client.c) | Both games | `sceHTTPCreate`, `hashed_send`, `transaction`, `sceHTTPRequest`, `readline` |
| [http_connect.c](http_connect.c) | Both games | `connect_proxy`, `open_connection`, `http_open` |
| [http_date_to_time.c](http_date_to_time.c) | Both games | `sceHTTPLibDateToTime` |
| [http_get_option.c](http_get_option.c) | Both games | `sceHTTPGetOption` |
| [http_gettime.c](http_gettime.c) | Both games | `sceHTTPLibGetTime` |
| [http_io.c](http_io.c) | Both games | `sceHTTPLibRestartThreads`, `sceHTTPAbort`, `sceHTTPClose` |
| [http_misc.c](http_misc.c) | Both games | `sceHTTPCleanUpResponse`, `sceHTTPGetSocketError`, `sceHTTPGetResolveError`, `sceHTTPLibReleaseDateTimer`, `lmalloc_terminate` and 1 more |
| [http_set_option.c](http_set_option.c) | Both games | `sceHTTPSetOption` |
| [http_threads.c](http_threads.c) | Both games | `recv_stream`, `send_stream`, `run_http_receive_worker_semaphore_loop_candidate`, `run_http_send_worker_semaphore_loop_candidate`, `http_receive_timeout_callback_advance_counter_and_wake_waiter_candidate` and 3 more |
| [http_transfer.c](http_transfer.c) | Both games | `sceHTTPLibRecv`, `sceHTTPLibSend` |
| [http_vectors.c](http_vectors.c) | Both games | `url_encoded_lenN`, `freevec` |
| [httpmd5.c](httpmd5.c) | Both games | `MD5Update`, `MD5Final`, `MD5Transform`, `Encode`, `Decode` and 2 more |
| [https_access.c](https_access.c) | Both games | `sceHTTPSSetDefaultOption`, `sceHTTPSClearErrnum`, `sceHTTPGetSSLError`, `flowpoint_output` |
| [obj_001487F0.gcc.c](obj_001487F0.gcc.c) | Both games | `sceHTTPLibGetMemoryFunctionRA`, `sceHTTPFreeMemory` |
| [obj_001504F0.gcc.c](obj_001504F0.gcc.c) | Both games | `sceHTTPLibInitIO` |
| [obj_001504F0.gcc_1.c](obj_001504F0.gcc_1.c) | Both games | `sceHTTPLibTerminateIO` |
| [scebase64.c](scebase64.c) | Both games | `sceBASE64Encoder`, `sceBASE64LineDecoder` |
| [scehttp.c](scehttp.c) | Both games | `istoken`, `sceHTTPLibSkipToken`, `sceHTTPLibSkipWS`, `delete_auto_headers`, `send_request` and 15 more |
| [scehttp_assemble.c](scehttp_assemble.c) | Both games | `assemble_request` |
| [scehttp_cleanup_response.c](scehttp_cleanup_response.c) | Both games | `cleanup_response` |
| [scehttp_headers.c](scehttp_headers.c) | Both games | `prepare_headers`, `get_content_length` |
| [scehttp_http_line_accum.c](scehttp_http_line_accum.c) | Both games | `getline` |
| [scehttp_http_status_has_no_body.c](scehttp_http_status_has_no_body.c) | Both games | `must_without_content` |
| [scehttp_http_status_is_redirect.c](scehttp_http_status_is_redirect.c) | Both games | `check_state` |
| [scehttp_mem.c](scehttp_mem.c) | Both games | `xcalloc`, `pool_init`, `sceHTTPInitMemory`, `pool_malloc`, `pool_realloc` and 8 more |
| [scehttpauth.c](scehttpauth.c) | Both games | `cvthex`, `digest_skey`, `digest_entity`, `digest_response`, `addlist` and 8 more |
| [scehttpauth_basic.c](scehttpauth_basic.c) | Both games | `sceHTTPSetBasicAuth` |
| [scehttpauth_parse.c](scehttpauth_parse.c) | Both games | `sceHTTPParseAuth`, `sceHTTPParseAuthInfo`, `sceHTTPVerifyAuthInfo` |
| [scehttpauth_setdigest.c](scehttpauth_setdigest.c) | Both games | `sceHTTPSetDigestAuth` |
| [scehttpdate.c](scehttpdate.c) | Both games | `digit2`, `digit4`, `maketime` |
| [scehttpdate_http_parse_month.c](scehttpdate_http_parse_month.c) | Both games | `month3` |
| [scehttpdate_http_parse_weekday.c](scehttpdate_http_parse_weekday.c) | Both games | `wkday` |
| [scehttpdate_parse.c](scehttpdate_parse.c) | Both games | `rfc_date2time`, `asctime_date2time`, `sceHTTPLibTimeToDate` |
| [scehttpdate_weekday_long.c](scehttpdate_weekday_long.c) | Both games | `weekday` |
| [scehttpheader.c](scehttpheader.c) | Both games | `sceHTTPAddHeaderList`, `sceHTTPLibCloneHeaderList`, `sceHTTPLibCatHeaderList` |
| [scehttpheader_delete.c](scehttpheader_delete.c) | Both games | `sceHTTPLibDelHeaderByName` |
| [scehttpredirect.c](scehttpredirect.c) | Both games | `sceHTTPSetRedirection` |
| [scehttpredirect_free.c](scehttpredirect_free.c) | Both games | `sceHTTPFreeLocations` |
| [scehttpredirect_parse.c](scehttpredirect_parse.c) | Both games | `sceHTTPParseLocations` |
| [scehttps.c](scehttps.c) | Both games | `ssl_info_cb`, `https_alert_cb`, `bio_dump_cb`, `sceHTTPSTerminate` |
| [scehttps_https_ssl_setup.c](scehttps_https_ssl_setup.c) | Both games | `https_init_common`, `create_cert_time`, `verify_cert_expiration`, `signal_output`, `print_cert_info` and 1 more |
| [scehttps_open.c](scehttps_open.c) | Both games | `sceHTTPSOpen` |
| [scehttps_scehttpsinit.c](scehttps_scehttpsinit.c) | Both games | `sceHTTPSInit`, `sceHTTPSInitCertFromMemory` |
| [scehttps_verify.c](scehttps_verify.c) | Both games | `ssl_verify_cb` |
| [scehttpstr.c](scehttpstr.c) | Both games | `to_upper`, `sceHTTPLibStrsave`, `sceHTTPLibStrnsave`, `sceHTTPLibStrcatsave`, `sceHTTPLibVStrcat` and 4 more |
| [scehttpuri.c](scehttpuri.c) | Both games | `sceHTTPParseURI`, `sceHTTPUnparseURI`, `sceHTTPFindAbsoluteURI` |
| [sceurl.c](sceurl.c) | Both games | `url_encoded_len` |
| [sceurl_escapen.c](sceurl_escapen.c) | Both games | `sceURLLibEscapeN` |
| [sceurl_unescape.c](sceurl_unescape.c) | Both games | `url_ishex`, `url_decoded_len`, `url_hexval`, `sceURLUnescape`, `sceURLEscape` |
| [xmalloc.c](xmalloc.c) | Both games | `xmalloc` |
| [xrealloc.c](xrealloc.c) | Both games | `xrealloc` |

Made by `tools/signs.py`.
