#include <iostream>
#include <sys/socket.h>
#include <netdb.h> //protoent -> getprotbyname();
#include <netinet/in.h>
#include <arpa/inet.h> 
#include <unistd.h>

void error_msg(std::string str)
{
    std::cout << "Error:\n >"<< str << std::endl;
    exit(1);
}

void write_msg(std::string str)
{
    std::cout << str << std::endl;
}

void init_server()
{
    //create a socket() and get protocol infos by name
    struct protoent* protocol = getprotobyname("tcp");
    if (!protocol)
        error_msg("Wrong protocol name.");
    int socketFd = socket(AF_INET, SOCK_STREAM, protocol->p_proto);

    //init and fill struct for addr and port of socket.
    struct sockaddr_in sin;
    sin.sin_family = AF_INET;
    sin.sin_port = htons(port);
    sin.sin_addr.s_addr = htonl(INADDR_ANY); //any IP avalible (format )

    //connect addr ip to socket. it's a server so we use bind() rather than connect();
    if (bind(socketFd, (struct sockaddr *)&sin, sizeof(sin)) == 0)
        write_msg("Connexion succesfull !");
    else
        error_msg("Connexion Failed.");

    listen(socketFd, 100);

    //Wait for connection and create socket to communique with it.
    struct sockaddr_in  cs;
    unsigned int        clen;
    int client= accept(socketFd, (struct sockaddr *)&cs, &clen);
    if ( client < 0)
        error_msg("No entry allowed.");
    else
        write_msg("Connexion succesfull with client !");
}

int main(int argc, char *argv[])
{

    if (argc < 2)
        error_msg("Please enter port number !");
    int port = std::atoi(argv[1]);

    // struct protoent* protocol = getprotobyname("tcp");
    // if (!protocol)
    //     error_msg("Wrong protocol name.");

    // int socketFd = socket(AF_INET, SOCK_STREAM, protocol->p_proto);

    // struct sockaddr_in sin;
    // sin.sin_family = AF_INET;
    // sin.sin_port = htons(port);
    // sin.sin_addr.s_addr = htonl(INADDR_ANY); //any IP avalible (format )

    //connecte addr ip au socket. Ici server donc on utilise bind();
    // if (bind(socketFd, (struct sockaddr *)&sin, sizeof(sin)) == 0)
    //     std::cout << "Connexion succesfull !" << std::endl;
    // else
    //     error_msg("Connexion Failed.");

    // listen(socketFd, 100);

    int client= accept(socketFd, (struct sockaddr *)&cs, &clen);
    if ( client < 0)
        error_msg("waiting ...");
    else
        write_msg("Connexion succesfull with client !");
    close(client);
    close(socketFd);
    return 0;
}