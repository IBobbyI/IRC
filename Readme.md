*This project has been created as part of the 42 curriculum by < eborderi >, < boschwie >, < sben-has >*

# Project: Ft_irc

## Description

**ft_irc** is a project from the 42 curriculum that consists of building an IRC (Internet Relay Chat) server in **C++98**, following the requirements of the IRC protocol.

The goal is to create a fully functional server capable of handling multiple client connections simultaneously, managing channels, private messages, and operator commands.

The server supports the core features of IRC, including client authentication, channel creation and management, private and channel messaging, operator privileges, and the execution of standard IRC commands. It is designed to be compatible with a standard IRC client, providing an experience similar to that of a traditional IRC server.

---

## Key Notions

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
    - `/PASS`
    - `/NICK`
    - `/USER`

### User Management

- Nickname handling.
- User connection/disconnection management.
- Same nickname detection.

### Channel Management

- Create channels dynamically.
- Join existing channels (`/JOIN`).
- Leave channels (`/PART`).
- List existing channel (`/LIST`).
- Channel operator privileges (`/MODE`).

### Messaging

- Private messages (`/PRIVMSG nick :message`).
- Channel messages (`/PRIVMSG channel :message`).

### Operator Commands

- `/KICK` : to kick someone out of the channel.
- `/INVITE`: to invite someone to join a channel with invite_only option.
- `/TOPIC`: to set the channel topic.
- `/MODE`: to set optional parameters for channel.
  `+/- i`: invite only.
  `+/- l (n)`: client limit.
  `+/- k (pass)`: password protection.
  `+/- t`: protect channel topic.
  `+/- o`: give operator right.

---

## Instructions

### Compilation using `make`

Build the project using:

```bash
make
```

This will generate the executable:

```bash
./ircserv
```

### Compilation using `make run`

```bash
make run
```

This will directly run the executbale file with port:6667 and password:1234.

---

### execution after `make`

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
- netcat 

### Example of connexion using netcat

Once the server is running:

```bash
nc localhost 6667
```

Authenticate with:

```text
/PASS mypassword
/NICK username
/USER username
```

After joining, you can /JOIN channel, send /PRIVMSG to user etc...

---

### Supported Commands

| Command | Description                  |
| ------- | ---------------------------- |
| /PASS   | Authenticate with the server |
| /NICK   | Set or change nickname       |
| /USER   | Register a user              |
| /JOIN   | Join a channel or create one |
| /PART   | Leave a channel              |
| /PRIVMSG| Send a private message       |
| /KICK   | Remove a user from a channel |
| /INVITE | Invite a user to a channel   |
| /TOPIC  | Set or view a channel topic  |
| /MODE   | Manage channel modes         |
| /LIST   | list all channels            |
| /INFO   | infos on channels or clients |
| /HELPBOT| bot of the server            |

---

### Usage Commands

```
/JOIN channel_name : create or join channel_name;
/JOIN channel_name1,channel_nameX : create or join multiple channel_name;
/JOIN channel_name1 password : create or join channel_name and set or enter password;
/PART channel_name (:reason) : leave channel_name (with reason if mentionned);
/LIST channel : list all channels on server;
/INFO channel_name : list infos about channel_name;
/INFO client_name : list infos about client_name;
/NICK new_nickname : set nickname as new_nickname;
/PRIVMSG client_name :message : send 'message' to client_name;
/PRIVMSG channel_name :message : send 'message' to channel_name;
/KICK channel_name client_name : kick out client_name from chanel_name;
/INVITE client_name channel_name : invite client_name in chanel_name;
/QUIT (:reason): quit the server (with reason if mentionned);
/TOPIC channel_name : display channel_name topic;
/TOPIC channel_name :new_topic: set channel_name topic as new_topic;
/HELPBOT commande : give infos about command;
/MODE channel_name: set mode for channel;
```

---

## Architecture

### Built With

- **C++98**
- **TCP/IP**
- **poll()**
- **Makefile**

---

### Project Structure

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

## Supported Tests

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
- Permission-related errors.

---

### Resources

- RFC 1459 — Internet Relay Chat Protocol
- RFC 2812 — Internet Relay Chat: Client Protocol
- BSD Socket Programming Documentation
- poll() Manual Pages
- Global IRC documentation : https://ircdocs.horse/	
- Netwrok programming in C : https://www.codequoi.com/programmation-reseau-via-socket-en-c/	
- 42Intranet videos for server / client basic implementations: https://elearning.intra.42.fr/notions/ft_p/subnotions
- Non Blocking I/O: https://www.geeksforgeeks.org/operating-systems/blocking-and-nonblocking-io-in-operating-system/ 
- IRC basic definition: https://www.ionos.fr/digitalguide/serveur/know-how/irc/ 
- Socket basic definition: https://jumpcloud.com/it-index/what-is-socket-programming
- Easy Socket / TCP manipulation:  https://bousk.developpez.com/cours/reseau-c++/TCP/01-premiers-pas/ 


AI USAGES:

 - General understanding of the project.
 - Infos about notions as : socket types, difference between multiplexor ...
 - Readme redaction.
 - Numeric code answer to IRC protocol
 - Test idea


---

## License

This project was developed for educational purposes as part of the 42 curriculum.
