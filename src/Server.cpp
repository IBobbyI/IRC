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
	_currentInput = EMPTY;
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

	_clientTab[clientFd].connexionMessage();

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


// TRY TO ADD CHECK COMMANDS FROM Elie
void    Server::command_join(std::string input, int fd)
{
	std::string channel_name, message, msg;
	size_t pos = input.find(' ');

	if (pos == std::string::npos || pos+1 >= input.size())
	{
		msg= "Channel name is needed to join a channel.\r\n";
        SendToClient(fd, msg);
		return;
	}

    channel_name = input.substr(pos+1);
    if (channel_name.find(' ') != std::string::npos)
    {
        SendToClient(fd, "Channel name can't have any space in it.\r\n");
		return;
    }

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
		SendToClient(fd, "You joined chanell '"+channel_name+"'\r\n");
    }
    else
	{
        newChannel(channel_name, fd);
		SendToClient(fd, "You created channel '"+channel_name+"'\r\n");
	}
}

void    Server::command_msg(std::string input, int fd)
{
    std::string message, channel_name, sender_name, cutInput;
	size_t firstPos, secondPos;

	firstPos = input.find(' ');
    if (firstPos == std::string::npos || firstPos+1 >= input.size())
    {
        SendToClient(fd, "Enter a target name to send message! \r\n");
		return;
    }

	secondPos = input.find(' ', firstPos+1);
	if(secondPos == std::string::npos || secondPos+1 >= input.size())
	{
        SendToClient(fd, "Enter a message after target ! \r\n");
		return;
    }

	channel_name = input.substr(firstPos+1, secondPos-firstPos-1);
	message = input.substr(secondPos+1);
	int fdToSend = isClient(channel_name);

    if (fdToSend != -1)
    {
        sender_name = _clientTab[fd].getNickname();
        SendToClient(fdToSend, sender_name + " send to you: " + message +"\r\n");
    }
    else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
    {
        SendToChannel(channel_name, message, fd);
    }
	else if (channel_list.find(channel_name) != channel_list.end() && !isMember(channel_name, fd))
    {
        SendToClient(fd, "Can't send message! You didn't join ["+channel_name+"]\r\n");
    }
    else
    {
        message = "Usage: /MSG [client_name or channel_name] [message_to_send]\r\n";
        SendToClient(fd, message);
    }
}

void    Server::command_nick(std::string input, int fd)
{
	std::string msg= "CMD 'nick ' called!\n";
	SendToClient(fd, msg);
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
	size_t firstPos = input.find(' ');
	if (firstPos == std::string::npos || firstPos+1 >= input.size())
	{
		SendToClient(fd, "Usage: LIST [channel, client]\r\n");
		return;
	}

    std::string arg = input.substr(firstPos+1);
    if (arg == "channel")
        SendListChannel(fd);
    else if (arg == "client")
        SendListClient(fd);
    else
       SendToClient(fd, "Usage: LIST [channel, client]\r\n");
}

void    Server::command_info(std::string input, int fd)
{
	std::string msg= "CMD ' info' called!\n";
	SendToClient(fd, msg);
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
	std::string msg= "CMD 'kick ' called!\n";
	SendToClient(fd, msg);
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
	std::string msg= "CMD ' invite' called!\n";
	SendToClient(fd, msg);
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
	std::string msg= "CMD ' not found ' called!\n";
	SendToClient(fd, msg);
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
            return (i);
        i++;
    }
    return (-1);
}

void Server::command_pass(int fd, std::string input, Client& client)
{
	if(_currentInput == EMPTY)
	{
		if (input != "/PASS" && input != "PASS")
			SendToClient(fd, "Please use command 'PASS' to connect to server!\r\n >");
		if (input == "/PASS" || input == "PASS")
		{
			SendToClient(fd, "Enter the server password:\r\n >");
			_currentInput = PASS;
		}
		return;
	}

	if(_currentInput == PASS)
	{
		if(!client.checkPass(_password, input))
		{
			SendToClient(fd, "Wrong password!\r\n");
			SendToClient(fd, "Enter the server password:\r\n >");
		}
		else
		{
			client.setAcces(Client::USER);
			_currentInput = EMPTY;
			SendToClient(fd, "You are connected to server!\r\n");
			SendToClient(fd, "Use 'USER' or 'NICK' to set user infos!\r\n >");
		}
	}
}

