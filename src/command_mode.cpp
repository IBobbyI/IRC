// #include "Server.hpp"

// bool Server::checkModes(int fd, std::string arg, std::string channel, std::string opt)
// {
// 	if(channel_list.find(channel) == channel_list.end())
// 		return(replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel, ERR_NOSUCHCHANNEL_MSG));
// 	if(opt[0] != '+' && opt[0] != '-')
// 		return(replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
// 	if(key_list.find(key[1]) == std::string::npos)
// 		return(replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
// 	if(isMember(channel, fd) == false)
// 		return(replyIRC(fd, ERR_NOTONCHANNEL, "#"+channel, ERR_NOTONCHANNEL_MSG));
// 	if(isOperator(channel, fd) == false)
// 		return(replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel, ERR_CHANOPRIVSNEEDED_MSG));
// 	if((key[1] == 'k' || key[1] == 'o') && (arg.empty()))
// 		return(replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
// 	if ((key[0] == '+') && key[1] == 'l' && (arg.empty()))
// 		return(replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
// 	return true;
// }


// void Server::selectMode(int fd, size_t pos3, std::string input, std::string channel, std::string opt)
// {
// 	char c = opt[1];

// 	switch (c)
// 	{
// 		case 'o':
// 		{
// 			setOperator(fd, channel, opt, arg);
// 			break;
// 		}
// 		case 'i':
// 		{
// 			setInvite(fd, channel, opt);
// 			break;
// 		}
// 		case 't':
// 		{
// 			setTopic(fd, channel, opt);
// 			break;
// 		}
// 		case 'k':
// 		{
// 			setPassword(fd, arg, channel, opt);
// 			break;
// 		}	
// 		case 'l': 
// 		{
// 			if(arg.empty())
// 				arg = "0";
// 			limitUser(fd, arg, channel, opt);
// 			break;
// 		}
// 		default:
// 			replyIRC(fd, ERR_UNKNOWNMODE, opt, ERR_UNKNOWNMODE_MSG);
// 			break;
// 	}	
// }

// // OLD MODE
// // void    Server::command_mode(std::string input, int fd)
// // {
// // 	size_t pos1, pos2, pos3;
// // 	std::string channel_name, opt, temp;

// // 	pos1 = input.find(' ');
// // 	pos2 = input.find(' ', pos1+1);
// // 	pos3 = input.find(' ', pos2+1);
// // 	if(pos2 == std::string::npos || pos2+1 >= input.size())
// // 	{
// // 		// replyMessage(fd, 353, _clientTab[fd], channel_name, "");
// // 		return;
// // 	}
// // 	temp = input.substr(pos1+1, pos2-pos1-1);
// // 	if (temp.find('#') != std::string::npos)
// // 		channel_name = input.substr(pos1+2, pos2-pos1-2);
// // 	else
// // 		channel_name = input.substr(pos1+1, pos2-pos1-1);
// // 	if(!isOperator(channel_name, fd))
// // 	{
// // 		SendFormattedToClient(fd, MT_ERROR, "", "", "Only channel operator can use 'MODE' command!\r\n", RED);
// // 		return;
// // 	}
// // 	if( pos3 == std::string::npos)
// // 		opt = input.substr(pos2+1);
// // 	else
// // 		opt = input.substr(pos2+1, pos3-pos2-1);

// // 	if (opt == "help")
// // 		commande_mode_help(fd);
// // 	else if (!checkModes(fd, pos3, input, channel_name, opt))
// // 		return;
// // 	else
// // 		selectMode(fd, pos3,input, channel_name, opt);
// // }

// void    Server::command_mode(std::string input, int fd)
// {
// 	size_t pos1, pos2, pos3;
// 	std::string channel_name, opt;

// 	pos1 = input.find(' ');
// 	pos2 = input.find(' ', pos1+1);
// 	pos3 = input.find(' ', pos2+1);
// 	if(pos2 == std::string::npos || pos2+1 >= input.size())
// 	{
// 		SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /MODE [channel_name] [options: (+/-) i, t, k, o, l | help]\r\n", GREEN);
// 		return;
// 	}
// 	channel_name = input.substr(pos1+1, pos2-pos1-1);
// 	if(!isOperator(channel_name, fd))
// 	{
// 		SendFormattedToClient(fd, MT_ERROR, "", "", "Only channel operator can use 'MODE' command!\r\n", RED);
// 		return;
// 	}
// 	if( pos3 == std::string::npos)
// 		opt = input.substr(pos2+1);
// 	else
// 		opt = input.substr(pos2+1, pos3-pos2-1);

