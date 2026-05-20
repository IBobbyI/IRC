<<<<<<< HEAD
#include "Server.hpp"

Server::Server(int port)
{
    _port = port;
    _idxFd = 0;
    _idxClient = 0;
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    this->addFds(this->getFd());
}

Server::~Server()
{  
    close(_serverFd);
    for(size_t x=0; x<_clientTab.size(); x++)
        delete(_clientTab[x]);
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
        delete it->second; 
    _channels.clear();
}

//return port of the server.
int Server::getPort()
{
    return(_port);
}

//return fd of the server.
int Server::getFd()
{
    return(_serverFd);
}

//Return Client* for client at index i in the _clientTab.
Client* Server::getClient(int i)
{
    return(_clientTab[i]);
}

//Add fds in fds tab. 0 is serverFd all others are clientFd that are currently connected to server.
void Server::addFds(int fd)
{
    pollfd fds;
    fds.fd = fd;
    fds.events = POLLIN;
    fds.revents = 0;
    _fds.push_back(fds);
    _idxFd ++;
}

//Create a new Client() with x(index in _clientTab from 0 to n) and fd(fd of client) and stock them as pointer.
void Server::addClient(int x, int fd)
{
    _clientTab.push_back(new Client(x, fd));
    _idxClient++;
}

// Set up the server address (IP and port), bind the socket to it,
// and enable the socket to accept incoming client connections.
void Server::bindSocket()
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
        error_msg("Server connexion Failed.");
    write_msg("Server connexion succesfull !");
    if (listen(_serverFd, MAX_CLIENTS) != 0)
        error_msg("Can not seems to listen to connection...");
}

// Accept an incoming client connection, create a new client socket,
// set it to non-blocking mode, and return its file descriptor.
int Server::acceptClient()
{
    struct sockaddr_in  clienAddr;
    unsigned int        clienLen;
    
    int clientFd = accept(_serverFd, (struct sockaddr *)&clienAddr, &clienLen);
    if ( clientFd < 0)
        error_msg("Failled to accept client.");
    if(fcntl(clientFd, F_SETFL, O_NONBLOCK)== -1)
        error_msg("fnctl failled !");
    write_msg("Client accepted !");
    return clientFd;
}

//when a client disconnect, removes the fds from the _fds tab, and erase it from the client tab. Idex of fd get down.
void Server::disconnectClient(int x)
{
    close(_fds[x].fd);
    _fds[x] = _fds.back();
    _fds.pop_back();
    _clientTab.erase(_clientTab.begin() + x - 1);
    write_msg("Client disconnected.");
    _idxFd--;
    _idxClient--;
}

// Accept a new client connection, add its fd for polling,
// create and store the associated Client object and prompt for a username (client side).
void Server::connectClient()
{
    int clientFd = this->acceptClient();
    addFds(clientFd);
    addClient(_idxClient, clientFd);
    getClient(_idxClient - 1)->askUsername();

}

// Read incoming data from the client associated with the given poll index,
// and if the client has not yet completed the username setup,
// use the received input to initialize it. Returns the extracted input line.
std::string Server::getInput(int x)
{
    std::string input = getClient(x-1)->readInput();
    if (!input.empty() && getClient(x-1)->getState() != INPUT_COMPLETE)
        getClient(x-1)->setUsername(input);
    return(input);
}

// Continuously monitor server and client sockets using poll():
// - Accept new client connections when the server socket is ready
// - Handle incoming data from connected clients
// - Detect and process client disconnections
// - Maintain and update the list of active file descriptors
void Server::monitor()
{
    while(1)
    {
        if (poll(_fds.data(), _idxFd, 1000) < 0)
        {
            write_msg("error for pool()");
            continue;
        }
        if (_idxFd >= MAX_CLIENTS)
            write_msg("Too many client connected!");
        if(_fds[0].revents & POLLIN && _idxFd < MAX_CLIENTS)
        {
            write_msg("New connection to server !");
            this->connectClient();
        }
        for (int x = 1; x < _idxFd; x++)
        {
            if(_fds[x].revents & POLLIN)
            {
                std::string input = this->getInput(x);
                executeCommand(input, x);
                // if (input == ""){
                //     this->disconnectClient(x);
                //     x--;}
            }
            if(_fds[x].revents & POLLHUP)
            {
                this->disconnectClient(x);
                x--;
            }
        }
        write_msg("coucou");
    } 
    
}


