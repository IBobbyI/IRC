#include "Server.hpp"
#include "Client.hpp"


int main(int argc, char *argv[])
{
    if (argc < 2)
        error_msg("Please enter port number !");
    int port = std::atoi(argv[1]);

    Server server(port);
    server.bindSocket();
    server.monitor();
    return 0;
}