void Server::command_setInfos(int fd, std::string input, Client& client)
{
	if(_currentInput == EMPTY)
	{
		if(input == "USER" || input == "/USER")
		{
        	SendToClient(fd, "Enter your username:\r\n >");
			_currentInput = USER;
		}
		else if (input == "NICK" || input == "/NICK")
		{
			SendToClient(fd, "Enter your nickname: (max 9 characters)\r\n >");
			_currentInput = NICK;
		}
		else
			SendToClient(fd, "You must use 'USER' or 'NICK' to set user infos first!\r\n >");
	}
	else if (_currentInput == USER)
	{
		if (!client.checkUsername(input))
        	SendToClient(fd, "Invalid username.\n Please enter valide username:\r\n >");
		else
		{
			_currentInput = OTHER;
			client.setUsername(input);
			client.setNickname(input);
			client.setAcces(Client::ALL);
        	SendToClient(fd, "You can now accesthe chat. You can use 'NICK' to set new nickname later.\r\n");
		}
	}
	else if (_currentInput == NICK)
	{
		if (!client.checkNickname(input))
        	SendToClient(fd, "Invalid nickname.\n Please enter valide nickname:\r\n >");
		else
		{
			_currentInput = OTHER;
			client.setNickname(input);
			client.setAcces(Client::ALL);
        	SendToClient(fd, "You can now acces the chat.\nYou can use 'USER' to set your username later.\r\n");
		}
	}
	else
		SendToClient(fd, "You must use 'USER' or 'NICK' to set user infos first!\r\n >");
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

bool    Server::checkCommands(std::string input, int fd)
{
	Client &client = _clientTab[fd];
	if(client.getAcces() != Client::ALL)
	{
		setUserAcces(fd, input);
		return (false);
	}
		
	if (input[0] != '/')
		return true;

    std::string channel_name, client_name, message, command;
	void (Server::*tab[7])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
	&Server::command_info, &Server::command_kick, &Server::command_invite};// &Server::command_topic, &Server::command_mode, &Server::command_quit,};

    size_t end_command_name = input.find(' ', 1);
    if (end_command_name == std::string::npos)
        command = input.substr(1);
    else
        command = input.substr(1, (end_command_name - 1));
    int c = defineCommand(command);

	if (c == -1)
		command_notFound(fd);
	else
		(this->*tab[c])(input, fd);
	return false;
}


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

// std::string	Server::readMessage(int fd)
// {
// 	std::string		input;

// 	input = readInput(fd);
// 	if (checkCommands(input, fd))
// 		displayMessage(fd, input);
// 	return (input);
// }


std::string	Server::readMessage(int fd)
{
	std::string		input;
	// Client &client = _clientTab[fd];

	input = readInput(fd);
	if (checkCommands(input, fd))
		displayMessage(fd, input);
	// if(client.getAcces() == PASS)
	// {
	// 	if(!client.checkPass(_password, input))
	// 	{
	// 		SendToClient(fd, "Wrong password!\r\n");
	// 		disconnectClient(fd);
	// 		return(input);
	// 	}
	// 	client.setWantsPass(false);
	// 	SendToClient(fd, "Connected to server!\r\n\n");
	// 	if(client.getPass())
	// 		SendToClient(fd, "Client pass is ok\n\r");
	// 	SendToClient(fd, "Enter your username:\r\n >");
	// 	return(input);
	// }
	// if(client.getAnsi() && client.getUsername().empty())
	// {
	// 	if (!client.checkUsername(input))
    // 	{
    //     	SendToClient(fd, "Invalid character in username, bye bye !\n");
	// 		disconnectClient(fd);
	// 		return(input);
    // 	}
	// 	client.setUsername(input);
    // 	SendToClient(fd,"\nGreat !\nYou can now enter a nickname (max 9 characters)\r\n >");
	// 	return(input);
	// }
	// if(client.getAnsi() && client.getNickname().empty())
	// {
	// 	if (!client.checkNickname(input))
    // 	{
    //     	SendToClient(fd, "Invalid nickname, bye bye !\n");
	// 		disconnectClient(fd);
	// 		return(input);
    // 	}
	// 	client.setNickname(input);
    // 	SendToClient(fd,"Welcome " + client.getNickname() + " \n\n");
	// 	client.setWantsAnsi(false);
	// 	return(input);
	// }
	
	return (input);
}


// std::string	Server::readMessage(int fd)
// {
// 	std::string		input;
// 	Client &client = _clientTab[fd];

// 	input = readInput(fd);
// 	if(client.getPass())
// 	{
// 		if(!client.checkPass(_password, input))
// 		{
// 			SendToClient(fd, "Wrong password!\r\n");
// 			disconnectClient(fd);
// 			return(input);
// 		}
// 		client.setWantsPass(false);
// 		SendToClient(fd, "Connected to server!\r\n\n");
// 		if(client.getPass())
// 			SendToClient(fd, "Client pass is ok\n\r");
// 		SendToClient(fd, "Enter your username:\r\n >");
// 		return(input);
// 	}
// 	if(client.getAnsi() && client.getUsername().empty())
// 	{
// 		if (!client.checkUsername(input))
//     	{
//         	SendToClient(fd, "Invalid character in username, bye bye !\n");
// 			disconnectClient(fd);
// 			return(input);
//     	}
// 		client.setUsername(input);
//     	SendToClient(fd,"\nGreat !\nYou can now enter a nickname (max 9 characters)\r\n >");
// 		return(input);
// 	}
// 	if(client.getAnsi() && client.getNickname().empty())
// 	{
// 		if (!client.checkNickname(input))
//     	{
//         	SendToClient(fd, "Invalid nickname, bye bye !\n");
// 			disconnectClient(fd);
// 			return(input);
//     	}
// 		client.setNickname(input);
//     	SendToClient(fd,"Welcome " + client.getNickname() + " \n\n");
// 		client.setWantsAnsi(false);
// 		return(input);
// 	}
// 	else if (checkCommands(input, fd))
// 		displayMessage(fd, input);
// 	return (input);
// }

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
