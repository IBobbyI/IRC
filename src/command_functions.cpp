#include "Server.hpp"

int		Server::defineCommand(std::string command)
{
	int i = 0;
	std::string list[12] = {"JOIN", "PRIVMSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "QUIT", "MODE", "HELPBOT", "TOPIC", "LEAVE"};

    while (i < 12)
    {
        if (command == list[i])
            return (i);
        i++;
    }
    return (-1);
}

bool    Server::checkCommands(std::string input, int fd)
{
	std::string first_arg, second_arg;
	Client &client = _clientTab[fd];

	if(client.getAcces() != Client::ALL_)
	{
		setHexchatInfos(input, fd);
		return (false);
	}
	write_msg("full commande: ["+input+"]\n"); /////////////////////////////////////////////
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

	void (Server::*tab[12])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
	&Server::command_info, &Server::command_kick, &Server::command_invite, &Server::command_quit, &Server::command_mode, &Server::command_helpbot, &Server::command_topic, &Server::command_leave};

    int c = defineCommand(first_arg);
	if (c == -1)
		command_notFound(fd, first_arg);
	else
		(this->*tab[c])(input, fd);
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

///MY JOIN;
// void	Server::command_join(std::string input, int fd)
// {
// 	std::string channel_name, message, msg, key, single_channel_name, single_key;
// 	size_t pos = input.find(' ');
// 	size_t pos2 = input.find(' ', pos+1);

// 	if(pos2 == std::string::npos)
//     	channel_name = input.substr(pos+1);
// 	else
// 	{
// 		channel_name = input.substr(pos+1, pos2-pos-1);
// 		key = input.substr(pos2+1);
// 	}

// 	write_msg("The join key is["+key+"]\n");
//     if(channel_name.find(',') != std::string::npos)
// 		multi_join(channel_name, &channel_name, &key,fd);
//     if (channel_list.find(channel_name) != channel_list.end())
//     {
// 		if(channel_list[channel_name].has_key == true)
// 		{
// 			if(single_key.empty() || single_key != channel_list[channel_name].key)
// 			{
// 				replyIRC(fd,ERR_BADCHANNELKEY, "#"+channel_name, ERR_BADCHANNELKEY_MSG);
// 				return;
// 			}
// 		}
//         if (channel_list[channel_name].inv_only == true)
//         {
//             if (channel_list[channel_name].invite_list.find(fd) == channel_list[channel_name].invite_list.end())
// 			{
// 				replyIRC(fd,ERR_INVITEONLYCHAN, "#"+channel_name, ERR_INVITEONLYCHAN_MSG);
// 				return;
// 			}
//             // channel_list[channel_name].members.insert(fd);
//         }
// 		if (channel_list[channel_name].has_limit == true)
//         {
// 			if(channel_list[channel_name].members.size() == channel_list[channel_name].user_limit)
// 			{
// 				replyIRC(fd,ERR_CHANNELISFULL, "#"+channel_name, ERR_CHANNELISFULL_MSG);
// 				return;
// 			}
//             // channel_list[channel_name].members.insert(fd);
//         }
// 		if (!isMember(channel_name, fd))
//             channel_list[channel_name].members.insert(fd);
// 		join_channel_reply(fd, channel_name);
//     }
//     else
// 	{
//         newChannel(channel_name, fd);
// 		if(!single_key.empty())
// 			setPassword(fd, single_key, channel_name, "+k");
// 		create_channel_reply(fd, channel_name);
// 	}
// }

void	Server::command_join(std::string input, int fd)
{
	// Client &client = _clientTab[fd];
	std::string channel_name, message, msg, key, single_channel_name, single_key;
	size_t pos = input.find(' ');
	size_t pos2 = input.find(' ', pos+1);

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
				{replyIRC(fd,ERR_BADCHANNELKEY, "#"+channel_name, ERR_BADCHANNELKEY_MSG); return;}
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
				{replyIRC(fd,ERR_INVITEONLYCHAN, "#"+channel_name, ERR_INVITEONLYCHAN_MSG); return;}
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

/// MY MSG;
// void	Server::command_msg(std::string input, int fd)
// {
//     std::string message, channel_name, sender_name, cutInput;
// 	size_t firstPos, secondPos;

// 	firstPos = input.find(' ');
// 	secondPos = input.find(' ', firstPos+1);
// 	if(input.find('#') != std::string::npos)
// 		channel_name = input.substr(firstPos+2, secondPos-firstPos-2);
// 	else
// 		channel_name = input.substr(firstPos+1, secondPos-firstPos-1);
		
// 	size_t pos = input.find(":");
// 	message = input.substr(pos);

// 	int fdToSend = isClient(channel_name);
// 	if (fdToSend != -1)
// 		hexchat_msg(fd, fdToSend, message+"\r\n");
//     else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
// 		hexchat_channel_msg(fd, channel_name,message);
// }


void	Server::command_msg(std::string input, int fd)
{
    std::string message, channel_name, sender_name, cutInput;
	size_t firstPos, secondPos;

	firstPos = input.find(' ');
	secondPos = input.find(' ', firstPos+1);
	if (firstPos == std::string::npos || secondPos == std::string::npos)
	{
		message = "Usage: PRIVMSG [target] :[message]\r\n";
		SendToClient(fd, message);
		return;
	}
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
}

void	Server::command_nick(std::string input, int fd)
{
	Client client = _clientTab[fd];
	std::string	msg;

	size_t pos = input.find(' ');
	std::string new_name = input.substr(pos+1);
	if(!_clientTab[fd].checkNickname(new_name))
	{
		// replyIRC(fd, ERR_ERRONEUSNICKNAME, new_name, ERR_ERRONEUSNICKNAME_MSG);

		// replyMessage(fd, 432, client, new_name);		Causes wrong error message (tries to join a channel)
		msg = ":ircserver 432 * "+client.getNickname()+"? :Erroneous nickname\r\n";
		SendToClient(fd, msg);
		return;
	}
	if (!checkNicknameClients(fd, new_name))
	{
		replyIRC(fd, ERR_NICKNAMEINUSE, new_name, ERR_NICKNAMEINUSE_MSG);
		// replyMessage(fd, 433, client, new_name);		Causes wrong error message (tries to join a channel)
		// msg = "ircserver 433 :Nickname is already in use\r\n";
		// SendToClient(fd, msg);
		return;
	}
	// write_msg("Before: ["+_clientTab[fd].getNickname()+"]");
	changeNickname(fd, new_name);
	// write_msg("New nick is:["+new_name+"]");
}

void	Server::command_list(std::string input, int fd)
{
	std::string msg, code, args;
	(void)input;

	Client &client = _clientTab[fd];
	std::map<std::string, channel>::iterator it = channel_list.begin();

	code = ":ircserve 322 "+client.getNickname()+" #";
	while(it != channel_list.end())
	{
		msg = code+it->second.name+" "+toString(it->second.members.size())+" :"+it->second.topic+"\r\n";
		SendToClient(fd,msg);
		it++;
	}
	msg = ":ircserver 323 "+client.getNickname()+" :End of /LIST\r\n";
	SendToClient(fd, msg);
}

void	Server::command_info(std::string input, int fd)
{
	size_t pos = input.find(' ');
	if(pos == std::string::npos || pos+1 >= input.size() || (input.find(' ', pos+1) != std::string::npos))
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
	else
		SendFormattedToClient(fd,MT_ERROR, "", "", "["+channel_name+"] is not a client or a channel.\r\n", RED);
}

void	Server::command_kick(std::string input, int fd)
{
	size_t pos1, pos2, pos3;
	std::string channel_name, client_name, reason;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	// if (pos2 == std::string::npos || pos2+1 > input.size())
	// {
	// 	SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /KICK [client_to_kick] [Reason]\r\n", GREEN);
	// 	return;
	// }
	
	pos3 = input.find(':', pos2+1);
	channel_name = input.substr(pos1+2, pos2-pos1-2);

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
			SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /KICK [client_to_kick] [Reason]\r\n", GREEN);
			return;
		}
		client_name = input.substr(pos2+1);
		reason = "No specified reason.";
	}
	// std::cout << channel_name << " -> " << channel_name.size() << std::endl << client_name << " -> " << client_name.size() << std::endl << reason << std::endl;

	int fdToKick = isClient(client_name);
	if (fdToKick != -1 && isMember(channel_name, fdToKick))
	{
		hexchat_channel_kick(fd, channel_name, client_name, reason);
		removeClientFromChannel(fdToKick);
				// channel_list[channel_name].members.erase(fdToKick);
				// SendFormattedToClient(fdToKick,MT_SERVER, "", "","You have been kicked from [" + channel_name + "]: " + reason + "\r\n", LILAC);
		check_empty_channel(fdToKick);
	}
	else
	{
		replyIRC(fd, ERR_USERNOTINCHANNEL, _clientTab[fdToKick].getNickname(), ERR_USERNOTINCHANNEL_MSG);
		return;
	}
}

