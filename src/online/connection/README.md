# Connection

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **connection**

**This folder:** Talking to the online servers: the network connection itself.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ave_rpc_bind.c](ave_rpc_bind.c)

| Function | What it does |
|---|---|
| `Ave_SifBindRpc` | Creates the RPC semaphore if needed and binds to the network library's RPC server, retrying until it is there |
| `Ave_SifCallRpc` | Calls the network library through RPC, waiting for the answer, or without waiting when non-blocking calls are on |
| `Ave_SifCallRpcNb` | Starts a non-blocking RPC call to the network library; returns AVE_ERR_RPC when the previous one is still running or the call fails |

### [ave_rpc_receive.c](ave_rpc_receive.c)

| Function | What it does |
|---|---|
| `Ave_TcpRecv` | Reads up to len bytes (at most 970 at a time) from a TCP socket into buf and returns the count |

### [ave_rpc_semaphore.c](ave_rpc_semaphore.c)

| Function | What it does |
|---|---|
| `Ave_SifCallRpcSemaWait` | Waits for the semaphore that guards the network RPC buffer |
| `Ave_SifCallRpcSemaSignal` | Releases the semaphore that guards the network RPC buffer |
| `Ave_TcpClose` | Asks the network library to close a TCP socket and returns its result |

### [ave_tcp_send.c](ave_tcp_send.c)

| Function | What it does |
|---|---|
| `Ave_TcpSend` | Sends len bytes on a TCP socket, at most 970 per call, and returns the last call's result |

### [ave_wrap.c](ave_wrap.c)

| Function | What it does |
|---|---|
| `Ave_SifUnBindRpc` | Forgets the RPC binding by clearing Ave_wrap_sif |
| `Ave_SifCallRpcEnd` | Returns 1 when no call to the wrapper is in progress, 0 while one is |
| `Ave_TcpInitialize` | Brings the network interface up: sends ifFlag and ifKind in the first two argument words of the buffer (AVE_FN_TCP_INITIALIZE) |
| `Ave_TcpTerminate` | Takes the network interface down (AVE_FN_TCP_TERMINATE) |
| `Ave_Ifconfig` | Gives the interface its address, netmask and broadcast address (AVE_FN_IFCONFIG) |
| `Ave_Ifdown` | Removes the address of the interface (AVE_FN_IFDOWN) |
| `Ave_SetOpt` | Sets option number option of TCP connection sock to the len bytes at src (AVE_FN_SET_OPT; at most 256 bytes fit) |
| `Ave_TcpOpen` | Opens a TCP connection to address addr, port port (AVE_FN_TCP_OPEN) |
| `Ave_TcpAbort` | Aborts TCP connection sock (AVE_FN_TCP_ABORT) |
| `Ave_TcpDelete` | Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE) |
| `Ave_RouteAdd` | Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0, the default route) |
| `Ave_RouteDel` | Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL) |
| `Ave_PppInit` | Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT) |
| `Ave_PppDisp` | Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP) |
| `Ave_PppStart` | Dials with the connection settings: phyMode, isPppoe and lineMode go in the three argument words; the payload (AveConfigArgs) gets the two modem chat scripts, ... |
| `Ave_PppFinish` | Hangs up the PPP connection (AVE_FN_PPP_FINISH) |
| `Ave_PppSetOption` | Sets PPP option number option to the len bytes at src (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen: option 1 with a 4-byte value) |
| `Ave_NdgInit` | Starts the Ethernet layer of the wrapper (AVE_FN_NDG_INIT) |
| `Ave_NdgDisp` | Stops the Ethernet layer of the wrapper (AVE_FN_NDG_DISP) |
| `Ave_NdgStart` | Starts the Ethernet link in mode phyMode (sent in the first argument word; AVE_FN_NDG_START) |
| `Ave_NdgPolling` | Asks whether the Ethernet link is up (AVE_FN_NDG_POLLING) |
| `Ave_NdgFinish` | Stops the Ethernet link (AVE_FN_NDG_FINISH) |
| `Ave_DhcpInit` | Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT) |
| `Ave_DhcpDisp` | Stops the DHCP client of the wrapper (AVE_FN_DHCP_DISP) |
| `Ave_DhcpTimer` | Returns the state of the DHCP client (AVE_FN_DHCP_TIMER); seen: the connect steps take 3 as address obtained and negative as failed |
| `Ave_DhcpReleaseNb` | Gives the leased address back (AVE_FN_DHCP_RELEASE_NB); dhcpArg is sent as given (seen: 5) |
| `Ave_DnsDisp` | Stops the resolver (AVE_FN_DNS_DISP) |
| `Ave_DnsGetTicket` | Starts looking up host name name (copied with at most 511 characters and always terminated; AVE_FN_DNS_GET_TICKET) |
| `Ave_DnsReleaseTicket` | Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET) |
| `Ave_DnsLookUp` | Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP); when the result is not negative stores the address found in \*addr |
| `Ave_DgGetDeviceInfo` | Reads device record number selector from the AVE module (AVE_FN_DG_GET_DEVICE_INFO; the game always asks for record 0) and stores its first three words in ... |
| `Ave_DgSelectDevice` | Tells the AVE module to use the device with this id, the one Ave_DgGetDeviceInfo read (AVE_FN_DG_SELECT_DEVICE) |

