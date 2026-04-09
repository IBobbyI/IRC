#include "../inc/Server.hpp"
#include "../inc/Client.hpp"

int main(int argc, char *argv[])
{
    // unsigned int client;
    // struct pollfd fds[5];
    // int i = 1;

    if (argc < 2)
        error_msg("Please enter port number !");
    char *end;
    int port = static_cast<int>(std::strtol(argv[1], &end, 10));
    // int port = std::atoi(argv[1]);

    Server server(port);
    // write_msg("port is "+ std::to_string(server.getPort()));
    server.bindSocket();
    server.monitor();
    return 0;
}

