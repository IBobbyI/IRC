#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <vector>

#include <sys/socket.h> //socket()
#include <netdb.h> //protoent -> getprotbyname();
#include <netinet/in.h> //sockadrr_in
#include <arpa/inet.h>  //hton
#include <poll.h>
#include <bits/stdc++.h> // strtol

# define RED		"\033[31m"
# define BLUE		"\033[34m"
# define GREEN		"\033[32m"
# define YELLOW		"\033[1;33m"
# define DEFAULT	"\033[0m"
# define BOLD		"\033[1m"

void    error_msg(std::string str);
void    write_msg(std::string str);
std::string readInput(int fd);

#endif