### [ave_wrap_results.c](ave_wrap_results.c)

| Function | What it does |
|---|---|
| `Ave_GetOpt` | Reads option number option of TCP connection sock (AVE_FN_GET_OPT) |
| `Ave_TcpStat` | Reads the state of TCP connection sock (AVE_FN_TCP_STAT) |
| `Ave_PppStatus` | Reads the status of the PPP connection (AVE_FN_PPP_STATUS) and copies it to \*out (AveInfo: phase, speed, error, the DNS servers PPP was given) |
| `Ave_PppGetUsbDeviceId` | Reads the USB device id of the PPP (modem) device (AVE_FN_PPP_GET_USB_DEVICE_ID) into \*out |
| `Ave_DhcpGetDns` | Reads what DHCP gave for name resolution (AVE_FN_DHCP_GET_DNS): copies the domain name string to domain and the two DNS server addresses to \*primaryDns and ... |
| `Ave_DhcpGetGateway` | Reads the router (gateway) address DHCP gave into \*out (AVE_FN_DHCP_GET_GATEWAY) |
| `Ave_DhcpGetIfInfo` | Reads the address and netmask DHCP gave, and a third word (seen: its caller drops it), into \*address, \*netmask and \*broadcast (AVE_FN_DHCP_GET_IF_INFO) |
| `Ave_DnsInit` | Starts the resolver with domain name domain (an empty string when NULL) and the DNS servers primaryDns and secondaryDns (AVE_FN_DNS_INIT) |
| `Ave_DgGetDeviceInfoNum` | Asks the AVE module how many device records it has for the network devices (AVE_FN_DG_GET_DEVICE_INFO_NUM) and, when the result is not negative, stores the ... |
| `Ave_DgGetOption` | Reads interface option number option (AVE_FN_DG_GET_OPTION) |
| `Ave_DhcpRequestNb` | Starts a DHCP request without waiting for the answer (AVE_FN_DHCP_REQUEST_NB) |

### [byte_swap_buffer.c](byte_swap_buffer.c)

| Function | What it does |
|---|---|
| `swapb` | Reverses the order of n bytes in a buffer |

### [byte_swap_halfword.c](byte_swap_halfword.c)

| Function | What it does |
|---|---|
| `CngNetSwapByteU16` | Returns a 16-bit value with its two bytes swapped |

### [cnlbsh.c](cnlbsh.c)

| Function | What it does |
|---|---|
| `write_col_numeric` | Writes the width lowest decimal digits of value at out (no terminator) |

### [connect_disconnect_step.c](connect_disconnect_step.c)

| Function | What it does |
|---|---|
| `prot_02` | Disconnects, a step a call; returns NET_STEP_STOPPED and goes back to the first protocol step when done, 0 before |
| `InetDisconnectAll` |  |

### [connection_setup.c](connection_setup.c)

| Function | What it does |
|---|---|
| `InetConnectInitialize` | Clears the network connection state and marks the socket as unset |
| `LobbyToMcsInitSocket` | Stores the lobby's socket for the online session and sets its TCP options |
| `LobbyToMcsInit` | Starts the online session after the lobby: stores the number of players and our player number, the line speed (from PPP for modem devices, else 99900 bps) in ... |
| `InetDnsSetAll` | Empties both host-name caches and starts the DNS resolver with the servers set by hand, or else the ones PPP or DHCP gave |
| `InetConnectStart` | Returns 1 |

### [cpinet_connect.c](cpinet_connect.c)

| Function | What it does |
|---|---|
| `InetConnectAll` | Runs one step of the network connection routine (InetConnectAllCore runs one handler per call) and returns the step's result: 0 while it is busy, else ... |

### [cpinet_dns_ticket.c](cpinet_dns_ticket.c)

| Function | What it does |
|---|---|
| `CpInetDnsGetTicket` | Asks the network library for a DNS ticket; any failure is returned as -1 |
| `CpInetDnsReleaseTicket` | Gives a DNS ticket back to the network library; any failure is returned as -1 |

### [cpinet_http_tables.c](cpinet_http_tables.c)

| Function | What it does |
|---|---|
| `CpInetHttpInitialize` | Creates the HTTP layer's two semaphores the first time, and clears its tables and error codes |

### [cpinet_layers.c](cpinet_layers.c)

| Function | What it does |
|---|---|
| `CpInetPppFinish` | Finishes the PPP connection and marks the interface as stopping |
| `CpInetPppCleanup` | Releases the PPP module and clears its started flag |
| `CpInetNdgInitialize` | Starts the Ethernet (NDG) layer and sets its started flag |
| `CpInetNdgPolling` | Asks the Ethernet (NDG) layer whether the link is up |
| `CpInetNdgFinish` | Stops the Ethernet (NDG) link and marks the interface as stopping |
| `CpInetNdgCleanup` | Releases the Ethernet (NDG) layer and clears its started flag |
| `CpInetDhcpInitialize` | Starts the DHCP module and sets its started flag |
| `CpInetDhcpRequestNb` | Starts a DHCP request without waiting for the answer; the two values go straight to the AVE call |
| `CpInetDhcpGetGateway` | Reads the gateway (router) address that DHCP assigned into \*out |
| `CpInetTcpDelayCloseReset` | Resets the count of TCP sockets closing with a delay |

