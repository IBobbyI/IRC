#include "../inc/Server.hpp"

Server::Server(int port, std::string pass)
{
    _port = port;
    _password = pass;
    _idxFd = 1;
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);

    struct pollfd server_fd;
    server_fd.fd = _serverFd;
    server_fd.events = POLLIN;
    server_fd.revents = 0;
    _fds.push_back(server_fd);
    // _fds.push_back({this->getFd(), POLLIN, 0});
}

Server::~Server()
{  
    close(_serverFd);
    // free(pollfd);
}

int Server::getPort()
{
    return(_port);
}

int Server::getFd()
{
    return(_serverFd);
}

std::string Server::getPassword()
{
    return (_password);
}

void Server::bindSocket()
{
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
        error_msg("Server connexion Failed.");
    write_msg("Server connexion succesfull !");
    listen(_serverFd, MAX_CLIENTS);
}

int Server::acceptClient()
{
    struct sockaddr_in  clienAddr;
    unsigned int        clienLen;
    
    int clientFd = accept(_serverFd, (struct sockaddr *)&clienAddr, &clienLen);
    if ( clientFd < 0)
        error_msg("Failled to accept client.");
    write_msg("Client accepted !");
    return clientFd;
}

void Server::disconnectClient(int x)
{
    close(_fds[x].fd);
    _fds[x] = _fds.back();
    _fds.pop_back();
    _clientTab.erase(_fds[x].fd);
    write_msg("Client disconnected.");
    _idxFd--;
}

void Server::connectClient()
{
    int clientFd = this->acceptClient();

    struct pollfd client_fd;
    client_fd.fd = clientFd;
    client_fd.events = POLLIN;
    client_fd.revents = 0;
    _fds.push_back(client_fd);

    Client n(_idxFd, clientFd);
    _clientTab[clientFd] = n;

    // Client cl(_idxFd, clientFd);
    // _clientTab.push_back(cl);
    _clientTab[clientFd].setUsername(this->_password);
    _idxFd++;
}

// ----------------------------------------------------------------------------------------------------------

void    Server::newChannel(std::string name, int fd)
{
    channel ch;

    ch.name = name;
    ch.topic = "";
    ch.key = "";
    ch.inv_only = false;
    ch.topic_command = false;
    ch.has_key = false;
    ch.has_limit = false;
    ch.user_limit = 0;
    ch.members.insert(fd);
    ch.operators.insert(fd);

    channel_list[name] = ch;
}

void    Server::SendToClient(int fd, std::string &message)
{
    send(fd, message.c_str(), message.size(), 0);
}

void    Server::SendToAll(int senderfd, std::string& message)
{
    std::map<int, Client>::iterator it = _clientTab.begin();
    
    while(it != _clientTab.end())
    {
        if (it->first != senderfd)
            SendToClient(it->first, message);
        it++;
    }
}

void    Server::SendToChannel(std::string& name, std::string& message, int senderfd)
{
    std::map<std::string, channel>::iterator it = channel_list.begin();
    bool stop = false;
    while(it != channel_list.end() && stop == false)
    {
        if (it->first == name)
            stop = true;
        it++;
    }

    std::set<int>::iterator itc = it->second.members.begin();
    std::string sender_name = _clientTab[senderfd].getNickname();
    std::string ajusted_message = name + ": " + sender_name + ": " + message;
    while(itc != it->second.members.end())
    {
        if (*itc != senderfd)
            SendToClient(*itc, message);
    }
}

int    Server::isClient(std::string& name)
{
    std::map<int, Client>::iterator it = _clientTab.begin();
    while(it != _clientTab.end())
    {
        if (it->second.getNickname() == name)
            return (it->first);
        it++;
    }

    return (-1);
}

bool Server::isOperator(std::string &channel_name, int fd)
{
    std::set<int>::iterator it = channel_list[channel_name].operators.begin();

    while (it != channel_list[channel_name].operators.end())
    {
        if (*it == fd)
            return (true);
        it++;
    }
    return (false);
}

bool    Server::isMember(std::string &channel_name, int fd)
{
    std::set<int>::iterator it = channel_list[channel_name].members.begin();

    while (it != channel_list[channel_name].members.end())
    {
        if (*it == fd)
            return (true);
        it++;
    }
    return (false);
}

void    Server::changeNickname(int fd, std::string name)
{
    _clientTab[fd].setNickname(name);
}

void Server::SendListChannel(int fd)
{
    std::string message = "Channel list: -------------\r\n";
    std::map<std::string, channel>::iterator it = channel_list.begin();
    SendToClient(fd, message);

    while(it != channel_list.end())
    {
        message = "- " + it->first + " \r\n";
        SendToClient(fd, message);
        it++;
    }
}

