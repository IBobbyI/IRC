#include "Server.hpp"

void Server::displayMessage(int fd, std::string input)
{
	/// Function to remove //////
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
	checkCommands(input, fd);
	return (input);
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
        	SendToClient(fd, "Enter your username:\r\n >");
			client.setCurrentInput(Client::USER);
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
			SendToClient(fd, "Enter your nickname: (max 9 characters)\r\n >");
			client.setCurrentInput(Client::NICK);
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
			client.setCurrentInput(Client::OTHER);
			client.setUsername(input);
			client.setNickname(input);
			client.setAcces(Client::ALL_);
        	SendToClient(fd, "You can now acces the chat.\nYou can use 'NICK' to set new nickname later.\r\n");
			std::string announce = _clientTab[fd].getNickname() + " has connected";
			SendFormattedToAll(fd, MT_JOIN, _clientTab[fd].getNickname(), "", announce, CYAN);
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
			client.setCurrentInput(Client::OTHER);
			client.setNickname(input);
			client.setAcces(Client::ALL_);
        	SendToClient(fd, "You can now acces the chat.\nYou can use 'USER' to set your username later.\r\n");
			std::string announce = _clientTab[fd].getNickname() + " has connected";
			SendFormattedToAll(fd, MT_JOIN, _clientTab[fd].getNickname(), "", announce, CYAN);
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
};

void Server::setHexchatInfos(std::string input, int fd)
{
	Client &client = _clientTab[fd];
	size_t p_user, p_nick, p_pass;

	p_user = input.find("USER");
	p_nick = input.find("NICK");
	p_pass = input.find("PASS");
	
	command_setInfos(fd, input, client);
	if(p_user != std::string::npos)
	{
		std::string user;

		size_t pos= p_user+5;
		if (pos < input.size())
			user = input.substr(pos);
		size_t pos2= user.find(" ");
		if (pos2 < input.size())
			client.setUsername(user.substr(0, pos2));
	}
	if(p_nick != std::string::npos)
	{
		std::string nick;

		size_t pos= p_nick+5;
		if (pos < input.size())
			nick = input.substr(pos);
		size_t pos2= nick.find("\n");
		if (pos2 < input.size())
		{
			nick = nick.substr(0, pos2);
			if(checkNicknameClients(fd, nick))
				client.setNickname(nick.substr(0, pos2));
		}
	}
	if(p_pass != std::string::npos && client.getPass().empty())
	{
		std::string pass;

		size_t pos= p_pass+5;
		if (pos < input.size())
			pass = input.substr(pos);
		size_t pos2= pass.find('\n');
		if (pos2 < input.size())
			pass = input.substr(pos, pos2-1);
		if(pass != _password)
		{
			// SendToClient(fd, "Wrong passWord !\r\n");
			replyIRC(fd, ERR_PASSWDMISMATCH, pass, ERR_PASSWDMISMATCH_MSG);
		}
		else
		{
			client.setPass(pass);
			SendToClient(fd, "You can now join channel !\r\n");
		}

		if(!client.getUsername().empty() && !client.getNickname().empty() && !client.getPass().empty())
		{
			client.setAcces(Client::ALL_);
			replyIRC(fd, 001, ":Welcome to the localhost Network,", client.getNickname()+"\r\n");
			// replyMessage(fd, 001, client, "");
			replyIRC(fd, 002, ":Your host is ircserver,", "running version 1.0\r\n");
			// replyMessage(fd, 002, client, "");
		}
		else
			command_setInfos(fd,input, client);
	}
	if(client.getPass().empty())
		SendToClient(fd, "Use '/PASS' to add password before joining channel\r\n");
}

