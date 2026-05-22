#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "Utils.hpp"

class Client
{
	public:
		Client();
		Client(int idx, int clientFd);
		~Client();

		// Enum for permission access:
		enum LEVEL
		{
			PASS = 0,
			USER = 1,
			NICK = 1,
			ALL = 2
		};

		int			getIdx();
		int			getFd();
		std::string	getUsername();
    	std::string getPrintableUsername();
		std::string	getNickname();
		bool		getAnsi();
		bool		getPass();
		LEVEL		getAcces();

		void	connexionMessage();
		void	setUsername(std::string origin);
		bool    checkPass(std::string origin, std::string pass);
		bool    checkUsername(std::string user);
		bool    checkNickname(std::string nick);
		void	setNickname(std::string name);
		bool	wantsAnsi() const;
		void	SendToSelf(std::string message);
		bool	isEmpty(std::string str);
		void	setWantsAnsi(bool enable);
		void	setWantsPass(bool enable);
		void	setAcces(LEVEL level);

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
		bool		_wantsPass;
		LEVEL		_acces;
};

#endif