### [cpinet_ndg_up.c](cpinet_ndg_up.c)

| Function | What it does |
|---|---|
| `CpInetNdgIfUp` | Marks the Ethernet (NDG) interface as up, with no problem |

### [cpinet_own.c](cpinet_own.c)

| Function | What it does |
|---|---|
| `CpInetTcpAbort` | Aborts a TCP socket; AVE's result is passed back unchanged |
| `CpInetTcpDelete` | Deletes \*sock (when open) and marks it closed |
| `http_wait_thread` | The HTTP thread's pause between polls |
| `CpInetHttpSignalThread` | Waits 64 ticks to let the HTTP thread run |

### [cpinet_sleep.c](cpinet_sleep.c)

| Function | What it does |
|---|---|
| `al_cbfunc` | The alarm handler: wakes the thread whose id arg points to |
| `CpInetDelayThread` | Sleeps for ms ticks of the alarm clock; al_cbfunc wakes the thread |

### [cpinet_startup.c](cpinet_startup.c)

| Function | What it does |
|---|---|
| `CpInetInitialize` | Resets the network interface state and binds to the network library's RPC server |

### [cpinet_tcp_and_ppp.c](cpinet_tcp_and_ppp.c)

| Function | What it does |
|---|---|
| `CpInetTcpInitialize` | Brings the network interface up for the device in use: its type (NET_DEV_\*) and driver pick the pair passed to Ave_TcpInitialize |
| `CpInetPppInitialize` | Starts the PPP module and sets its initialised flag |
| `CpInetTcpGetOption` | Reads a TCP socket's two options into buf; returns the first error |
| `CpInetTcpSetOption` | Sets a TCP socket's options from buf; returns the first error |
| `CpInetTcpGetStatus` | Asks the IOP for a socket's state and maps its code (-1, 0..10) to the game's 0..11 |
| `CpInetPppGetStatus` | Reads the IOP's PPP status into o and maps its phase (0..9) and detail (0..13) codes to the game's numbering |

### [cpinet_tcp_close.c](cpinet_tcp_close.c)

| Function | What it does |
|---|---|
| `CpInetTcpClose` | Closes a TCP socket, sets the handle to -1 and returns any error |

### [cpinet_tcp_receive.c](cpinet_tcp_receive.c)

| Function | What it does |
|---|---|
| `CpInetTcpRecv` | Receives up to len bytes from a TCP socket into buf; AVE's result is passed back unchanged |

### [device_and_session_start.c](device_and_session_start.c)

| Function | What it does |
|---|---|
| `DeviceModuleInitialize_blocking` | Sets up the network devices at start-up: resets all network settings, loads the AVE TCP module, copies Sony's device list into the device table when its module ... |
| `CngNetMcsP2PInit` | Sets up the three message buffers of a peer-to-peer session (8 KiB each) and resets its state |
| `CngSessionStart_online` | Joins the session the server set up: the members in order, ourselves, and the mcs session on its socket |

### [ipstr.c](ipstr.c)

| Function | What it does |
|---|---|
| `parse_ipv4_string` | "a.b.c.d" with one to three digits in each part: a \| b &lt;&lt; 8 \| c &lt;&lt; 16 \| d &lt;&lt; 24, or 0 for anything else |

### [mcs_session_attend.c](mcs_session_attend.c)

| Function | What it does |
|---|---|
| `mcsls_r0_init` | Moves the online session to status 1 |
| `mcsls_r0_wait_attend` | Sends the attendance sync command every 30 frames until all players have joined |
| `mcsls_r0_pingpong` | Eight rounds of pings with every player, then each player's best, worst and average round trip (ours: over the others) |

### [mcs_session_drop.c](mcs_session_drop.c)

| Function | What it does |
|---|---|
| `mcsls_syssend_command_drop2` | Puts a player-drop message (a system message of 3 bytes) into the receive queue as if the system had sent it: which player dropped and who is the host now |
| `mcsls_get_error_code` | Returns the session's error code: the critical error's plus 100 when there is one, else the plain one |
| `mcsls_critical_error` | Records a critical session error with the given code |
| `CCnNetMsg_CnShareMSGDAT` | Copies a message queue's record (its 20-byte header, not the bytes it holds) |
| `CCnNetMsg_Construct` | Copies a message queue's record, so that a reader can look ahead without moving the original |

### [mcs_session_start.c](mcs_session_start.c)

