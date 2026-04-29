#ifndef SERVER_HPP
#define SERVER_HPP

#include <fcntl.h>
#include <map>
#include "Client.hpp"
#include "Channel.hpp"

#define MAX_CLIENTS 100

class Server{
public:
    Server(int port);
    ~Server();

    int getPort();
    int getFd();
    Client* getClient(int i);
    void bindSocket();

    void addFds(int fd);
    void addClient(int x, int fd);
    int acceptClient();
    void connectClient();
    void disconnectClient(int x);
    void monitor();
    std::string getInput(int x);

    void executeCommand(std::string input, int x);
    // void sendMessage();
    void addChannel(std::string channel, int x);

private:
    int _port; 
    int _serverFd;
    int _idxFd;
    int _idxClient;
    std::vector<pollfd> _fds;
    std::vector<Client*> _clientTab; //stock pointer rather than obj to avoid memory moves.
    std::map<std::string, Channel*> _channels;
};

#endif