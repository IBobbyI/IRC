#include "Server.hpp"
#include "Utils.hpp"

void error_msg(std::string str)
{
    std::cout << BOLD << RED << "Error:" << DEFAULT << "\n >  "<< str << std::endl;
    exit(1);
}

void write_msg(std::string str)
{
    std::cout << str << std::endl;
}

// Make this readUsername only
std::string readInput(int fd)
{
    std::string input;
    char buffer[1024];

    int n = recv(fd, buffer, sizeof(buffer), 0);
    if (n > 0)
    {
        input.append(buffer, n);
        std::cout << "New user is " << input << std::endl;
    }
    return(input);
}
