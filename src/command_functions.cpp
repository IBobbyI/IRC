#include "Server.hpp"

int		Server::defineCommand(std::string command)
{
	int i = 0;
	std::string list[12] = {"JOIN", "PRIVMSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "QUIT", "MODE", "HELPBOT", "TOPIC", "PART"};

	while (i < 12)
	{
		if (command == list[i])
			return (i);
		i++;
	}
	return (-1);
}

bool	Server::checkCommands(std::string input, int fd)
{
	std::string first_arg, second_arg;
	Client &client = _clientTab[fd];

	write_msg("enterring check_commande");
	if(client.getAcces() != Client::ALL_)
	{
		setHexchatInfos(input, fd);
		return (false);
	}
	write_msg("full commande: ["+input+"]\n");
	if(input[0] == '/')
		input = input.substr(1);

	size_t pos = input.find(" ");
	if(pos != std::string::npos)
	{
		first_arg = input.substr(0, pos);
		second_arg = input.substr(pos+1);
	}
	else
		first_arg = input;

	if(first_arg == "PASS" || first_arg == "USER")
		return(replyIRC(fd, ERR_ALREADYREGISTRED, first_arg, ERR_ALREADYREGISTRED_MSG));

	void (Server::*tab[11])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
	&Server::command_info, &Server::command_kick, &Server::command_invite, &Server::command_quit, &Server::command_mode, &Server::command_helpbot, &Server::command_topic};

	int c = defineCommand(first_arg);
	if (c == -1)
		command_notFound(fd, first_arg);
	else
		(this->*tab[c])(input, fd);

	if(first_arg == "QUIT")
		return true;
	write_msg("end of check function called");
	return false;
}

void	Server::multi_join(std::string channel_list, std::string *channel_name, std::string *key, int fd)
{
	std::string single_channel_name, single_key;

	single_channel_name = channel_list.substr(0,channel_list.find(','));
	if(key->find(',') != std::string::npos)
	{
		single_key = key->substr(0, key->find(','));
		*key = " "+key->substr(key->find(',')+1);
	}
	else if(!key->empty())
	{
		single_key = *key;
		*key = "";
	}
	command_join("/JOIN "+channel_list.substr(channel_list.find(",")+1)+*key, fd);
	*channel_name = single_channel_name ;
}

