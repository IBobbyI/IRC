#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

class Client{
public:
    Client();
    Client(int idx, int clientFd);
    ~Client();

    int getIdx();
    int getFd();
    std::string getUsername();
    std::string getPrintableUsername();
    std::string getNickname();

    void    setUsername();
    void    setNickname(std::string name);
    void    SendToSelf(std::string message);
    bool    isEmpty(std::string str);
    bool    checkPass(std::string origin, std::string pass);
    bool    checkUsername(std::string user);
    bool    checkNickname(std::string nick);

private:
    int _clientFd;
    int _idx;
    std::string _userName;
    std::string _nickName;
};

#endif