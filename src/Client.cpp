#include "../inc/Client.hpp"

Client::Client(int idx, int clientFd): _idx(idx), _clientFd(clientFd)
{
    // _idx = idx;
    // _clientFd = clientFd;
    _operator = false;
}

Client::~Client()
{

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

void Client::setUsername()
{
    std::string message = "Hello, welcome to here.\n\n";
    send(_clientFd, message.c_str(), sizeof(message), 0);
    message.clear();
    message = "Enter your username: \n> ";
    send(_clientFd, message.c_str(), sizeof(message), 0);
    message.clear();
    _userName = readInput(_clientFd);
    message = "Welcome "+_userName;
    send(_clientFd, message.c_str(), sizeof(message), 0);
    write_msg("ok, done.");
}

