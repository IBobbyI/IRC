#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <vector>
#include <sys/stat.h>

#include <sys/socket.h> //socket()
#include <netdb.h> //protoent -> getprotbyname();
#include <netinet/in.h> //sockadrr_in
#include <arpa/inet.h>  //hton
#include <poll.h>

#define BUFFER_SIZE 1024

void error_msg(std::string str);
void write_msg(std::string str);
// std::string getLine(std::string msg);
// std::string readInput(int fd);

#endif