void	Server::command_invite(std::string input, int fd)
{
	std::string channel_name, client_name;
	size_t channel_pos, client_pos;

	client_pos = input.find(' ')+1;

	channel_pos =input.find('#');
	if(channel_pos == std::string::npos)
	{
		channel_pos = input.find(' ', client_pos);
		client_name = input.substr(client_pos, channel_pos+1-client_pos-1);
	}
	else
		client_name = input.substr(client_pos, channel_pos+1-client_pos-2);
	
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
				// SendFormattedToClient(fdToAdd, MT_SERVER, "", "", "You have been invited to [" + channel_name + "].\r\n", LILAC);
			}
		}
}

void    Server::command_quit(std::string input, int fd)
{
	size_t	i = 0;
	bool	s = false;
	int		fdToClose = fd;
	if (input.find(' ') != std::string::npos)
	{
		SendFormattedToClient(fd,MT_INFO, "", "", "Usage: QUIT\r\n", GREEN);
		return;
	}

	removeClientFromChannel(fdToClose);
	check_empty_channel(fd);
	while (i < _fds.size() && s == false)
	{
		if (_fds[i].fd == fdToClose)
		{
			s = true;
			disconnectClient(i);
		}
		i++;
	}
}

void	Server::command_notFound(int fd, std::string command)
{
	if(command == "WHO")
		return;
	std::string msg;
	msg = ":ircserver 421 "+_clientTab[fd].getNickname()+" "+command+" :Unknown command\r\n";
	SendToClient(fd, msg);
}

