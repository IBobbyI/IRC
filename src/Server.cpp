#include <fcntl.h>
#include <cstring>
#include <cerrno>
#include <sstream>

#include "Server.hpp"
#include "Utils.hpp"

Server::Server(int port)
{
	_port = port;
	_idxFd = 1;
	_serverFd = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverFd < 0)
		error_msg("socket() failed");

	int	opt = 1;
	if (setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
		error_msg("setsockopt() failed");
	if (fcntl(_serverFd, F_SETFL, O_NONBLOCK) == -1)
		error_msg("fcntl() failed to set non-blocking on server socket");

	struct pollfd	server_fd;
	server_fd.fd = _serverFd;
	server_fd.events = POLLIN;
	server_fd.revents = 0;
	_fds.push_back(server_fd);
}

Server::~Server()
{
	close(_serverFd);
	// free(pollfd);
}

int	Server::getPort()
{
	return(_port);
}

int	Server::getFd()
{
	return(_serverFd);
}

void	Server::bindSocket()
{
	struct	sockaddr_in	addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(_port);
	addr.sin_addr.s_addr = htonl(INADDR_ANY);

	if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
		error_msg("Server bind Failed.");
	write_msg((std::string)BOLD + (std::string)GREEN + "Server connexion succesfull !" + (std::string)DEFAULT);
	if (listen(_serverFd, MAX_CLIENTS) != 0)
		error_msg("listen failed");
}

int	Server::acceptClient()
{
	struct sockaddr_in	clienAddr;
	socklen_t		clienLen = sizeof(clienAddr);

	int clientFd = accept(_serverFd, (struct sockaddr *)&clienAddr, &clienLen);
	if ( clientFd < 0)
		error_msg("Failed to accept client.");
	write_msg("Client accepted !");
	return (clientFd);
}

void	Server::disconnectClient(int x)
{
	int	fdToClose = _fds[x].fd;
	std::map<int, Client>::iterator it = _clientTab.find(fdToClose);
	std::string nick = "";
	if (it != _clientTab.end())
		nick = it->second.getNickname();

	std::string announce = "[SERVER] " + nick + " has disconnected\r\n";
	// announce to others (exclude the disconnecting fd)
	SendColoredToAll(fdToClose, YELLOW, announce);

	close(fdToClose);
	if (it != _clientTab.end())
		_clientTab.erase(it);
	if (x != static_cast<int>(_fds.size()) - 1)
		_fds[x] = _fds.back();
	_fds.pop_back();
	write_msg("Client disconnected.");
	_idxFd--;
}

void	Server::connectClient()
{
	int	clientFd = this->acceptClient();

	Client n(_idxFd, clientFd);
	_clientTab[clientFd] = n;

	_clientTab[clientFd].setUsername();

	// announce new connection to all other clients
	std::string announce = "[SERVER] " + _clientTab[clientFd].getNickname() + " has connected\r\n";
	SendColoredToAll(clientFd, CYAN, announce);

	if (fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1)
		error_msg("Client Fcntl failed");

	struct pollfd	client_fd;
	client_fd.fd = clientFd;
	client_fd.events = POLLIN;
	client_fd.revents = 0;
	_fds.push_back(client_fd);

	_idxFd++;
}

// ----------------------------------------------------------------------------------------------------------

void	Server::newChannel(std::string name, int fd)
{
	channel	ch;

	ch.name = name;
	ch.topic = "";
	ch.key = "";
	ch.inv_only = false;
	ch.topic_command = false;
	ch.has_key = false;
	ch.has_limit = false;
	ch.user_limit = 0;
	ch.members.insert(fd);
	ch.operators.insert(fd);

	channel_list[name] = ch;
}

