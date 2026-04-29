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

    int getFd();
    int getIdx();
    int getState();
    std::string getUsername();
    std::string getNickname();
    int getState(int state);
    bool isOperator();

    void setState(int state);
    void setNickname(std::string nickname);
    void addChannel(std::string channel);
    void setOperator(bool op);

    void writeOnClient(std::string msg);
    void setUsername(std::string input);
    void askUsername();
    std::string readInput();
    std::string getLine();

    void joinChannel(std::string channel);
    void leaveChannel(std::string channel);


private:
    int _clientFd;
    int _idx;
    int _state;
    std::string _userName;
    std::string _nickName;
    std::vector<std::string> _channels;
    std::string _msg;
    bool _operator;
};

#endif