#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Client.hpp"

#define USERS_LIMIT 25

class Channel{
public:
    Channel(std::string name);
    ~Channel();

    std::string getTopic();
    void setTopic(std::string str);
    void setLimit(int limit);
    void setLimit();

    void addMembers(Client* member);
    void removeMembers(std::string name);
    void broadcast(Client* member, std::string msg);

private:
    int _limit;
    std::string _name;
    std::string _topic;
    std::string _pwd;
    std::vector<Client*> _members;
    std::vector<Client*> _operators;

    bool _inviteOnly;
    bool _restrictTopic;
    bool _pwdLock;
    bool _userLimit;
};

#endif