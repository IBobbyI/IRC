#include "Server.hpp"

bool	Server::checkModes(int fd, std::string arg, std::string channel, std::string key)
{
	std::string key_list = "iotkl";

	if (channel_list.find(channel) == channel_list.end())
		return (replyIRC(fd, ERR_NOSUCHCHANNEL, "#" + channel, ERR_NOSUCHCHANNEL_MSG));
	if (key[0] != '+' && key[0] != '-')
		return (replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
	if (key_list.find(key[1]) == std::string::npos)
		return (replyIRC(fd, ERR_UNKNOWNMODE, key, ERR_UNKNOWNMODE_MSG));
	if (isMember(channel, fd) == false)
		return (replyIRC(fd, ERR_NOTONCHANNEL, "#" + channel, ERR_NOTONCHANNEL_MSG));
	if (isOperator(channel, fd) == false)
		return (replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#" + channel, ERR_CHANOPRIVSNEEDED_MSG));
	if ((key[1] == 'k' || key[1] == 'o') && (arg.empty()))
		return (replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
	if ((key[0] == '+') && key[1] == 'l' && (arg.empty()))
		return (replyIRC(fd, ERR_NEEDMOREPARAMS, key, ERR_NEEDMOREPARAMS_MSG));
	return true;
}

void	Server::selectMode(int fd, std::string arg, std::string channel, std::string opt)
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
		if (arg.empty())
			arg = "0";
		limitUser(fd, arg, channel, opt);
		break;
	}
	default:
		replyIRC(fd, ERR_UNKNOWNMODE, opt, ERR_UNKNOWNMODE_MSG);
		break;
	}
}

void	Server::command_mode(std::string input, int fd)
{
	size_t channel_pos, key_pos, arg_pos;
	std::string channel_name, opt, key, arg;
	input = erase_empty_end(input);

	input = erase_empty_end(input);
	channel_pos = input.find('#');
	if (channel_pos == std::string::npos)
		channel_pos = input.find(' ');

	key_pos = input.find(' ', channel_pos + 1);
	arg_pos = input.find(' ', key_pos + 1);

	if (channel_pos == std::string::npos)
	{
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/MODE", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	if (key_pos != std::string::npos)
		channel_name = input.substr(channel_pos + 1, key_pos - channel_pos - 1);
	else
		channel_name = input.substr(channel_pos + 1);

	if (key_pos == std::string::npos)
	{
		replyIRC(fd, RPL_CHANNELMODEIS, "#" + channel_name, getModeChannel(channel_name) + "\r\n");
		return;
	}
	else if (arg_pos != std::string::npos)
	{
		key = input.substr(key_pos + 1, arg_pos - key_pos - 1);
		arg = input.substr(arg_pos + 1);
	}
	else if (key_pos != std::string::npos)
		key = input.substr(key_pos + 1);

	if (key == "help")
		commande_mode_help(fd);
	else if (checkModes(fd, arg, channel_name, key))
		selectMode(fd, arg, channel_name, key);
}

void	Server::commande_mode_help(int fd)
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

void	Server::limitUser(int fd, std::string str, std::string name, std::string opt)
{
	int n = toInt(str);
	channel_list[name].user_limit = n;

	if (opt[0] == '+')
	{
		channel_list[name].has_limit = true;
		channel_list[name].user_limit = n;
	}
	else if (opt[0] == '-')
		channel_list[name].inv_only = false;
	SendToClient(fd, modeMsg(fd, name, opt, str));
	hexchat_sendToChannel(fd, name, "MODE", opt + " " + str);
}

void	Server::setPassword(int fd, std::string pass, std::string name, std::string opt)
{
	if (opt[0] == '+')
	{
		if (channel_list[name].has_key)
		{
			replyIRC(fd, ERR_KEYSET, name, ERR_KEYSET_MSG);
			return;
		}
		channel_list[name].has_key = true;
		channel_list[name].key = pass;
	}
	else if (opt[0] == '-')
	{
		if (!channel_list[name].has_key)
			return;
		{
			if (pass != channel_list[name].key)
			{
				replyIRC(fd, ERR_PASSWDMISMATCH, pass, ERR_PASSWDMISMATCH_MSG);
				return;
			}
			channel_list[name].has_key = false;
			channel_list[name].key = "";
		}
	}
	SendToClient(fd, modeMsg(fd, name, opt, pass));
	hexchat_sendToChannel(fd, name, "MODE", opt + " " + pass);
}

void	Server::setInvite(int fd, std::string name, std::string opt)
{
	if (opt[0] == '+')
		channel_list[name].inv_only = true;
	else if (opt[0] == '-')
		channel_list[name].inv_only = false;
	SendToClient(fd, modeMsg(fd, name, opt, ""));
	hexchat_sendToChannel(fd, name, "MODE", opt);
}

void	Server::setOperator(int fd, std::string channel, std::string opt, std::string arg)
{
	int fdToAdd = isClient(arg);
	if (fdToAdd == -1)
	{
		replyIRC(fd, ERR_USERNOTINCHANNEL, arg, ERR_USERNOTINCHANNEL_MSG);
		return;
	}

	if (opt[0] == '+')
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
	hexchat_sendToChannel(fd, channel, "MODE", opt + " " + arg);
}

void	Server::setTopic(int fd, std::string name, std::string opt)
{
	if (opt[0] == '+')
		channel_list[name].topic_command = true;
	else if (opt[0] == '-')
		channel_list[name].topic_command = false;

	SendToClient(fd, modeMsg(fd, name, opt, ""));
	hexchat_sendToChannel(fd, name, "MODE", opt);
}

std::string	Server::getModeChannel(std::string channel_name)
{
	std::string mode, arg;

	mode = "+nt";
	if (channel_list[channel_name].inv_only)
		mode += "i";
	if (channel_list[channel_name].has_key)
	{
		mode += "k";
		arg += " " + channel_list[channel_name].key;
	}
	if (channel_list[channel_name].has_limit)
	{
		mode += "l";
		arg += " " + toString(channel_list[channel_name].user_limit);
	}
	return (mode + arg);
}
