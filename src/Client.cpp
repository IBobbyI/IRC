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
    return (_userName);
}

std::string Client::getNickname()
{
    return (_nickName);
}

int Client::getState()
{
    return (_state);
}

void Client::setState(int state)
{
    _state = state;
}

void Client::setUsername()
{
    _userName = readInput(_clientFd);
    if(_userName.empty())
        return;
    std::string message = "Welcome "+_userName;
    this->setState(INPUT_COMPLETE);
    send(_clientFd, message.c_str(), message.size(), 0);
    write_msg("ok, done.");
}

void Client::printAnnonce()
{
    std::string message = "Hello, welcome to here.\n\n";
    send(_clientFd, message.c_str(), sizeof(message), 0);
    message.clear();
    message = "Enter your username: \n> ";
    send(_clientFd, message.c_str(), sizeof(message), 0);
    message.clear();
}

