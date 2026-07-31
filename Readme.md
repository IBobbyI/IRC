# Project: Ft_irc

## About

**ft_irc** is a project from the 42 curriculum that consists of building an IRC (Internet Relay Chat) server in **C++98**, following the requirements of the IRC protocol.

The goal is to create a fully functional server capable of handling multiple client connections simultaneously, managing channels, private messages, and operator commands.

---

## Objectives

- Understand client/server architectures.
- Work with TCP/IP sockets.
- Handle multiple connections using a single-threaded event loop.
- Implement a real-time communication protocol.
- Improve object-oriented programming skills in C++98.

---

## Features

### Authentication

- Password-protected server access.
- User registration needed before accessing the server using:
    - `PASS` or `/PASS`
    - `NICK` or `/NICK`
    - `USER` or `/USER`

### User Management

- Nickname handling.
- User connection/disconnection management.
- Same nickname detection.

### Channel Management

- Create channels dynamically.
- Join existing channels (`JOIN`).
- Leave channels (`LEAVE`).
- List channel members.
- List channel infos.
- Channel operator privileges.

### Messaging

- Private messages (`/MSG nick message`).
- Channel messages (`/MSG channel message`).
- Message broadcasting (`message`).

### Operator Commands

- `KICK` : to kick someone out of the channel.
- `INVITE`: to invite someone to join a channel with invite_only option.
- `TOPIC`: to set the channel topic.
- `MODE`: to set optional parameters for channel.
  `+/- i`: invite only.
  `+/- l (n)`: client limit.
  `+/- k (pass)`: password protection.
  `+/- t`: protect channel topic.
  `+/- o`: give operator right.

---

## Built With

- **C++98**
- **BSD Sockets**
- **TCP/IP**
- **poll()**
- **Makefile**

---

## Project Structure

```
ft_irc/
├── include/
│   ├── Server.hpp
│   ├── Client.hpp
│   ├── Utils.hpp
│
│
├── src/
│   ├── Channel_functions.cpp
│   ├── Client.cpp
│   ├── command_function.cpp
│   ├── command_mode.cpp
│   ├── Connection.cpp
│   ├── main.cpp
│   ├── send_function.cpp
│   ├── Server.cpp
│   ├── Client.cpp
│   └── Utils.cpp/
│
├── Makefile
└── README.md
```

---

## Compilation

Build the project using:

```bash
make
```

This will generate the executable:

```bash
./ircserv
```

Or, you can use:

```bash
make run
```

This will directly run the executbale file.

---

## Usage (without make run)

Start the server:

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 1234
```

Where:

- `<port>` is the listening port.
- `<password>` is the connection password required by clients.

---

## Connecting to the Server

You can connect using any IRC client:

- HexChat
- WeeChat
- irssi
- LimeChat
- netcat (for testing)

### Example with netcat

```bash
nc localhost 6667
```

Authenticate with:

```text
PASS mypassword
NICK username
USER username
```

---

## Supported Commands

| Command | Description                  |
| ------- | ---------------------------- |
| /PASS   | Authenticate with the server |
| /NICK   | Set or change nickname       |
| /USER   | Register a user              |
| /JOIN   | Join a channel or create one |
| /LEAVE  | Leave a channel              |
| /MSG    | Send a private message       |
| /KICK   | Remove a user from a channel |
| /INVITE | Invite a user to a channel   |
| /TOPIC  | Set or view a channel topic  |
| /MODE   | Manage channel modes         |
| /LIST   | list all channels or clients |
| /INFO   | infos on channels or clients |

---

## Usage Commands

```
/JOIN channel_name : create or join channel_name;
/JOIN channel_name1,channel_nameX : create or join multiple channel_name;
/JOIN channel_name1 password : create or join channel_name and set or enter password;
/LEAVE channel_name : leave channel_name;
/LIST channel : list all channels on server;
/LIST client : list all clients on server;
/INFO channel_name : list infos about channel_name;
/INFO client_name : list infos about client_name;
/NICK new_nickname : set nickname as new_nickname;
/MSG client_name 'message' : send 'message' to client_name;
/MSG channel_name 'message' : send 'message' to channel_name;
/KICK client_name channel_name : kick out client_name from chanel_name;
/INVITE client_name channel_name : invite client_name in chanel_name;
/QUIT : quit the server;
/TOPIC channel_name : display channel_name topic;
/TOPIC channel_name new_topic: set channel_name topic as new_topic;
/HELPBOT commande : give infos about command;
/MODE : set mode for channel;
```

---

## Architecture

### Server

Responsible for:

- Creating and configuring the listening socket.
- Accepting new client connections.
- Managing events with `poll()`.
- Dispatching commands.

### Client

Responsible for:

- Storing user information.
- Managing authentication state.
- Sending and receiving messages.

### Channel

Responsible for:

- Managing channel members.
- Handling operators.
- Managing channel modes.
- Broadcasting messages.

---

## Testing

### Multiple Clients

Open several terminals and connect:

```bash
nc localhost 6667
```

Or use graphical IRC clients such as HexChat.

### Suggested Tests

- Multiple simultaneous connections.
- Nickname conflicts.
- Channel creation and deletion.
- Private messaging.
- Channel operator permissions.
- KICK, INVITE, TOPIC, and MODE commands.
- Client disconnection and reconnection.

---

## Error Handling

The server handles:

- Invalid passwords.
- Nickname collisions.
- Unknown commands.
- Invalid channel operations.
- Permission-related errors.

---

## References

- RFC 1459 — Internet Relay Chat Protocol
- RFC 2812 — Internet Relay Chat: Client Protocol
- BSD Socket Programming Documentation
- poll() Manual Pages

---

## Authors

Developed as part of the 42 School curriculum.

- boschwie
- eborderi
- sben-has

---

## License

This project was developed for educational purposes as part of the 42 curriculum.