void	Server::SendToClient(int fd, const std::string &message)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;

	// If there is already pending data, enqueue new message
	if (it->second.hasOutgoing())
	{
		it->second.appendOut(message);
		setPollOut(fd, true);
		return;
	}

	ssize_t sent = send(fd, message.c_str(), message.size(), MSG_NOSIGNAL);
	if (sent == -1)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			it->second.appendOut(message);
			setPollOut(fd, true);
		}
		else
		{
			std::ostringstream ss;
			ss << "send() failed to client fd " << fd << " errno=" << errno;
			write_msg(ss.str());
			// attempt to buffer so we can retry later
			it->second.appendOut(message);
			setPollOut(fd, true);
		}
	}
	else if (static_cast<size_t>(sent) < message.size())
	{
		it->second.appendOut(message.substr(sent));
		setPollOut(fd, true);
	}
}

void	Server::SendToAll(int senderfd, const std::string& message)
{
	// route through the colored/formatted sender so timestamps are applied
	SendColoredToAll(senderfd, "", message);
}

void	Server::SendToChannel(const std::string& name, const std::string& message, int senderfd)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;

	std::set<int>::iterator itc = it->second.members.begin();
	std::string sender_name = _clientTab[senderfd].getNickname();
	std::string ajusted_message = name + ": " + sender_name + ": " + message;
	while(itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendColoredToClient(*itc, "", ajusted_message);
		++itc;
	}
}

void	Server::SendColoredToChannel(const std::string& name, const std::string &color, const std::string &message, int senderfd)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;

	std::set<int>::iterator itc = it->second.members.begin();
	while(itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendColoredToClient(*itc, color, message);
		++itc;
	}
}

void	Server::SendColoredToAll(int senderfd, const std::string &color, const std::string &text)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		if (it->first != senderfd)
			SendColoredToClient(it->first, color, text);
		++it;
	}
}
void	Server::SendColoredToClient(int fd, const std::string &color, const std::string &text)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;
	bool ansi = it->second.wantsAnsi();
	std::string msg = formatMessageFull(text, color, ansi);
	SendToClient(fd, msg);
}

int	Server::isClient(std::string& name)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while(it != _clientTab.end())
	{
		if (it->second.getNickname() == name)
			return (it->first);
		it++;
	}
	return (-1);
}

void	Server::changeNickname(int fd, std::string name)
{
	_clientTab[fd].setNickname(name);
}

void	Server::SendListChannel(int fd)
{
	std::string	message = "Channel list: -------------\r\n";
	std::map<std::string, channel>::iterator it = channel_list.begin();
	SendColoredToClient(fd, "", message);

	while(it != channel_list.end())
	{
		message = "- " + it->first + " \r\n";
		SendColoredToClient(fd, "", message);
		it++;
	}
}

void	Server::SendListClient(int fd)
{
	std::string	message = "Client list: -------------\r\n";
	std::map<int, Client>::iterator it = _clientTab.begin();
	SendColoredToClient(fd, "", message);

	while(it != _clientTab.end())
	{
		message = "- " + it->second.getNickname() + " \r\n";
		SendColoredToClient(fd, "", message);
		it++;
	}
}

