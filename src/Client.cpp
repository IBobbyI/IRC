#include "Client.hpp"

<<<<<<< HEAD
Client::Client(int idx, int clientFd): _clientFd(clientFd), _idx(idx)
{
    _operator = false;
    _state = WAITING_INPUT;
=======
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
>>>>>>> Stables
}

Client::~Client()
{
<<<<<<< HEAD

    // for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
    //     delete it->second; 
    // _channels.clear();
}

Client& Client::operator=(const Client& old)
{
    if (this != &old)
    {
    _clientFd= old._clientFd;
    _idx = old._idx;
    _operator = old._operator;
    _state = old._state;}
    return(*this);
}

Client::Client(const Client& old)
{
    _clientFd= old._clientFd;
    _idx = old._idx;
    _operator = old._operator;
    _state = old._state;
}

int Client::getFd()
{
    return (_clientFd);
}

int Client::getIdx()
{
    return (_idx);
}

std::string Client::getUsername()
{
    return (this->_userName);
}

std::string Client::getNickname()
{
    return (this->_nickName);
}

int Client::getState()
{
    return (_state);
}

bool Client::isOperator()
{
    return(_operator);
}

void Client::setState(int state)
{
    this->_state = state;
}

void Client::setNickname(std::string nickname)
{
    _nickName= nickname;
}

void Client::addChannel(std::string channel)
{
    _channels.push_back(channel);
}

void Client::setOperator(bool op)
{
    _operator = op;
}

void Client::writeOnClient(std::string msg)
{
    send(_clientFd, msg.c_str(), msg.size(), 0);
}

void Client::askUsername()
{
    writeOnClient("Successfully connected to server!\n");
    writeOnClient("Enter your username:\n >");
    setState(WAITING_INPUT);
}

void Client::setUsername(std::string input)
{
    this->_userName = input;
    writeOnClient("Welcome "+_userName+"\n");
    setState(INPUT_COMPLETE);
}

std::string Client::getLine()
{
    std::string line;
    size_t pos;

    if ((pos = _msg.find('\n')) != std::string::npos)
    {
        line = _msg.substr(0, pos);
        _msg.erase(0, pos + 1);
    }
    return (line);
}

//send input to server
std::string Client::readInput()
{
    char buffer[BUFFER_SIZE];

    int n = recv(_clientFd, buffer, sizeof(buffer), 0);
    if (n == 0)
        return "(null)";
    if (n < 0 )
    {
        if (errno != EAGAIN && errno != EWOULDBLOCK)
        {
            write_msg("Error detected while reading for input!");
            return "";
        }
        return "(null)";
    }
    _msg.append(buffer, n);
    std::string line = getLine();
    if(!line.empty() && _state != WAITING_INPUT && _channels.empty())
        std::cout <<"[Server] " << _userName <<": " << line << std::endl;
    return(line);
}

void Client::joinChannel(std::string channel)
{
    // _channels = channel;
    (void)channel;
}

void Client::leaveChannel(std::string channel)
{
    (void)channel;
    // if(channel == _channels)
    //     writeOnClient("Leaving "+channel);
=======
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
	// Users can't have the same username
    // Users can't have the same nickname
    // Add password verification first
    // Username trunc at 9 char when printed.
    // Nickname max 9 characters
    // std::string                authorizedChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-[]\\^{}_";
    // std::string                startWith = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

	std::string message = "Hello, welcome there.\n\n";
    SendToSelf(message);

    message = "Enter the server passord's !\n   >";
    SendToSelf(message);
    std::string pass = readInput(_clientFd);
    if (!checkPass(origin, pass))
    {
        message = "Wrong passord, bye bye !\n";
        SendToSelf(message);
        // NEED TO DISCONNECT THE CLIENT PROPERLY
    }

    message = "Enter your username !\n   >";
    SendToSelf(message);
    _userName = readInput(_clientFd);   
    if (!checkUsername(_userName))
    {
        message = "Invalid character in username, bye bye !\n";
        SendToSelf(message);
        // NEED TO DISCONNECT THE CLIENT PROPERLY
    }

    message = "\nGreat !\nYou can now enter a nickname (max 9 characters)\n   >";
    SendToSelf(message);
    _nickName = readInput(_clientFd);
    if (!checkNickname(_nickName))
    {
        message = "Invalid nickname, bye bye !\n";
        SendToSelf(message);
        // NEED TO DISCONNECT THE CLIENT PROPERLY
    }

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
>>>>>>> Stables
}
