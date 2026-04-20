#include "../inc/Server.hpp"
#include "../inc/Client.hpp"

// Use fcntl() to make sockets non blocking
// Care about blocked status in readInput or readMessage
// Care about blocking status in monitor (refer to readInput/Message)

int main(int argc, char *argv[])
{
    if (argc < 2)
        error_msg("Please enter port number !");
    char *end;
    int port = static_cast<int>(std::strtol(argv[1], &end, 10));

    Server server(port);
    // write_msg("port is "+ std::to_string(server.getPort()));
    server.bindSocket();
    server.monitor();
    return 0;
}

