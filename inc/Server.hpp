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
    std::set<int>   members;
    std::set<int>   operators;
    std::set<int>   invite_list;
};

class Server{
public:
    Server(int port);
    ~Server();

    void        bindSocket();
    int         acceptClient();
    void        connectClient();
    void        disconnectClient(int x);
    void        monitor();

    void        newChannel(std::string name, int fd);
    void        SendToClient(int fd, std::string &message);
    void        SendToAll(int senderfd, std::string& message);
    void        SendToChannel(std::string& name, std::string& message, int senderfd);
    int         isClient(std::string& name);
    bool        isOperator(std::string &channel_name, int fd);
    bool        isMember(std::string &channel_name, int fd);
    void        changeNickname(int fd, std::string name);
    void        SendListChannel(int fd);
    void        SendListClient(int fd);
    std::string getClientInfo(int fd);
    std::string getChannelMembers(std::string name);
    std::string getChannelOperators(std::string name);
    std::string getChannelInvited(std::string name);
    std::string getChannelInfo(std::string name);
    bool        checkCommands(std::string input, int fd);
    std::string readMessage(int fd);


    int getPort();
    int getFd();
    std::string getPassword();
private:
    int _port; 
    int _serverFd;
    int _idxFd;
    std::string _password;
    std::vector<pollfd> _fds;
    std::map<int, Client> _clientTab;
    std::map<std::string, channel> channel_list;
};

#endif