// 	if (opt == "help")
// 		commande_mode_help(fd);
// 	else if (checkModes(fd, arg, channel_name, key))
// 		selectMode(fd, arg, channel_name, key);
// 	write_msg("end of function ");
// }

// void Server::commande_mode_help(int fd)
// {
// 	SendToClient(fd, "Help for command 'MODE'\n  ===================  \n");
// 	SendToClient(fd, "/MODE [channel_name] [(+/-) i, t, k, o, l]\n");
// 	SendToClient(fd, "/MODE [channel_name] +i: activate invite only\n");
// 	SendToClient(fd, "/MODE [channel_name] -i: deactivate invite only\n");
// 	SendToClient(fd, "/MODE [channel_name] +k [pwd]: activate password with [pwd] as password\n");
// 	SendToClient(fd, "/MODE [channel_name] -k [pwd]: deactivate password\n");
// 	SendToClient(fd, "/MODE [channel_name] +l [n]: activate users limit with max=[n]\n");
// 	SendToClient(fd, "/MODE [channel_name] -l : deactivate user limit\n");
// 	SendToClient(fd, "/MODE [channel_name] +o [name] : give operator right to [name]\n");
// 	SendToClient(fd, "/MODE [channel_name] -o [name] : remove operator right from [name]\n");
// 	SendToClient(fd, "/MODE [channel_name] +t : only operator can change topic\n");
// 	SendToClient(fd, "/MODE [channel_name] -t : everyone can change topic\n\r\n");
// }
// // OLD LIMIT
// // void Server::limitUser(int fd, std::string str, std::string name, std::string opt)
// // {
// // 	if(opt[0] == '+')
// // 	{
// // 		int n = StringToInt(str);
// // 		if (n <= 0)
// // 		{
// // 			SendFormattedToClient(fd, MT_ERROR, "", "", "You must give a positiv numeric value for user limits!\r\n", RED);
// // 			return;
// // 		}
// // 		int	size = channel_list[name].members.size();
// // 		if (n < size)
// // 		{
// // 			SendFormattedToClient(fd, MT_ERROR, "", "", "Can't set a limit lower than the current number of member!\r\n", RED);
// // 			return;
// // 		}
// // 		channel_list[name].user_limit = n;
// // 		channel_list[name].has_limit = true;
// // 		SendFormattedToClient(fd, MT_SERVER, "","", "Channel is now limited to '"+str+"' user!\r\n", MAGENTA);
// // 	}
// // 	else if (opt[0] == '-')
// // 	{
// // 		channel_list[name].has_limit = false;
// // 		SendFormattedToClient(fd,MT_SERVER, "", "", "User limits is now off!\r\n", MAGENTA);
// // 	}	
// // }

// void Server::limitUser(int fd, std::string str, std::string name, std::string opt)
// {
// 	int n;
// 	std::stringstream ss(str);
// 	ss >> n;

// 	channel_list[name].user_limit = n;
// 	if(opt[0] == '+')
// 	{
// 		int n = StringToInt(str);
// 		int	size = channel_list[name].members.size();
// 		if (n <= 0 || n < size)
// 			return;
// 		channel_list[name].has_limit = true;
// 		channel_list[name].user_limit = n;
// 	}
// 	else if (opt[0] == '-')
// 	{
// 		channel_list[name].inv_only = false;
// 		SendFormattedToClient(fd,MT_SERVER, "", "", "User limits is now off!\r\n", MAGENTA);
// 	}	
// }

// void Server::setPassword(int fd, std::string pass, std::string name, std::string opt)
// {
// 	if(opt[0] == '+')
// 	{
// 		channel_list[name].has_key = true;
// 		channel_list[name].key = pass;
// 		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel password active! ["+pass+"]\r\n", MAGENTA);
// 	}
// 	else if (opt[0] == '-')
// 	{
// 		if(!channel_list[name].has_key)
// 			return;
// 		{
// 			if(pass != channel_list[name].key)
// 				return;
// 			channel_list[name].has_key = false;
// 			channel_list[name].key = "";
// 			SendFormattedToClient(fd, MT_SERVER, "", "","Channel password protection deactivated.\r\n", MAGENTA);
// 		}	
// 	}	
// 	SendToClient(fd, modeMsg(fd, name, opt, pass));
// 	hexchat_sendToChannel(fd, name, "MODE", opt+" "+pass);
// }

// void Server::setInvite(int fd, std::string name, std::string opt)
// {
// 	if(opt[0] == '+')
// 		channel_list[name].inv_only = true;
// 	else if (opt[0] == '-')
// 		channel_list[name].inv_only = false;
// 		SendFormattedToClient(fd, MT_SERVER, "", "", "Channel is open to all.\r\n", MAGENTA);
// }

