#include <iostream>
#include <sys/socket.h>
#include <netdb.h> //protoent -> getprotbyname();
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdlib>

void error_msg(std::string str)
{
    std::cout << "Error:\n >"<< str << std::endl;
    exit(1);
}

void write_msg(std::string str)
{
    std::cout << str << std::endl;
}

int init_server(int port)
{
    struct protoent* protocol = getprotobyname("tcp");
    if (!protocol)
        error_msg("Wrong protocol name.");
    int socketFd = socket(AF_INET, SOCK_STREAM, protocol->p_proto);
    if (socketFd < 0)
        error_msg("socket() failed");

    struct sockaddr_in sin;
    sin.sin_family = AF_INET;
    sin.sin_port = htons(port);
    sin.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(socketFd, (struct sockaddr *)&sin, sizeof(sin)) == 0)
        write_msg("Bind successful!");
    else
        error_msg("Bind Failed.");

    if (listen(socketFd, 100) < 0)
        error_msg("listen() failed");

    return socketFd;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
        error_msg("Please enter port number !");
    int port = std::atoi(argv[1]);

    int server_fd = init_server(port);

    struct sockaddr_in cs;
    socklen_t clen = sizeof(cs);
    int client = accept(server_fd, (struct sockaddr *)&cs, &clen);
    if ( client < 0)
        error_msg("No entry allowed.");
    else
        write_msg("Connexion successful with client !");
    close(client);
    close(server_fd);
    return 0;
}
