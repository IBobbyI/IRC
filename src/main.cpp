#include "../inc/Server.hpp"
#include "../inc/Client.hpp"


// void monitor(int nb, Server server)
// {
//     struct pollfd fds[nb];
//     int i = 1;

//     fds[0].fd = server.getFd();
//     fds[0].events = POLLIN;
//     while(1)
//     {
//         poll(fds, i, -1);
//         if(fds[0].revents & POLLIN && i < nb)
//         {
//             int client = server.acceptClient();
//             fds[i].fd = client;
//             fds[i].events = POLLIN;
//             write_msg("New connection to server !");
//             i++;
//         }
//         for (int x = 0; x < i; x++)
//         {
//             if(fds[x].revents & POLLIN)
//             {
//                 write_msg("New intercation with client");

//             }
//         }
//     }
// }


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

// int main(int argc, char *argv[])
// {
//     unsigned int client;

//     if (argc < 2)
//         error_msg("Please enter port number !");
//     int port = std::atoi(argv[1]);

//     Server server(port);
//     server.bindSocket();
//     client = server.waitForEntry();
//     if (client)
//         close(client);
    
//     return 0;
// }
