#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

#define WAITING_INPUT 1
#define INPUT_COMPLETE 0

class Client{
public:
    Client(int idx, int clientFd);
    ~Client();
    // Client& operator=(Client& old);
    // Client (Client& old);

    int getIdx();
    int getFd();
    std::string getUsername();
    std::string getNickname();
    int getState();
    void setState(int state);

    void setUsername();
    void printAnnonce();


private:
    int _clientFd;
    int _idx;
    int _state;
    std::string _userName;
    std::string _nickName;
    std::string _chanel;
    bool _operator;
};

#endif