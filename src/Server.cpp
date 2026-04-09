#include "../inc/Server.hpp"

Server::Server(int port)
{
    _port = port;
    _idxFd = 1;
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);

    struct pollfd server_fd;
    server_fd.fd = _serverFd;
    server_fd.events = POLLIN;
    server_fd.revents = 0;
    _fds.push_back(server_fd);
    // _fds.push_back({this->getFd(), POLLIN, 0});
}

Server::~Server()
{  
    close(_serverFd);
    // free(pollfd);
}

int Server::getPort()
{
    return(_port);
}

int Server::getFd()
{
    return(_serverFd);
}

void Server::bindSocket()
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
        error_msg("Server connexion Failed.");
    write_msg("Server connexion succesfull !");
    listen(_serverFd, MAX_CLIENTS);
}

int Server::acceptClient()
{
    struct sockaddr_in  clienAddr;
    unsigned int        clienLen;
    
    int clientFd = accept(_serverFd, (struct sockaddr *)&clienAddr, &clienLen);
    if ( clientFd < 0)
        error_msg("Failled to accept client.");
    write_msg("Client accepted !");
    return clientFd;
}

void Server::disconnectClient(int x)
{
    close(_fds[x].fd);
    _fds[x] = _fds.back();
    _fds.pop_back();
    _clientTab.erase(_clientTab.begin() + x - 1);
    write_msg("Client disconnected.");
    _idxFd--;
}

void Server::connectClient()
{
    int clientFd = this->acceptClient();

    struct pollfd client_fd;
    client_fd.fd = clientFd;
    client_fd.events = POLLIN;
    client_fd.revents = 0;
    _fds.push_back(client_fd);

    Client n(_idxFd, clientFd);
    _clientTab[clientFd] = n;

    // Client cl(_idxFd, clientFd);
    // _clientTab.push_back(cl);
    _clientTab[_idxFd-1].setUsername();
    _idxFd++;
}


void Server::monitor()
{
    while(1)
    {
        poll(_fds.data(), _idxFd, 1000);
        if (_idxFd >= MAX_CLIENTS)
            write_msg("Too many client connected!");
        if(_fds[0].revents & POLLIN && _idxFd < MAX_CLIENTS)
        {
            write_msg("New connection to server !");
            this->connectClient();
        }
        for (int x = 1; x < _idxFd; x++)
        {
            if(_fds[x].revents & POLLIN)
            {
                std::string input = readInput(_fds[x].fd);
                if (input.empty()){
                    this->disconnectClient(x);
                    x--;}
            }
            if(_fds[x].revents & POLLHUP)
            {
                this->disconnectClient(x);
                x--;
            }
        }
        write_msg("coucou");
    } 
}
