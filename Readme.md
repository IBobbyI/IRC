*This project has been created as part of the 42 curriculum by eborderi, boschwie, sben-has.*

# ft_irc

## Description

**ft_irc** is an IRC (Internet Relay Chat) server written in **C++98**, following the IRC protocol (RFC 1459 / RFC 2812).

It handles many clients at once in a **single thread**, using non-blocking sockets and one `poll()` loop. Clients can authenticate, pick a nickname, create and join channels, talk in channels or in private, and channel operators can kick, invite, set the topic and change channel modes. It is meant to be used with a real IRC client such as HexChat, or with a raw TCP tool like `nc`.

---

## Key Notions

- Client/server architecture
- TCP/IP sockets and non-blocking I/O
- I/O multiplexing with `poll()` in a single-threaded event loop
- Implementing a real-time, text-based network protocol
- Object-oriented design in C++98

---

## Features

### Authentication
- Password-protected server
- Clients must register with `PASS`, `NICK` and `USER` before using any other command
- Wrong passwords and nicknames already in use are rejected with the standard numeric replies

### Channels
- Create a channel by joining it; the creator becomes its operator
- Join one or several channels at once, with a key if the channel has one
- Leave a channel with an optional reason (`PART`)
- List channels and show information about a channel or a user (`LIST`, `INFO`)

### Messaging
- Messages to a channel or to a single user (`PRIVMSG`)

### Operator commands
| Command  | Effect |
| :------- | :----- |
| `KICK`   | Remove a user from the channel |
| `INVITE` | Invite a user to the channel |
| `TOPIC`  | View or change the channel topic |
| `MODE`   | Change the channel modes below |

| Mode         | Meaning |
| :----------- | :------ |
| `+i` / `-i`  | Invite-only channel |
| `+t` / `-t`  | Only operators can change the topic |
| `+k <key>` / `-k` | Set or remove the channel key (password) |
| `+o <nick>` / `-o <nick>` | Give or take operator rights |
| `+l <n>` / `-l` | Set or remove the user limit |

### Help bot
`HELPBOT <command>` explains how to use any command; `HELPBOT COMMANDS` lists them all.

---

## Instructions

### Requirements
- A C++ compiler with C++98 support (`c++`, `g++` or `clang++`)
- `make`

### Build

```bash
make
```

This creates the `ircserv` executable.

### Run

```bash
./ircserv <port> <password>
```

- `<port>`: the port the server listens on
- `<password>`: the password clients must send with `PASS`

Example:

```bash
./ircserv 6667 1234
```

`make run` builds the server and starts it on port **6667** with password **1234**.

---

## Connecting to the server

### With an IRC client
Any IRC client should work; the project was tested with **HexChat**. Add a server pointing to `localhost/6667` and set the server password.

### With netcat

```bash
nc -C localhost 6667
```

Then register (the leading `/` is optional):

```text
PASS 1234
NICK alice
USER alice 0 * :Alice
```

After that you can join a channel, send messages, and so on.

### Command reference

```text
JOIN <channel>[,<channel>...] [<key>]      Join or create one or more channels
PART <channel> [:<reason>]                 Leave a channel
LIST                                       List all channels
INFO <channel|nick>                        Show information about a channel or a user
NICK <new_nick>                            Change your nickname
PRIVMSG <nick|channel> :<message>          Send a message
KICK <channel> <nick> [:<reason>]          Remove a user from a channel (operator)
INVITE <nick> <channel>                    Invite a user to a channel (operator)
TOPIC <channel> [:<new_topic>]             Show or set the topic
MODE <channel> <+|-><mode> [<argument>]    Change channel modes (operator)
HELPBOT [<command>|COMMANDS]               Ask the help bot
QUIT [:<reason>]                           Disconnect from the server
```

---

## Architecture

### Built with
- **C++98**
- **TCP/IP sockets**
- **poll()**
- **Makefile**

### Project structure

```
.
├── inc/
│   ├── Client.hpp
│   ├── Server.hpp
│   └── Utils.hpp
├── src/
│   ├── main.cpp                Argument checks, server start-up
│   ├── Server.cpp              Socket setup, poll() loop, help bot
│   ├── Connection.cpp          Accepting, reading from and disconnecting clients
│   ├── Client.cpp              Client state (nickname, registration, buffers)
│   ├── command_functions.cpp   Command parsing and dispatch
│   ├── command_mode.cpp        MODE command
│   ├── Channel_functions.cpp   Channel creation, membership, topic, invites
│   ├── send_functions.cpp      Replies and broadcasts to clients and channels
│   └── Utils.cpp               String and number helpers
├── Makefile
└── Readme.md
```

### Server
- Creates and configures the listening socket
- Accepts new clients
- Watches every socket with `poll()` and reacts to incoming data or disconnections
- Parses each complete line and dispatches the command

### Client
- Stores user information (nickname, username, registration state)
- Buffers partial input until a full line is received
- Receives replies and messages

### Channels
- Track members and operators
- Store modes, key, user limit, topic and invite list
- Broadcast messages to their members

---

## Tested scenarios

- Several clients connected at the same time
- Wrong password and nickname conflicts
- Channel creation, keys, user limits and invite-only channels
- Channel and private messages
- Operator rights and the `KICK`, `INVITE`, `TOPIC` and `MODE` commands
- Clients disconnecting cleanly (`QUIT`) or abruptly

---

## Error handling

The server answers with the standard IRC numeric replies for:

- Wrong password
- Nickname already in use
- Unknown commands
- Missing parameters
- Missing operator rights, or channels the user is not on

---

## Resources

- [RFC 1459: Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
- [RFC 2812: Internet Relay Chat: Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812)
- [Modern IRC documentation](https://ircdocs.horse/)
- [Network programming with sockets in C](https://www.codequoi.com/programmation-reseau-via-socket-en-c/) (French)
- [Blocking and non-blocking I/O](https://www.geeksforgeeks.org/operating-systems/blocking-and-nonblocking-io-in-operating-system/)
- [What is IRC?](https://www.ionos.fr/digitalguide/serveur/know-how/irc/) (French)
- [What is socket programming?](https://jumpcloud.com/it-index/what-is-socket-programming)
- [TCP with C++, first steps](https://bousk.developpez.com/cours/reseau-c++/TCP/01-premiers-pas/) (French)
- Manual pages: `socket(2)`, `bind(2)`, `listen(2)`, `accept(2)`, `poll(2)`, `recv(2)`, `send(2)`, `fcntl(2)`

---

## AI Usage

AI tools were used as a learning aid for:

- Understanding the overall project
- Clarifying networking notions (socket types, I/O multiplexing, ...)
- Looking up the numeric replies defined by the IRC protocol
- Ideas for test cases
- Writing this README

---

## License

This project was developed for educational purposes as part of the 42 curriculum.
