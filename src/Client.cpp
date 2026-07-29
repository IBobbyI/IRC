#include "Client.hpp"

Client::Client()
{
	_idx = -1;
	_clientFd = -1;
	_wantsAnsi = true;
	_acces = PASS_;
	_currentInput = EMPTY;
	_nickName = "*";
}

Client::Client(int idx, int clientFd)
{
	_idx = idx;
	_clientFd = clientFd;
	_wantsAnsi = true;
	_acces = PASS_;
	_currentInput = EMPTY;
}

Client::~Client()
{
}

std::string Client::mygetInBuffer(){return _inBuffer;}
std::string Client::mygetOutBuffer(){return _outBuffer;}
void Client::mysetInBuffer(std::string str){_inBuffer=_inBuffer.append(str);}
void Client::mysetOutBuffer(std::string str){_outBuffer=(str);}


bool Client::getAnsi()
{
	return(_wantsAnsi);
}


Client::LEVEL Client::getAcces()
{
	return(_acces);
}

int	Client::getFd()
{
	return (_clientFd);
}

int	Client::getIdx()
{
	return (_idx);
}

std::string	Client::getPass()
{
	return (_pass);
}

void	Client::setPass(std::string pass)
{
	_pass = pass;
}

std::string	Client::getUsername()
{
	return (_userName);
}

Client::INPUT Client::getCurrentInput()
{
	return(_currentInput);
}

std::string Client::getPrintableUsername()
{
	if (this->_userName.size() <= 9)
		return (_userName);
	std::string truncName = "";
	int i = 0;

	while (i < 8)
	{
		truncName += _userName[i];
		i++;
	}
	truncName += ".";
	return (truncName);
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

void Client::setCurrentInput(Client::INPUT currentInput)
{
    _currentInput = currentInput;
}

void	Client::appendInput(const std::string &s)
{
	_inBuffer.append(s);
}

bool	Client::hasInput() const
{
	return (!_inBuffer.empty());
}

std::string	&Client::getInputBuffer()
{
	return (_inBuffer);
}

void	Client::consumeInput(size_t n)
{
	if (n >= _inBuffer.size())
		_inBuffer.clear();
	else
		_inBuffer.erase(0, n);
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

bool	Client::checkNickname(std::string nick)
{
	if (nick.size() > 9)
		return (false);

	std::string authorizedChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-[]\\^{}_";
	std::string startWith = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

	if (startWith.find(nick[0]) == std::string::npos)
		return (false);

	size_t  i = 1;

	while (i < nick.size())
	{
		if (authorizedChars.find(nick[i]) == std::string::npos)
			return (false);
		i++;
	}
	return (true);
}

bool	Client::checkUsername(std::string user)
{
	std::string authorizedChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-[]\\^{}_";
	std::string startWith = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

	if (startWith.find(user[0]) == std::string::npos)
		return (false);

	size_t  i = 1;

	while (i < user.size())
	{
		if (authorizedChars.find(user[i]) == std::string::npos)
			return (false);
		i++;
	}
	return (true);
}

bool	Client::checkPass(std::string origin, std::string pass)
{
	if (origin != pass)
		return (false);
	return (true);
}

void	Client::setUsername(std::string origin)
{
	_userName = origin;
}

void	Client::connexionMessage()
{

	// SendToSelf(":: Accessing the server ::\r\n\n");
	SendToSelf("use '/PASS' to enter password.\r\n >");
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

void	Client::setWantsAnsi(bool enable)
{
	_wantsAnsi = enable;
}

bool	Client::wantsAnsi() const
{
	return (_wantsAnsi);
}

void Client::setAcces(LEVEL level)
{
	_acces= level;
}
