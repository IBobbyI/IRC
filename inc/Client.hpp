#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

class Client
{
	private:
    	int _idx;
    	int _clientFd;
    	std::string _userName;
    	std::string _nickName;
    	std::string _chanel;
    	bool _operator;
    	struct sockaddr_in _clientAddr;

	public:
	    Client(int idx, int clientFd);
	    ~Client();

	    int getIdx();
	    int getFd();
	    std::string getUsername();
	    std::string getNickname();

    void setUsername();
};

#endif