| Function | What it does |
|---|---|
| `mcsls_r0_wait_start` | Once the start hold is released (mcsls_run_game_move, called straight after mcsls_init), tells the others once (sync flag 2), then waits until every live ... |
| `mcsls_r0_start_init` | Marks the session as past its start-up and moves it to status 5 (running) |
| `mcsls_r0_game_move` | Sends the queued app messages once enough time has passed since the last send; tries again next time when the send window has no room |
| `mcsls_app_push_is_ready` | Tells whether the send queue has room for n bytes of application data |
| `mcsls_app_push` | Appends an app message (n bytes, tagged with our player number) to the outgoing queue; error 5 when it does not fit |
| `mcsls_app_que_send` | Moves waiting app messages (up to 200 bytes, splitting a longer one into fragments) into app data packets, when the send window and our own queue have room |
| `mcsls_app_que_recv_is_stock` | Tells whether any live player has received data waiting |
| `mcsls_calc_master_id` | Returns the index of the first live player, who acts as the master, or -1 |
| `mcsls_app_que_recv_rot` | Moves the next packet of each player's received queue to the game's queue, joining a fragmented one, and drops a player who left once its last packet is taken; ... |
| `mcsls_app_pull` | Takes the next tagged piece of application data from the receive queue: \*data points at it inside the queue and \*tag gets its 4-bit tag |
| `mcsls_app_purge` | Drops the application data already read from the receive queue and moves what is left to the front |
| `mcsls_r0_user_drop` | Empty handler for a player dropping out |
| `mcsls_r0_error` | Empty handler for an error |
| `mcsls_r0_close` | Empty handler for closing the session |
| `mcsls_send` | Sends the queued bytes to the server, as many whole packets as mcsls_send_size_get allows; a keep-alive packet first when nothing has gone out for a second or ... |
| `mcsls_recv` | Reads what came in on the session's socket: each message's head byte gives its length and the next its sender (low 4 bits) and kind (high 4) |

### [mcs_session_state.c](mcs_session_state.c)

| Function | What it does |
|---|---|
| `mcsls_set_status` | Moves the online session to a status and clears its step counters |
| `mcsls_set_error` | Records an error code and moves the session to the error status, unless it is already there |
| `mcsls_send_size_get` | How many bytes of whole packets in q fit the socket's free send window (keeping 7,682 bytes spare), at most 200; a 40-byte packet in it is reported as error 5 |

### [mcs_session_sync.c](mcs_session_sync.c)

| Function | What it does |
|---|---|
| `mcsls_check_syncflag` | Returns 1 when every live player has sent sync flag `flag`. For flag 4 the session's needed sync level n counts instead: 1 when exactly the player count less n ... |
| `mcsls_send_command_syncfrag` | Sends the session command that tells the other players this player reached a sync point |
| `mcsls_send_command_ping` | Sends the session ping command with an id and the current network time |
| `mcsls_send_command_app_data` | Queues an app data packet (length, tag with our player number, data) for ourselves and sends it to the others; a 40-byte packet is padded by one byte and its ... |

### [mcs_session_update.c](mcs_session_update.c)

| Function | What it does |
|---|---|
| `CCnNetMsgBob_CnReadU16` | Reads a 16-bit value from a byte-swapped message |
| `CCnNetMsgBob_CnReadU8` | Reads one byte from a byte-swapped message |
| `mcsls_get_execute_state` | Returns 1 while the session is still starting up, and 0 once the game is running |
| `mcsls_run_game_move` | Releases the session's start hold, which mcsls_r0_wait_start waits on |
| `mcsls_move` | One frame of the session: the clock, receiving, the current state's step, sending, ageing the byte counters each second and watching for a stalled session or a ... |
| `mcsls_init` | Sets up the mcs session over sock for num players (we are me): the state cleared, every player alive, the byte queues and the clocks |
| `f2_func_001CC130` |  |

### [message_buffer_append.c](message_buffer_append.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_Write` | Appends n bytes to a message, and raises a session error when they do not fit |

### [message_buffer_big_endian.c](message_buffer_big_endian.c)

| Function | What it does |
|---|---|
| `CngNet_MSGBOB_ReadU16` | Reads a 16-bit value from a message and swaps its bytes |

### [message_buffer_float.c](message_buffer_float.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_WriteFloat32` | Appends a float to a message |
| `CngNet_MSG_ReadFloat32` | Reads a float from a message |

### [message_buffer_read_write.c](message_buffer_read_write.c)

| Function | What it does |
|---|---|
| `CngNet_MSG_Read` | Reads n bytes from a message into dst, and raises a session error when fewer are left |
| `CngNet_MSG_ReadTop` | Moves a message's read position back to the start |
| `CngNet_MSG_WriteU8` | Appends one byte to a message |
| `CngNet_MSG_ReadU8` | Reads one byte from a message |
| `CngNet_MSG_ReadU32` | Reads a 32-bit value from a message |
| `CngNet_MSG_WriteU16` | Appends a 16-bit value to a message |
| `CngNet_MSG_ReadU16` | Reads a 16-bit value from a message |

### [net_connection.c](net_connection.c)

| Function | What it does |
|---|---|
| `InetDnsCacheInitialize` | Empties the cache of the last eight host names InetDnsGetIPAddress looked up |
| `InetDnsGetIPAddress` | Resolves name to an address, a step a call: a dotted address or one of the last eight looked up at once, else a DNS query |
| `_device_check` | For an Ethernet device, checks for a device change; if there is one, the interface is down and AVE accepts the new device, its id is stored in the device's ... |
| `InetConnectAllCore` | Logs (InetDbgPrint, compiled out) and runs the connection handler for \*handler (NET_HANDLER_\*: prot_00 to prot_02), passing it the connection's step, ... |
| `prot_00` | One frame of the dial-up (PPP) connection, a modem or PPPoE on an Ethernet adaptor; a static or DHCP Ethernet connection is handed to prot_01 |
| `prot_01` | One frame of the Ethernet connection, static or DHCP: brings TCP and Ethernet up, sets the address (static) or waits for DHCP's lease, adds the default route, ... |

