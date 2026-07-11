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

void	Server::hexchat_msg(int fd_sender, int fd_recepter, std::string msg)
{
	Client &sender = _clientTab[fd_sender];
	Client &recepter = _clientTab[fd_recepter];

	SendToClient(fd_recepter, ":"+sender.getNickname()+"!"+sender.getUsername()+"@ircserver PRIVMSG "+recepter.getNickname()+" :"+msg);
}

void	Server::hexchat_channel_msg(int senderfd, std::string channel_name, std::string msg)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	Client &sender = _clientTab[senderfd];


	std::string code = ":"+sender.getNickname()+"!"+sender.getUsername()+"@ircserver PRIVMSG #"+channel_name;

	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendToClient(*itc, code+" :"+msg+"\r\n");
		++itc;
	}
}

void	Server::hexchat_channel_join(int senderfd, std::string channel_name, std::string msg)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	Client &sender = _clientTab[senderfd];


	std::string code = ":"+sender.getNickname()+"!"+sender.getUsername()+"@ircserver JOIN #"+channel_name;

	while (itc != it->second.members.end())
	{
		if (*itc != senderfd)
			SendToClient(*itc, code+" :"+msg+"\r\n");
		++itc;
	}
}


std::string Server::create_channel_reply(int fd, std::string channel_name, Client client)
{
	std::string message;

	message = ":"+client.getNickname()+"!"+client.getUsername()+"@ircserver JOIN #"+channel_name+"\r\n";
	SendToClient(fd, message);
	if(channel_list[channel_name].topic == "No topic is set")
		replyMessage(fd, 331, client, channel_name);
	else
		replyMessage(fd, 332, client, channel_name);
	replyMessage(fd, 353, client, channel_name);
	replyMessage(fd, 366, client, channel_name);
	return(message);
}

void Server::join_channel_reply(int fd, std::string channel_name, Client client)
{
	std::string message;

	message = create_channel_reply(fd, channel_name, client);
	hexchat_channel_join(fd, channel_name, message);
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

void	Server::hexchat_channel_part(int fd, std::string channel_name, std::string reason)
{
	std::map<std::string, channel>::iterator it = channel_list.find(channel_name);
	if (it == channel_list.end())
		return;
	std::set<int>::iterator itc = it->second.members.begin();
	Client &leaver = _clientTab[fd];
	std::string code = ":"+leaver.getNickname()+"!"+leaver.getUsername()+"@ircserver PART #"+channel_name+" :"+reason+"\r\n";

	while (itc != it->second.members.end())
	{
		SendToClient(*itc, code);
		itc++;
	}
}