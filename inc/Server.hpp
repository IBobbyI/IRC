#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"

#define MAX_CLIENTS 100
#define RPL_WELCOME 001
#define RPL_YOURHOST 002
#define RPL_TOPIC 332
#define RPL_NAMREPLY 353
#define RPL_CHANNELMODEIS 324
#define RPL_INVITING 341
#define RPL_INVITELIST 346
#define RPL_ENDOFINVITELIST 347
#define RPL_WHOREPLY 352

#define RPL_ENDOFWHO 315
#define RPL_ENDOFWHO_MSG ":End of WHO list\r\n"
#define RPL_NOTOPIC 331
#define RPL_NOTOPIC_MSG ":No topic is set\r\n"
#define RPL_ENDOFNAMES 366
#define RPL_ENDOFNAMES_MSG ":End of NAMES list\r\n"
#define ERR_NOSUCHNICK 401
#define ERR_NOSUCHNICK_MSG ":No such nick/channel\r\n"
#define ERR_NOSUCHCHANNEL 403
#define ERR_NOSUCHCHANNEL_MSG ":no such channel\r\n"
#define ERR_ERRONEUSNICKNAME 432
#define ERR_ERRONEUSNICKNAME_MSG ":Erroneus nickname\r\n"
#define ERR_NICKNAMEINUSE 433
#define ERR_NICKNAMEINUSE_MSG ":Nickname is already in use\r\n"
#define ERR_USERNOTINCHANNEL 441
#define ERR_USERNOTINCHANNEL_MSG ":User isn't on the channel\r\n"
#define ERR_NOTONCHANNEL 442
#define ERR_NOTONCHANNEL_MSG ":You're not on that channel\r\n"
#define ERR_USERONCHANNEL 443
#define ERR_USERONCHANNEL_MSG ":is already on channel\r\n"
#define ERR_NEEDMOREPARAMS 461
#define ERR_NEEDMOREPARAMS_MSG ":Not enough parameters\r\n"
#define ERR_ALREADYREGISTRED 462
#define ERR_ALREADYREGISTRED_MSG ":You may not reregister\r\n"
#define ERR_PASSWDMISMATCH 464
#define ERR_PASSWDMISMATCH_MSG ":Password incorrect\r\n"
#define ERR_KEYSET 467
#define ERR_KEYSET_MSG  ":Channel key already set\r\n"
#define ERR_CHANNELISFULL 471
#define ERR_CHANNELISFULL_MSG ":Cannot join channel (+l)\r\n"
#define ERR_UNKNOWNMODE 472
#define ERR_UNKNOWNMODE_MSG ":unknown MODE char\r\n"
#define ERR_INVITEONLYCHAN 473
#define ERR_INVITEONLYCHAN_MSG ":Cannot join channel (+i)\r\n"
#define ERR_BADCHANNELKEY 475
#define ERR_BADCHANNELKEY_MSG ":Cannot join channel (+k)\r\n"
#define ERR_CHANOPRIVSNEEDED 482
#define ERR_CHANOPRIVSNEEDED_MSG ":You're not channel operator\r\n"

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
		void	shutdownServer();
		void	setUserAcces(int fd, std::string input);
		void	changeNickname(int fd, std::string name);
		bool	checkNicknameClients(int fd, std::string nick);
		void	monitor();

		void	multi_join(std::string channel_list, std::string *channel_name, std::string *key, int fd);
		void	hexchat_msg(int fd_sender, int fd_recepter, std::string msg);
		void	hexchat_channel_msg(int senderfd, std::string channel, std::string msg);
		void	hexchat_channel_join(int senderfd, std::string channel);
		void	hexchat_channel_kick(int senderfd, std::string channel_name, std::string target_name, std::string reason);
		void	hexchat_channel_part(int fd, std::string channel_name, std::string reason);
		// New
		void	hexchat_sendToChannel(int senderfd, std::string channel_name, std::string key, std::string msg);
		// New
		void	join_channel_reply(int fd, std::string channel_name);
		void	create_channel_reply(int fd, std::string channel_name);
		// New
		bool	replyIRC(int fd, int num,std::string param, std::string msg);
		// New

		// void	command_who(std::string input, int fd, std::string channel_name);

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
		void	printClientList(int fd);
		void	printChannelList(int fd);
		int		isClient(std::string& name);
		bool        isOperator(std::string &channel_name, int fd);
    	bool        isMember(std::string &channel_name, int fd);
		bool		isInvited(std::string &channel_name, int fd);
		std::string getClientInfo(int fd);
		std::string getChannelMembers(std::string name);
		std::string getChannelOperators(std::string name);
		std::string getChannelInvited(std::string name);
		std::string getChannelInfo(std::string name);
		std::string	getHelperMessage(int c);
		// New
		std::string nickFormatMsg(int fd);
		std::string channelFormatMsg(int fd, std::string key, std::string channel);
		std::string modeMsg(int fd, std::string channel, std::string opt, std::string arg);
		// New

		// ALL COMMANDS FUNCTIONS
		void    command_join(std::string input, int fd);
		void    command_msg(std::string input, int fd);
		void    command_nick(std::string input, int fd);
		void    command_list(std::string input, int fd);
		void    command_info(std::string input, int fd);
		void    command_kick(std::string input, int fd);
		void    command_invite(std::string input, int fd);
		void    command_topic(std::string input, int fd);
		void    command_mode(std::string input, int fd);
		void 	commande_mode_help(int fd);
		void    command_quit(std::string input, int fd);
		void    command_helpbot(std::string input, int fd);
		void    command_pass(int fd, std::string input, Client& client);
		void    command_notFound(int fd, std::string command);
		void    command_setInfos(int fd, std::string input, Client& client);
		void	command_part(std::string input, int fd);

		bool	checkModes(int fd, std::string arg, std::string channel, std::string opt);
		void	selectMode(int fd, std::string arg, std::string channel, std::string opt);
		void 	limitUser(int fd, std::string str, std::string name, std::string opt);
		void	setPassword(int fd, std::string pass, std::string name, std::string opt);
		void 	setInvite(int fd, std::string name, std::string opt);
		void 	setOperator(int fd,std::string channel, std::string name, std::string opt);
		void 	setTopic(int fd, std::string name, std::string opt);
		void 	removeClientFromAllChannel(int fd);
		bool 	removeClientFromChannel(int fd, std::string channel_name);
		void 	check_empty_channel(int fd);
		void	hexchat_quitChannelMsg(int fd, std::string msg);

		// New
		std::string getModeChannel(std::string channel_name);
		// New
		bool		readMessage(int fd);
		int			defineCommand(std::string command);
		bool		checkCommands(std::string input, int fd);
		// void 		displayMessage(int fd, std::string input);
		void		accessChat(Client& client, int fd);
		void		setHexchatInfos(std::string input, int fd);
		static void	handle_sigint(int sig);
		void		SendSDMessage(std::string message);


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
		char	_buffer[1024];
};

#endif
