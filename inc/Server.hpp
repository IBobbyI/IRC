#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"
#include <fcntl.h>

#define MAX_CLIENTS 100

class Server{
public:
    Server(int port);
    ~Server();

    void bindSocket();
    int acceptClient();
    void connectClient();
    void disconnectClient(int x);
    void monitor();
    void addFds(int fd);
    void addClient(int x, int fd);
    std::string getInput(int x);

    int getPort();
    int getFd();
    Client* getClient(int i);

private:
    int _port; 
    int _serverFd;
    int _idxFd;
    int _idxClient;
    std::vector<pollfd> _fds;
    std::vector<Client*> _clientTab; //stock pointer rather than obj to avoid memory moves.
};

#endif