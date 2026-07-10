#include "Server.hpp"

void	Server::SendToClient(int fd, const std::string &message)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;

	// If there is already pending data, enqueue new message
	if (it->second.hasOutgoing())
	{
		it->second.appendOut(message);
		setPollOut(fd, true);
		return;
	}

	ssize_t sent = send(fd, message.c_str(), message.size(), MSG_NOSIGNAL);
	if (sent == -1)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			it->second.appendOut(message);
			setPollOut(fd, true);
		}
		else
		{
			std::ostringstream ss;
			ss << "send() failed to client fd " << fd << " errno=" << errno;
			write_msg(ss.str());
			// attempt to buffer so we can retry later
			it->second.appendOut(message);
			setPollOut(fd, true);
		}
	}
	else if (static_cast<size_t>(sent) < message.size())
	{
		it->second.appendOut(message.substr(sent));
		setPollOut(fd, true);
	}
}

void	Server::SendToAll(int senderfd, const std::string& message)
{
	if(message.empty())
		return;
	// route through structured formatter with sender info
	std::string sender_name = "";
	std::map<int, Client>::iterator it = _clientTab.find(senderfd);
	if (it != _clientTab.end())
		sender_name = it->second.getNickname();
	SendFormattedToAll(senderfd, MT_GENERIC, sender_name, "", message, "");
}

void	Server::SendToChannel(const std::string& name, const std::string& message, int senderfd)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;

	// Use structured channel formatter
	SendFormattedToChannel(name, MT_CHANNEL, senderfd, message, "");
}


//########### Formated / Colored ################# //
void	Server::SendColoredToChannel(const std::string& name, const std::string &color, const std::string &message, int senderfd)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;

	std::set<int>::iterator itc = it->second.members.begin();
	while(itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendColoredToClient(*itc, color, message);
		++itc;
	}
}

void	Server::SendColoredToAll(int senderfd, const std::string &color, const std::string &text)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		if (it->first != senderfd)
			SendColoredToClient(it->first, color, text);
		++it;
	}
}

void	Server::SendColoredToClient(int fd, const std::string &color, const std::string &text)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;
	bool ansi = it->second.wantsAnsi();
	std::string msg = formatMessageFull(text, color, ansi);
	SendToClient(fd, msg);
}

void	Server::SendFormattedToClient(int fd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color)
{
	std::map<int, Client>::iterator it = _clientTab.find(fd);
	if (it == _clientTab.end())
		return;
	bool ansi = it->second.wantsAnsi();
	std::string msg = formatStructuredMessage(type, sender, target, text, color, ansi);
	SendToClient(fd, msg);
}

void	Server::SendFormattedToAll(int excludeFd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while (it != _clientTab.end())
	{
		if (it->first != excludeFd && _clientTab[it->first].getAcces() == Client::ALL_)
			SendFormattedToClient(it->first, type, sender, target, text, color);
		++it;
	}
}

// void	Server::SendFormattedToChannel(const std::string &name, MessageType type, int senderfd, const std::string &text, const std::string &color)
// {
// 	std::map<std::string, channel>::iterator it = channel_list.find(name);
// 	if (it == channel_list.end())
// 		return;
// 	std::set<int>::iterator itc = it->second.members.begin();
// 	std::string sender_name = "";
// 	std::map<int, Client>::iterator cit = _clientTab.find(senderfd);
// 	if (cit != _clientTab.end())
// 		sender_name = cit->second.getNickname();
// 	while (itc != it->second.members.end())
// 	{
// 		if (*itc != senderfd)
// 			SendFormattedToClient(*itc, type, sender_name, name, text, color);
// 		++itc;
// 	}
// }


void	Server::SendFormattedToChannel(const std::string &name, MessageType type, int senderfd, const std::string &text, const std::string &color)
{
	std::map<std::string, channel>::iterator it = channel_list.find(name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	std::string sender_name = "";
	std::map<int, Client>::iterator cit = _clientTab.find(senderfd);
	if (cit != _clientTab.end())
		sender_name = cit->second.getNickname();
	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			hexchat_msg(senderfd, *itc, text);
		++itc;
	}
	(void) color;
	(void) type;
}

std::string Server::nickFormatMsg(int fd)
{
	Client &client = _clientTab[fd];

	std::string res = ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver ";
	return(res);
}

std::string Server::channelFormatMsg(int fd, std::string key, std::string channel)
{
	std::string res = nickFormatMsg(fd)+key+" #"+channel;
	return(res);
}

std::string Server::modeMsg(int fd, std::string channel, std::string opt, std::string arg)
{
	std::string res;

	res = channelFormatMsg(fd, "MODE", channel)+" "+opt;
	if(!arg.empty())
		res+= " "+arg+"\r\n";
	else
		res+="\r\n";
	return(res);
}

void	Server::hexchat_msg(int fd_sender, int fd_recepter, std::string msg)
{
	Client &recepter = _clientTab[fd_recepter];

	SendToClient(fd_recepter, nickFormatMsg(fd_sender)+"PRIVMSG "+recepter.getNickname()+" :"+msg+"\r\n");
}

//MY hexchatChannelMsg
// void	Server::hexchat_channel_msg(int senderfd, std::string channel_name, std::string msg)
// {
// 	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
// 	if (it == channel_list.end())
// 		return;

// 	std::set<int>::iterator itc = it->second.members.begin();

// 	std::string code = channelFormatMsg(senderfd, "PRIVMSG", channel_name);
// 	while (itc != it->second.members.end())
// 	{
// 		if (*itc != senderfd)
// 			SendToClient(*itc, code+" :"+msg+"\r\n");
// 		++itc;
// 	}
// }