// void Server::parsseInput(std::string input)
// {

// }

// void    Server::SendToChannel(std::string& name, std::string& message, int senderfd)
// {
//     std::map<std::string, channel>::iterator it = channel_list.begin();
//     bool stop = false;
//     while(it != channel_list.end() && stop == false)
//     {
//         if (it->first == name)
//             stop = true;
//         it++;
//     }

//     std::set<int>::iterator itc = it->second.members.begin();
//     std::string sender_name = _clientTab[senderfd].getNickname();
//     std::string ajusted_message = name + ": " + sender_name + ": " + message;
//     while(itc != it->second.members.end())
//     {
//         if (*itc != senderfd)
//             SendToClient(*itc, message);
//     }
// }


void Server::executeCommand(std::string input, int x)
{
    if(input.find("/") == std::string::npos)
    {
        write_msg("no command");
        return;
    }
    std::vector<std::string> cmds;
    cmds.push_back("/JOIN");
    cmds.push_back("/LIST");
    cmds.push_back("/NICK");
    if(input.find(cmds[0]) != std::string::npos)
    {
        std::string line = input.substr(cmds[0].size());
        if(line.empty())
        {
        write_msg("no args !");
        return;
        }
        write_msg("You want to join :"+line);
        addChannel(line,x);
    }
    else if(input.find(cmds[1]) != std::string::npos)
    {
        std::string line = input.substr(cmds[0].size());
        if(!line.empty())
        {
        write_msg("no args needed for /LIST!");
        return;
        }
        write_msg("List channels:\n");
        for (std::map<std::string, Channel*>::const_iterator it = _channels.begin();
            it != _channels.end();
            ++it)
            {
                std::cout << it->first << std::endl;
            }
    }
    else
        write_msg("it's another cmds");

}

void Server::addChannel(std::string channel, int x)
{
    Channel* chan = new Channel(channel);
    if (!_channels.insert(std::make_pair(channel, chan)).second)
        delete chan;
    else
        getClient(x-1)->setOperator(true);
    chan->addMembers(getClient(x-1));
}

=======
#include <fcntl.h>
#include <cstring>
#include <cerrno>
#include <sstream>

#include "Server.hpp"
#include "Utils.hpp"

Server::Server(int port, std::string pass)
{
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

	_clientTab[clientFd].setUsername(this->_password);

	// announce new connection to all other clients
	std::string announce = _clientTab[clientFd].getNickname() + " has connected";
	SendFormattedToAll(clientFd, MT_JOIN, _clientTab[clientFd].getNickname(), "", announce, CYAN);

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
	// route through structured formatter with sender info
	std::string sender_name = "";
	std::map<int, Client>::iterator it = _clientTab.find(senderfd);
	if (it != _clientTab.end())
		sender_name = it->second.getNickname();
	SendFormattedToAll(senderfd, MT_GENERIC, sender_name, "", message, "");
}

void	Server::SendToChannel(const std::string& name, const std::string& message, int senderfd)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;

	// Use structured channel formatter
	SendFormattedToChannel(name, MT_CHANNEL, senderfd, message, "");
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

void	Server::SendFormattedToClient(int fd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;
	bool ansi = it->second.wantsAnsi();
	std::string msg = formatStructuredMessage(type, sender, target, text, color, ansi);
	SendToClient(fd, msg);
}