void	Server::command_join(std::string input, int fd)
{
	std::string channel_name, message, msg, key, single_channel_name, single_key;
	input = erase_empty_end(input);
	size_t pos = input.find(' ');
	size_t pos2 = input.find(' ', pos+1);

	if(pos == std::string::npos)
	{
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/JOIN", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	if(pos2 == std::string::npos)
		channel_name = input.substr(pos+1);
	else
	{
		channel_name = input.substr(pos+1, pos2-pos-1);
		key = input.substr(pos2+1);
	}

	write_msg("The join key is["+key+"]\n");
	if(channel_name.find(',') != std::string::npos)
		multi_join(channel_name, &channel_name, &key,fd);
	if (channel_list.find(channel_name) != channel_list.end())
	{
		if(channel_list[channel_name].has_key)
		{
			if(key.empty() || key != channel_list[channel_name].key)
			{
				replyIRC(fd,ERR_BADCHANNELKEY, "#"+channel_name, ERR_BADCHANNELKEY_MSG);
				return;
			}
		}
		if (channel_list[channel_name].has_limit == true)
		{
			if(channel_list[channel_name].members.size() == channel_list[channel_name].user_limit)
			{
				replyIRC(fd,ERR_CHANNELISFULL, "#"+channel_name, ERR_CHANNELISFULL_MSG);
				return;
			}
		}
		if (channel_list[channel_name].inv_only == true)
		{
			if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
			{
				channel_list[channel_name].members.insert(fd);
				channel_list[channel_name].invite_list.erase(fd);
				join_channel_reply(fd, channel_name);
			}
			else
			{
				replyIRC(fd,ERR_INVITEONLYCHAN, "#"+channel_name, ERR_INVITEONLYCHAN_MSG);
				return;
			}
		}
		if (!isMember(channel_name, fd))
		{
			channel_list[channel_name].members.insert(fd);
			join_channel_reply(fd, channel_name);
		}
	}
	else
	{
		newChannel(channel_name, fd);
		if(!key.empty())
			setPassword(fd, key, channel_name, "+");
		create_channel_reply(fd, channel_name);
	}
}

void	Server::command_msg(std::string input, int fd)
{
	std::string message, channel_name, sender_name, cutInput;
	size_t firstPos, secondPos;
	input = erase_empty_end(input);

	firstPos = input.find(' ');
	secondPos = input.find(' ', firstPos+1);
	if (firstPos == std::string::npos || secondPos == std::string::npos)
	{
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/PRIVMSG", ERR_NEEDMOREPARAMS_MSG);
		return;
	}
	// {
	// 	message = "Usage: PRIVMSG [target] :[message]\r\n";
	// 	SendToClient(fd, message);
	// 	return;
	// }
	if(input.find('#') != std::string::npos)
		channel_name = input.substr(firstPos+2, secondPos-firstPos-2);
	else
		channel_name = input.substr(firstPos+1, secondPos-firstPos-1);

	size_t pos = input.find(":");
	if ((pos + 1) < input.size())
		message = input.substr(pos + 1);
	else
	{
		message = "Usage: PRIVMSG [target] :[message]\r\n";
		SendToClient(fd, message);
		return;
	}

	int fdToSend = isClient(channel_name);
	if (fdToSend != -1)
	{
		if (fd != fdToSend)
			hexchat_msg(fd, fdToSend, message+"\r\n");
	}
	else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
		hexchat_channel_msg(fd, channel_name,message);
	else
		replyIRC(fd, ERR_NOSUCHNICK, channel_name, ERR_NOSUCHNICK_MSG);
}

void	Server::command_nick(std::string input, int fd)
{
	Client client = _clientTab[fd];
	input = erase_empty_end(input);
	std::string	msg;

	size_t pos = input.find(' ');
	std::string new_name = input.substr(pos+1);
	if(!_clientTab[fd].checkNickname(new_name))
	{
		msg = ":ircserver 432 * "+client.getNickname()+"? :Erroneous nickname\r\n";
		SendToClient(fd, msg);
		return;
	}
	if (!checkNicknameClients(fd, new_name))
		return;
	changeNickname(fd, new_name);
}

void	Server::command_list(std::string input, int fd)
{
	std::string msg, code, args, topic;
	(void)input;

	Client &client = _clientTab[fd];
	std::map<std::string, channel>::iterator it = channel_list.begin();

	code = ":ircserve 322 "+client.getNickname()+" #";
	while(it != channel_list.end())
	{
		topic = it->second.topic;
		if(topic.empty())
			topic = "No topic is set";
		msg = code+it->second.name+" "+toString(it->second.members.size())+" :"+topic+"\r\n";
		SendToClient(fd,msg);
		it++;
	}
	msg = ":ircserver 323 "+client.getNickname()+" :End of /LIST\r\n";
	SendToClient(fd, msg);
}

void	Server::printChannelList(int fd)
{
	std::string message = "Channel list:\n";
	std::map<std::string, channel>::iterator it = channel_list.begin();
	while (it != channel_list.end())
	{
		message += " - " + it->first + "\n";
		it++;
	}
	message += "\r\n";
	SendToClient(fd, message);
}

void	Server::printClientList(int fd)
{
	std::string message = "Client list:\n";
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		message += " - " + it->second.getNickname() + "\n";
		it++;
	}
	message += "\r\n";
	SendToClient(fd, message);

}

void	Server::command_info(std::string input, int fd)
{
	input = erase_empty_end(input);
	size_t pos = input.find(' ');
	if(pos == std::string::npos)
	{
		SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /INFO [Channel_name or Client_name]\r\n", GREEN);
		return;
	}
	std::string message;
	std::string channel_name = input.substr(pos+1);
	SendToClient(fd, "\n >INFO:["+channel_name+"]\r\n");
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
	else if (channel_name == "all")
	{
		printChannelList(fd);
		printClientList(fd);
	}
	else
		replyIRC(fd, ERR_NOSUCHNICK, channel_name, ERR_NOSUCHNICK_MSG);
		// SendFormattedToClient(fd,MT_ERROR, "", "", "["+channel_name+"] is not a client or a channel.\r\n", RED);
}

void	Server::command_kick(std::string input, int fd)
{
	size_t pos1, pos2, pos3;
	std::string channel_name, client_name, reason;
	input = erase_empty_end(input);

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	pos3 = input.find(':', pos2+1);
	if(pos1 == std::string::npos || pos2 == std::string::npos)
	{
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/KICK", ERR_NEEDMOREPARAMS_MSG);
		return;
	}

	if(input.find("#") != std::string::npos)
		channel_name = input.substr(pos1+2, pos2-pos1-2);
	else
		channel_name = input.substr(pos1+1, pos2-pos1-1);

	if(channel_list.find(channel_name) == channel_list.end())
	{
		replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG);
		return;
	}
	if(!isOperator(channel_name, fd))
	{
		replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel_name, ERR_CHANOPRIVSNEEDED_MSG);
		return;
	}

	if (pos3 != std::string::npos)
	{
		client_name = input.substr(pos2+1, pos3-pos2-2);
		reason = input.substr(pos3+1);
	}
	else
	{
		if (input.find(' ', pos2+1) != std::string::npos)
		{
			SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /KICK <#channel_name> <client_to_kick> [:Reason]\r\n", GREEN);
			return;
		}
		client_name = input.substr(pos2+1);
		reason = "No specified reason.";
	}

	int fdToKick = isClient(client_name);
	if (fdToKick != -1 && isMember(channel_name, fdToKick))
	{
		hexchat_channel_kick(fd, channel_name, client_name, reason);
		removeClientFromChannel(fdToKick, channel_name);
		check_empty_channel(fdToKick);
	}
	else
	{
		replyIRC(fd, ERR_USERNOTINCHANNEL, _clientTab[fdToKick].getNickname(), ERR_USERNOTINCHANNEL_MSG);
		return;
	}
}

