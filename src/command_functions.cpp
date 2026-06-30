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
	write_msg("full commande: ["+input+"]\n");
	size_t pos = input.find(" ");
	if(pos != std::string::npos)
	{
		first_arg = input.substr(0, pos);
		second_arg = input.substr(pos+1);
	}
	else
		first_arg = input;

	if(defineCommand(first_arg) == -1)
		return (true);
	else if (input.size() == 1)
		return (false);

    // std::string channel_name, client_name, message, command;
	void (Server::*tab[12])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
	&Server::command_info, &Server::command_kick, &Server::command_invite, &Server::command_quit, &Server::command_mode, &Server::command_helpbot, &Server::command_topic, &Server::command_leave};

    int c = defineCommand(first_arg);
	if (c == -1)
		command_notFound(fd);
	else
		(this->*tab[c])(input, fd);
	return false;
}

// void	Server::command_join(std::string input, int fd)
// {
// 	Client &client = _clientTab[fd];
// 	std::string channel_name, message, msg, key, single_channel_name, single_key;
// 	size_t pos = input.find(' ');
// 	size_t pos2 = input.find(' ', pos+1);

//     channel_name = input.substr(pos+1);
// 	if(pos2 != std::string::npos)
// 		key = input.substr(pos2+1);
  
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
// 		command_join("/JOIN "+channel_name.substr(channel_name.find(",")+1)+key, fd);
// 		channel_name = single_channel_name ;
// 	}

//     if (channel_list.find(channel_name) != channel_list.end())
//     {
// 		write_msg(" on est ici\n");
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
// 		else if (isMember(channel_name, fd))
// 		{
// 			SendFormattedToClient(fd, MT_WARN, "", "","You are already member of channel ["+channel_name+"]\r\n", YELLOW);
// 			return;
// 		}
//         else
//             channel_list[channel_name].members.insert(fd);
// 		message = ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver JOIN #"+channel_name+"\r\n";
// 		SendToClient(fd, message);
// 		replyMessage(fd, 331, _clientTab[fd], channel_name, "");
// 		replyMessage(fd, 353, _clientTab[fd], channel_name, "");
// 		replyMessage(fd, 366, _clientTab[fd], channel_name, "");
// 		hexchat_channel_join(fd, channel_name, message);
//     }
//     else
// 	{
// 		write_msg(" on est la\n");

//         newChannel(channel_name, fd);
// 		message = ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver JOIN #"+channel_name+"\r\n";
// 		SendToClient(fd, message);
// 		replyMessage(fd, 331, _clientTab[fd], channel_name, "");
// 		replyMessage(fd, 353, _clientTab[fd], channel_name, "");
// 		replyMessage(fd, 366, _clientTab[fd], channel_name, "");
// 		if(!single_key.empty())
// 			setPassword(fd, single_key, channel_name, "+");
// 	}
// }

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
	Client &client = _clientTab[fd];
	std::string channel_name, message, msg, key, single_channel_name, single_key;
	size_t pos = input.find(' ');
	size_t pos2 = input.find(' ', pos+1);

    channel_name = input.substr(pos+1);
	if(pos2 != std::string::npos)
		key = input.substr(pos2+1);
  
    if(channel_name.find(',') != std::string::npos)
		multi_join(channel_name, &channel_name, &key,fd);

    if (channel_list.find(channel_name) != channel_list.end())
    {
		if(channel_list[channel_name].has_key)
		{
			if(single_key.empty() || single_key != channel_list[channel_name].key)
				return(replyMessage(fd,475, client, channel_name));
		}
        if (channel_list[channel_name].inv_only == true)
        {
            if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                channel_list[channel_name].members.insert(fd);
            else
				return(replyMessage(fd,473, client, channel_name));
        }
		if (!isMember(channel_name, fd))
            channel_list[channel_name].members.insert(fd);
		join_channel_reply(fd, channel_name, client);
    }
    else
	{
        newChannel(channel_name, fd);
		create_channel_reply(fd, channel_name, client);
		if(!single_key.empty())
			setPassword(fd, single_key, channel_name, "+");
	}
}

void	Server::command_msg(std::string input, int fd)
{
	write_msg("PRIVATE MSG CALLED\r\n");
    std::string message, channel_name, sender_name, cutInput;
	size_t firstPos, secondPos;

	firstPos = input.find(' ');
	secondPos = input.find(' ', firstPos+1);
	if(input.find('#') != std::string::npos)
		channel_name = input.substr(firstPos+2, secondPos-firstPos-2);
	else
		channel_name = input.substr(firstPos+1, secondPos-firstPos-1);
	
	write_msg("Channel name is:["+channel_name+"]\n");
	
	size_t pos = input.find(":");
	message = input.substr(pos);

	int fdToSend = isClient(channel_name);

	if (fdToSend != -1)
    {
		write_msg("sending message here\n["+message+"]\n");
		hexchat_msg(fd, fdToSend, message+"\r\n");
    }
	// else if (channel_list.find(channel_name) != channel_list.end())
	// {
	// 	write_msg("is member yess 22222\n");
	// 	hexchat_channel_msg(fd, channel_name,message);
	// }
    else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
	{
		write_msg("is member yess\n");
		hexchat_channel_msg(fd, channel_name,message);
	}
	else if (channel_list.find(channel_name) != channel_list.end() && !isMember(channel_name, fd))
		hexchat_channel_msg(fd, channel_name, "you didn't joined chan");

}