// void Server::setOperator(int fd,std::string channel, std::string opt, std::string arg)
// {
// 	int fdToAdd = isClient(arg);
// 	if(fdToAdd == -1)
// 	{
// 		replyIRC(fd, ERR_USERNOTINCHANNEL, arg, ERR_USERNOTINCHANNEL_MSG);
// 		return;
// 	}

// 	if(opt[0] == '+')
// 	{
// 		if (isOperator(channel, fdToAdd))
// 		{
// 			SendFormattedToClient(fd, MT_WARN, "", "", "'"+name+"' is already an operator for ["+channel+"].\r\n", YELLOW);
// 			return;
// 		channel_list[channel].operators.insert(fdToAdd);
		
// 	}
// 	else if (opt[0] == '-')
// 	{
// 		if (!isOperator(channel, fdToAdd))
// 		{
// 			SendFormattedToClient(fd,MT_ERROR, "", "",  "'"+name+"' is not an operator for ["+channel+"]\r\n", RED);
// 			return;
// 		}
// 		channel_list[channel].operators.erase(fdToAdd);
// 	}
// 	SendToClient(fd, modeMsg(fd, channel, opt, arg));
// 	hexchat_sendToChannel(fd, channel, "MODE", opt+" "+arg);
// }

// void Server::setTopic(int fd, std::string name, std::string opt)
// {
// 	if(opt[0] == '+')
// 	{
// 		channel_list[name].topic_command = true;
// 		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is now closed! Only operators can change it.\r\n", MAGENTA);
// 	}
// 	else if (opt[0] == '-')
// 	{
// 		channel_list[name].topic_command = false;
// 		SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is open to all.\r\n", MAGENTA);
// 	}	
// }

// std::string Server::getModeChannel(std::string channel_name)
// {
// 	std::string mode, arg;

// 	mode = "+nt";
// 	if(channel_list[channel_name].inv_only)
// 		mode+="i";
// 	if(channel_list[channel_name].has_key)
// 	{
// 		mode+="k";
// 		arg+= " "+channel_list[channel_name].key;
// 	}
// 	if(channel_list[channel_name].has_limit)
// 	{
// 		mode+="l";
// 		arg+= " "+toString(channel_list[channel_name].user_limit);
// 	}
// 	return(mode+arg);
// }

// std::string Server::getModeChannel(std::string channel_name)
// {
// 	std::string mode, arg;

// 	mode = "+nt";
// 	if(channel_list[channel_name].inv_only)
// 		mode+="i";
// 	if(channel_list[channel_name].has_key)
// 	{
// 		mode+="k";
// 		arg+= " "+channel_list[channel_name].key;
// 	}
// 	if(channel_list[channel_name].has_limit)
// 	{
// 		mode+="l";
// 		arg+= " "+toString(channel_list[channel_name].user_limit);
// 	}
// 	return(mode+arg);
// }


#include "Server.hpp"