// void	Server::command_kick(std::string input, int fd)
// {
// 	size_t pos1, pos2, pos3;
// 	std::string channel_name, client_name, reason;
// 	input = erase_empty_end(input);
// 	reason = "No specified reason.";

// 	pos1 = input.find(' ');
// 	pos2 = input.find(' ', pos1+1);
// 	pos3 = input.find(':', pos2+1);
// 	if(pos1 == std::string::npos || pos2 == std::string::npos)
// 	{
// 		replyIRC(fd, ERR_NEEDMOREPARAMS, "/KICK", ERR_NEEDMOREPARAMS_MSG);
// 		return;
// 	}

// 	// if(input.find("#") != std::string::npos)
// 	if(pos3 != std::string::npos)
// 	{
// 		channel_name = input.substr(pos1+1, pos3-pos2-2);
// 		reason = input.substr(pos3+1);
// 	}
// 	else
// 		channel_name = input.substr(pos2+1);

// 	if(channel_list.find(channel_name) == channel_list.end())
// 	{
// 		replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG);
// 		return;
// 	}
// 	if(!isOperator(channel_name, fd))
// 	{
// 		replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel_name, ERR_CHANOPRIVSNEEDED_MSG);
// 		return;
// 	}

// 	if (input.find("#") != std::string::npos)
// 		client_name = input.substr(pos1+1, pos2-pos1-2);
// 	else
// 	{
// 		// if (input.find(' ', pos2+1) != std::string::npos)
// 		// {
// 		// 	SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /KICK [client_to_kick] [#channel_name][:Reason]\r\n", GREEN);
// 		// 	return;
// 		// }
// 		client_name = input.substr(pos1+1, pos2-pos1-1);
		
// 	}

// 	std::cout << "commade KICK : nick=[" << client_name << "] channel:[" << channel_name << "]" << std::endl;

// 	int fdToKick = isClient(client_name);
// 	if (fdToKick != -1 && isMember(channel_name, fdToKick))
// 	{
// 		hexchat_channel_kick(fd, channel_name, client_name, reason);
// 		removeClientFromChannel(fdToKick, channel_name);
// 		check_empty_channel(fdToKick);
// 	}
// 	else
// 	{
// 		replyIRC(fd, ERR_USERNOTINCHANNEL, _clientTab[fdToKick].getNickname(), ERR_USERNOTINCHANNEL_MSG);
// 		return;
// 	}
// }

void	Server::command_invite(std::string input, int fd)
{
	std::string channel_name, client_name;
	size_t channel_pos, client_pos;
	input = erase_empty_end(input);

	client_pos = input.find(' ');
	channel_pos =input.find('#');
	if(channel_pos == std::string::npos)
		channel_pos = input.find(' ', client_pos+1);
	if(channel_pos == std::string::npos || client_pos == std::string::npos)
	{
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/INVITE", ERR_NEEDMOREPARAMS_MSG);
		return;
	}
	
	if(input.find('#') == std::string::npos)
		client_name = input.substr(client_pos+1, channel_pos+1-client_pos-2);
	else
		client_name = input.substr(client_pos+1, channel_pos+1-client_pos-3);

	channel_name = input.substr(channel_pos+1);
	int fdToAdd = isClient(client_name);

	if(channel_list.find(channel_name) == channel_list.end())
		replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG);
	else if(isMember(channel_name, fd) == false)
		replyIRC(fd, ERR_USERNOTINCHANNEL, _clientTab[fd].getNickname(), ERR_USERNOTINCHANNEL_MSG);
	else if(fdToAdd == -1)
		replyIRC(fd, ERR_NOSUCHNICK, client_name, ERR_NOSUCHNICK_MSG);
	else if(!isOperator(channel_name, fd))
		replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel_name, ERR_CHANOPRIVSNEEDED_MSG);
	else
	{
		if (isMember(channel_name, fdToAdd))
			replyIRC(fd, ERR_USERONCHANNEL, client_name+" "+channel_name, ERR_USERONCHANNEL_MSG);
		else
		{
			write_msg("channel name is: "+channel_name);
			channel_list[channel_name].invite_list.insert(fdToAdd);
			replyIRC(fd, 341, client_name, "#"+channel_name+"\r\n");
			SendToClient(fdToAdd, nickFormatMsg(fd)+"INVITE "+client_name+" :#"+channel_name+"\r\n");
		}
	}
}

