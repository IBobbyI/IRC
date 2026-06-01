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

	std::string announce = nick + " has disconnected";
	// announce to others (exclude the disconnecting fd)
	SendFormattedToAll(fdToClose, MT_LEAVE, nick, "", announce, YELLOW);

	removeClientFromChannel(fdToClose);
	close(fdToClose);
	if (it != _clientTab.end())
		_clientTab.erase(it);
	if (x != static_cast<int>(_fds.size()) - 1)
		_fds[x] = _fds.back();
	_fds.pop_back();
	write_msg(nick +" disconnected.");
	_idxFd--;
}

void	Server::SendSDMessage(std::string message)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		SendToClient(it->first, message);
		it++;
	}
}

void	Server::shutdownServer()
{
	// Message to say "SERVER IS CLOSING"
	SendSDMessage("Server is closing ! Bye bye o7\n(Press enter to leave)\r\n");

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
	_clientTab[clientFd].connexionMessage();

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

void	Server::changeNickname(int fd, std::string name)
{
	_clientTab[fd].setNickname(name);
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
			return ("Hey ! This command does not exists, here is a list of all available commands:.\n[JOIN, MSG, NICK, LIST, INFO, KICK, INVITE, QUIT, HELPBOT, TOPIC, MODE]\r\n");
		case 0:		// JOIN
			return ("The JOIN command is used to join or create channels, depends if it already exists or not. If you try to create a new channel, take note that its name cannot contain any space type\nUsage: /JOIN [channel_name]\r\n");
		case 1:		// MSG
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
		case 8:		// HELPBOT
			return ("Helloooo, I am your helpbot! I will tell you how to use any commands on this server! If you want a list of all available command, just type /HELPBOT COMMANDS!\nUsage: /HELPBOT [Command_name]\r\n");
		case 9:		// TOPIC
			return ("The TOPIC command will be available only if you are operators on a channel. It is used to change the topic of a channel, only if the Topic mdoe is set on.\nUsage: /TOPIC [Topic]\r\n");
		case 10:	// MODE
			return ("The MODE command will be available only if you are operators on a channel. It will allow you to change parameters of a channel. There is 5 modes:\n - i: Set on/off invite-only mode\n - t: Set on/off the topic command\n - k: Set on/off the key recquierement to join the channel\n - o: Give or remove the operator role to a client\n - l: Set on/off the user limit\nUsage: /MODE [i/t/k/o/l]\r\n");
		default:
			return ("(NULL)\r\n");
	}
}

// void    Server::command_topic(std::string input, int fd)
// {
// }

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
		message = "Hey ! Just type /HELPBOT [command_name] and i will tell you how to use this command !\r\n";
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

void Server::command_pass(int fd, std::string input, Client& client)
{
	if(client.getCurrentInput() == Client::EMPTY)
	{
		if (input != "/PASS" && input != "PASS")
			SendToClient(fd, "Please use command 'PASS' to connect to server!\r\n >");
		if (input == "/PASS" || input == "PASS")
		{
			SendToClient(fd, "Enter the server password:\r\n >");
			client.setCurrentInput(Client::PASS);
		}
	}
	else if(client.getCurrentInput() == Client::PASS)
	{
		if(!client.checkPass(_password, input))
		{
			SendToClient(fd, "Wrong password!\r\n");
			SendToClient(fd, "Enter the server password:\r\n >");
		}
		else
		{
			client.setAcces(Client::USER_);
			client.setCurrentInput(Client::EMPTY);
			SendToClient(fd, "You are connected to server!\r\n");
			SendToClient(fd, "Use 'USER' and 'NICK' to set user infos!\r\n >");
		}
	}
}

void Server::accessChat(Client& client, int fd)
{
	client.setCurrentInput(Client::OTHER);
	client.setAcces(Client::ALL_);
	SendToClient(fd, "You can now acces the chat.\nYou can use 'NICK' to change your nickname later.\r\n");
	std::string announce = _clientTab[fd].getNickname() + " has connected";
	SendFormattedToAll(fd, MT_JOIN, _clientTab[fd].getNickname(), "", announce, CYAN);
}