### [net_devices.c](net_devices.c)

| Function | What it does |
|---|---|
| `DeviceGetOptionalStatus` | The device in use, for the lobby: its vendor and product ids, whether the USB keyboard is ready, and for modem-type devices (types 2 and 3) the link speed / ... |
| `DeviceSelectInitialize` | When no device is in use, clears the device list and sets both counts to -1, so the next DeviceUpdateStatus reads it again |
| `DeviceRollbackDriver` | Releases the Ethernet device in use and remembers that it did |

### [net_if.c](net_if.c)

| Function | What it does |
|---|---|
| `CpInetTcpOpen` | Opens a TCP connection to dest's address and port (Ave_TcpOpen) |
| `CpInetPppSetOption` | Sets AVE PPP option 1 (4 bytes) from \*src |
| `CpInetPppGetUsbDeviceID` | Returns the USB device id of the modem from AVE (Ave_PppGetUsbDeviceId) when that call returns 1, else -1 |
| `CpInetNdgSetConfig` | Sets the interface's address and netmask from the pair in addrMask (Ave_Ifconfig), with the broadcast address worked out from them |
| `CpInetNdgGetStatus` | Reads AVE interface option 8 (4 bytes) into buf |
| `CpInetDhcpGetIfInfo` | Reads the address and netmask DHCP got into the pair in addrMask; the broadcast address AVE also gives is dropped |
| `CpInetDhcpGetDns` | Reads the domain name DHCP gave into domain and the two DNS servers into dnsServers |
| `CpInetDhcpReleaseNb` | Gives the address DHCP lent (the first of addrMask) back to the server (Ave_DhcpReleaseNb); the game passes 5 as dhcpParam |
| `CpInetDevSelect` | Tells the AVE module to use the device with this id (Ave_DgSelectDevice) |
| `CpInetPppIfUp` | Marks the PPP interface as up, with no problem |

### [net_interface_ave.c](net_interface_ave.c)

| Function | What it does |
|---|---|
| `CpInetTerminate` | Clears the pending network event, the connection state and the error-check switch, then forgets the AVE wrapper's RPC binding (Ave_SifUnBindRpc) |
| `common_error` | Passes an AVE result code through unchanged; the CpInet calls return their AVE result through it |
| `CpInetTcpNbCallEnd` | Returns nonzero when the AVE wrapper has no RPC call in flight (Ave_SifCallRpcEnd), taken as an s16 |
| `CpInetInterfaceProblemEnable` | Turns CpInetInterfaceProblem's checks on (enable nonzero) or off |
| `CpInetInterfaceProblem` | Checks the connection and returns its problem code (0 for none, else NET_IF_ERR_\*) |
| `CpInetTcpTerminate` | Takes the AVE interface down, clears its started flag, marks the interface down (NET_IF_DOWN) and forgets any connection problem |
| `CpInetTcpSend` | Sends len bytes of data on sock |
| `CpInetDnsInitialize` | Starts the resolver with the domain name and two DNS servers (Ave_DnsInit) and marks DNS started |
| `CpInetDnsDispose` | Stops the resolver and clears its started flag |
| `CpInetDnsLookUp` | Asks for lookup id's answer; on success the address is in \*addr |
| `CpInetPppGetDns` | Reads the PPP link's details (Ave_PppStatus) into out[0-5]: the local address, a second address-sized word, the two DNS servers and two more words |
| `CpInetPppGetATScript` | Gives the modem chat scripts for a device: the first and second scripts (the second is always empty) |
| `CpInetPppIfDown` | Clears the connected flag and marks the interface closed (NET_IF_CLOSED) |
| `CpInetNdgStart` | Starts the Ethernet link in link mode phyMode and marks the interface connecting (NET_IF_CONNECTING) |
| `CpInetNdgIfDown` | Clears the interface's address (Ave_Ifdown), clears the connected flag and marks the interface closed (NET_IF_CLOSED) |
| `CpInetRouteAdd` | Adds a route to dest through gateway (the Ethernet steps pass 0 and the gateway DHCP gave) and marks the route set |
| `CpInetRouteDel` | Deletes the route to dest through gateway and clears the route flag |
| `CpInetDhcpDispose` | Stops AVE's DHCP client and clears its started flag |
| `CpInetDhcpTimer` | Returns AVE's DHCP state: negative on a failure, 3 once an address is bound (seen: the LAN steps wait for 3) |
| `CpInetDevChanged` | Checks for a device change (AVE has a new device record) |
| `CpInetDevGetStatus` | Forgets the kept device change and reads AVE's device record (Ave_DgGetDeviceInfo): the device's id into \*deviceId; the other two words are dropped |
| `wait_http_static_sema` | Takes the socket layer's lock (a semaphore) |
| `signal_http_static_sema` | Releases the socket layer's lock |
| `CpInetInterfaceGetStatus` | Returns the network interface status |
| `CpInetGetStatus` | Returns the network interface's problem code (0 when there is none); CpInetInterfaceGetStatus gives its status |

