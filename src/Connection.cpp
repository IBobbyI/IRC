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
	// if (checkCommands(input, fd))
	// 	displayMessage(fd, input);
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
		nick = nick.substr(0, pos2);
		if(checkNicknameClients(fd, nick))
			client.setNickname(nick.substr(0, pos2));
	}
	if(p_pass != std::string::npos && client.getPass().empty())
	{
		size_t pos= p_pass+5;
		std::string pass = input.substr(pos);
		size_t pos2= pass.find('\n');
		pass = input.substr(pos, pos2-1);
		if(pass != _password)	// if (checkCommands(input, fd))
	// 	displayMessage(fd, input);
		{
			SendToClient(fd, "Wrong passWord !\r\n");
		}
		else
		{
			client.setPass(pass);
			SendToClient(fd, "You can now join channel !\r\n");
		}

		if(!client.getUsername().empty() && !client.getNickname().empty() && !client.getPass().empty())
		{
			client.setAcces(Client::ALL_);
			replyMessage(fd, 001, client, "");
			replyMessage(fd, 002, client, "");
		}
	}
	if(client.getPass().empty())
		SendToClient(fd, "Use '/PASS' to add password before joining channel\r\n");
}