void Server::SendListClient(int fd)
{
    std::string message = "Client list: -------------\r\n";
    std::map<int, Client>::iterator it = _clientTab.begin();
    SendToClient(fd, message);

    while(it != _clientTab.end())
    {
        message = "- " + it->second.getNickname() + " \r\n";
        SendToClient(fd, message);
        it++;
    }
}

std::string Server::getClientInfo(int fd)
{
    std::string user_name = _clientTab[fd].getPrintableUsername();
    std::string nick_name = _clientTab[fd].getNickname();
    std::string message = nick_name + "'s username is: " + user_name + "\r\n";
    return (message);
}

std::string Server::getChannelMembers(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].members.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].members.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelOperators(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].operators.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].operators.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelInvited(std::string channel_name)
{
    std::set<int>::iterator it = channel_list[channel_name].invite_list.begin();
    std::string list;
    std::string name;

    while (it != channel_list[channel_name].invite_list.end())
    {
        name = _clientTab[*it].getNickname();
        list.append(name);
        it++;
        if (it != channel_list[channel_name].members.end())
            list.append(", ");
    }
    return (list);
}

std::string Server::getChannelInfo(std::string name)
{
    std::string members = getChannelMembers(name);
    char         n_member = static_cast<char>(channel_list[name].members.size());
    std::string operators = getChannelOperators(name);
    char         n_op = static_cast<char>(channel_list[name].operators.size());
    std::string invited = getChannelInvited(name);
    char         n_inv = static_cast<char>(channel_list[name].invite_list.size());
    std::string message = name + " have " + n_member + " members, " + n_op + " operators and " + n_inv + " invited client.\nMembers:" + members + "\nOperators: " + operators + "\nInvited client: " + invited + "\r\n";
    return (message);
}

// SWITCH CASE VERSION
void    Server::command_join(std::string input, int fd)
{
    std::string channel_name = input.substr(5);
    std::string message;

    if (channel_name.find(' ') != std::string::npos)
    {
        message = "Channel name can't have any space in it.\r\n";
        SendToClient(fd, message);
    }
    else
    {
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (channel_list[channel_name].inv_only == true)
            {
                if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                    channel_list[channel_name].members.insert(fd);
                else
                {
                    message = channel_name + ": Cannot join channel.\r\n";
                    SendToClient(fd, message);
                }
            }
            else
                channel_list[channel_name].members.insert(fd);
        }
        else
            newChannel(channel_name, fd);
    }
}

void    Server::command_msg(std::string input, int fd)
{
    std::string message;
    std::string channel_name;
    std::string sender_name;
    size_t end_name = input.find(' ', 4);

    if (end_name == std::string::npos)
    {
        message = "Enter a message after the target name\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(4, (end_name - 4));
        if (isClient(channel_name) != -1)
        {
            int fdToSend = isClient(channel_name);
            sender_name = _clientTab[fd].getNickname();
            message = sender_name + " send to you: " + input.substr(end_name);
            SendToClient(fdToSend, message);
        }
        else if (channel_list.find(channel_name) != channel_list.end() && isMember(channel_name, fd))
        {
            message = input.substr(end_name);
            SendToChannel(channel_name, message, fd);
        }
        else
        {
            message = "Usage: /MSG [client_name or channel_name] [message_to_send]\r\n";
            SendToClient(fd, message);
        }
    }
}

void    Server::command_nick(std::string input, int fd)
{
    std::string new_name = input.substr(5);
    std::string message;

    if (new_name.find(' ') != std::string::npos)
    {
        message = "No space in nickname please.\r\n";
        SendToClient(fd, message);
    }
    else
        changeNickname(fd, new_name);
}

void    Server::command_list(std::string input, int fd)
{
    std::string arg = input.substr(5);
    std::string message = "Usage: LIST [channel, client]\r\n";

    if (arg == "channel")
        SendListChannel(fd);
    else if (arg == "client")
        SendListClient(fd);
    else
        SendToClient(fd, message);
}

void    Server::command_info(std::string input, int fd)
{
    std::string channel_name = input.substr(5);
    std::string message;
    int fdGetInfo = isClient(channel_name);
    if (fdGetInfo != -1)
    {
        message = getClientInfo(fdGetInfo);
        SendToClient(fd, message);
    }
    else if (channel_list.find(channel_name) != channel_list.end())
    {
        message = getChannelInfo(channel_name);
        SendToClient(fd, message);
    }
    else
    {
        message = "Usage: /INFO [Channel_name or Client_name]";
        SendToClient(fd, message);
    }
}

