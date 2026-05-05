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



void        error_msg(std::string str);
void        write_msg(std::string str);
std::string IntToString(int n);
bool        isNumbers(std::string s);
int         StringToInt(std::string s);
std::string readInput(int fd);

#endif