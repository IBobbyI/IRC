#include "../inc/Server.hpp"
#include "../inc/Client.hpp"
#include "../inc/Utils.hpp"


// Use fcntl() to make sockets non blocking
// Care about blocked status in readInput or readMessage
// Care about blocking status in monitor (refer to readInput/Message)

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        error_msg("Please enter port number first and a password (digits) !");
        return (0);
    }
    // char *end;
    // int port = static_cast<int>(std::strtol(argv[1], &end, 10));
    int         port = StringToInt(argv[1]);
    std::string pass = argv[2]; 

    if (port == -1 || pass == NULL)
    {
        error_msg("Please enter a positiv port number and a valid password !");
        return (0);
    }
    Server server(port, pass);
    server.bindSocket();
    server.monitor();
    return 0;
}