void	Server::SendFormattedToAll(int excludeFd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		if (it->first != excludeFd)
			SendFormattedToClient(it->first, type, sender, target, text, color);
		++it;
	}
}

void	Server::SendFormattedToChannel(const std::string &name, MessageType type, int senderfd, const std::string &text, const std::string &color)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	std::string sender_name = "";
	std::map<int, Client>::iterator cit = _clientTab.find(senderfd);
	if (cit != _clientTab.end())
		sender_name = cit->second.getNickname();
	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendFormattedToClient(*itc, type, sender_name, name, text, color);
		++itc;
	}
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

bool Server::isOperator(std::string &channel_name, int fd)
{
    std::set<int>::iterator it = channel_list[channel_name].operators.begin();

    while (it != channel_list[channel_name].operators.end())
    {
        if (*it == fd)
            return (true);
        it++;
    }
    return (false);
}

bool    Server::isMember(std::string &channel_name, int fd)
{
    std::set<int>::iterator it = channel_list[channel_name].members.begin();

    while (it != channel_list[channel_name].members.end())
    {
        if (*it == fd)
            return (true);
        it++;
    }
    return (false);
}

void	Server::changeNickname(int fd, std::string name)
{
	_clientTab[fd].setNickname(name);
}

void	Server::SendListChannel(int fd)
{
	std::string	message = "Channel list: -------------\r\n";
	std::map<std::string, channel>::iterator it = channel_list.begin();
	SendFormattedToClient(fd, MT_INFO, "", "", "Channel list: -------------", "");

	while(it != channel_list.end())
	{
		message = "- " + it->first;
		SendFormattedToClient(fd, MT_INFO, "", "", message, "");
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

std::string Server::getChannelMembers(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].members.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].members.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelOperators(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].operators.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].operators.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelInvited(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].invite_list.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].invite_list.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelInfo(std::string name)
{
    std::string members = getChannelMembers(name);
    char         n_member = static_cast<char>(channel_list[name].members.size());
    std::string operators = getChannelOperators(name);
    char         n_op = static_cast<char>(channel_list[name].operators.size());
    std::string invited = getChannelInvited(name);
    char         n_inv = static_cast<char>(channel_list[name].invite_list.size());
    std::string message = name + " have " + n_member + " members, " + n_op + " operators and " + n_inv + " invited client.\nMembers:" + members + "\nOperators: " + operators + "\nInvited client: " + invited + "\r\n";
    return (message);
}

// bool	Server::checkCommands(std::string input, int fd)
// {
// 	std::string	channel_name;
// 	std::string	message;

// 	size_t pos = input.find(' ');
// 	std::string cmd = (pos == std::string::npos) ? input : input.substr(0, pos);

// 	enum	Command { CMD_JOIN, CMD_MSG, CMD_NICK, CMD_LIST, CMD_ANSI, CMD_UNKNOWN };
// 	Command	c = CMD_UNKNOWN;
// 	if (cmd == "JOIN")
// 		c = CMD_JOIN;
// 	else if (cmd == "MSG")
// 		c = CMD_MSG;
// 	else if (cmd == "NICK")
// 		c = CMD_NICK;
// 	else if (cmd == "LIST")
// 		c = CMD_LIST;
// 	else if (cmd == "ANSI")
// 		c = CMD_ANSI;