### [net_path_and_log.c](net_path_and_log.c)

| Function | What it does |
|---|---|
| `SlashToBackslash` | Turns every '/' of a path into a backslash |
| `InetDbgPrint` | The network code's log, compiled out: it does nothing |

### [net_sockets.c](net_sockets.c)

| Function | What it does |
|---|---|
| `sceNetGlueHtons` | htons(): x's low 16 bits with the two bytes swapped |
| `sceNetGlueInetAton` | inet_aton(): \*out = ipaddr_from_string(str) |

### [net_sockets_bsd.c](net_sockets_bsd.c)

| Function | What it does |
|---|---|
| `ipaddr_from_string` | inet_addr(): the dotted-quad address in str, in network order |
| `sceNetGlueInetAddr` | The address of host, in network order: a dotted address directly, otherwise a DNS lookup (sceNetGlueGethostbyname) |
| `CpInetHttpResolvCacheInitialize` | Empties the cache of the last eight host names sceNetGlueGethostbyname looked up, holding the socket lock |
| `__sceNetGlueErrnoLoc` | Returns the address of the socket error number |
| `__sceNetGlueHErrnoLoc` | Returns the address of the host lookup error number |
| `sceNetGlueAbortResolver` | Does nothing and returns -1: aborting a lookup is not supported |
| `sceNetGlueThreadInit` | Does nothing and returns 0 |
| `sceNetGlueThreadTerminate` | Does nothing and returns 0 |
| `sceNetGlueAbort` | Asks for socket fd to be cancelled: the next wait in sceNetGlueConnect, sceNetGlueRecv or sceNetGlueGethostbyname fails with ECONNABORTED. Returns 0, or -1 for ... |
| `sceNetGlueSocket` | socket(): takes a free one of the three socket slots and marks it opened |
| `sceNetGlueConnect` | connect(): opens an AVE TCP connection for socket fd and polls it (at most 16800 times, waiting between polls) while AVE's state is 2 or 3 |
| `sceNetGlueGethostbyname` | gethostbyname(): from the cache, or a DNS request polled (until it answers, fails or a socket is closed) whose answer is cached; the hostent, or NULL with the ... |
| `sceNetGlueRecv` | recv(): polls until data is waiting or the peer has closed, then reads at most len bytes |
| `sceNetGlueSend` | send(): polls (at most 16800 times, waiting between polls) while the socket is busy (state 2 or 3), then sends len bytes |
| `sceNetGlueShutdown` | close(): aborts and deletes fd's AVE TCP connection, and just frees a socket that never connected |

### [netdev_dial_parameter.c](netdev_dial_parameter.c)

| Function | What it does |
|---|---|
| `_reset_dialtype` | Switches to the other dial type after a failed attempt; returns 0 when it did, -1 once both have been tried |

### [netdev_dial_type.c](netdev_dial_type.c)

| Function | What it does |
|---|---|
| `_decide_dialtype` | Fixes the dial type to the one that worked |

### [netdev_load_driver.c](netdev_load_driver.c)

| Function | What it does |
|---|---|
| `DeviceLoadDriver2` | Unloads the USB device searcher; for an Ethernet device then loads its adapter's driver and AVE's wrapper module, and starts the network library |

### [netdev_load_selected_driver.c](netdev_load_selected_driver.c)

| Function | What it does |
|---|---|
| `DeviceLoadDriver` | Unloads the USB device searcher and loads the modules the selected device needs: for a modem or another PPP device its driver, AVE's PPP and wrapper; for ... |

### [netdev_ppp_recognition.c](netdev_ppp_recognition.c)

| Function | What it does |
|---|---|
| `_reset_recognize` | Moves the PPP connection parameter on (1, 3, 2, 0, then 1 again) after a failed attempt; returns -1 once it is back at PppRecognize, so every value has been ... |

### [netdev_rpc_init.c](netdev_rpc_init.c)

| Function | What it does |
|---|---|
| `DeviceUpdateStatus` | Re-reads the USB device list when the count changed: asks the IOP's device searcher for the count, then for each of the 32 USB places its answer (vendor id, ... |
| `bind_rpc_blocking` | Binds client to the IOP's RPC server id, retrying until the server is there |
| `rpc_initialize` | Starts the network library |

### [netdev_search_module.c](netdev_search_module.c)

| Function | What it does |
|---|---|
| `search_sif_call_rpc` | Sends a command to the device search RPC server and returns its result, or -1 on failure |
| `set_device_no` | Fills out from the table entry for this USB vendor and product (the modems, then the Ethernet adaptors), with the given status; marks it unknown when neither ... |

### [netppp.c](netppp.c)

| Function | What it does |
|---|---|
| `CpInetPppStart` | Builds the AVE PPP start request from the dial-up settings in arg and starts the connection |

### [netstate.c](netstate.c)

| Function | What it does |
|---|---|
| `CpInetTcpConnected` | Tells whether the network interface is connected (NET_IF_CONNECTED) |

### [network_modules.c](network_modules.c)