bool	Server::checkCommands(std::string input, int fd)
{
	std::string	channel_name;
	std::string	message;

	size_t pos = input.find(' ');
	std::string cmd = (pos == std::string::npos) ? input : input.substr(0, pos);

	enum	Command { CMD_JOIN, CMD_MSG, CMD_NICK, CMD_LIST, CMD_ANSI, CMD_UNKNOWN };
	Command	c = CMD_UNKNOWN;
	if (cmd == "JOIN")
		c = CMD_JOIN;
	else if (cmd == "MSG")
		c = CMD_MSG;
	else if (cmd == "NICK")
		c = CMD_NICK;
	else if (cmd == "LIST")
		c = CMD_LIST;
	else if (cmd == "ANSI")
		c = CMD_ANSI;

	switch (c)
	{
		case CMD_JOIN:
			channel_name = (pos == std::string::npos) ? "" : input.substr(pos + 1);
			if (channel_name.empty())
			{
				message = "Usage: JOIN <channel>\r\n";
				SendColoredToClient(fd, YELLOW, message);
				break;
			}
			if (channel_list.find(channel_name) != channel_list.end())
			{
				if (channel_list[channel_name].inv_only == true)
				{
					if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
						channel_list[channel_name].members.insert(fd);
					else
					{
						std::string message = channel_name + " :Cannot join channel.\r\n";
						SendColoredToClient(fd, YELLOW, message);
					}
				}
				else
				{
				channel_list[channel_name].members.insert(fd);
					// announce to channel members
					std::string msg = _clientTab[fd].getNickname() + " has joined " + channel_name + "\r\n";
					SendColoredToChannel(channel_name, GREEN, msg, fd);
				}
			}
			else
			{
				newChannel(channel_name, fd);
			}
			break;
		case CMD_MSG:
		{
			if (pos == std::string::npos)
			{
				message = "Usage: MSG <target> <message>\r\n";
				SendColoredToClient(fd, YELLOW, message);
				break;
			}
			size_t end_name = input.find(' ', pos + 1);
			if (end_name == std::string::npos)
			{
				message = "Enter a message after the channel name\r\n";
				SendColoredToClient(fd, YELLOW, message);
			}
			else
			{
				channel_name = input.substr(pos + 1, end_name - (pos + 1));
				write_msg(channel_name);
				int userFd = isClient(channel_name);
				if (userFd != -1)
				{
					std::string sender_name = _clientTab[fd].getNickname();
					message = sender_name + " send to you: " + input.substr(end_name + 1);
					SendColoredToClient(userFd, CYAN, message);
				}
				else
				{
					if (channel_list.find(channel_name) != channel_list.end())
					{
						message = input.substr(end_name + 1);
						SendColoredToChannel(channel_name, CYAN, message, fd);
					}
				}
			}
			break;
		}
		case CMD_NICK:
		{
			std::string new_name = (pos == std::string::npos) ? "" : input.substr(pos + 1);
			if (new_name.find(' ') != std::string::npos)
			{
				message = "No space in nickname please.\r\n";
				SendColoredToClient(fd, YELLOW, message);
			}
			else
				changeNickname(fd, new_name);
			break;
		}
		case CMD_LIST:
		{
			std::string arg = (pos == std::string::npos) ? "" : input.substr(pos + 1);
			message = "Usage: LIST [channel, client]\r\n";

			if (arg == "channel")
				SendListChannel(fd);
			else if (arg == "client")
				SendListClient(fd);
			else
				SendColoredToClient(fd, "", message);
			break;
		}
		case CMD_ANSI:
		{
			std::string arg = (pos == std::string::npos) ? "" : input.substr(pos + 1);
			// trim CR/LF
			while (!arg.empty() && (arg[arg.size() - 1] == '\n' || arg[arg.size() - 1] == '\r'))
				arg.erase(arg.size() - 1);
			// uppercase
			for (size_t i = 0; i < arg.size(); ++i)
			{
				if (arg[i] >= 'a' && arg[i] <= 'z')
					arg[i] = arg[i] - 'a' + 'A';
			}
			if (arg == "ON")
			{
				_clientTab[fd].setWantsAnsi(true);
				SendColoredToClient(fd, GREEN, "ANSI colors enabled\r\n");
			}
			else if (arg == "OFF")
			{
				_clientTab[fd].setWantsAnsi(false);
				SendColoredToClient(fd, "", "ANSI colors disabled\r\n");
			}
			else
			{
				SendColoredToClient(fd, YELLOW, "Usage: ANSI ON|OFF\r\n");
			}
			break;
		}
		default:
			return (true);
	}
	return (false);
}

