# TinyNet

TinyNet is an experimental C++ networking project focused on building a small client-server communication layer on top of UDP sockets.

The project is organized into reusable C++ modules and currently provides message serialization, socket handling, and basic client/server abstractions. It is intended as a learning and experimentation project rather than a production-ready networking library.

## Features

- UDP-based client-server communication.
- IPv6 sockets with IPv4-mapped address support.
- A fixed-size message format with a message type, payload size, and payload data.
- Basic client connection handshake.
- Configurable maximum client capacity through the `Server` template.
- C++ modules to keep the networking components separated.
- CMake-based build system.

## Project structure

The source code is split into four modules:

```text
TinyNet/
├── cmake/
│   └── CreateModuleLib.cmake
├── src/
│   ├── Message/
│   │   ├── CMakeLists.txt
│   │   └── Message.cxx
│   ├── Socket/
│   │   ├── CMakeLists.txt
│   │   └── Socket.cxx
│   ├── Server/
│   │   ├── CMakeLists.txt
│   │   ├── Server.cxx
│   │   └── main.cxx
│   ├── Client/
│   │   ├── CMakeLists.txt
│   │   ├── Client.cxx
│   │   └── main.cxx
│   └── CMakeLists.txt
└── CMakeLists.txt
```

### Modules

| Module | Responsibility |
| --- | --- |
| `Message` | Defines the message structure, message types, and serialization to/from a fixed-size buffer. |
| `Socket` | Wraps the UDP socket and provides bind, send, receive, and IP-address conversion operations. |
| `Server` | Provides the server-side API, receives client messages, and handles the initial connection handshake. |
| `Client` | Provides the client-side API, sends the connection request, and exchanges messages with the server. |

The modules are linked as follows:

```text
Message
   ▲
   │
 Socket
   ▲
   ├────────┐
   │        │
 Server   Client
```

## Requirements

- CMake 3.30 or newer.
- A C++ compiler with support for the C++26 features and C++ modules used by the project.
- A POSIX-compatible environment for the current socket implementation.

The current socket implementation uses POSIX networking headers and system calls, so Windows support is not provided by the implementation as it currently stands.

## Build

Clone the repository:

```bash
git clone https://github.com/conpdepablo/TinyNet.git
cd TinyNet
```

Configure the project:

```bash
cmake -S . -B build
```

Build the examples:

```bash
cmake --build build
```

The CMake project defines two example executables:

- `server_main`
- `client_main`

They can also be built individually:

```bash
cmake --build build --target server_main
cmake --build build --target client_main
```

## Usage

The project includes small command-line programs to try the client and server.

### 1. Start the server

Run the server with the port to listen on:

```bash
./build/src/Server/server_main 1234
```

If no port is supplied, the example defaults to port `1234`.

### 2. Start the client

In another terminal, provide the server address and port:

```bash
./build/src/Client/client_main 127.0.0.1 1234
```

The client also accepts IPv6 addresses. Once the connection handshake succeeds, enter messages in the client terminal to send them to the server.

The server prints received messages together with the sender's IP address.

## Message format

Messages use a fixed-size buffer. The serialized representation contains:

| Field | Description |
| --- | --- |
| Type | Identifies the kind of message. |
| Size | Size of the payload. |
| Data | Message payload. |

The message type is represented by `Message::Type_t`. The currently defined types are:

- `RAW_STRING`
- `CLIENT_CONNECT`
- `SERVER_CONNECTION_OK`
- `SERVER_CONNECTION_NOK`
- `MESSAGE_ERROR`

The `Message` template takes the total buffer capacity as a template parameter. The socket layer currently uses the `Message256` alias, which provides a 256-byte message buffer.

## Current status

TinyNet is a work in progress. The current implementation is a minimal foundation for experimenting with UDP communication, C++ modules, and a simple client-server protocol.

The client and socket interfaces are not fully synchronized yet: `Client::SendMessage` currently forwards a `std::string_view` to `Socket::SendMessage`, while the socket API accepts a `Message256`. This needs to be resolved before the client example can be expected to compile. The build instructions describe the configured CMake targets; they should not be taken as confirmation that the current revision builds successfully.

TinyNet does not currently aim to provide the guarantees or features expected from a production networking stack. In particular, UDP does not guarantee delivery, ordering, or duplicate protection. The current implementation should therefore be considered a starting point for further development.

## License

No license information is specified here. Check the repository for the current licensing terms before using or redistributing the code.