void    Server::command_kick(std::string input, int fd)
{
    size_t end_channel_name = input.find(' ', 5);
    std::string message;
    std::string channel_name;
    std::string client_name;

    if (end_name == std::string::npos)
    {
        message = "Usage: /KICK [channel_name] [client_to_kick]\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(5, (end_channel_name - 5));
        client_name = input.substr(end_channel_name);
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (isOperator(channel_name, fd))
            {
                int fdToKick = isClient(client_name);
                if (fdToKick != -1 && isMember(channel_name, fdToKick))
                {
                    channel_list[channel_name].members.erase(fdToKick);
                    message = "You have been kicked from " + channel_name " \r\n";
                    SendToClient(fdToKick, message);
                }
                else
                {
                    message = "Wrong Client name\r\n";
                    SendToClient(fd, message);
                }
            }
            else
            {
                message = "You have to be an operator to use the KICK command\r\n";
                SendToClient(fd, message);
            }
        }
        else
        {
            message = "Channel not find\r\n";
            SendToClient(fd, message);
        }
    }
}

void    Server::command_invite(std::string input, int fd)
{
    size_t end_client_name = input.find(' ', 7);
    std::string message;
    std::string channel_name;
    std::string client_name;

    if (end_name == std::string::npos)
    {
        message = "Usage: /INVITE [client_name] [channel_name]\r\n";
        SendToClient(fd, message);
    }
    else
    {
        channel_name = input.substr(end_client_name);
        client_name = input.substr(7, (end_client_name - 7));
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (isOperator(channel_name, fd) && channel_list[channel_name].inv_only == true)
            {
                int fdToAdd = isClient(client_name);
                if (fdToAdd != -1 && !isMember(channel_name, fdToAdd))
                {
                    channel_list[channel_name].invite_list.insert(fdToAdd);
                    message = "You have beed invited to " + channel_name + ".\r\n";
                    SendToClient(fdToAdd, message);
                }
                else
                {
                    message = "Wrong Client name\r\n";
                    SendToClient(fd, message);
                }
            }
            else
            {
                message = "You have to be an operator to use the INVITE command\r\n";
                SendToClient(fd, message);
            }
        }
        else
        {
            message = "Channel not find\r\n";
            SendToClient(fd, message);
        }
    }
}

void    Server::command_topic(std::string input, int fd)
{
}

void    Server::command_mode(std::string input, int fd)
{
}

void    Server::command_quit(std::string input, int fd)
{
}

void    Server::command_helpbot(std::string input, int fd)
{
}

void    Server::command_notFound(std::string input, int fd)
{
    std::string message = "Command not found.\r\n";
    SendToClient(fd, message);
}

int     Server::defineCommand(std::string command)
{
    int i = 0;
    std::string[10] list = {"JOIN", "MSG", "NICK", "LIST", "INFO", "KICK", "INVITE", "TOPIC", "MODE", "QUIT"};

    while (i < 10)
    {
        if (command == list[i])
            return (i + 1);
        i++;
    }
    return (-1);
}

bool    Server::checkCommands(std::string input, int fd)
{
    // std::map<int, Client>::iterator it = _clientTab.find(fd);
    std::string channel_name;
    std::string client_name;
    std::string message;
    if (input[0] == '/')
    {
        std::string command;
        size_t end_command_name = input.find(' ', 1);
        if (end_command_name == std::string::npos)
            command = input.substr(1);
        else
            command = input.substr(1, (end_command_name - 1))
        int c = defineCommand(command);
        switch (c)
        {
            case 1:
                command_join(input, fd);
                break;
            case 2:
                command_msg(input, fd);
                break;
            case 3:
                command_nick(input, fd);
                break;
            case 4:
                command_list(input, fd);
                break;
            case 5;
                command_info(input, fd);
                break;
            case 6:
                command_kick(input, fd);
                break;
            case 7:
                command_invite(input, fd);
                break;
            // case 8:
            //     command_topic();
            //     break;
            // case 9:
            //     command_mode();
            //     break;
            // case 10:
            //     command_quit();
            //     break;
            default:
                command_notFound();
        }
    }
    else
        return (true);
    return (false);
}


std::string Server::readMessage(int fd)
{
    std::string input;
    char buffer[1024];

    int n = recv(fd, buffer, sizeof(buffer), 0);
    if (n > 0)
    {
        input.append(buffer, n);
        if (checkCommands(input, fd))
        {
            std::map<int, Client>::iterator it = _clientTab.find(fd);
            std::string message = it->second.getNickname() + ": " + input;
            SendToAll(fd, message);
        }
    }
    return (input);
}

// ----------------------------------------------------------------------------------------------------------


void Server::monitor()
{
    while(1)
    {
        poll(_fds.data(), _idxFd, 1000);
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
                std::string input = readMessage(_fds[x].fd);
                // Replace readInput by readMessage
                if (input.empty()){
                    this->disconnectClient(x);
                    x--;}
            }
            if(_fds[x].revents & POLLHUP)
            {
                this->disconnectClient(x);
                x--;
            }
        }
        write_msg("Server status");
    } 
}