std::string	Server::readMessage(int fd)
{
	std::string		input;
	std::ostringstream	ss;
	char			buffer[1024];
	int				n = recv(fd, buffer, sizeof(buffer), 0);

	if (n > 0)
	{
		input.append(buffer, n);

		std::map<int, Client>::iterator it = _clientTab.find(fd);
		if (it != _clientTab.end())
		{
			std::string log = it->second.getNickname() + ": " + input;
			write_msg(log);
		}
		else
		{
			ss << "Received from fd " << fd << input;
			write_msg(ss.str());
		}

		if (checkCommands(input, fd))
		{
			if (it != _clientTab.end())
			{
				std::string message = it->second.getNickname() + ": " + input;
				SendToAll(fd, message);
			}
		}
	}
	else if (n == 0)
	{
		// peer closed connection
		input.clear();
	}
	else
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			// no data available right now
			input.clear();
		}
		else
		{
			write_msg("recv error");
			input.clear();
		}
	}
	return (input);
}

// ----------------------------------------------------------------------------------------------------------


void	Server::monitor()
{
	while(1)
	{
		int ret = poll(_fds.data(), static_cast<nfds_t>(_fds.size()), 1000);
		if (ret == -1)
		{
			if (errno == EINTR)
				continue;
			error_msg("poll failed");
		}
		if (_clientTab.size() >= MAX_CLIENTS)
			write_msg("Too many client connected!");
		if (!_fds.empty() && (_fds[0].revents & POLLIN) && _clientTab.size() < MAX_CLIENTS)
		{
			write_msg("New connection to server !");
			this->connectClient();
		}
		for (int x = 1; x < static_cast<int>(_fds.size()); x++)
		{
			if(_fds[x].revents & POLLIN)
			{
				std::string input = readMessage(_fds[x].fd);
				// Replace readInput by readMessage
				if (input.empty()){
					this->disconnectClient(x);
					x--;
					continue;
				}
			}

			// flush outbound buffer if socket is writable
			if (_fds[x].revents & POLLOUT)
			{
				int fd = _fds[x].fd;
				std::map<int, Client>::iterator it = _clientTab.find(fd);
				if (it != _clientTab.end() && it->second.hasOutgoing())
				{
					std::string &buf = it->second.getOutBuffer();
					ssize_t sent = send(fd, buf.c_str(), buf.size(), MSG_NOSIGNAL);
					if (sent > 0)
					{
						it->second.consumeOut(static_cast<size_t>(sent));
						if (!it->second.hasOutgoing())
							setPollOut(fd, false);
					}
					else if (sent == -1)
					{
						if (errno != EAGAIN && errno != EWOULDBLOCK)
						{
							this->disconnectClient(x);
							x--;
							continue;
						}
					}
				}
				else
				{
					setPollOut(fd, false);
				}
			}

			if(_fds[x].revents & (POLLHUP | POLLERR))
			{
				this->disconnectClient(x);
				x--;
			}
		}
		this->renderUI();
	}
}

void	Server::renderUI()
{
	clearScreen();
	std::ostringstream ss;
	ss << BOLD << GREEN << "IRC Server" << DEFAULT << " - port: " << _port;
	write_msg(ss.str());

	ss.str(""); ss.clear();
	ss << BLUE << "Connected clients: " << _clientTab.size() << DEFAULT;
	write_msg(ss.str());

	write_msg(std::string(BOLD) + "Clients list:" + DEFAULT);
	int shown = 0;
	for (std::map<int, Client>::iterator it = _clientTab.begin(); it != _clientTab.end(); ++it)
	{
		std::ostringstream line;
		line << "- " << it->second.getNickname() << " (fd " << it->first << ")";
		write_msg(line.str());
		if (++shown >= 20)
			break;
	}
}

void	Server::setPollOut(int fd, bool enable)
{
	for (size_t i = 0; i < _fds.size(); ++i)
	{
		if (_fds[i].fd == fd)
		{
			if (enable)
				_fds[i].events |= POLLOUT;
			else
				_fds[i].events &= ~POLLOUT;
			break;
		}
	}
}