void    Server::command_topic(std::string input, int fd)
{
	size_t pos1, pos2;
	std::string channel_name, topic, new_topic;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	if(pos1 == std::string::npos || pos1+1 >= input.size())
	{
		SendFormattedToClient(fd,MT_INFO, "","", "Usage: /TOPIC <channel> [<topic>]\r\n", GREEN);
		return;
	}

	if(pos2 == std::string::npos)
		channel_name = input.substr(pos1+1);
	else
	{
		channel_name = input.substr(pos1+1, pos2-pos1-1);
		new_topic = input.substr(pos2+1);
	}

	if (channel_list[channel_name].topic_command && !isOperator(channel_name, fd))
		SendFormattedToClient(fd,MT_WARN, "","", "Channel topic protected! Only channel operator can use 'TOPIC' commande!\r\n", YELLOW);
	else if (channel_list.find(channel_name) == channel_list.end())
		SendFormattedToClient(fd,MT_ERROR, "","", "Channel ["+channel_name+"] doesn't exist!\r\n", RED);
	else
	{
		if(new_topic.empty())
		{
			topic = channel_list[channel_name].topic;
			SendColoredToClient(fd,CYAN, "Topic -> ["+channel_name+"] :"+topic+"\r\n");
		}
		else
		{
			channel_list[channel_name].topic = new_topic;
			SendColoredToClient(fd,CYAN, "Topic -> ["+channel_name+"] :"+new_topic+"\r\n");
			SendColoredToChannel(channel_name, CYAN, "Topic -> ["+channel_name+"] :"+new_topic+"\r\n" , fd);
		}
	}
}