bool Server::checkModes(int fd, std::string arg, std::string channel, std::string key)
{
	std::string key_list = "iotkl";

	if(channel_list.find(channel) == channel_list.end())
		return(replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel, ERR_NOSUCHCHANNEL_MSG));
	if(key[0] != '+' && key[0] != '-')
		return(replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
	if(key_list.find(key[1]) == std::string::npos)
		return(replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
	if(isMember(channel, fd) == false)
		return(replyIRC(fd, ERR_NOTONCHANNEL, "#"+channel, ERR_NOTONCHANNEL_MSG));
	if(isOperator(channel, fd) == false)
		return(replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel, ERR_CHANOPRIVSNEEDED_MSG));
	if((key[1] == 'k' || key[1] == 'o') && (arg.empty()))
		return(replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
	if ((key[0] == '+') && key[1] == 'l' && (arg.empty()))
		return(replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
	return true;
}


void Server::selectMode(int fd,std::string arg , std::string channel, std::string opt)
{
	char c = opt[1];

	switch (c)
	{
		case 'o':
		{
			setOperator(fd, channel, opt, arg);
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
			setPassword(fd, arg, channel, opt);
			break;
		}	
		case 'l': 
		{
			if(arg.empty())
				arg = "0";
			limitUser(fd, arg, channel, opt);
			break;
		}
		default:
			replyIRC(fd, ERR_UNKNOWNMODE, opt, ERR_UNKNOWNMODE_MSG);
			break;
	}	
}

void    Server::command_mode(std::string input, int fd)
{
	size_t channel_pos, key_pos, arg_pos;
	std::string channel_name, opt, key, arg;

	channel_pos = input.find('#');
	if(channel_pos == std::string::npos)
		channel_pos = input.find(' ');
	channel_pos+=1;

	key_pos = input.find(' ', channel_pos)+1;
	arg_pos = input.find(' ', key_pos);
	
	if(channel_pos == std::string::npos || key_pos == std::string::npos)
		return(SendToClient(fd, "Usage: MODE <channel> <key> (<arg>), change channel settings.\r\n"));

	channel_name = input.substr(channel_pos, key_pos-channel_pos-1);
	if(arg_pos != std::string::npos)
	{
		key = input.substr(key_pos, arg_pos-key_pos);
		arg = input.substr(arg_pos+1);
	}
	else
		key = input.substr(key_pos);
		
	write_msg("value: channel:["+channel_name+"] key:["+key+"] args:["+arg+"]\r\n");

	if(key == "MODE")
		return;
	if (key == "help")
		commande_mode_help(fd);
	else if (checkModes(fd, arg, channel_name, key))
		selectMode(fd, arg, channel_name, key);
	write_msg("end of function ");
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
	int n = toInt(str);
	channel_list[name].user_limit = n;

	if(opt[0] == '+')
	{
		channel_list[name].has_limit = true;
		channel_list[name].user_limit = n;
	}
	else if (opt[0] == '-')
		channel_list[name].inv_only = false;
	SendToClient(fd, modeMsg(fd, name, opt, str));
	hexchat_sendToChannel(fd, name, "MODE", opt+" "+str);
}

void Server::setPassword(int fd, std::string pass, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].has_key = true;
		channel_list[name].key = pass;
		// SendToClient(fd, modeMsg(fd, name, opt, pass));
		// hexchat_sendToChannel(fd, name, "MODE", opt+" "+pass);
	}
	else if (opt[0] == '-')
	{
		if(!channel_list[name].has_key)
			return;
		{
			if(pass != channel_list[name].key)
				return;
			channel_list[name].has_key = false;
			channel_list[name].key = "";
			// SendToClient(fd, modeMsg(fd, name, opt, pass));
			// hexchat_channel_msg(fd, name, modeMsg(fd,name,opt, pass));
			// hexchat_sendToChannel(fd, name, "MODE", opt+" "+pass);

			// SendFormattedToClient(fd, MT_SERVER, "", "","Channel password protection deactivated.\r\n", MAGENTA);
		}	
	}	
	SendToClient(fd, modeMsg(fd, name, opt, pass));
	hexchat_sendToChannel(fd, name, "MODE", opt+" "+pass);
}

void Server::setInvite(int fd, std::string name, std::string opt)
{
	if(opt[0] == '+')
		channel_list[name].inv_only = true;
	else if (opt[0] == '-')
		channel_list[name].inv_only = false;
	SendToClient(fd, modeMsg(fd, name, opt, ""));
	hexchat_sendToChannel(fd, name, "MODE", opt);
}

void Server::setOperator(int fd,std::string channel, std::string opt, std::string arg)
{
	int fdToAdd = isClient(arg);
	if(fdToAdd == -1)
	{
		replyIRC(fd, ERR_USERNOTINCHANNEL, arg, ERR_USERNOTINCHANNEL_MSG);
		return;
	}

	if(opt[0] == '+')
	{
		if (isOperator(channel, fdToAdd))
			return;
		channel_list[channel].operators.insert(fdToAdd);
		
	}
	else if (opt[0] == '-')
	{
		if (!isOperator(channel, fdToAdd))
			return;
		channel_list[channel].operators.erase(fdToAdd);
	}
	SendToClient(fd, modeMsg(fd, channel, opt, arg));
	hexchat_sendToChannel(fd, channel, "MODE", opt+" "+arg);
}

void Server::setTopic(int fd, std::string name, std::string opt)
{
	if(opt[0] == '+')
	{
		channel_list[name].topic_command = true;
		// SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is now closed! Only operators can change it.\r\n", MAGENTA);
	}
	else if (opt[0] == '-')
	{
		channel_list[name].topic_command = false;
		// SendFormattedToClient(fd,MT_SERVER, "", "", "Channel topic is open to all.\r\n", MAGENTA);
	}	

	SendToClient(fd, modeMsg(fd, name, opt, ""));
	hexchat_sendToChannel(fd, name, "MODE", opt);
}

std::string Server::getModeChannel(std::string channel_name)
{
	std::string mode, arg;

	mode = "+nt";
	if(channel_list[channel_name].inv_only)
		mode+="i";
	if(channel_list[channel_name].has_key)
	{
		mode+="k";
		arg+= " "+channel_list[channel_name].key;
	}
	if(channel_list[channel_name].has_limit)
	{
		mode+="l";
		arg+= " "+toString(channel_list[channel_name].user_limit);
	}
	return(mode+arg);
}