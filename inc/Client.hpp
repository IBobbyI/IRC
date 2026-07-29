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
			PASS_ = 0,
			USER_ = 1,
			NICK_ = 1,
			ALL_ = 2
		};

		//Enum for current input:
		enum INPUT
		{
			EMPTY,
			PASS,
			USER,
			NICK,
			OTHER
		};

		int			getIdx();
		int			getFd();
		std::string	getPass();
		std::string	getUsername();
    	std::string getPrintableUsername();
		std::string	getNickname();
		bool		getAnsi();
		LEVEL		getAcces();
		INPUT		getCurrentInput();
		std::string mygetInBuffer();
		std::string mygetOutBuffer();
		void		mysetInBuffer(std::string str);
		void		mysetOutBuffer(std::string str);

		void	connexionMessage();
		void	setPass(std::string pass);
		void	setUsername(std::string origin);
		bool    checkPass(std::string origin, std::string pass);
		bool    checkUsername(std::string user);
		bool    checkNickname(std::string nick);
		void	setNickname(std::string name);
		bool	wantsAnsi() const;
		void	SendToSelf(std::string message);
		bool	isEmpty(std::string str);
		void	setWantsAnsi(bool enable);
		void	setAcces(LEVEL level);
		void	setCurrentInput(INPUT currentInput);
		void	appendInput(const std::string &s);
		bool	hasInput() const;
		std::string	&getInputBuffer();
		void	consumeInput(size_t n);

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
		std::string	_inBuffer;
		std::string	_pass;
		bool		_wantsAnsi;
		LEVEL		_acces;
		INPUT 		_currentInput;
};

#endif
