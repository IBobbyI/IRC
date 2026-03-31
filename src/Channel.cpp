#include "Channel.hpp"

Channel::Channel(std::string name): _name(name)
{
    _inviteOnly=false;
    _restrictTopic=false;
    _pwdLock=false;
    _userLimit=false;
    _topic = "Nothing to display yet.";
    (void)_limit;
}

Channel::~Channel()
{
    for(size_t i = 0; i < _members.size(); i++)
        delete(_members[i]);
    for(size_t i = 0; i < _operators.size(); i++)
        delete(_operators[i]);
}

std::string Channel::getTopic()
{
    return (_topic);
}

void Channel::setTopic(std::string str)
{
    _topic = str;
}

void Channel::setLimit(int limit)
{
    _limit = limit;
    _userLimit = true;
}

void Channel::setLimit()
{
    _limit = USERS_LIMIT;
    _userLimit = true;
}

void Channel::addMembers(Client* client)
{
    _members.push_back(client);
    if (client->isOperator())
        _operators.push_back(client);
}

void Channel::removeMembers(std::string name)
{
    for(size_t i = 0; i < _members.size(); i++)
    {
        if(_members[i]->getNickname() == name)
        {
            _members[i] = _members.back();
            _members.pop_back();
        }
    }
    // for(size_t i = 0; i < _operators.size(); i++)
    // {
    //     if(_operators[i]->getNickname() == name)
    //     {
    //         _operators[i] = _operators.back();
    //         _operators.pop_back();
    //     }
    // }
}

void Channel::broadcast(Client* member, std::string msg)
{
    std::string fullMsg = member->getNickname() + ": " + msg;
    for(size_t i= 0; i < _members.size(); i++)
    {
        if(member->getFd() != _members[i]->getFd())
            send(_members[i]->getFd(), fullMsg.c_str(), fullMsg.size(), 0);
    }
}

