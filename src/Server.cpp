#include <fcntl.h>
#include <cstring>
#include <cerrno>
#include <sstream>

#include "Server.hpp"
#include "Utils.hpp"
volatile sig_atomic_t _server_sigint = 0;


Server::Server(int port, std::string pass)
{
	_server_sigint = false;
	_port = port;
	_password = pass;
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
	else
		return;

	SendFormattedToAll(fdToClose, MT_LEAVE, nick, "", "", YELLOW);
	removeClientFromChannel(fdToClose);
	check_empty_channel(fdToClose);
	close(fdToClose);
	if (it != _clientTab.end())
		_clientTab.erase(it);
	if (x != static_cast<int>(_fds.size()) - 1)
		_fds[x] = _fds.back();
	_fds.pop_back();
	write_msg(nick +" disconnected.");
	_idxFd--;
}

bool Server::checkNicknameClients(int fd, std::string nick)
{
	Client &client = _clientTab[fd];
	std::map<int, Client>::iterator it;
	for(it = _clientTab.begin(); it != _clientTab.end(); it++)
	{
		if(it->second.getNickname() == nick)
		{
			SendToClient(fd, ":ircserver 433 "+client.getNickname()+" "+nick+" :Nickname is already in use");
			return(false);
		}
	}
	return(true);
}

void	Server::SendSDMessage(std::string message)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		SendFormattedToClient(it->first,MT_SERVER, "","", message, YELLOW);
		it++;
	}
}

void	Server::shutdownServer()
{
	// Message to say "SERVER IS CLOSING"
	SendSDMessage("Server is closing ! Bye bye o7\r\n");

	// Close all clients and clear _clientTab
	for (size_t i = 1; i < _fds.size(); i++)
	{
		shutdown(_fds[i].fd, SHUT_RDWR);
		close(_fds[i].fd);
	}
	_clientTab.clear();

	// Close ServerFD and clear _fds
	if (!_fds.empty())
	{
		shutdown(_fds[0].fd, SHUT_RDWR);
		close(_fds[0].fd);
	}
	_fds.clear();

	channel_list.clear();
}

void	Server::connectClient()
{
	int	clientFd = this->acceptClient();

	Client n(_idxFd, clientFd);
	_clientTab[clientFd] = n;

	if (fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1)
		error_msg("Client Fcntl failed");

	struct pollfd	client_fd;
	client_fd.fd = clientFd;
	client_fd.events = POLLIN;
	client_fd.revents = 0;
	_fds.push_back(client_fd);

	_idxFd++;
	write_msg("Client connected!\r\n");
}

// ----------------------------------------------------------------------------------------------------------

void	Server::changeNickname(int fd, std::string name)
{
	std::string msg;
	std::set<int> notified;

	Client &client = _clientTab[fd];

	msg = ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver NICK :"+name+"\r\n";
	client.setNickname(name);
	SendToClient(fd, msg);

	std::map<std::string, channel>::iterator it = channel_list.begin();
	while(it != channel_list.end())
	{
		if(isMember(it->second.name, fd))
		{
			std::set<int>::iterator itc = it->second.members.begin();
			while (*itc != fd)
			{
				if (*itc != fd && notified.find(*itc) == notified.end())
				{
					SendToClient(*itc,msg);
					notified.insert(*itc);
				}
				++itc;
			}
		}
		it++;
	}
}


void	Server::SendListClient(int fd)
{
	std::string	message = "Client list: -------------\r\n";
	std::map<int, Client>::iterator it = _clientTab.begin();
	SendFormattedToClient(fd, MT_INFO, "", "", "Client list: -------------", "");

	while(it != _clientTab.end())
	{
		message = "- " + it->second.getNickname();
		SendFormattedToClient(fd, MT_INFO, "", "", message, "");
		it++;
	}
}

std::string Server::getClientInfo(int fd)
{
	std::string user_name = _clientTab[fd].getPrintableUsername();
	std::string nick_name = _clientTab[fd].getNickname();
	std::string message = nick_name + "'s username is: " + user_name + "\r\n";
	return (message);
}

// ----------------------------------------------------------------------------------------------------------