void	Server::command_quit(std::string input, int fd)
{
	// size_t	i = 0;J
	std::string msg, ch_name;

	size_t msg_pos = input.find(':');
	if(msg_pos != std::string::npos)
		msg = input.substr(msg_pos+1);
	else
		msg = "Leaving";

	hexchat_quitChannelMsg(fd, msg); /////
	// removeClientFromAllChannel(fd);
	// check_empty_channel(fd);
	// std::cout << "Fd closing is " << fd << std::endl;
	// while (i < _fds.size())
	// {
	// 	if (_fds[i].fd == fd)
	// 	{
	// 		std::cout << "Fd de i is " << _fds[i].fd<< "for i ="<<i << std::endl;
	// 		disconnectClient(i);
	// 		break;
	// 	}
	// 	i++;
	// }
}

void	Server::command_notFound(int fd, std::string command)
{
	if(command == "WHO")
		return;
	std::string msg;
	msg = ":ircserver 421 "+_clientTab[fd].getNickname()+" "+command+" :Unknown command\r\n";
	SendToClient(fd, msg);
}

void	Server::command_topic(std::string input, int fd)
{
	size_t chan_pos, topic_pos;
	std::string channel_name, topic, new_topic;

	chan_pos = input.find('#');
	if(chan_pos == std::string::npos)
		chan_pos = input.find(' ');
	topic_pos = input.find(':');

	if(topic_pos != std::string::npos)
	{
		new_topic = input.substr(topic_pos+1);
		channel_name = input.substr(chan_pos+1, topic_pos-chan_pos-2);
	}
	else
		channel_name = input.substr(chan_pos+1);

	if(channel_name.empty())
		replyIRC(fd, ERR_NEEDMOREPARAMS, "/TOPIC", ERR_NEEDMOREPARAMS_MSG);
	else if(channel_list.find(channel_name) == channel_list.end())
		replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG);
	else if(isMember(channel_name, fd) == false)
		replyIRC(fd, ERR_NOTONCHANNEL, "#"+channel_name, ERR_NOTONCHANNEL_MSG);
	else{
	if(new_topic.empty())
	{
		topic = channel_list[channel_name].topic;
		if(!topic.empty())
			SendToClient(fd,":RPL_TOPIC 332 "+_clientTab[fd].getNickname()+" #"+channel_name+" :"+topic+"\r\n");
		else
			replyIRC(fd, RPL_NOTOPIC, "#"+channel_name, RPL_NOTOPIC_MSG);
		return;
	}

	if(channel_list[channel_name].topic_command)
	{
		if(!isOperator(channel_name, fd)){
			replyIRC(fd, ERR_CHANOPRIVSNEEDED, "#"+channel_name, ERR_CHANOPRIVSNEEDED_MSG);
			return;}
	}

	channel_list[channel_name].topic = new_topic;
	SendToClient(fd, nickFormatMsg(fd)+"TOPIC #"+channel_name+" :"+new_topic+"\r\n");
	hexchat_sendToChannel(fd, channel_name, "TOPIC", new_topic);}
}

// void	Server::command_part(std::string input, int fd)
// {
// 	std::string channel_name, reason, temp;
// 	size_t	pos1, pos2;

// 	pos1 = input.find('#');
// 	if(pos1 == std::string::npos)
// 		pos1 = input.find(' ');
// 	pos2 = input.find(':', pos1+1);
// 	if(pos2 == std::string::npos)
// 		pos2 = input.find(' ', pos1+1);

// 	if(pos1 == std::string::npos)
// 	{
// 		replyIRC(fd, ERR_NEEDMOREPARAMS, "/PART", ERR_NEEDMOREPARAMS_MSG);
// 		return;
// 	}

// 	if(pos2 != std::string::npos)
// 	{
// 		channel_name = input.substr(pos1+1, pos2-pos1-2);
// 		reason = input.substr(pos2+1);
// 	}
// 	else
// 		channel_name = input.substr(pos1+1);

// 	if (channel_list.find(channel_name) == channel_list.end())
// 	{
// 		replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG);
// 		return;
// 	}
// 	if (!isMember(channel_name, fd))
// 	{
// 		replyIRC(fd, ERR_NOTONCHANNEL, "#"+channel_name, ERR_NOTONCHANNEL_MSG);
// 		return;
// 	}
// 	hexchat_channel_part(fd, channel_name, reason);
// 	channel_list[channel_name].members.erase(fd);
// 	if (isOperator(channel_name, fd))
// 		channel_list[channel_name].operators.erase(fd);
// 	if (isInvited(channel_name, fd))
// 		channel_list[channel_name].invite_list.erase(fd);
// 	check_empty_channel(fd);
// }
