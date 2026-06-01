#include "Server.hpp"

bool Server::checkModes(int fd, size_t pos3, std::string input, std::string channel, std::string opt)
{
	if(channel_list.find(channel) == channel_list.end())
	{
		SendToClient(fd, "Channel ["+channel+"] doesn't exist.\r\n");
		return (false);
	}
	if(opt.size() != 2)
	{
		SendToClient(fd, "Usage: /MODE [channel_name] [options: (+/-) i, t, k, o, l | help]\r\n");
		return (false);
	}

	char sign = opt[0];
	std::string opt_list = "itkol";
	if ((sign != '+' && sign != '-') || (opt_list.find(opt[1]) == std::string::npos))
	{
		SendToClient(fd, "Wrong command option!\r\n");
		return false;
	}
	if((opt[1] == 'k' || opt[1] == 'o') && (pos3 == std::string::npos || pos3 >= input.size()))
	{
		SendToClient(fd, "You must precise value for option!\r\n");
		return false;
	}
	if ((sign == '+') && opt[1] == 'l' && (pos3 == std::string::npos || pos3 >= input.size()))
	{
		SendToClient(fd, "You must precise value for user limits!\r\n");
		return false;
	}
	return true;
}


void Server::selectMode(int fd, size_t pos3, std::string input, std::string channel, std::string opt)
{
	char c = opt[1];

	switch (c)
	{
		case 'o':
		{
			std::string name = input.substr(pos3+1);
			setOperator(fd, channel, name, opt);
			break;
		}
		case 'i':
		{
			setInvite(fd, channel, opt);
			break;
		}
		case 't':
		{
			setTopic(fd, channel, opt);
			break;
		}
		case 'k':
		{
			std::string pass = input.substr(pos3+1);
			setPassword(fd, pass, channel, opt);
			break;
		}	
		case 'l': 
		{
			std::string n = "0";
			if (pos3 != std::string::npos)
				n = input.substr(pos3+1);
			limitUser(fd, n, channel, opt);
			break;
		}
		default:
			break;
	}	
}

// void Server::selectMode(int fd, size_t pos3, std::string input, std::string channel, std::string opt)
// {
// 	if(opt[1] == 'l')
// 	{
// 		std::string n = "0";
// 		if (pos3 != std::string::npos)
// 			n = input.substr(pos3+1);
// 		limitUser(fd, n, channel, opt);
// 	}
// 	else if (opt[1] == 'k')
// 	{
// 		std::string pass = input.substr(pos3+1);
// 		setPassword(fd, pass, channel, opt);
// 	}
// 	else if (opt[1] == 'i')
// 		setInvite(fd, channel, opt);
// 	else if (opt[1] == 'o')
// 	{
// 		std::string name = input.substr(pos3+1);
// 		setOperator(fd, channel, name, opt);
// 	}
// 	else if (opt[1] == 't')
// 		setTopic(fd, channel, opt);
// }

void    Server::command_mode(std::string input, int fd)
{
	size_t pos1, pos2, pos3;
	std::string channel_name, opt;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	pos3 = input.find(' ', pos2+1);
	if(pos2 == std::string::npos || pos2+1 >= input.size())
	{
		SendToClient(fd, "Usage: /MODE [channel_name] [options: (+/-) i, t, k, o, l | help]\r\n");
		return;
	}
	channel_name = input.substr(pos1+1, pos2-pos1-1);
	if( pos3 == std::string::npos)
		opt = input.substr(pos2+1);
	else
		opt = input.substr(pos2+1, pos3-pos2-1);

	if (opt == "help")
		commande_mode_help(fd);
	else if (!checkModes(fd, pos3, input, channel_name, opt))
		return;
	else
		selectMode(fd, pos3,input, channel_name, opt);
}

