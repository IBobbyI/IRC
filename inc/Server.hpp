#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"

#define MAX_CLIENTS 100

// Add parse for JOIN and PRIVMSG command (Xchat)
    // in readinput (utils.cpp)
        // If JOIN (or PRIVMSG) 
            // skip space and search for channel name

// Create a Channel struct (or class ?)
    // Name / Topic / All modes / Members list / Operator list / Invited list

struct channel 
{
    std::string         name;
    std::string         topic;
    std::string         key;
    bool                inv_only;
    bool                topic_command;
    bool                has_key;
    bool                has_limit;
    unsigned int        user_limit;
    std::set<Client*>   members;
    std::set<Client*>   operators;
    std::set<std::string>   invite_list;
    // std::set<Client*>   invite_list;
}

class Server{
public:
    Server(int port);
    ~Server();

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
    std::vector<pollfd> _fds;
    std::map<int, Client> _clientTab;
    str::map<std::string, channel> channel_list;
};

#endif