#include "../inc/Server.hpp"

# define RED		"\033[31m"
# define BLUE		"\033[34m"
# define GREEN		"\033[32m"
# define YELLOW		"\033[1;33m"
# define DEFAULT	"\033[0m"
# define BOLD		"\033[1m"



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