| Function | What it does |
|---|---|
| `module_unload_00232D00` | Stops and unloads an IOP module, retrying each step until it succeeds |
| `module_load_00232F60` |  |
| `module_loadhigh` |  |

### [network_wrapper_short_f2.c](network_wrapper_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flush_dma_and_frames` | Waits for the DMA to end, runs Frame_RunSystemFrames(1) and empties the list of textures in video memory |

### [online_library_address.c](online_library_address.c)

| Function | What it does |
|---|---|
| `CpInetSetLocalIpAddr` | Stores this machine's local IP address |
| `CnInetNetworkAveTcpEnvSet` | Sets the step CnInetNetworkAveTcpPoll runs next (2 skips straight to watching the link, 5 closes) |
| `CnInetNetworkAveTcpPoll` | One step of bringing the network up from the menu: 0 starts, 1 waits for the connection, 2 watches the link, 3 disconnects; 4 and 5 are the failed and closed ... |
| `CngNetPS2ModuleBootInitialize` | Loads the network modules and reads the device list at boot, waiting for each step |
| `InetSramInitialize` | Clears the online library's device table and connection settings |

### [online_library_start.c](online_library_start.c)

| Function | What it does |
|---|---|
| `CnInetNetworkInitialize_online` | Switches the online network library on and sets its status to 2 |

### [online_library_start_stop.c](online_library_start_stop.c)

| Function | What it does |
|---|---|
| `CnInetNetworkCleanup_online` | Switches the online network library off and sets its status to 5 |
| `CnInetNetworkStatusCheck` | Polls the network library's status; returns -1 when it is off |
| `CngNet_MSG_Init` | Sets up a message over a buffer of the given size and empties it |
| `CngNet_MSG_Clear` | Empties a message: both the read and write positions go to zero |
| `CngNet_MSG_GetReadSize` | Returns how many unread bytes a message holds |

### [p2p_poll_f2.c](p2p_poll_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CngNetMcsP2PPoll` | Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up |

### [packet_queue_commands.c](packet_queue_commands.c)

| Function | What it does |
|---|---|
| `AQGetFreeNode` | The first free node of the list's pool, 0 when there is none |
| `CngNetAQdataToObj` | Reads one received command from m into a free node of the list the mode's top bit picks; 0 when it is full |
| `CngNetAQcommandExec` | Takes the next queued command that is due from list a or b (b when bit 7 of mode is set) and returns it, or 0 when none is due |
| `AQListHasRoom` | 1 while the list that flag's top bit picks has room |
| `CngNetAQcommandSort` | Sorts a command list by packet time |
| `MakePointerList` | The list's nodes in order, into v |
| `UpdateAQcommandList` | Relinks the list in v's order |
| `AQQuickSort` | Quick-sorts an array of command nodes |
| `AQQuickSortSub` | Sorts v[lo..hi] by packet time (quicksort around the middle element) |

### [packet_queue_send_receive.c](packet_queue_send_receive.c)

