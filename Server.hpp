#ifndef SERVER_HPP
#define SERVER_HPP

// #include <sys/socket.h> //socket()
// #include <netdb.h> //protoent -> getprotbyname();
// #include <netinet/in.h> //sockadrr_in
// #include <arpa/inet.h>  //hton
// #include <poll.h>

// #include "Utils.hpp"
#include "Client.hpp"

#define MAX_CLIENTS 100

class Server{
public:
    Server(int port);
    ~Server();
    // Server(Server& old);
    // Server& operator=(Server& old);

    void bindSocket();
    int acceptClient();
    void connectClient();
    void disconnectClient(int x);
    void monitor();

    int getPort();
    int getFd();

private:
    int _port; 
    int _serverFd;
    int _idxFd;
    // struct pollfd _fds[5];
    std::vector<pollfd> _fds;
    std::vector<Client> _clientTab;
    // Client tabClient[];
    // struct sockaddr_in _addr;
};

#endif