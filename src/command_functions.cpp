#include "Server.hpp"

int		Server::defineCommand(std::string command)
{
	int i = 0;
	std::string list[12] = {"JOIN", "MSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "QUIT", "MODE", "HELPBOT", "TOPIC", "LEAVE"};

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
	Client &client = _clientTab[fd];
	if(client.getAcces() != Client::ALL_)
	{
		setUserAcces(fd, input);
		return (false);
	}
		
	if (input[0] != '/')
		return true;
	else if (input.size() == 1)
		return (false);

    std::string channel_name, client_name, message, command;
	void (Server::*tab[12])(std::string input, int fd)  = { &Server::command_join, &Server::command_msg, &Server::command_nick, &Server::command_list,
	&Server::command_info, &Server::command_kick, &Server::command_invite, &Server::command_quit, &Server::command_mode, &Server::command_helpbot, &Server::command_topic, &Server::command_leave};

    size_t end_command_name = input.find(' ', 1);
    if (end_command_name == std::string::npos)
        command = input.substr(1);
    else
        command = input.substr(1, (end_command_name - 1));
    int c = defineCommand(command);

	if (c == -1)
		command_notFound(fd);
	else
		(this->*tab[c])(input, fd);
	return false;
}

void	Server::command_join(std::string input, int fd)
{
	std::string channel_name, message, msg, key, single_channel_name, single_key;
	size_t pos = input.find(' ');

	if (pos == std::string::npos || pos+1 >= input.size())
	{
		msg= "Channel name is needed to join a channel.\r\n";
        SendToClient(fd, msg);
		SendToClient(fd, "Usage: /JOIN channel[{,channel2,...} [key{,key2,...}]");
		return;
	}

    channel_name = input.substr(pos+1);
	size_t posKey = channel_name.find(' ');
  
	if (posKey != std::string::npos)
	{
		key = channel_name.substr(posKey+1);
		single_key = key;
		channel_name = channel_name.substr(0, posKey);
	}

    if(channel_name.find(',') != std::string::npos)
	{
		single_channel_name = channel_name.substr(0,channel_name.find(','));
		if(key.find(',') != std::string::npos)
		{
			single_key = key.substr(0, key.find(','));
			key = " "+key.substr(key.find(',')+1);
		}
		else if(!key.empty())
		{
			single_key = key;
			key = "";
		}
		command_join("/JOIN "+ channel_name.substr(channel_name.find(",")+1)+key, fd);
		channel_name = single_channel_name ;
	}

    if (channel_list.find(channel_name) != channel_list.end())
    {
		if(channel_list[channel_name].has_key)
		{
			if(single_key.empty() || single_key != channel_list[channel_name].key)
				return(SendToClient(fd, "Wrong password key! Channel is protected.\r\n"));
		}
        if (channel_list[channel_name].inv_only == true)
        {
            if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                channel_list[channel_name].members.insert(fd);
            else
            {
                message = channel_name + ": Cannot join channel.\r\n";
                SendToClient(fd, message);
				return;
            }
        }
		else if (isMember(channel_name, fd))
		{
			SendToClient(fd, "You are already member of channel ["+channel_name+"]\r\n");
			return;
		}
        else
            channel_list[channel_name].members.insert(fd);
		SendToClient(fd, "You joined channel '"+channel_name+"'\r\n");
    }
    else
	{
        newChannel(channel_name, fd);
		SendToClient(fd, "You created channel '"+channel_name+"'\r\n");
		if(!single_key.empty())
			setPassword(fd, single_key, channel_name, "+");
	}
}


void	Server::command_msg(std::string input, int fd)
{
    std::string message, channel_name, sender_name, cutInput;
	size_t firstPos, secondPos;

	firstPos = input.find(' ');
    if (firstPos == std::string::npos || firstPos+1 >= input.size())
    {
        SendToClient(fd, "Enter a target name to send message! \r\n");
		return;
    }

	secondPos = input.find(' ', firstPos+1);
	if(secondPos == std::string::npos || secondPos+1 >= input.size())
	{
        SendToClient(fd, "Usage: /MSG [client_name or channel_name] [message_to_send]\r\n");
		return;
    }

	channel_name = input.substr(firstPos+1, secondPos-firstPos-1);
	message = input.substr(secondPos+1);
	int fdToSend = isClient(channel_name);

	if (fdToSend != -1)
    {
		if(fdToSend == fd)
        	SendToClient(fd, "You can't send a message to yourself.\r\n");
		else
		{
			sender_name = _clientTab[fd].getNickname();
        	SendToClient(fdToSend, sender_name + " send to you: " + message +"\r\n");
		}
    }
    else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
    {
        SendToChannel(channel_name, message, fd);
    }
	else if (channel_list.find(channel_name) != channel_list.end() && !isMember(channel_name, fd))
    {
        SendToClient(fd, "Can't send message! You didn't join ["+channel_name+"]\r\n");
    }
    else
    {
        message = "Usage: /MSG [client_name or channel_name] [message_to_send]\r\n";
        SendToClient(fd, message);
    }
}

void	Server::command_nick(std::string input, int fd)
{
	std::string new_name = input.substr(5);

	size_t pos = input.find(' ');
	if (pos == std::string::npos || pos+1 == input.size())
		SendToClient(fd, "Usage: /NICK [new_nickname]\r\n");
	else if (input.find(' ', pos+1) != std::string::npos)
		SendToClient(fd, "No space in nickname allowed.\r\n");
	else
	{
		std::string new_name = input.substr(pos+1);
		if(!_clientTab[fd].checkNickname(new_name))
			SendToClient(fd, "Invalid nickname. (max 9 characters)\n Try another one.\r\n");
		else if (!checkNicknameClients(fd, new_name))
			return;
		else
			changeNickname(fd, new_name);
	}
}

void	Server::command_list(std::string input, int fd)
{
	size_t firstPos = input.find(' ');
	if (firstPos == std::string::npos || firstPos+1 >= input.size())
	{
		SendToClient(fd, "Usage: LIST [channel, client]\r\n");
		return;
	}

    std::string arg = input.substr(firstPos+1);
    if (arg == "channel")
        SendListChannel(fd);
    else if (arg == "client")
        SendListClient(fd);
    else
       SendToClient(fd, "Usage: LIST [channel, client]\r\n");
}

void	Server::command_info(std::string input, int fd)
{
	size_t pos = input.find(' ');
	if(pos == std::string::npos || pos+1 >= input.size() || (input.find(' ', pos+1) != std::string::npos))
	{
		SendToClient(fd, "Usage: /INFO [Channel_name or Client_name]\r\n");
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
		SendToClient(fd, "["+channel_name+"] is not a client or a channel.\r\n");
}


void	Server::command_kick(std::string input, int fd)
{
	size_t pos1, pos2;
	std::string channel_name, client_name;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	if (pos2 == std::string::npos || pos2+1 > input.size() || input.find(' ', pos2+1) != std::string::npos)
	{
		SendToClient(fd, "Usage: /KICK [client_to_kick] [channel_name]\r\n");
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
				SendToClient(fdToKick, "You have been kicked from " + channel_name + " \r\n");
				check_empty_channel(fd);
			}
			else
				SendToClient(fd, "Wrong Client name\r\n");
		}
		else
			SendToClient(fd, "You have to be an operator to use the KICK command\r\n");
	}
	else
		SendToClient(fd, "Channel not found\r\n");
}