void	Server::command_leave(std::string input, int fd)
{
	std::string channel_name;
	size_t pos = input.find(' ');

	if (pos == std::string::npos || pos+1 >= input.size() || input.find(' ', pos+1) != std::string::npos)
	{
		SendFormattedToClient(fd,MT_INFO, "", "", "Usage: /LEAVE channel_name", GREEN);
		return;
	}

    channel_name = input.substr(pos+1);
  
	if(!isMember(channel_name, fd))
	{
		SendFormattedToClient(fd, MT_ERROR, "","", "You are not a members of '"+channel_name+"'\r\n", RED);
		return;
	}

	if(isMember(channel_name, fd))
		channel_list[channel_name].members.erase(fd);
	if(isOperator(channel_name, fd))
		channel_list[channel_name].operators.erase(fd);
	if (isInvited(channel_name, fd))
		channel_list[channel_name].invite_list.erase(fd);
	SendFormattedToClient(fd, MT_SERVER, "", "", "You left ["+channel_name+"]\r\n", LILAC);
	check_empty_channel(fd);
}

// void	Server::command_join(std::string input, int fd)
// {
// 	Client &client = _clientTab[fd];
// 	std::string channel_name, message, msg, key, single_channel_name, single_key;
// 	size_t pos = input.find(' ');

//     channel_name = input.substr(pos+1);
  
//     if(channel_name.find(',') != std::string::npos)
// 	{
// 		single_channel_name = channel_name.substr(0,channel_name.find(','));
// 		if(key.find(',') != std::string::npos)
// 		{
// 			single_key = key.substr(0, key.find(','));
// 			key = " "+key.substr(key.find(',')+1);
// 		}
// 		else if(!key.empty())
// 		{
// 			single_key = key;
// 			key = "";
// 		}
// 		command_join("/JOIN "+ channel_name.substr(channel_name.find(",")+1)+key, fd);
// 		channel_name = single_channel_name ;
// 	}

//     if (channel_list.find(channel_name) != channel_list.end())
//     {
// 		if(channel_list[channel_name].has_key)
// 		{
// 			if(single_key.empty() || single_key != channel_list[channel_name].key)
// 				return(SendFormattedToClient(fd, MT_ERROR, "", "","Wrong password key! Channel is protected.\r\n", RED));
// 		}
//         if (channel_list[channel_name].inv_only == true)
//         {
//             if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
//                 channel_list[channel_name].members.insert(fd);
//             else
//             {
//                 message = channel_name + ": Cannot join channel.\r\n";
//                 SendFormattedToClient(fd,MT_ERROR, "", "", message, RED);
// 				return;
//             }
//         }
// 		// else if (isMember(channel_name, fd))
// 		// {
// 		// 	SendFormattedToClient(fd, MT_WARN, "", "","You are already member of channel ["+channel_name+"]\r\n", YELLOW);
// 		// 	return;
// 		// }
//         else
//             channel_list[channel_name].members.insert(fd);
// 		SendToClient(fd, ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver JOIN :"+channel_name+"\r\n");
// 		replyMessage(fd, 331, _clientTab[fd], channel_name, "");
// 		// replyMessage(fd, 353, _clientTab[fd], channel_name, "");
// 		// replyMessage(fd, 366, _clientTab[fd], channel_name, "");
//     }
//     else
// 	{
//         newChannel(channel_name, fd);
// 		SendToClient(fd, ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver JOIN :"+channel_name+"\r\n");
// 		replyMessage(fd, 331, _clientTab[fd], channel_name, "");
// 		// replyMessage(fd, 353, _clientTab[fd], channel_name, "");
// 		// replyMessage(fd, 366, _clientTab[fd], channel_name, "");
// 		if(!single_key.empty())
// 			setPassword(fd, single_key, channel_name, "+");
// 	}
// }