// 	switch (c)
// 	{
// 		case CMD_JOIN:
// 			channel_name = (pos == std::string::npos) ? "" : input.substr(pos + 1);
// 			if (channel_name.empty())
// 			{
// 				message = "Usage: JOIN <channel>";
// 				SendFormattedToClient(fd, MT_WARN, "", "", message, YELLOW);
// 				break;
// 			}
// 			if (channel_list.find(channel_name) != channel_list.end())
// 			{
// 				if (channel_list[channel_name].inv_only == true)
// 				{
// 					if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
// 						channel_list[channel_name].members.insert(fd);
// 					else
// 					{
// 						std::string message = channel_name + " :Cannot join channel.";
// 						SendFormattedToClient(fd, MT_WARN, "", "", message, YELLOW);
// 					}
// 				}
// 				else
// 				{
// 				channel_list[channel_name].members.insert(fd);
// 					// announce to channel members
// 					std::string msg = _clientTab[fd].getNickname() + " has joined " + channel_name;
// 					SendFormattedToChannel(channel_name, MT_JOIN, fd, msg, GREEN);
// 				}
// 			}
// 			else
// 			{
// 				newChannel(channel_name, fd);
// 			}
// 			break;
// 		case CMD_MSG:
// 		{
// 			if (pos == std::string::npos)
// 			{
// 				message = "Usage: MSG <target> <message>";
// 				SendFormattedToClient(fd, MT_WARN, "", "", message, YELLOW);
// 				break;
// 			}
// 			size_t end_name = input.find(' ', pos + 1);
// 			if (end_name == std::string::npos)
// 			{
// 				message = "Enter a message after the channel name";
// 				SendFormattedToClient(fd, MT_WARN, "", "", message, YELLOW);
// 			}
// 			else
// 			{
// 				channel_name = input.substr(pos + 1, end_name - (pos + 1));
// 				write_msg(channel_name);
// 				int userFd = isClient(channel_name);
// 				if (userFd != -1)
// 				{
// 					std::string sender_name = _clientTab[fd].getNickname();
// 					message = input.substr(end_name + 1);
// 					SendFormattedToClient(userFd, MT_PRIVATE, sender_name, "", message, CYAN);
// 				}
// 				else
// 				{
// 					if (channel_list.find(channel_name) != channel_list.end())
// 					{
// 						message = input.substr(end_name + 1);
// 						SendFormattedToChannel(channel_name, MT_CHANNEL, fd, message, CYAN);
// 					}
// 				}
// 			}
// 			break;
// 		}
// 		case CMD_NICK:
// 		{
// 			std::string new_name = (pos == std::string::npos) ? "" : input.substr(pos + 1);
// 			if (new_name.find(' ') != std::string::npos)
// 			{
// 				message = "No space in nickname please.";
// 				SendFormattedToClient(fd, MT_WARN, "", "", message, YELLOW);
// 			}
// 			else
// 				changeNickname(fd, new_name);
// 			break;
// 		}
// 		case CMD_LIST:
// 		{
// 			std::string arg = (pos == std::string::npos) ? "" : input.substr(pos + 1);
// 			message = "Usage: LIST [channel, client]\r\n";

// 			if (arg == "channel")
// 				SendListChannel(fd);
// 			else if (arg == "client")
// 				SendListClient(fd);
// 			else
// 				SendFormattedToClient(fd, MT_INFO, "", "", message, "");
// 			break;
// 		}
// 		case CMD_ANSI:
// 		{
// 			std::string arg = (pos == std::string::npos) ? "" : input.substr(pos + 1);
// 			// trim CR/LF
// 			while (!arg.empty() && (arg[arg.size() - 1] == '\n' || arg[arg.size() - 1] == '\r'))
// 				arg.erase(arg.size() - 1);
// 			// uppercase
// 			for (size_t i = 0; i < arg.size(); ++i)
// 			{
// 				if (arg[i] >= 'a' && arg[i] <= 'z')
// 					arg[i] = arg[i] - 'a' + 'A';
// 			}
// 			if (arg == "ON")
// 			{
// 				_clientTab[fd].setWantsAnsi(true);
// 				SendFormattedToClient(fd, MT_INFO, "", "", "ANSI colors enabled", GREEN);
// 			}
// 			else if (arg == "OFF")
// 			{
// 				_clientTab[fd].setWantsAnsi(false);
// 				SendFormattedToClient(fd, MT_INFO, "", "", "ANSI colors disabled", "");
// 			}
// 			else
// 			{
// 				SendFormattedToClient(fd, MT_WARN, "", "", "Usage: ANSI ON|OFF", YELLOW);
// 			}
// 			break;
// 		}
// 		default:
// 			return (true);
// 	}
// 	return (false);
// }