void	Server::hexchat_channel_msg(int senderfd, std::string channel_name, std::string msg)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();


	std::string code = channelFormatMsg(senderfd, "PRIVMSG", channel_name);

	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendToClient(*itc, code+" :"+msg+"\r\n");
		++itc;
	}
}

void	Server::hexchat_sendToChannel(int senderfd, std::string channel_name, std::string key, std::string msg)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();

	std::string code = channelFormatMsg(senderfd, key, channel_name);
	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendToClient(*itc, code+" :"+msg+"\r\n");
		++itc;
	}
}

void	Server::hexchat_channel_join(int senderfd, std::string channel_name)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();

	std::string code = channelFormatMsg(senderfd, "JOIN", channel_name);
	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendToClient(*itc, code+"\r\n");
		++itc;
	}
}

void Server::create_channel_reply(int fd, std::string channel_name)
{
	std::string topic = channel_list[channel_name].topic;

	SendToClient(fd, channelFormatMsg(fd, "JOIN", channel_name)+"\r\n");
	hexchat_channel_join(fd, channel_name);
	replyIRC(fd, RPL_NOTOPIC, "#"+channel_name, RPL_NOTOPIC_MSG);
	replyIRC(fd, RPL_NAMREPLY, "= #"+channel_name, ":"+getChannelMembers(channel_name)+"\r\n");
	replyIRC(fd, RPL_ENDOFNAMES, "#"+channel_name, RPL_ENDOFNAMES_MSG);
	replyIRC(fd, RPL_CHANNELMODEIS, "#"+channel_name, getModeChannel(channel_name)+"\r\n");
	// replyIRC(fd, RPL_WHOREPLY, "#"+channel_name+" "+_clientTab[fd].getUsername()+" localhost ircserver "+_clientTab[fd].getNickname()+" H@",":0 "+_clientTab[fd].getUsername()+"\r\n");
	// replyIRC(fd, RPL_ENDOFWHO, "#"+channel_name, RPL_ENDOFWHO_MSG);
}

void Server::join_channel_reply(int fd, std::string channel_name)
{
	std::string topic = channel_list[channel_name].topic;

	SendToClient(fd, channelFormatMsg(fd, "JOIN", channel_name)+"\r\n");
	hexchat_channel_join(fd, channel_name);
	if(topic != ":No topic is set")
		replyIRC(fd, 332, "#"+channel_name, topic+"\r\n");
	else
		replyIRC(fd, RPL_NOTOPIC, "#"+channel_name, RPL_NOTOPIC_MSG);

	replyIRC(fd, RPL_NAMREPLY, "= #"+channel_name, ":"+getChannelMembers(channel_name)+"\r\n");
	replyIRC(fd, RPL_ENDOFNAMES, "#"+channel_name, RPL_ENDOFNAMES_MSG);
	replyIRC(fd, RPL_CHANNELMODEIS, "#"+channel_name, getModeChannel(channel_name)+"\r\n");
	// replyIRC(fd, RPL_WHOREPLY, "#"+channel_name+" "+_clientTab[fd].getUsername()+" localhost ircserver "+_clientTab[fd].getNickname()+" H@",":0 "+_clientTab[fd].getUsername()+"\r\n");
	// replyIRC(fd, RPL_ENDOFWHO, "#"+channel_name, RPL_ENDOFWHO_MSG);
}

// void	Server::replyMessage(int fd, int seq, Client client, std::string channel)
// {
// 	std::string msg;

// 	if(seq == 001)
// 		msg = "Welcome to the Internet Relay Network "+client.getNickname()+"!"+client.getUsername()+"@ircserver\r\n";
// 	else if(seq == 002)
// 		msg = "Your host is ircserver, running version 1.0\r\n";
// 	else if (seq == 331)
// 		msg = ":ircserver 331 "+client.getNickname()+" #"+channel+" :no topic is set\r\n";
// 	else if (seq == 332)
// 		msg = ":ircserver 332 "+client.getNickname()+" #"+channel+" :"+channel_list[channel].topic+"\r\n";
// 	else if(seq == 353)
// 		msg =  ":ircserver 353 "+client.getNickname()+" = #"+channel+" :"+getChannelMembers(channel)+"\r\n";
// 	else if (seq == 366)
// 		msg = ":ircserver 366 "+client.getNickname()+" #"+channel+" :End of /NAMES list.\r\n";
// 	else if(475)
// 		msg = ":ircserver 475 "+client.getNickname()+" #"+channel+" :Cannot join channel (+k) - bad key\r\n";
// 	else if(seq == 473)
// 		msg = ":ircserver 473 "+client.getNickname()+" #"+channel+" :Cannot join channel (+i)\r\n";
// 	else if(433)
// 		msg = "ircserver 433 "+client.getNickname()+" "+channel+" :Nickname is already in use\r\n";
// 	else if(432)
// 		msg = "ircserver 432 "+client.getNickname()+" "+channel+" :Erroneous nickname\r\n";
// 	SendToClient(fd, msg);
// }

bool	Server::replyIRC(int fd, int num,std::string param, std::string msg)
{
	std::string res = ":ircserver "+toString(num)+" "+_clientTab[fd].getNickname()+" "+param+" "+msg;
	SendToClient(fd, res);
	return false;
}

void	Server::hexchat_channel_kick(int senderfd, std::string channel_name, std::string target_name, std::string reason)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	Client &sender = _clientTab[senderfd];

	std::string code = ":"+sender.getNickname()+"!"+sender.getUsername()+"@ircserver KICK #"+channel_name+" "+target_name;

	while (itc != it->second.members.end())
	{
		SendToClient(*itc, code+" :"+reason+"\r\n");
		++itc;
	}
}