void Server::commande_mode_help(int fd)
{
	SendToClient(fd, "Help for command 'MODE'\n  ===================  \n");
	SendToClient(fd, "/MODE [channel_name] [(+/-) i, t, k, o, l]\n");
	SendToClient(fd, "/MODE [channel_name] +i: activate invite only\n");
	SendToClient(fd, "/MODE [channel_name] -i: deactivate invite only\n");
	SendToClient(fd, "/MODE [channel_name] +k [pwd]: activate password with [pwd] as password\n");
	SendToClient(fd, "/MODE [channel_name] -k [pwd]: deactivate password\n");
	SendToClient(fd, "/MODE [channel_name] +l [n]: activate users limit with max=[n]\n");
	SendToClient(fd, "/MODE [channel_name] -l : deactivate user limit\n");
	SendToClient(fd, "/MODE [channel_name] +o [name] : give operator right to [name]\n");
	SendToClient(fd, "/MODE [channel_name] -o [name] : remove operator right from [name]\n");
	SendToClient(fd, "/MODE [channel_name] +t : only operator can change topic\n");
	SendToClient(fd, "/MODE [channel_name] -t : everyone can change topic\n\r\n");
}

void Server::limitUser(int fd, std::string str, std::string name, std::string opt)
{
	int n;
	std::stringstream ss(str);
	ss >> n;

	channel_list[name].user_limit = n;
	if(opt[0] == '+')
	{
		channel_list[name].has_limit = true;
		SendToClient(fd, "Channel is now limited to "+str+" user!\r\n");
	}
	else if (opt[0] == '-')
	{
		channel_list[name].inv_only = false;
		SendToClient(fd, "User limits is now off!\r\n");
	}	
}

void Server::setPassword(int fd, std::string pass, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].has_key = true;
		channel_list[name].key = pass;
		SendToClient(fd, "Channel password active! ["+pass+"]\r\n");
	}
	else if (opt[0] == '-')
	{
		channel_list[name].has_key = false;
		channel_list[name].key = "";
		SendToClient(fd, "Channel password not active.\r\n");
	}	
}

void Server::setInvite(int fd, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].inv_only = true;
		SendToClient(fd, "Channel is now invite only!\r\n");
	}
	else if (opt[0] == '-')
	{
		channel_list[name].inv_only = false;
		SendToClient(fd, "Channel is open to all.\r\n");
	}	
}

void Server::setOperator(int fd,std::string channel, std::string name, std::string opt)
{
	int fdToAdd = isClient(name);
	if(fdToAdd == -1)
	{
		SendToClient(fd, "'"+name+"' is not a client.\r\n");
		return;
	}

	if(opt[0] == '+')
	{
		if (isOperator(channel, fdToAdd))
		{
			SendToClient(fd, "'"+name+"' is already an operator for ["+channel+"].\r\n");
			return;
		}
		channel_list[channel].operators.insert(fdToAdd);
		SendToClient(fd, "'"+name+"' is now an operator for ["+channel+"]\r\n");
		SendToClient(fdToAdd, "You are now an operator for ["+channel+"]\r\n");
	}
	else if (opt[0] == '-')
	{
		if (!isOperator(channel, fdToAdd))
		{
			SendToClient(fd, "'"+name+"' is not an operator for ["+channel+"]\r\n");
			return;
		}
		channel_list[channel].operators.erase(fdToAdd);
		SendToClient(fd, "'"+name+"' has been removed from operators for ["+channel+"]\r\n");
		SendToClient(fdToAdd, "You have been removed as operator for ["+channel+"]\r\n");
	}	
}

void Server::setTopic(int fd, std::string name, std::string opt)
{
	if(!isOperator(name, fd))
	{
		SendToClient(fd, "You must be operators to change channel options.\r\n");
		return;
	}

	if(opt[0] == '+')
	{
		channel_list[name].topic_command = true;
		SendToClient(fd, "Channel topic is closed! Only operators can change it.\r\n");
	}
	else if (opt[0] == '-')
	{
		channel_list[name].topic_command = false;
		SendToClient(fd, "Channel topic is open to all.\r\n");
	}	
}



void Server::removeClientFromChannel(int fd)
{
	std::map<std::string, channel>::iterator it;
	std::string channel;

	for (it = channel_list.begin(); it != channel_list.end(); ++it)
	{
		channel = it->first;
		if(isMember(channel, fd))
			channel_list[channel].members.erase(fd);
		if(isOperator(channel, fd))
			channel_list[channel].operators.erase(fd);
		if (isInvited(channel, fd))
			channel_list[channel].invite_list.erase(fd);
	}
}
