#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <vector>
<<<<<<< HEAD
#include <sys/stat.h>
=======
>>>>>>> Stables

#include <sys/socket.h> //socket()
#include <netdb.h> //protoent -> getprotbyname();
#include <netinet/in.h> //sockadrr_in
#include <arpa/inet.h>  //hton
#include <poll.h>
<<<<<<< HEAD

#define BUFFER_SIZE 1024

void error_msg(std::string str);
void write_msg(std::string str);
// std::string getLine(std::string msg);
// std::string readInput(int fd);

#endif
=======
#include <bits/stdc++.h> // strtol

# define RED		(std::string)"\033[31m"
# define BLUE		(std::string)"\033[34m"
# define GREEN		(std::string)"\033[32m"
# define YELLOW		(std::string)"\033[1;33m"
# define DEFAULT	(std::string)"\033[0m"
# define BOLD		(std::string)"\033[1m"

# define MAGENTA	(std::string)"\033[35m"
# define CYAN		(std::string)"\033[36m"
# define WHITE		(std::string)"\033[37m"
# define UNDERLINE	(std::string)"\033[4m"
# define INVERT		(std::string)"\033[7m"

// Terminal control sequences
# define CLEAR_SCREEN	(std::string)"\033[2J\033[H"
# define HIDE_CURSOR	(std::string)"\033[?25l"
# define SHOW_CURSOR	(std::string)"\033[?25h"
# define CLEAR_LINE	(std::string)"\033[K"

void		error_msg(std::string str);
void		write_msg(std::string str);
std::string IntToString(int n);
bool        isNumbers(std::string s);
int         StringToInt(std::string s);
std::string	readInput(int fd);

// Color / TUI helpers (C++98-safe)
std::string	colorize(const std::string &color, const std::string &text);
std::string	timestamp();
std::string	formatMessageFull(const std::string &text, const std::string &color, bool useColor);
// Structured message types for richer formatting
enum MessageType {
	MT_GENERIC = 0,
	MT_SERVER,
	MT_CHANNEL,
	MT_PRIVATE,
	MT_INFO,
	MT_WARN,
	MT_ERROR,
	MT_JOIN,
	MT_LEAVE
};

// Rich formatter: builds a full message using type, sender and target context
std::string	formatStructuredMessage(MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color, bool useColor);
std::string	ensureCRLF(const std::string &s);
void		clearScreen();
void		moveCursor(int row, int col);
void		hideCursor();
void		showCursor();
void		clearLine();
void		write_colored(const std::string &color, const std::string &str);

#endif
>>>>>>> Stables