void	Server::command_nick(std::string input, int fd)
{
	write_msg("before: ["+_clientTab[fd].getNickname()+"]");

	size_t pos = input.find(' ');
	std::string new_name = input.substr(pos+1);
	write_msg("nick is:["+new_name+"]");
	if(!_clientTab[fd].checkNickname(new_name))
		SendFormattedToClient(fd, MT_ERROR, "", "", "Invalid nickname. (max 9 characters)\n Try another one.\r\n", RED);
	else if (!checkNicknameClients(fd, new_name))
		return;
	else
		changeNickname(fd, new_name);
	}

void	Server::command_list(std::string input, int fd)
{
	size_t firstPos = input.find(' ');
	if (firstPos == std::string::npos || firstPos+1 >= input.size())
	{
		SendFormattedToClient(fd,MT_INFO, "", "", "Usage: LIST [channel, client]\r\n", GREEN);
		return;
	}

    std::string arg = input.substr(firstPos+1, input.size()-firstPos-2);
    if (arg == "channel")
        SendListChannel(fd);
    else if (arg == "client")
        SendListClient(fd);
    else
       	SendFormattedToClient(fd,MT_INFO, "", "", "Usage: LIST [channel, client]\r\n", GREEN);

}

void	Server::command_info(std::string input, int fd)
{
	size_t pos = input.find(' ');
	if(pos == std::string::npos || pos+1 >= input.size() || (input.find(' ', pos+1) != std::string::npos))
	{
		SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /INFO [Channel_nacheckNicknameClientsme or Client_name]\r\n", GREEN);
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
	size_t pos1, pos2;
	std::string channel_name, client_name;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	if (pos2 == std::string::npos || pos2+1 > input.size() || input.find(' ', pos2+1) != std::string::npos)
	{
		SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /KICK [client_to_kick] [channel_name]\r\n", GREEN);
		return;
	}
	
	client_name = input.substr(pos1+1, pos2-pos1-1);
	channel_name = input.substr(pos2+1);
	if (channel_list.find(channel_name) != channel_list.end())
	{
		if (isOperator(channel_name, fd))
		{
			int fdToKick = isClient(client_name);
			if (fdToKick != -1 && isMember(channel_name, fdToKick))
			{
				channel_list[channel_name].members.erase(fdToKick);
				SendFormattedToClient(fdToKick,MT_SERVER, "", "","You have been kicked from [" + channel_name + "]\r\n", LILAC);
				check_empty_channel(fd);
			}
			else
				SendFormattedToClient(fd,MT_ERROR, "", "", "Wrong Client name\r\n", RED);
		}
		else
			SendFormattedToClient(fd,MT_ERROR, "", "", "You have to be an operator to use the KICK command\r\n", RED);
	}
	else
		SendFormattedToClient(fd, MT_ERROR, "", "", "Channel not found\r\n", RED);
}

void	Server::command_invite(std::string input, int fd)
{
	std::string channel_name, client_name;

	size_t firstPos = input.find(' ');
	size_t secondPos = input.find(' ', firstPos+1);
	if (firstPos == std::string::npos || secondPos == std::string::npos || secondPos+1 >= input.size() || (input.find(' ', secondPos+1) != std::string::npos))
	{
		SendFormattedToClient(fd, MT_INFO, "", "", "Usage: /INVITE [client_name] [channel_name]\r\n", GREEN);
		return;
	}

	channel_name = input.substr(secondPos+1);
	client_name = input.substr(firstPos+1, (secondPos - firstPos -1));
	if (channel_list.find(channel_name) != channel_list.end())
	{
		if (isOperator(channel_name, fd))
		{
			int fdToAdd = isClient(client_name);
			if (channel_list[channel_name].inv_only == false)
				SendFormattedToClient(fd,MT_INFO, "", "", "Channel is not invite only. No need for invite.\r\n", GREEN);
			else if( fdToAdd == -1)
				SendFormattedToClient(fd,MT_ERROR, "", "", "Client doesn't exist.\r\n",  RED);
			else
			{
				if (!isMember(channel_name, fdToAdd))
				{
					channel_list[channel_name].invite_list.insert(fdToAdd);
					SendFormattedToClient(fdToAdd, MT_SERVER, "", "", "You have been invited to [" + channel_name + "].\r\n", LILAC);
				}
				else
					SendFormattedToClient(fd,MT_ERROR, "", "", "Client is already a member of channel ["+ channel_name+"]\r\n", RED);
			}
		}
		else
			SendFormattedToClient(fd,MT_ERROR, "", "", "You must be an operator to use the INVITE command\r\n", RED);
	}
	else
		SendFormattedToClient(fd,MT_ERROR, "", "", "Channel ["+ channel_name +"] doesn't exist.\r\n", RED);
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

void	Server::command_notFound(int fd)
{
	std::string message = "Command not found.\r\n";
	SendFormattedToClient(fd,MT_WARN, "", "", message, YELLOW);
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

void	Server::command_who(std::string input, int fd, std::string channel_name)
{
	replyMessage(fd, 366, _clientTab[fd], channel_name);
	(void)input;
}