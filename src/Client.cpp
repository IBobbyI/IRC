#include "Client.hpp"

Client::Client()
{
	_idx = -1;
	_clientFd = -1;
	_wantsAnsi = true;
	_wantsPass = true;
    _acces = PASS_;
	_currentInput = EMPTY;

}

Client::Client(int idx, int clientFd)
{
	_idx = idx;
	_clientFd = clientFd;
	_wantsAnsi = true;
	_wantsPass = true;
    _acces = PASS_;
	_currentInput = EMPTY;
}

Client::~Client()
{
}

bool Client::getAnsi()
{
    return(_wantsAnsi);
}

bool Client::getPass()
{
    return(_wantsPass);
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

bool    Client::checkNickname(std::string nick)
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

bool    Client::checkUsername(std::string user)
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

bool    Client::checkPass(std::string origin, std::string pass)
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

    SendToSelf(":: Accessing the server ::\r\n\n");
    SendToSelf("To fully connect use 'PASS' to enter password.\r\n >");


	// Users can't have the same username
    // Users can't have the same nickname
    // Add password verification first
    // Username trunc at 9 char when printed.
    // Nickname max 9 characters
    // std::string                authorizedChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-[]\\^{}_";
    // std::string                startWith = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

	// std::string message = "Hello, welcome there.\n\n";
    // SendToSelf(message);

    // message = "Enter the server passord's !\n   >";
    // SendToSelf(message);
    // (void)origin;
    // if(getAcces() == PASS)
    // {
    //     SendToSelf("Enter the server passord's !\n>>");
    // }
    // std::string pass = readInput(_clientFd);
    // if (!checkPass(origin, pass))
    // {
    //     message = "Wrong passord, bye bye !\n";
    //     SendToSelf(message);
    //     // NEED TO DISCONNECT THE CLIENT PROPERLY
    // }

    // message = "Enter your username !\n   >";
    // SendToSelf(message);
    // _userName = readInput(_clientFd);   
    // if (!checkUsername(_userName))
    // {
    //     message = "Invalid character in username, bye bye !\n";
    //     SendToSelf(message);
    //     // NEED TO DISCONNECT THE CLIENT PROPERLY
    // }

    // message = "\nGreat !\nYou can now enter a nickname (max 9 characters)\n   >";
    // SendToSelf(message);
    // _nickName = readInput(_clientFd);
    // if (!checkNickname(_nickName))
    // {
    //     message = "Invalid nickname, bye bye !\n";
    //     SendToSelf(message);
    //     // NEED TO DISCONNECT THE CLIENT PROPERLY
    // }

    // message = "Welcome " + _nickName + " \n\n";
    // SendToSelf(message);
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

void Client::setWantsPass(bool enable)
{
	_wantsPass = enable;
}

bool Client::wantsAnsi() const
{
	return _wantsAnsi;
}

void Client::setAcces(LEVEL level)
{
    _acces= level;
}
