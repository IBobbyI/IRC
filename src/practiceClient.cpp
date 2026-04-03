#include <iostream>
// #include <netinet/in.h>
// #include <arpa/inet.h>
#include <netinet/in.h> //struct sockaddr_in
#include <arpa/inet.h>  //htons()
#include <sys/socket.h> //socket


int main()
{
    std::string str = "hello world";
    std::cout << str << std::endl;
    
    std::string ip = "8.8.8.8";


    //on cree un socket
    int socketFd = socket(AF_INET, SOCK_STREAM, 0);

    // on initialise us struct pour l'addresse du socket.
    struct sockaddr_in adress;
    adress.sin_family =  AF_INET ; //type ipV4
    adress.sin_port =  htons(443) ; //on rmplie le port, ici https

    //convertir l'addr ip de std::string en binary.
    inet_pton(AF_INET, "172.253.62.94", &adress.sin_addr.s_addr); 

    //connecte le socket a l'addresse ip (ici client donc on se connecte a une adresse distante.)
    int result =  connect(socketFd, (struct sockaddr *)&adress, sizeof(adress));

    if (result == 0)
        std::cout << "Connexion succesfull !" << std::endl;

    return 0;
}