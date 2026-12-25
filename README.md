# consolechat

A terminal chat application for local networks, written in C++ with Boost.Asio and SQLite.
One server accepts multiple clients, saves every message and then delivers it to everyone connected.

<img width="2559" height="764" alt="image" src="https://github.com/user-attachments/assets/88f3fbdc-e498-4b5d-882a-877cd0c0dd1c" />


## Features

- Multiple clients connected to one server over TCP
- Messages stored in SQLite before they are delivered
- A color for each nickname
- Input line fixed at the bottom of the terminal
- Commands for chat history and cleanup

## Requirements

- Windows with a terminal that supports ANSI escape codes (Windows Terminal recommended)
- A MinGW-w64 GCC toolchain with C++26 support
- CMake 4.4 or newer
- Ninja
- [vcpkg](https://github.com/microsoft/vcpkg), cloned into the project root

## Build

From a PowerShell prompt:

```powershell
git clone https://github.com/crawl3r1/consolechat
cd consolechat

git clone https://github.com/microsoft/vcpkg
.\vcpkg\bootstrap-vcpkg.bat
.\vcpkg\vcpkg install boost-asio sqlitecpp sqlite3 --triplet x64-mingw-static --host-triplet x64-mingw-static

cmake -S . -B build -G Ninja
cmake --build build
```

## Run

Start both programs from inside the build directory, because the database path is relative to it.

Start the server:

```powershell
cd build
.\server.exe
```

Then, in another terminal, start a client:

```powershell
cd build
.\client.exe
```

Enter a nickname and start typing. Open more terminals to add more clients.

In CLion, set the working directory of both run configurations to the build directory, and allow multiple instances of `client`.

## Commands

| Command    | Description                               |
|------------|-------------------------------------------|
| `/help`    | List the commands                         |
| `/history` | Show the last 10 messages, newest first   |
| `/clean`   | Delete the chat history for **everyone**  |
| `/exit`    | Leave the chat                            |

## Chatting across devices

The server listens on all IPv4 interfaces, port `25000`.

1. On the server machine, find its LAN IP address with `ipconfig`.
2. In `client/main.cpp`, replace `127.0.0.1` with that address and rebuild the client.
3. Allow the server through the Windows firewall if prompted.

## Project structure

```
client/
  main.cpp            entry point
  messenger/          console input and output, database access class
  network/            connection to the server
server/
  server_main.cpp     entry point
  Server.h            accepts connections
  Session.h           reads and writes one socket
  chat/               chat logic and commands
  user/               user data
  storage/sql/        SQL queries, embedded into a header by CMake
```

## Protocol

Messages are plain text, each terminated by a `\0` byte. The first message from a client is its nickname. A later message starting with `/` is treated as a command.

## Limitations

There is no authentication or encryption, so use it only on a network you trust.
