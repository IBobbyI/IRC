#include "Server.hpp"

void	Server::newChannel(std::string name, int fd)
{
	channel	ch;

	ch.name = name;
	ch.topic = "";
	ch.key = "";
	ch.inv_only = false;
	ch.topic_command = true;
	ch.has_key = false;
	ch.has_limit = false;
	ch.user_limit = 0;
	ch.members.insert(fd);
	ch.operators.insert(fd);

	channel_list[name] = ch;
}

int	Server::isClient(std::string& name)
{
	std::map<int, Client>::iterator it = _clientTab.begin();
	while(it != _clientTab.end())
	{
		if (it->second.getNickname() == name)
			return (it->first);
		it++;
	}
	return (-1);
}

bool	Server::isOperator(std::string &channel_name, int fd)
{
	std::set<int>::iterator it = channel_list[channel_name].operators.begin();

	while (it != channel_list[channel_name].operators.end())
	{
		if (*it == fd)
			return (true);
		it++;
	}
	return (false);
}

bool	Server::isMember(std::string &channel_name, int fd)
{
	std::set<int>::iterator it = channel_list[channel_name].members.begin();

	while (it != channel_list[channel_name].members.end())
	{
		if (*it == fd)
			return (true);
		it++;
	}
	return (false);
}

bool	Server::isInvited(std::string &channel_name, int fd)
{
	std::set<int>::iterator it = channel_list[channel_name].invite_list.begin();

	while (it != channel_list[channel_name].invite_list.end())
	{
		if (*it == fd)
			return (true);
		it++;
	}
	return (false);
}

void	Server::SendListChannel(int fd)
{
	std::string	message = "Channel list: -------------\r\n";
	std::map<std::string, channel>::iterator it = channel_list.begin();
	SendFormattedToClient(fd, MT_INFO, "", "", "Channel list: -------------", "");

	while(it != channel_list.end())
	{
		message = "- " + it->first;
		SendFormattedToClient(fd, MT_INFO, "", "", message, "");
		it++;
	}
}

std::string Server::getChannelMembers(std::string channel_name)
{
	std::set<int>::iterator it = channel_list[channel_name].members.begin();
	std::string list;
	std::string name;

	while (it != channel_list[channel_name].members.end())
	{
		name = _clientTab[*it].getNickname();
		if(isOperator(channel_name,_clientTab[*it].getFd()))
			list.append("@");
		list.append(name);
		it++;
		if (it != channel_list[channel_name].members.end())
			list.append(" ");
	}
	return (list);
}

std::string Server::getChannelOperators(std::string channel_name)
{
	std::set<int>::iterator it = channel_list[channel_name].operators.begin();
	std::string list;
	std::string name;

	while (it != channel_list[channel_name].operators.end())
	{
		name = _clientTab[*it].getNickname();
		list.append(name);
		it++;
		if (it != channel_list[channel_name].operators.end())
			list.append(", ");
	}
	return (list);
}

std::string Server::getChannelInvited(std::string channel_name)
{
	std::set<int>::iterator it = channel_list[channel_name].invite_list.begin();
	std::string list;
	std::string name;

	while (it != channel_list[channel_name].invite_list.end())
	{
		name = _clientTab[*it].getNickname();
		list.append(name);
		it++;
		if (it != channel_list[channel_name].members.end())
			list.append(", ");
	}
	return (list);
}

std::string Server::getChannelInfo(std::string name)
{
	std::string members = getChannelMembers(name);
	std::stringstream	sm;
	sm << channel_list[name].members.size();
	std::string n_member = sm.str();

	std::string operators = getChannelOperators(name);
	std::stringstream	so;
	so << channel_list[name].operators.size();
	std::string n_op = so.str();

	std::string invited = getChannelInvited(name);
	std::stringstream	si;
	si << channel_list[name].invite_list.size();
	std::string n_inv = si.str();

	std::string message = name + " have " + n_member + " members, " + n_op + " operators and " + n_inv + " invited client.\nMembers: " + members + "\nOperators: " + operators + "\nInvited client: " + invited + "\r\n";

	///////////////
	std::string msg;
	if(channel_list[name].inv_only)
		msg = "Invite only: Yes\r\n";
	else
		msg = "Invite only: No\r\n";
	message = message + msg;

	if(channel_list[name].has_limit)
	{
		std::stringstream ss;
		ss << channel_list[name].user_limit;
		msg = "Limits: "+ss.str()+"\r\n";
	}
	else
		msg = "Limits: None\r\n";
	message = message + msg;

	if(channel_list[name].has_key)
		msg = "Password: Yes\r\n";
	else
		msg = "Password: No\r\n";
	message = message + msg;

	if(channel_list[name].topic_command)
		msg = "Topic protected: Yes\r\n";
	else
		msg = "Topic protected: No\r\n";
	message = message + msg;
	/////////////////////////

	return (message);
}

void Server::removeClientFromAllChannel(int fd)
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

bool Server::removeClientFromChannel(int fd, std::string channel_name)
{
	std::string client_name = _clientTab[fd].getNickname();

	if(channel_list.find(channel_name) == channel_list.end())
		return(replyIRC(fd, ERR_NOSUCHCHANNEL, "#"+channel_name, ERR_NOSUCHCHANNEL_MSG));
	if(isMember(channel_name, fd) == false)
		return(replyIRC(fd, ERR_USERNOTINCHANNEL, client_name, ERR_USERNOTINCHANNEL_MSG));
	if(isClient(client_name) == -1)
		return(replyIRC(fd, ERR_NOSUCHNICK, client_name, ERR_NOSUCHNICK_MSG));
		
	channel_list[channel_name].members.erase(fd);
	if(isOperator(channel_name, fd))
		channel_list[channel_name].operators.erase(fd);
	if (isInvited(channel_name, fd))
			channel_list[channel_name].invite_list.erase(fd);
	return(true);
}

void Server::check_empty_channel(int fd)
{
	(void)fd;
	std::map<std::string, channel>::iterator it= channel_list.begin();

	while (it != channel_list.end())
	{
    	std::map<std::string, channel>::iterator current = it;
    	++it;

    	if (current->second.members.empty())
    	{
       		// SendToClient(fd,"Channel '" +current->first+ "' is now empty and is removed from server channel.\r\n");
        	channel_list.erase(current);
    	}
	}
}