void	Server::command_invite(std::string input, int fd)
{
	std::string channel_name, client_name;

	size_t firstPos = input.find(' ');
	size_t secondPos = input.find(' ', firstPos+1);
	if (firstPos == std::string::npos || secondPos == std::string::npos || secondPos+1 >= input.size() || (input.find(' ', secondPos+1) != std::string::npos))
	{
		SendToClient(fd, "Usage: /INVITE [client_name] [channel_name]\r\n");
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
				SendToClient(fd, "Channel is not invite only. No need for invite.\r\n");
			else if( fdToAdd == -1)
				SendToClient(fd, "Client doesn't exist.\r\n");
			else
			{
				if (!isMember(channel_name, fdToAdd))
				{
					channel_list[channel_name].invite_list.insert(fdToAdd);
					SendToClient(fdToAdd, "You have been invited to [" + channel_name + "].\r\n");
				}
				else
					SendToClient(fd, "Client is already a member of channel ["+ channel_name+"]\r\n");
			}
		}
		else
			SendToClient(fd, "You must be an operator to use the INVITE command\r\n");
	}
	else
		SendToClient(fd, "Channel ["+ channel_name +"] doesn't exist.\r\n");
}

void    Server::command_quit(std::string input, int fd)
{
	size_t	i = 0;
	bool	s = false;
	int		fdToClose = fd;
	if (input.find(' ') != std::string::npos)
	{
		SendToClient(fd, "Usage: QUIT\r\n");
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
	SendToClient(fd, message);
}

void    Server::command_topic(std::string input, int fd)
{
	size_t pos1, pos2;
	std::string channel_name, topic, new_topic;

	pos1 = input.find(' ');
	pos2 = input.find(' ', pos1+1);
	if(pos1 == std::string::npos || pos1+1 >= input.size())
	{
		SendToClient(fd, "Usage: /TOPIC <channel> [<topic>]\r\n");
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
		SendToClient(fd, "Channel topic protected! Only channel operator can use 'TOPIC' commande!\r\n");
	else if (channel_list.find(channel_name) == channel_list.end())
		SendToClient(fd, "Channel ["+channel_name+"] doesn't exist!\r\n");
	else
	{
		if(new_topic.empty())
		{
			topic = channel_list[channel_name].topic;
			SendToClient(fd, "Topic -> ["+channel_name+"] :"+topic+"\r\n");
		}
		else
		{
			channel_list[channel_name].topic = new_topic;
			SendToClient(fd, "Topic -> ["+channel_name+"] :"+new_topic+"\r\n");
			SendToChannel(channel_name, "Topic -> ["+channel_name+"] :"+new_topic+"\r\n" , fd);
		}
	}
}

void	Server::command_leave(std::string input, int fd)
{
	std::string channel_name;
	size_t pos = input.find(' ');

	if (pos == std::string::npos || pos+1 >= input.size() || input.find(' ', pos+1) != std::string::npos)
	{
		SendToClient(fd, "Usage: /LEAVE channel_name");
		return;
	}

    channel_name = input.substr(pos+1);
  
	if(!isMember(channel_name, fd))
	{
		SendToClient(fd, "You are not a members of '"+channel_name+"'\r\n");
		return;
	}

	if(isMember(channel_name, fd))
		channel_list[channel_name].members.erase(fd);
	if(isOperator(channel_name, fd))
		channel_list[channel_name].operators.erase(fd);
	if (isInvited(channel_name, fd))
		channel_list[channel_name].invite_list.erase(fd);
	SendToClient(fd, "You left ["+channel_name+"]\r\n");
	check_empty_channel(fd);
}