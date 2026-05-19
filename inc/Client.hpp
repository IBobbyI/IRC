#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

class Client
{
	public:
		Client();
		Client(int idx, int clientFd);
		~Client();

		int			getIdx();
		int			getFd();
		std::string	getUsername();
    	std::string getPrintableUsername();
		std::string	getNickname();

		void	setUsername(std::string origin);
		bool    checkPass(std::string origin, std::string pass);
		bool    checkUsername(std::string user);
		bool    checkNickname(std::string nick);
		void	setNickname(std::string name);
		void	setWantsAnsi(bool enable);
		bool	wantsAnsi() const;
		void	SendToSelf(std::string message);
		bool	isEmpty(std::string str);

		// outbound buffer management (non-blocking send support)
		void	appendOut(const std::string &s);
		bool	hasOutgoing() const;
		std::string	&getOutBuffer();
		void	consumeOut(size_t n);

	private:
		int			_clientFd;
		int			_idx;
		std::string	_userName;
		std::string	_nickName;
		std::string	_outBuffer;
		bool		_wantsAnsi;
};

#endif
