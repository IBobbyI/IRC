#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

class Client{
public:
    Client(int idx, int clientFd);
    ~Client();

    int getIdx();
    int getFd();
    std::string getUsername();
    std::string getNickname();

    void setUsername();
private:
    int _clientFd;
    int _idx;
    std::string _userName;
    std::string _nickName;
};

#endif