std::string	Server::getHelperMessage(int c)
{

	switch (c)
	{
		case -1:
<<<<<<< HEAD
			return ("Hey ! This command does not exists, here is a list of all available commands:.\n[JOIN, MSG, NICK, LIST, INFO, KICK, INVITE, QUIT, HELPBOT, TOPIC, MODE]\r\n");
		case 0:		// JOIN
			return ("The JOIN command is used to join or create channels, depends if it already exists or not. If you try to create a new channel, take note that its name cannot contain any space type\nUsage: /JOIN [channel_name]\r\n");
		case 1:		// MSG
=======
			return ("Hey ! Here is a list of all available commands:.\n[JOIN, PRIVMSG, NICK, INFO, KICK, INVITE, QUIT, MODE, HELPBOT, TOPIC]\r\n");
		case 0:		// JOIN
			return ("The JOIN command is used to join or create channels, depends if it already exists or not. If you try to create a new channel, take note that its name cannot contain any space type\nUsage: /JOIN [channel_name]\r\n");
		case 1:		// PRIVMSG
>>>>>>> Elie
			return ("The MSG command is used to send a private message either to a specified client or a whole channel! Note that if you're not a member of a channel you can't send message in it.\n*And Remember, don't be mean c:*\nUsage: /MSG [Channel_name or Client_name] [message]\r\n");
		case 2:		// NICK
			return ("The NICK command allows you to change your nickname! Remember that there is somme rules around your nickname:\n - It cannot contain more than 9 characters;\n - It have to start with a letter, capital or not;\n - It can only contain authorized characters: numbers, letters and some specified special characters : -[]\\^{}_\nUsage: /NICK [new_nickname]\r\n");
		case 3:		// LIST
			return ("The LIST command will show you the list of the connected user or channel that are existing in the server.\nUsage: /LIST [channel, client]\r\n");
		case 4:		// INFO
			return ("The INFO command will give you all the public information about a client or a channel. Public informations about a client are their username and nickname. Meanwhile public informations about a channel will be a list of its members, operators and invited client.\nUsage: /INFO [Channel_name or Client_name]\r\n");
		case 5:		// KICK
			return ("The KICK command will be available only if you are operators on a channel. It will kick out a specified client from a specified channel.\nUsage: /KICK [client_name] [channel_name]\r\n");
		case 6:		// INVITE
			return ("The INVITE command will be available only if you are operators on a channel. It will put a client on the invite list of a channel, this will give them the right to join it with the /JOIN command. Only works if the invite mode is set on the channel.\nUsage: /INVITE [client_name] [channel_name]\r\n");
		case 7:		// QUIT
			return ("The QUIT command is used to leave the server!\nUsage: /QUIT\r\n");
<<<<<<< HEAD
		case 8:		// HELPBOT
			return ("Helloooo, I am your helpbot! I will tell you how to use any commands on this server! If you want a list of all available command, just type /HELPBOT COMMANDS!\nUsage: /HELPBOT [Command_name]\r\n");
		case 9:		// TOPIC
			return ("The TOPIC command will be available only if you are operators on a channel. It is used to change the topic of a channel, only if the Topic mdoe is set on.\nUsage: /TOPIC [Topic]\r\n");
		case 10:	// MODE
			return ("The MODE command will be available only if you are operators on a channel. It will allow you to change parameters of a channel. There is 5 modes:\n - i: Set on/off invite-only mode\n - t: Set on/off the topic command\n - k: Set on/off the key recquierement to join the channel\n - o: Give or remove the operator role to a client\n - l: Set on/off the user limit\nUsage: /MODE [i/t/k/o/l]\r\n");
=======
		case 8:		// MODE
			return ("The MODE command will be available only if you are operators on a channel. It will allow you to change parameters of a channel. There is 5 modes:\n - i: Set on/off invite-only mode\n - t: Set on/off the topic command\n - k: Set on/off the key recquierement to join the channel\n - o: Give or remove the operator role to a client\n - l: Set on/off the user limit\nUsage: /MODE [i/t/k/o/l]\r\n");
		case 9:		// HELPBOT
			return ("Helloooo, I am your helpbot! I will tell you how to use any commands on this server! If you want a list of all available command, just type /HELPBOT COMMANDS!\nUsage: /HELPBOT [Command_name]\r\n");
		case 10:	// TOPIC
			return ("The TOPIC command will be available only if you are operators on a channel. It is used to change the topic of a channel, only if the Topic mdoe is set on.\nUsage: /TOPIC [Topic]\r\n");
>>>>>>> Elie
		default:
			return ("(NULL)\r\n");
	}
}

void    Server::command_helpbot(std::string input, int fd)
{
	// Hey message / Ask wich commands the client need precision

	// Wait for an answer from the Client {"JOIN", "MSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "QUIT", "HELPBOT"} // "TOPIC", "MODE",

	// Send a helpful commentary wich depends on each function client is asking about.
	// Send an error if command is not recognize

	std::string message;
	size_t firstPos = input.find(' ');

	if (firstPos == std::string::npos)
	{
		message = "Hey ! Just type /HELPBOT [command_name] and I will tell you how to use this command !\r\n";
		SendToClient(fd, message);
	}
	else
	{
		std::string command = input.substr(firstPos + 1);
		int	c = defineCommand(command);

		message = getHelperMessage(c);
		SendToClient(fd, message);
	}
}

// ----------------------------------------------------------------------------------------------------------


void	Server::monitor()
{
	std::signal(SIGINT, handle_sigint);

	while(_server_sigint == 0)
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
		// this->renderUI();
	}
	shutdownServer();
}

void	Server::renderUI()
{
	// clearScreen();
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

void	Server::handle_sigint(int sig)
{
	(void)sig;
	_server_sigint = 1;
}

<<<<<<< HEAD
=======
void	Server::replyMessage(int fd, int seq, Client client, std::string channel)
{
	std::string msg;

	if(seq == 001)
		msg = "Welcome to the Internet Relay Network "+client.getNickname()+"!"+client.getUsername()+"@ircserver\r\n";
	else if(seq == 002)
		msg = "Your host is ircserver, running version 1.0\r\n";
	else if (seq == 331)
		msg = ":ircserver 331 "+client.getNickname()+" #"+channel+" :no topic is set\r\n";
	else if (seq == 332)
		msg = ":ircserver 332 "+client.getNickname()+" #"+channel+" :"+channel_list[channel].topic+"\r\n";
	else if(seq == 353)
		msg =  ":ircserver 353 "+client.getNickname()+" = #"+channel+" :"+getChannelMembers(channel)+"\r\n";
	else if (seq == 366)
		msg = ":ircserver 366 "+client.getNickname()+" #"+channel+" :End of /NAMES list.\r\n";
	else if(475)
		msg = ":ircserver 475 "+client.getNickname()+" #"+channel+" :Cannot join channel (+k) - bad key\r\n";
	else if(seq == 473)
		msg = ":ircserver 473 "+client.getNickname()+" #"+channel+" :Cannot join channel (+i)\r\n";
	else if(433)
		msg = "ircserver 433 "+client.getNickname()+" "+channel+" :Nickname is already in use\r\n";
	else if(432)
		msg = "ircserver 432 "+client.getNickname()+" "+channel+" :Erroneous nickname\r\n";
	SendToClient(fd, msg);
}
>>>>>>> Elie