// TRY TO ADD CHECK COMMANDS FROM Elie
void    Server::command_join(std::string input, int fd)
{
    std::string channel_name = input.substr(5);
    std::string message;

    if (channel_name.find(' ') != std::string::npos)
    {
        message = "Channel name can't have any space in it.\r\n";
        SendToClient(fd, message);
    }
    else
    {
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (channel_list[channel_name].inv_only == true)
            {
                if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                    channel_list[channel_name].members.insert(fd);
                else
                {
                    message = channel_name + ": Cannot join channel.\r\n";
                    SendToClient(fd, message);
                }
            }
            else
                channel_list[channel_name].members.insert(fd);
        }
        else
            newChannel(channel_name, fd);
    }
}

void    Server::command_msg(std::string input, int fd)
{
    std::string message;
    std::string channel_name;
    std::string sender_name;
    size_t end_name = input.find(' ', 4);

    if (end_name == std::string::npos)
    {
        message = "Enter a message after the target name\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(4, (end_name - 4));
        if (isClient(channel_name) != -1)
        {
            int fdToSend = isClient(channel_name);
            sender_name = _clientTab[fd].getNickname();
            message = sender_name + " send to you: " + input.substr(end_name);
            SendToClient(fdToSend, message);
        }
        else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
        {
            message = input.substr(end_name);
            SendToChannel(channel_name, message, fd);
        }
        else
        {
            message = "Usage: /MSG [client_name or channel_name] [message_to_send]\r\n";
            SendToClient(fd, message);
        }
    }
}

void    Server::command_nick(std::string input, int fd)
{
    std::string new_name = input.substr(5);
    std::string message;

    if (new_name.find(' ') != std::string::npos)
    {
        message = "No space in nickname please.\r\n";
        SendToClient(fd, message);
    }
    else
        changeNickname(fd, new_name);
}

void    Server::command_list(std::string input, int fd)
{
    std::string arg = input.substr(5);
    std::string message = "Usage: LIST [channel, client]\r\n";

    if (arg == "channel")
        SendListChannel(fd);
    else if (arg == "client")
        SendListClient(fd);
    else
        SendToClient(fd, message);
}

void    Server::command_info(std::string input, int fd)
{
    std::string channel_name = input.substr(5);
    std::string message;
    int fdGetInfo = isClient(channel_name);
    if (fdGetInfo != -1)
    {
        message = getClientInfo(fdGetInfo);
        SendToClient(fd, message);
    }
    else if (channel_list.find(channel_name) != channel_list.end())
    {
        message = getChannelInfo(channel_name);
        SendToClient(fd, message);
    }
    else
    {
        message = "Usage: /INFO [Channel_name or Client_name]";
        SendToClient(fd, message);
    }
}

void    Server::command_kick(std::string input, int fd)
{
    size_t end_channel_name = input.find(' ', 5);
    std::string message;
    std::string channel_name;
    std::string client_name;

    if (end_channel_name == std::string::npos)
    {
        message = "Usage: /KICK [channel_name] [client_to_kick]\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(5, (end_channel_name - 5));
        client_name = input.substr(end_channel_name);
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (isOperator(channel_name, fd))
            {
                int fdToKick = isClient(client_name);
                if (fdToKick != -1 && isMember(channel_name, fdToKick))
                {
                    channel_list[channel_name].members.erase(fdToKick);
                    message = "You have been kicked from " + channel_name + " \r\n";
                    SendToClient(fdToKick, message);
                }
                else
                {
                    message = "Wrong Client name\r\n";
                    SendToClient(fd, message);
                }
            }
            else
            {
                message = "You have to be an operator to use the KICK command\r\n";
                SendToClient(fd, message);
            }
        }
        else
        {
            message = "Channel not find\r\n";
            SendToClient(fd, message);
        }
    }
}

