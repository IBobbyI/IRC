#include "Server.hpp"

bool Server::checkModes(int fd, size_t pos3, std::string input, std::string channel, std::string opt)
{
	if(channel_list.find(channel) == channel_list.end())
	{
		SendFormattedToClient(fd,MT_ERROR, "", "", "Channel ["+channel+"] doesn't exist.\r\n", RED);
		return (false);
	}
	if(opt.size() != 2)
	{
		SendFormattedToClient(fd,MT_INFO,"","", "Usage: /MODE [channel_name] [options: (+/-) i, t, k, o, l | help]\r\n", GREEN);
		return (false);
	}

	char sign = opt[0];
	std::string opt_list = "itkol";
	if ((sign != '+' && sign != '-') || (opt_list.find(opt[1]) == std::string::npos))
	{
		SendFormattedToClient(fd, MT_ERROR, "", "","Wrong command option!\r\n", RED);
		return false;
	}
	if((opt[1] == 'k' || opt[1] == 'o') && (pos3 == std::string::npos || pos3 >= input.size()))
	{
		SendFormattedToClient(fd,MT_ERROR, "", "", "You must precise value for option!\r\n", RED);
		return false;
	}
	if ((sign == '+') && opt[1] == 'l' && (pos3 == std::string::npos || pos3 >= input.size()))
	{
		SendFormattedToClient(fd, MT_ERROR, "", "", "You must precise value for user limits!\r\n", RED);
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

void    Server::command_mode(std::string input, int fd)
{
	size_t pos1, pos2, pos3;
	std::string channel_name, opt, temp;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	pos3 = input.find(' ', pos2+1);
	if(pos2 == std::string::npos || pos2+1 >= input.size())
	{
		// replyMessage(fd, 353, _clientTab[fd], channel_name, "");
		return;
	}
	temp = input.substr(pos1+1, pos2-pos1-1);
	if (temp.find('#') != std::string::npos)
		channel_name = input.substr(pos1+2, pos2-pos1-2);
	else
		channel_name = input.substr(pos1+1, pos2-pos1-1);
	if(!isOperator(channel_name, fd))
	{
		SendFormattedToClient(fd, MT_ERROR, "", "", "Only channel operator can use 'MODE' command!\r\n", RED);
		return;
	}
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
	if(opt[0] == '+')
	{
		int n = StringToInt(str);
		if (n <= 0)
		{
			SendFormattedToClient(fd, MT_ERROR, "", "", "You must give a positiv numeric value for user limits!\r\n", RED);
			return;
		}
		int	size = channel_list[name].members.size();
		if (n < size)
		{
			SendFormattedToClient(fd, MT_ERROR, "", "", "Can't set a limit lower than the current number of member!\r\n", RED);
			return;
		}
		channel_list[name].user_limit = n;
		channel_list[name].has_limit = true;
		SendFormattedToClient(fd, MT_SERVER, "","", "Channel is now limited to '"+str+"' user!\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		channel_list[name].has_limit = false;
		SendFormattedToClient(fd,MT_SERVER, "", "", "User limits is now off!\r\n", MAGENTA);
	}	
}

void Server::setPassword(int fd, std::string pass, std::string name, std::string opt)
{
	write_msg("setting pass for channel\n");
	if(opt[0] == '+')
	{
		channel_list[name].has_key = true;
		channel_list[name].key = pass;
		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel password active! ["+pass+"]\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		if(!channel_list[name].has_key)
			SendFormattedToClient(fd, MT_ERROR, "", "", "Channel is not password protected.\r\n", RED);
		else
		{
			if(pass != channel_list[name].key)
				return(SendFormattedToClient(fd,MT_ERROR,"", "", "Wrong password. Can't remove password protection.\r\n", RED));
			channel_list[name].has_key = false;
			channel_list[name].key = "";
			SendFormattedToClient(fd, MT_SERVER, "", "","Channel password protection deactivated.\r\n", MAGENTA);
		}	
	}	
}

void Server::setInvite(int fd, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].inv_only = true;
		SendFormattedToClient(fd,MT_SERVER, "","", "Channel is now invite only!\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		channel_list[name].inv_only = false;
		SendFormattedToClient(fd, MT_SERVER, "", "", "Channel is open to all.\r\n", MAGENTA);
	}	
}

void Server::setOperator(int fd,std::string channel, std::string name, std::string opt)
{
	int fdToAdd = isClient(name);
	if(fdToAdd == -1)
	{
		SendFormattedToClient(fd, MT_ERROR, "", "", "'"+name+"' is not a client.\r\n", RED);
		return;
	}

	if(opt[0] == '+')
	{
		if (isOperator(channel, fdToAdd))
		{
			SendFormattedToClient(fd, MT_WARN, "", "", "'"+name+"' is already an operator for ["+channel+"].\r\n", YELLOW);
			return;
		}
		else if (!isMember(channel, fdToAdd))
		{
			SendFormattedToClient(fd, MT_WARN, "", "", "'"+name+"' is not in ["+channel+"].\r\n", YELLOW);
			return;
		}
		channel_list[channel].operators.insert(fdToAdd);
		SendFormattedToClient(fd, MT_SERVER, "", "", "'"+name+"' is now an operator for ["+channel+"]\r\n", MAGENTA);
		SendFormattedToClient(fdToAdd,MT_SERVER, "", "", "You are now an operator for ["+channel+"]\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		if (!isOperator(channel, fdToAdd))
		{
			SendFormattedToClient(fd,MT_ERROR, "", "",  "'"+name+"' is not an operator for ["+channel+"]\r\n", RED);
			return;
		}
		else if (!isMember(channel, fdToAdd))
		{
			SendFormattedToClient(fd, MT_WARN, "", "", "'"+name+"' is not in ["+channel+"].\r\n", YELLOW);
			return;
		}
		channel_list[channel].operators.erase(fdToAdd);
		SendFormattedToClient(fd, MT_SERVER, "", "", "'"+name+"' has been removed from operators for ["+channel+"]\r\n", MAGENTA);
		SendFormattedToClient(fdToAdd,MT_SERVER, "", "",  "You have been removed as operator for ["+channel+"]\r\n",MAGENTA);
	}	
}

void Server::setTopic(int fd, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].topic_command = true;
		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is now closed! Only operators can change it.\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		channel_list[name].topic_command = false;
		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is open to all.\r\n", MAGENTA);
	}	
}


