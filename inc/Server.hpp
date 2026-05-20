#ifndef SERVER_HPP
#define SERVER_HPP

<<<<<<< HEAD
#include <fcntl.h>
#include <map>
#include "Client.hpp"
#include "Channel.hpp"

#define MAX_CLIENTS 100

class Server{
public:
    Server(int port);
    ~Server();

    int getPort();
    int getFd();
    Client* getClient(int i);
    void bindSocket();

    void addFds(int fd);
    void addClient(int x, int fd);
    int acceptClient();
    void connectClient();
    void disconnectClient(int x);
    void monitor();
    std::string getInput(int x);

    void executeCommand(std::string input, int x);
    // void sendMessage();
    void addChannel(std::string channel, int x);

private:
    int _port; 
    int _serverFd;
    int _idxFd;
    int _idxClient;
    std::vector<pollfd> _fds;
    std::vector<Client*> _clientTab; //stock pointer rather than obj to avoid memory moves.
    std::map<std::string, Channel*> _channels;
};

#endif
=======
#include "Client.hpp"

#define MAX_CLIENTS 100

// Add parse for JOIN and PRIVMSG command (Xchat)
	// in readinput (utils.cpp)
		// If JOIN (or PRIVMSG)
			// skip space and search for channel name

// Create a Channel struct (or class ?)
	// Name / Topic / All modes / Members list / Operator list / Invited list

struct channel
{
	std::string			name;
	std::string 		topic;
	std::string 		key;
	bool				inv_only;
	bool				topic_command;
	bool				has_key;
	bool				has_limit;
	unsigned int		user_limit;
	std::set<int>		members;
	std::set<int>		operators;
	std::set<int>		invite_list;
};

class Server
{
	public:
		Server(int port, std::string pass);
		~Server();

		void	bindSocket();
		int		acceptClient();
		void	connectClient();
		void	disconnectClient(int x);
		void	monitor();

		void	newChannel(std::string name, int fd);
		void	SendToClient(int fd, const std::string &message);
		void	SendColoredToClient(int fd, const std::string &color, const std::string &text);
		void	SendFormattedToClient(int fd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color);
		void	SendColoredToAll(int senderfd, const std::string &color, const std::string &text);
		void	SendColoredToChannel(const std::string& name, const std::string &color, const std::string &message, int senderfd);
		void	SendFormattedToAll(int excludeFd, MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color);
		void	SendFormattedToChannel(const std::string &name, MessageType type, int senderfd, const std::string &text, const std::string &color);
		void	SendToAll(int senderfd, const std::string& message);
		void	SendToChannel(const std::string& name, const std::string& message, int senderfd);
		void	SendListClient(int fd);
		void	SendListChannel(int fd);
		int		isClient(std::string& name);
		bool        isOperator(std::string &channel_name, int fd);
    	bool        isMember(std::string &channel_name, int fd);
		std::string getClientInfo(int fd);
		std::string getChannelMembers(std::string name);
		std::string getChannelOperators(std::string name);
		std::string getChannelInvited(std::string name);
		std::string getChannelInfo(std::string name);
		void	changeNickname(int fd, std::string name);

		// ALL COMMANDS FUNCTIONS
		void    command_join(std::string input, int fd);
		void    command_msg(std::string input, int fd);
		void    command_nick(std::string input, int fd);
		void    command_list(std::string input, int fd);
		void    command_info(std::string input, int fd);
		void    command_kick(std::string input, int fd);
		void    command_invite(std::string input, int fd);
		// void    command_topic(std::string input, int fd);
		// void    command_mode(std::string input, int fd);
		// void    command_quit(std::string input, int fd);
		// void    command_helpbot(std::string input, int fd);
		void    command_notFound(int fd);
		
		int		defineCommand(std::string command);
		bool	checkCommands(std::string input, int fd);
		std::string readMessage(int fd);

		/* Server-side CLI/TUI rendering */
		void	renderUI();


		int	getPort();
		int	getFd();

	private:
		int	_port;
		int	_serverFd;
		int	_idxFd;
    	std::string _password;
		std::vector<pollfd>	_fds;
		std::map<int, Client>	_clientTab;
		std::map<std::string, channel>	channel_list;

		/* set/unset POLLOUT on pollfd for a given fd */
		void	setPollOut(int fd, bool enable);
};

#endif
>>>>>>> Stables