void    Server::command_invite(std::string input, int fd)
{
    size_t end_client_name = input.find(' ', 7);
    std::string message;
    std::string channel_name;
    std::string client_name;

    if (end_client_name == std::string::npos)
    {
        message = "Usage: /INVITE [client_name] [channel_name]\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(end_client_name);
        client_name = input.substr(7, (end_client_name - 7));
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (isOperator(channel_name, fd) && channel_list[channel_name].inv_only == true)
            {
                int fdToAdd = isClient(client_name);
                if (fdToAdd != -1 && !isMember(channel_name, fdToAdd))
                {
                    channel_list[channel_name].invite_list.insert(fdToAdd);
                    message = "You have beed invited to " + channel_name + ".\r\n";
                    SendToClient(fdToAdd, message);
                }
                else
                {
                    message = "Wrong Client name\r\n";
                    SendToClient(fd, message);
                }
            }
            else
            {
                message = "You have to be an operator to use the INVITE command\r\n";
                SendToClient(fd, message);
            }
        }
        else
        {
            message = "Channel not find\r\n";
            SendToClient(fd, message);
        }
    }
}

// void    Server::command_topic(std::string input, int fd)
// {
// }

// void    Server::command_mode(std::string input, int fd)
// {
// }

// void    Server::command_quit(std::string input, int fd)
// {
// }

// void    Server::command_helpbot(std::string input, int fd)
// {
// }

void    Server::command_notFound(int fd)
{
    std::string message = "Command not found.\r\n";
    SendToClient(fd, message);
}

int     Server::defineCommand(std::string command)
{
    int i = 0;
    std::string list[10] = {"JOIN", "MSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "TOPIC", "MODE", "QUIT"};

    while (i < 10)
    {
        if (command == list[i])
            return (i + 1);
        i++;
    }
    return (-1);
}

bool    Server::checkCommands(std::string input, int fd)
{
    // std::map<int, Client>::iterator it = _clientTab.find(fd);
    std::string channel_name;
    std::string client_name;
    std::string message;
    if (input[0] == '/')
    {
        std::string command;
        size_t end_command_name = input.find(' ', 1);
        if (end_command_name == std::string::npos)
            command = input.substr(1);
        else
            command = input.substr(1, (end_command_name - 1));
        int c = defineCommand(command);
        switch (c)
        {
            case 1:
                command_join(input, fd);
                break;
            case 2:
                command_msg(input, fd);
                break;
            case 3:
                command_nick(input, fd);
                break;
            case 4:
                command_list(input, fd);
                break;
            case 5:
                command_info(input, fd);
                break;
            case 6:
                command_kick(input, fd);
                break;
            case 7:
                command_invite(input, fd);
                break;
            // case 8:
            //     command_topic();
            //     break;
            // case 9:
            //     command_mode();
            //     break;
            // case 10:
            //     command_quit();
            //     break;
            default:
                command_notFound(fd);
        }
    }
    else
        return (true);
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

		// std::map<int, Client>::iterator it = _clientTab.find(fd);
		// if (it != _clientTab.end())
		// {
		// 	std::string log = it->second.getNickname() + ": " + input;
		// 	write_msg(log);
		// }
		// else
		// {
		// 	ss << "Received from fd " << fd << input;
		// 	write_msg(ss.str());
		// }

		if (checkCommands(input, fd))
		{
			std::map<int, Client>::iterator it = _clientTab.find(fd);
			if (it != _clientTab.end())
			{
				std::string message = it->second.getNickname() + ": " + input;
				SendToAll(fd, message);
			}
			else
			{
				ss << "Received from fd " << fd << input;
				write_msg(ss.str());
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
>>>>>>> Stables
