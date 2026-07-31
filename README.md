*This project has been created as part of the 42 curriculum by <login1>, <login2>.*

# 🌐 ft_irc — A C++98 IRC Server Built From Scratch

[![C++98](https://img.shields.io/badge/C%2B%2B-98-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://en.wikipedia.org/wiki/C%2B%2B98)
[![42 Network](https://img.shields.io/badge/42-Network-000000?style=for-the-badge&logo=42&logoColor=white)](https://42.fr/)
[![1337 School](https://img.shields.io/badge/1337-School-00BABC?style=for-the-badge)](https://1337.ma/)
[![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)](https://www.linux.org/)
[![TCP/IP](https://img.shields.io/badge/Protocol-TCP%2FIP-blue?style=for-the-badge)](https://en.wikipedia.org/wiki/Internet_protocol_suite)
[![IRC](https://img.shields.io/badge/Protocol-IRC-purple?style=for-the-badge)](https://en.wikipedia.org/wiki/Internet_Relay_Chat)

---

# 📖 Description

**ft_irc** is a network programming project from the 42 curriculum.

The goal is to implement an Internet Relay Chat (IRC) server from scratch using **C++98** and **TCP sockets**. The server supports multiple clients simultaneously using **non-blocking sockets** and a single **poll()** event loop.

The project reproduces the core behavior of a real IRC server, including:

- Client authentication
- Nickname and username registration
- Channel management
- Private messaging
- Channel operators
- IRC modes
- Multiple simultaneous clients

The server is compatible with standard IRC clients such as **HexChat**.

---

# ✨ Features

- TCP/IP communication
- Non-blocking sockets
- Single poll() event loop
- Multiple clients
- Multiple channels
- IRC authentication
- Channel operators
- Channel modes
- Private messages
- Invite-only channels
- Password-protected channels
- User limit
- Topic management

### Supported Commands

| Command | Description |
|----------|-------------|
| PASS | Authenticate client |
| NICK | Set nickname |
| USER | Register username |
| JOIN | Join channel |
| PRIVMSG | Send private/channel messages |
| KICK | Remove a user from a channel |
| INVITE | Invite a user |
| TOPIC | View or change channel topic |
| MODE | Manage channel modes |

---

# 🏗 Architecture

```
                +----------------+
                | IRC Client     |
                | (HexChat / nc) |
                +--------+-------+
                         |
                     TCP Socket
                         |
                         v
              +-------------------+
              |    IRC Server     |
              |-------------------|
              | poll()            |
              | accept()          |
              | recv()            |
              | Parser            |
              | Command Handler   |
              +--------+----------+
                       |
              +--------+---------+
              |                  |
        +-----v-----+      +-----v-----+
        | Clients   |      | Channels  |
        +-----------+      +-----------+
```

---

# 🚀 Instructions

## Clone the repository

```bash
git clone <repository_url>
cd ft_irc
```

## Build

```bash
make
```

## Run the server

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 password
```

---

# 🔌 Connect using HexChat

Create a new network.

Server:

```
127.0.0.1/6667
```

Password:

```
password
```

After connecting:

```
/join #42
```

---

# 💻 Connect using nc

```bash
nc 127.0.0.1 6667
```

Example:

```
PASS password
NICK user
USER user 0 * :Real Name
JOIN #42
```

---

# 🤖 Bonus — IRC Bot

The project also includes a simple IRC Bot.

Features:

- Automatic connection
- Automatic authentication
- Automatic channel join
- PING/PONG handling
- Private message parsing
- Channel message parsing
- Command parsing

Supported commands:

- !help
- !ping
- !time
- !echo

Run:

```bash
./ircbot <host> <port> <password> <channel> <nickname>
```

Example:

```bash
./ircbot 127.0.0.1 6667 password "#42" bot
```

---

# 🧪 Testing

Compile:

```bash
make
```

Run server:

```bash
./ircserv 6667 password
```

Connect using:

- HexChat
- nc
- ircbot

Examples:

```
PASS password
NICK alice
USER alice 0 * :Alice
JOIN #42
PRIVMSG #42 :Hello!
```

---

# 📚 Resources

### IRC Protocol

- RFC 1459  
  https://datatracker.ietf.org/doc/html/rfc1459

- RFC 2812  
  https://datatracker.ietf.org/doc/html/rfc2812

### 42 Resources

- 42 Docs — ft_irc  
  https://harm-smits.github.io/42docs/projects/ft_irc

- 42 Network  
  https://42.fr/

- 1337 School  
  https://1337.ma/

### Network Programming

- Beej's Guide to Network Programming  
  https://beej.us/guide/bgnet/

### Linux Documentation

- poll()  
  https://man7.org/linux/man-pages/man2/poll.2.html

- socket()  
  https://man7.org/linux/man-pages/man2/socket.2.html

- recv()  
  https://man7.org/linux/man-pages/man2/recv.2.html

- send()  
  https://man7.org/linux/man-pages/man2/send.2.html

- fcntl()  
  https://man7.org/linux/man-pages/man2/fcntl.2.html

### IRC Documentation

- Modern IRC Documentation  
  https://modern.ircdocs.horse/

- HexChat Documentation  
  https://hexchat.readthedocs.io/

---

# 🤖 AI Usage

Artificial Intelligence (ChatGPT) was used **only as a learning and research tool** during this project.

It was used to:

- Understand IRC protocol concepts
- Learn socket programming
- Learn TCP/IP networking
- Understand poll() and non-blocking I/O
- Review C++98 concepts
- Improve documentation (README)

All project architecture, design decisions, implementation, debugging, and testing were completed by the project authors.

---

# 👨‍💻 Authors

- **<aschalh>**
- **<oelmanso>**

42 School / 1337 Coding School