void Server::command_setInfos(int fd, std::string input, Client& client)
{
	if(client.getCurrentInput() == Client::EMPTY || client.getCurrentInput() == Client::OTHER)
	{
		if(input == "USER" || input == "/USER")
		{
			if(!client.getUsername().empty())
				SendToClient(fd, "Username already set. You can't change your username.\r\nUse 'NICK' to set user nickname!\r\n >");
			else
			{
				SendToClient(fd, "Enter your username:\r\n >");
				client.setCurrentInput(Client::USER);
			}
		}
		else if (input == "NICK" || input == "/NICK")
		{
			if(client.getCurrentInput() == Client::OTHER)
				SendToClient(fd, "Nickname already set! You have tou use 'USER' to set username.\r\n >");
			else
			{
				SendToClient(fd, "Enter your nickname: (max 9 characters)\r\n >");
				client.setCurrentInput(Client::NICK);
			}
		}
		else
			SendToClient(fd, "You must use 'USER' and 'NICK' to set user infos first!\r\n >");
	}
	else if (client.getCurrentInput() == Client::USER)
	{
		if (!client.checkUsername(input))
        	SendToClient(fd, "Invalid username.\n Please enter valide username:\r\n >");
		else
		{
			client.setUsername(input);
			if(!client.getNickname().empty())
				accessChat(client, fd);
			else
			{
				client.setCurrentInput(Client::EMPTY);
				SendToClient(fd, "Username set! You have to use 'NCIK' to set user nickanme now.\r\n >");
			}	
		}
	}
	else if (client.getCurrentInput() == Client::NICK)
	{
		if (!client.checkNickname(input))
        	SendToClient(fd, "Invalid nickname.\n Please enter valide nickname:\r\n >");
		else
		{
			client.setNickname(input);
			if(!client.getUsername().empty())
				accessChat(client,fd);
			else
			{
				client.setCurrentInput(Client::OTHER);
        		SendToClient(fd, "Nickname set! You have to use 'USER' to set username now.\r\n >");
			}
		}
	}
	else
		SendToClient(fd, "You must use 'USER' and 'NICK' to set user infos first!\r\n >");
}

void Server::setUserAcces(int fd, std::string input)
{
	Client &client = _clientTab[fd];
	Client::LEVEL level = client.getAcces();

	switch (level){
		case 0:
			command_pass(fd, input, client);
			break;
		case 1:
			command_setInfos(fd, input, client);
			break;
		default:
			SendToClient(fd, "Error: \n >Authentification failed! You can't fully acces the server.\r\n");
	}
}

// bool    Server::checkCommands(std::string input, int fd)
// {
// 	Client &client = _clientTab[fd];
// 	if(client.getAcces() != Client::ALL_)
// 	{
// 		setUserAcces(fd, input);
// 		return (false);
// 	}
		
// 	if (input[0] != '/')
// 		return true;
// 	else if (input.size() == 1)
// 		return (false);

//     std::string channel_name, client_name, message, command;
// 	void (Server::*tab[10])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
// 	&Server::command_info, &Server::command_kick, &Server::command_invite, &Server::command_quit, &Server::command_mode, &Server::command_helpbot};// &Server::command_topic,};

//     size_t end_command_name = input.find(' ', 1);
//     if (end_command_name == std::string::npos)
//         command = input.substr(1);
//     else
//         command = input.substr(1, (end_command_name - 1));
//     int c = defineCommand(command);

// 	if (c == -1)
// 		command_notFound(fd);
// 	else
// 		(this->*tab[c])(input, fd);
// 	return false;
// }

void Server::displayMessage(int fd, std::string input)
{
	std::ostringstream ss;

	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it != _clientTab.end())
		SendToAll(fd, input);
	else
	{
		ss << "Received from fd " << fd << " " << input;
		write_msg(ss.str());
	}
}

std::string	Server::readMessage(int fd)
{
	std::string		input;

	input = readInput(fd);
	if (checkCommands(input, fd))
		displayMessage(fd, input);
	return (input);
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
		this->renderUI();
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
