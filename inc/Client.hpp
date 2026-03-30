#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

#define WAITING_INPUT 1
#define INPUT_COMPLETE 0

class Client{
public:
    Client();
    Client(int idx, int clientFd);
    ~Client();
    Client(const Client& old);
    Client& operator=(const Client& old);

    int getIdx();
    int getFd();
    std::string getUsername();
    std::string getNickname();
    int getState();
    void setState(int state);

    void writeOnClient(std::string msg);
    void setUsername(std::string input);
    void askUsername();
    std::string readInput();
    std::string getLine();



private:
    int _clientFd;
    int _idx;
    int _state;
    std::string _userName;
    std::string _nickName;
    std::string _chanel;
    std::string _msg;
    bool _operator;
};

#endif