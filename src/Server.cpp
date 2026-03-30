#include "Server.hpp"

Server::Server(int port)
{
    _port = port;
    _idxFd = 1;
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    this->addFds(this->getFd());
    // pollfd server;
    // server.fd = this->getFd();
    // server.events = POLLIN;
    // server.revents = 0;
    // _fds.push_back(server);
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

Client Server::getClient(int i)
{
    return(_clientTab[i]);
}

void Server::addFds(int fd)
{
    pollfd fds;
    fds.fd = fd;
    fds.events = POLLIN;
    fds.revents = 0;
    _fds.push_back(fds);
}

void Server::addClient(int x, int fd)
{
    Client client(x, fd);
    _clientTab.push_back(client);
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
    fcntl(clientFd, F_SETFL, O_NONBLOCK);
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
    this->addFds(clientFd);
    this->addClient(_idxFd, clientFd);
    _clientTab[_idxFd-1].printAnnonce();
    _idxFd++;
}

// std::string Server::getInput(int x)
// {
//     std::string input;
//     Client& client = this->getClient(x - 1);
//     write_msg("Client state is " + std::to_string(_clientTab[x - 1].getState()));
//     if (client.getState() == INPUT_COMPLETE)
//         input = readInput(_fds[x].fd);
//     else
//         client.setUsername();
//     return(input);
// }


std::string Server::getInput(int x)
{
    std::string input;
    write_msg("Client state is " + std::to_string(_clientTab[x - 1].getState()));
    if (_clientTab[x - 1].getState() == INPUT_COMPLETE)
        input = readInput(_fds[x].fd);
    else
        _clientTab[x - 1].setUsername();
    return(input);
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
                this->getInput(x);
                // if (input.empty()){
                //     this->disconnectClient(x);
                //     x--;}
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



// void Server::monitor()
// {
//     while(1)
//     {
//         poll(_fds.data(), _idxFd, 1000);
//         if (_idxFd >= MAX_CLIENTS)
//             write_msg("Too many client connected!");
//         if(_fds[0].revents & POLLIN && _idxFd < MAX_CLIENTS)
//         {
//             write_msg("New connection to server !");
//             this->connectClient();
//         }
//         for (int x = 1; x < _idxFd; x++)
//         {
//             if(_fds[x].revents & POLLIN)
//             {
//                 std::string input = readInput(_fds[x].fd);
//                 if (input.empty()){
//                     this->disconnectClient(x);
//                     x--;}
//             }
//             if(_fds[x].revents & POLLHUP)
//             {
//                 this->disconnectClient(x);
//                 x--;
//             }
//         }
//         write_msg("coucou");
//     } 
    
// }



// void Server::monitor(int max)
// {
//     while(1)
//     {
//         poll(_fds, _idxFd, -1);
//         if (_idxFd >= max)
//             write_msg("Too many client connected!");
//         if(_fds[0].revents & POLLIN && _idxFd < max - 1)
//         {
//             int clientFd = this->acceptClient();
//             _fds[_idxFd].fd = clientFd;
//             _fds[_idxFd].events = POLLIN;
//             Client client(_idxFd - 1, clientFd);
//             // _clientTab.insert(_idxFd, client);
//             _clientTab.push_back(client);
//             client.setUsername();
//             write_msg("New connection to server !");
//             for(Client _clientTab:_clientTab)
//                 std::cout << "id is " << _clientTab.getIdx() << std::endl;
//             _idxFd++;
//         }
//         for (int x = 1; x < _idxFd; x++)
//         {
//             if(_fds[x].revents & POLLIN)
//             {
//                 std::string input = readInput(_fds[x].fd);
//                 if (input.empty()){
//                     this->disconnectClient(x);
//                     x--;}
//             }
//             if(_fds[x].revents & POLLHUP)
//             {
//                 this->disconnectClient(x);
//                 x--;
//             }
//         }
//     }
// }



// void Server::monitor(int max)
// {
//     while(1)
//     {
//         poll(_fds, _idxFd, -1);
//         if (_idxFd >= max)
//             write_msg("Too many client connected!");
//         if(_fds[0].revents & POLLIN && _idxFd < max - 1)
//         {
//             int clientFd = this->acceptClient();
//             _fds[_idxFd].fd = clientFd;
//             _fds[_idxFd].events = POLLIN;
//             Client client(_idxFd, clientFd);
//             client.connect();
//             write_msg("New connection to server !");
//             _idxFd++;
//         }
//         for (int x = 1; x < _idxFd; x++)
//         {
//             if(_fds[x].revents & POLLIN)
//             {
//                 std::string input = readInput(_fds[x].fd);
//                 if (input.empty()){
//                     this->disconnectClient(x);
//                     x--;}
//             }
//             if(_fds[x].revents & POLLHUP)
//             {
//                 this->disconnectClient(x);
//                 x--;
//             }
//         }
//     }
// }










