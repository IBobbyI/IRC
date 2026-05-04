#include "Client.hpp"

Client::Client()
{
	_idx = -1;
	_clientFd = -1;
	_wantsAnsi = true;
}

Client::Client(int idx, int clientFd)
{
	_idx = idx;
	_clientFd = clientFd;
	_wantsAnsi = true;
}

Client::~Client()
{

}

int	Client::getFd()
{
	return (_clientFd);
}

int	Client::getIdx()
{
	return (_idx);
}

std::string	Client::getUsername()
{
	return (_userName);
}

std::string	Client::getNickname()
{
	std::string	temp = _nickName;
	while (!temp.empty() && (temp[temp.size() - 1] == '\n' || temp[temp.size() - 1] == '\r'))
		temp.erase(temp.size() - 1);
	return (temp);
}

void	Client::setNickname(std::string name)
{
	_nickName = name;
}

void	Client::SendToSelf(std::string message)
{
	send(this->_clientFd, message.c_str(), message.size(), 0);
}

bool	Client::isEmpty(std::string str)
{
	size_t	i = 0;

	while (i < str.size())
	{
		if (str[i] != ' ' && str[i] != '\n' && str[i] != '\r')
			return (false);
		i++;
	}
	return (true);
}

void	Client::setUsername()
{
	// std::string message = "Hello, welcome to here.\n\n";
	// send(_clientFd, message.c_str(), sizeof(message), 0);
	// message.clear();
	// message = "Enter your username: \n> ";
	// send(_clientFd, message.c_str(), sizeof(message), 0);
	// message.clear();
	// _userName = readInput(_clientFd);
	// // Users can't have the same username
	// _nickName = _userName;
	// message = "Welcome " + _userName + " \n";
	// send(_clientFd, message.c_str(), sizeof(message), 0);

	std::string	message = "Hello, welcome there.\n\n";
	SendToSelf(message);

	message = "Enter your username !\n   >";
	SendToSelf(message);
	// Users can't have the same username ?
	_userName = readInput(_clientFd);

	message = "\nGreat !\nYou can now enter a nickname, leave a blank if you don't want to !\n   >";
	SendToSelf(message);
	_nickName = readInput(_clientFd);
	if (isEmpty(_nickName))
		_nickName = _userName;

	message = "Welcome " + _nickName + " \n\n";
	SendToSelf(message);
}

void	Client::appendOut(const std::string &s)
{
	_outBuffer.append(s);
}

bool	Client::hasOutgoing() const
{
	return !_outBuffer.empty();
}

std::string	&Client::getOutBuffer()
{
	return _outBuffer;
}

void	Client::consumeOut(size_t n)
{
	if (n >= _outBuffer.size())
		_outBuffer.clear();
	else
		_outBuffer.erase(0, n);
}

void Client::setWantsAnsi(bool enable)
{
	_wantsAnsi = enable;
}

bool Client::wantsAnsi() const
{
	return _wantsAnsi;
}
