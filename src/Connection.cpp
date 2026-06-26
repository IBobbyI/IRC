#include "Server.hpp"

void Server::accessChat(Client& client, int fd)
{
	client.setCurrentInput(Client::OTHER);
	client.setAcces(Client::ALL_);
	SendToClient(fd, "You can now acces the chat.\nYou can use 'NICK' to change your nickname later.\r\n");
	SendFormattedToAll(fd, MT_JOIN, _clientTab[fd].getNickname(), "", "", CYAN);
}

void Server::command_pass(int fd, std::string input, Client& client)
{
	if(client.getCurrentInput() == Client::EMPTY)
	{
		if (input != "/PASS" && input != "PASS")
			SendFormattedToClient(fd, MT_WARN, "", "", "Please use command 'PASS' to connect to server!\r\n >", YELLOW);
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
			SendFormattedToClient(fd,MT_ERROR, "", "", "Wrong password!\r\n", RED);
			SendToClient(fd, "Enter the server password:\r\n >");
		}
		else
		{
			client.setAcces(Client::USER_);
			client.setCurrentInput(Client::EMPTY);
			SendFormattedToClient(fd,MT_SERVER, "", "", "You are connected to server!\r\n", MAGENTA);
			SendToClient(fd, "Use 'USER' and 'NICK' to set user infos!\r\n >");
		}
	}
}

// void Server::command_pass(int fd, std::string input, Client& client)
// {
// 	if(client.getCurrentInput() == Client::EMPTY)
// 	{
// 		size_t	pos = input.find(' ');
// 		std::string	command = input.substr(1, pos - 1);
// 		std::string	password = input.substr(pos);

// 		if (command != "/PASS" && command != "PASS")
// 			SendToClient(fd, "Please use command 'PASS' to connect to server!\r\n >");
// 		if (command == "/PASS" || command == "PASS")
// 		{
// 			if (client.checkPass(_password, password))
// 				client.setCurrentInput(Client::PASS);
// 		}
// 	}
// 	else if(client.getCurrentInput() == Client::PASS)
// 	{
// 		if(!client.checkPass(_password, input))
// 		{
// 			SendToClient(fd, "Wrong password!\r\n");
// 			SendToClient(fd, "Use /PASS again.\r\n >");
// 		}
// 		else
// 		{
// 			client.setAcces(Client::USER_);
// 			client.setCurrentInput(Client::EMPTY);
// 			SendToClient(fd, "You are connected to server!\r\n");
// 			SendToClient(fd, "Use 'USER' and 'NICK' to set user infos!\r\n >");
// 		}
// 	}
// }

void Server::command_setInfos(int fd, std::string input, Client& client)
{
	if(client.getCurrentInput() == Client::EMPTY || client.getCurrentInput() == Client::OTHER)
	{
		if(input == "USER" || input == "/USER")
		{
			if(!client.getUsername().empty())
				SendFormattedToClient(fd, MT_WARN, "", "", "Username already set. You can't change your username.\r\nUse 'NICK' to set user nickname!\r\n >", YELLOW);
			else
			{
				SendToClient(fd, "Enter your username:\r\n >");
				client.setCurrentInput(Client::USER);
			}
		}
		else if (input == "NICK" || input == "/NICK")
		{
			if(client.getCurrentInput() == Client::OTHER)
				SendFormattedToClient(fd, MT_WARN, "", "", "Nickname already set! You have tou use 'USER' to set username.\r\n >", YELLOW);
			else
			{
				SendToClient(fd, "Enter your nickname: (max 9 characters)\r\n >");
				client.setCurrentInput(Client::NICK);
			}
		}
		else
			SendFormattedToClient(fd,MT_WARN, "","", "You must use 'USER' and 'NICK' to set user infos first!\r\n >",  YELLOW);
	}
	else if (client.getCurrentInput() == Client::USER)
	{
		if (!client.checkUsername(input))
		{
			SendFormattedToClient(fd, MT_ERROR, "", "", "Invalide Username.\r\n", RED);
        	SendToClient(fd, "Please enter valide username:\r\n >");
		}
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
		{
			SendFormattedToClient(fd, MT_ERROR, "", "", "Invalide Nickname!\r\n", RED);
        	SendToClient(fd, "Invalid nickname.\n Please enter valide nickname:\r\n >");
		}
		else if (!checkNicknameClients(fd, input))
			return(SendToClient(fd, "Please enter valide nickname:\r\n >"));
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

void Server::setHexchatInfos(std::string input, int fd)
{
	Client &client = _clientTab[fd];
	size_t p_user, p_nick, p_pass;

	p_user = input.find("USER") ;
	p_nick = input.find("NICK") ;
	p_pass = input.find("PASS");
	
	if(p_user != std::string::npos)
	{
		size_t pos= p_user+5;
		std::string user = input.substr(pos);
		size_t pos2= user.find(" ");
		client.setUsername(user.substr(0, pos2));
	}
	if(p_nick != std::string::npos)
	{
		size_t pos= p_nick+5;
		std::string nick = input.substr(pos);
		size_t pos2= nick.find("\n");
		client.setNickname(nick.substr(0, pos2));
	}
	if(p_pass != std::string::npos && client.getPass().empty())
	{
		std::string pass = input.substr(p_pass+5);
		if(pass != _password)
		{
			SendToClient(fd, "Wrong passWord !\r\n");
			return;
		}
		else
		{
			client.setPass(pass);
			SendToClient(fd, "You can now join channel !\r\n");
		}

		if(!client.getUsername().empty() && !client.getNickname().empty() && !client.getPass().empty())
			client.setAcces(Client::ALL_);
	}
	if(client.getPass().empty())
		SendToClient(fd, "Use '/PASS' to add password before joining channel\r\n");
}