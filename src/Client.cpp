#include "Client.hpp"

Client::Client(int idx, int clientFd): _clientFd(clientFd), _idx(idx)
{
    _operator = false;
    _state = WAITING_INPUT;
}

Client::~Client()
{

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

void Client::setChannel(std::string channel)
{
    _channel = channel;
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
    if(!line.empty() && _state != WAITING_INPUT)
        std::cout << _userName <<": " << line << std::endl;
    return(line);
}

void Client::joinChannel(std::string channel)
{
    _channel = channel;
}

void Client::leaveChannel(std::string channel)
{
    if(channel == _channel)
        _channel = "";
}
