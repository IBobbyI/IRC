#include "Server.hpp"

Server::Server(int port)
{
    _port = port;
    _idxFd = 0;
    _idxClient = 0;
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    this->addFds(this->getFd());
}

Server::~Server()
{  
    close(_serverFd);
    for(size_t x=0; x<_clientTab.size(); x++)
        delete(_clientTab[x]);
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
        delete it->second; 
    _channels.clear();
}

//return port of the server.
int Server::getPort()
{
    return(_port);
}

//return fd of the server.
int Server::getFd()
{
    return(_serverFd);
}

//Return Client* for client at index i in the _clientTab.
Client* Server::getClient(int i)
{
    return(_clientTab[i]);
}

//Add fds in fds tab. 0 is serverFd all others are clientFd that are currently connected to server.
void Server::addFds(int fd)
{
    pollfd fds;
    fds.fd = fd;
    fds.events = POLLIN;
    fds.revents = 0;
    _fds.push_back(fds);
    _idxFd ++;
}

//Create a new Client() with x(index in _clientTab from 0 to n) and fd(fd of client) and stock them as pointer.
void Server::addClient(int x, int fd)
{
    _clientTab.push_back(new Client(x, fd));
    _idxClient++;
}

// Set up the server address (IP and port), bind the socket to it,
// and enable the socket to accept incoming client connections.
void Server::bindSocket()
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
        error_msg("Server connexion Failed.");
    write_msg("Server connexion succesfull !");
    if (listen(_serverFd, MAX_CLIENTS) != 0)
        error_msg("Can not seems to listen to connection...");
}

// Accept an incoming client connection, create a new client socket,
// set it to non-blocking mode, and return its file descriptor.
int Server::acceptClient()
{
    struct sockaddr_in  clienAddr;
    unsigned int        clienLen;
    
    int clientFd = accept(_serverFd, (struct sockaddr *)&clienAddr, &clienLen);
    if ( clientFd < 0)
        error_msg("Failled to accept client.");
    if(fcntl(clientFd, F_SETFL, O_NONBLOCK)== -1)
        error_msg("fnctl failled !");
    write_msg("Client accepted !");
    return clientFd;
}

//when a client disconnect, removes the fds from the _fds tab, and erase it from the client tab. Idex of fd get down.
void Server::disconnectClient(int x)
{
    close(_fds[x].fd);
    _fds[x] = _fds.back();
    _fds.pop_back();
    _clientTab.erase(_clientTab.begin() + x - 1);
    write_msg("Client disconnected.");
    _idxFd--;
    _idxClient--;
}

// Accept a new client connection, add its fd for polling,
// create and store the associated Client object and prompt for a username (client side).
void Server::connectClient()
{
    int clientFd = this->acceptClient();
    addFds(clientFd);
    addClient(_idxClient, clientFd);
    getClient(_idxClient - 1)->askUsername();

}

// Read incoming data from the client associated with the given poll index,
// and if the client has not yet completed the username setup,
// use the received input to initialize it. Returns the extracted input line.
std::string Server::getInput(int x)
{
    std::string input = getClient(x-1)->readInput();
    if (!input.empty() && getClient(x-1)->getState() != INPUT_COMPLETE)
        getClient(x-1)->setUsername(input);
    return(input);
}

// Continuously monitor server and client sockets using poll():
// - Accept new client connections when the server socket is ready
// - Handle incoming data from connected clients
// - Detect and process client disconnections
// - Maintain and update the list of active file descriptors
void Server::monitor()
{
    while(1)
    {
        if (poll(_fds.data(), _idxFd, 1000) < 0)
        {
            write_msg("error for pool()");
            continue;
        }
        if (_idxFd >= MAX_CLIENTS)
            write_msg("Too many client connected!");
        if(_fds[0].revents & POLLIN && _idxFd < MAX_CLIENTS)
        {
            write_msg("New connection to server !");
            this->connectClient();
        }
        for (int x = 1; x < _idxFd; x++)
        {
            if(_fds[x].revents & POLLIN)
            {
                std::string input = this->getInput(x);
                executeCommand(input, x);
                // if (input == ""){
                //     this->disconnectClient(x);
                //     x--;}
            }
            if(_fds[x].revents & POLLHUP)
            {
                this->disconnectClient(x);
                x--;
            }
        }
        write_msg("coucou");
    } 
    
}


// void Server::parsseInput(std::string input)
// {

// }

// void    Server::SendToChannel(std::string& name, std::string& message, int senderfd)
// {
//     std::map<std::string, channel>::iterator it = channel_list.begin();
//     bool stop = false;
//     while(it != channel_list.end() && stop == false)
//     {
//         if (it->first == name)
//             stop = true;
//         it++;
//     }

//     std::set<int>::iterator itc = it->second.members.begin();
//     std::string sender_name = _clientTab[senderfd].getNickname();
//     std::string ajusted_message = name + ": " + sender_name + ": " + message;
//     while(itc != it->second.members.end())
//     {
//         if (*itc != senderfd)
//             SendToClient(*itc, message);
//     }
// }


void Server::executeCommand(std::string input, int x)
{
    if(input.find("/") == std::string::npos)
    {
        write_msg("no command");
        return;
    }
    std::vector<std::string> cmds;
    cmds.push_back("/JOIN");
    cmds.push_back("/LIST");
    cmds.push_back("/NICK");
    if(input.find(cmds[0]) != std::string::npos)
    {
        std::string line = input.substr(cmds[0].size());
        if(line.empty())
        {
        write_msg("no args !");
        return;
        }
        write_msg("You want to join :"+line);
        addChannel(line,x);
    }
    else if(input.find(cmds[1]) != std::string::npos)
    {
        std::string line = input.substr(cmds[0].size());
        if(!line.empty())
        {
        write_msg("no args needed for /LIST!");
        return;
        }
        write_msg("List channels:\n");
        for (std::map<std::string, Channel*>::const_iterator it = _channels.begin();
            it != _channels.end();
            ++it)
            {
                std::cout << it->first << std::endl;
            }
    }
    else
        write_msg("it's another cmds");

}

void Server::addChannel(std::string channel, int x)
{
    Channel* chan = new Channel(channel);
    if (!_channels.insert(std::make_pair(channel, chan)).second)
        delete chan;
    else
        getClient(x-1)->setOperator(true);
    chan->addMembers(getClient(x-1));
}

