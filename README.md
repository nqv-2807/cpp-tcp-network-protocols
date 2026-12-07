# C++ TCP Network Protocol Suite (POP3 & Telnet CLI)

Low-level C++ network programming projects implementing custom TCP client-server protocols and interactive CLI interfaces (Code::Blocks / MinGW / Winsock).

## Modules

### 1. Custom POP3 Mail Server & Client (`pop3-client-server/`)
- **`server/` (`MyPop3Server`, `Pop3Session`, `TcpServerSocket`):** Multi-session TCP server handling POP3 protocol states and configuration loading.
- **`client/` (`MyPop3TcpClient`, `MyPop3CLI`):** Interactive CLI client supporting `LOGIN`, `GET`, `READ`, `QUIT`, and `HELP` over raw TCP sockets.

### 2. Interactive Telnet CLI (`telnet-cli/`)
- **`TelnetCLI` (`CmdLineInterface`):** Command parser implementing connection lifecycle and session options (`open`, `close`, `display`, `set`, `unset`, `send`, `status`, `help`).