| Function | What it does |
|---|---|
| `CngNetAQPacketSend` | Builds the queued data into a packet |
| `CngNetAQImageTrans` | Copies the queued send data into the outgoing message |
| `CngNetAQPacketReceive` | Receives one message and returns a code for what arrived (0 for none) |
| `CngNetAQDataSearch` | Returns the unread part of the receive message, or 0 when it is all read |
| `CngNetAQDataTrans2Work` | Reads one received command from the queue's message into a free node of one of w's two lists: the top bit of mode picks list b, else list a (CngNetAQdataToObj ... |
| `CngReceiveBuffAdjust` | Moves the unread bytes of a receive message to the start of its buffer |
| `CngNetAQIsHost` | Tells whether this machine is the session's host |
| `CngNetAQConnectIdGet` | Returns this machine's connection id in the session |
| `CngNetAQJoinNumGet` | Returns the number of players that have joined the session |
| `CngNetAQBuffCheck` | Returns how empty the command buffer is, from 0 (full) to 5 (empty) |
| `CngNetAQBuffInit` | Sets up the buffer of commands to send, with the size of one entry, and clears it |
| `CngNetAQSendBuffInit` | Sets up the send buffer and clears it |
| `CngNetAQHostIPSet` | Sets the host's address to connect to, when one is given |
| `CngNetAQDropOutSet` | Sets how many polls may pass without a send before CngNetAQPacketReceive reports the link as dropped, and restarts that count |
| `CngNetAQNetTimeGet` | Returns the session time in milliseconds |
| `CngNetAQDisconnectUserIDGet` | Returns the id of the player who last disconnected |

### [packet_queue_session.c](packet_queue_session.c)

| Function | What it does |
|---|---|
| `CngNetAQSendBuffReset` | Rewinds the send buffer, and the command buffer when its position was unset |
| `CngNetAQSessionInit_online` | Starts the online session of a command queue |
| `CngNetAQSessionExit` | Leaves the session of a command queue |
| `CngNetAQSessionExit_online` | Leaves the online session of a command queue |
| `CngNetAQSessionWait` | Returns 1 when the session is running (status 3), and 0 otherwise |
| `CngNetAQSessionCheck` | Checks whether the session is running (calls CngNetAQSessionWait) |
| `CngNetAQPoll` | Runs the session a step and counts it; 1 while the session is running (state 3) |

### [packet_queue_swap.c](packet_queue_swap.c)

| Function | What it does |
|---|---|
| `AQSwap` | Swaps two node pointers |

### [saved_options_copy_f2.c](saved_options_copy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `copy_saved_option_bytes` | Copies the 16 saved option bytes to dst |

### [session_exit_f1.c](session_exit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CngExitSession` | Empty function; leaving a session needs nothing in File 1 |
| `CngExitSession_online` | Shuts the online network library down |
| `CngNetMcsP2PPoll` | Runs the peer-to-peer session each frame: waits for the network, sets the player order, then keeps it up |

### [session_getters.c](session_getters.c)

| Function | What it does |
|---|---|
| `CngIsHost` | Tells whether this machine hosts the session |
| `CngGetConnectID` | Returns this machine's connection id |
| `CngGetSessionInfo` | Returns a pointer to the session's join count |
| `CngHostIPSet` | Copies the host's IP address string into the session |
| `CngSessionTimeGet` | Returns the session's current time |
| `CngNetAQInit` | Sets up the receive and send messages and the peer-to-peer session of a command queue |
| `CngNetAQDataPut` | Appends a command to the buffer of commands to send; 0 when it is empty or does not fit |
| `CngNetAQPacketMake` | Builds the packet to send from the buffered commands: all of them when they fit, else the most urgent first; urgent ones that do not fit stay for next time |
| `CngNetTimeGet` | Seconds since the first call, from hardware timer 1, which the first call starts counting horizontal blanks |

### [session_message_seek.c](session_message_seek.c)

| Function | What it does |
|---|---|
| `CCnNetMsg_CnReadSeek` | Skips n bytes of a message, and raises a session error when fewer are left |

### [session_message_setup.c](session_message_setup.c)

| Function | What it does |
|---|---|
| `tmplCCnNetMsg_CnClear` | Sets up a message over a buffer and empties it |

### [session_message_write.c](session_message_write.c)

| Function | What it does |
|---|---|
| `CCnNetMsg_CnWrite` | Appends n bytes to a message |

### [session_messages.c](session_messages.c)

| Function | What it does |
|---|---|
| `CnInetStreamRecv` | Receives up to 900 bytes (and no more than the free space) into the message buffer; returns the byte count |
| `CnInetMcsInitialize` | Stores the session socket and empties the 1 KB receive buffer |
| `CnInetMcsReceive` | Pulls whole packets from the mcs socket into out (at most max bytes): type-1 packets (>= 12 bytes) get a 2-byte header (their length and a type mark) in front, ... |
| `CnInetCheckMcsPacket2` | Looks at the first packet in the receive queue: returns 0 = incomplete, -1 = bad, 1 = whole packet marked 40, 2 = whole packet; len gets the packet size |
| `CCnNetMsg_CnGetReadSize` | Returns how many unread bytes a message holds |
| `CCnNetMsg_CnGetMsgSize` | Returns the number of bytes written to a message |
| `CCnNetMsg_CnGetBuffSizeLeft` | Returns how many more bytes fit in a message |
| `CCnNetMsg_CnGetReadTopPtr` | Returns a pointer to the next unread byte of a message |
| `CCnNetMsgBob_Construct` | Copies the 20-byte header of one message to another |
| `CCnNetMsgBob_CnGetReadSize` | Returns how many unread bytes a byte-swapped message holds |
| `CCnNetMsg_CnReadTop` | Moves a message's read position back to the start |
| `CCnNetMsg_CnClear` | Empties a message |
| `CCnNetMsg_CnRead` | Copies the next n bytes of a message into dst |
| `CCnNetMsg_CnWriteU16` | Appends a 16-bit value to a message |
| `CCnNetMsg_CnWriteU8` | Appends one byte to a message |
| `CCnNetMsg_CnWriteNetTime` | Appends the network time to a message |
| `CCnNetMsg_CnReadU16` | Reads a 16-bit value from a message |
| `CCnNetMsg_CnReadU8` | Reads one byte from a message |
| `CCnNetMsg_CnReadNetTime` | Reads the network time from a message |
| `CCnNetMsg_CnPurgeData` | Drops the first n bytes (the read position if n &lt;= 0) and moves the rest to the front |
| `CpInetTcpSelect2` | The socket's state (CpInetTcpGetStatus): nonzero when it is ready for kind (0 connected, 2 readable, 3 writable; -6 when reading or writing a socket that is ... |

### [session_state_get.c](session_state_get.c)

| Function | What it does |
|---|---|
| `CngSessionStatGet` | Returns the session's state: 0 idle to 3 running, 5 error |

### [session_traffic.c](session_traffic.c)

| Function | What it does |
|---|---|
| `CngGetTrafficLevel` | Returns 1 when the session is running, past its start-up and has room for 700 more bytes, and 3 otherwise |
| `CngSendMsg` | Pushes a message into the session's send queue; returns 0 when the session is not running |
| `CngRecvMsg` | The next message from the session into out, with its sender in \*id: a member leaving is taken out of the member list (4), game data is appended (1); 32 after a ... |

Made by `tools/signs.py`.
