#include "../inc/Server.hpp"

void    Server::command_join(std::string input, int fd)
{
    std::string channel_name = input.substr(5);
    std::string message;

    if (channel_list.find(channel_name) != channel_list.end())
    {
        if (channel_list[channel_name].inv_only == true)
        {
            if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                channel_list[channel_name].members.insert(fd);
            else
            {
                message = channel_name + " :Cannot join channel.\r\n";
                SendToClient(fd, message);
            }
        }
        else
            channel_list[channel_name].members.insert(fd);
    }
    else
        newChannel(channel_name, fd);
}

void    Server::command_msg(std::string input, int fd)
{
    std::string message;
    std::string channel_name;
    std::string sender_name;
    size_t end_name = input.find(' ', 4);

    if (end_name == std::string::npos)
    {
        message = "Enter a message after the channel name\r\n";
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

void    Server::command_notFound(std::string input, int fd)
{
    std::string message = "Command not found.\r\n";
    SendToClient(fd, message);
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
        switch (command)
        {
            case "JOIN":
                command_join();
                break;
            case "MSG":
                command_msg();
                break;
            case "NICK":
                command_nick();
                break;
            case "LIST":
                command_list();
                break;
            case "KICK":
                command_kick();
                break;
            case "INVITE":
                command_invite();
                break;
            // case "TOPIC":
            //     command_topic();
            //     break;
            // case "MODE":
            //     command_mode();
            //     break;
            // case "QUIT":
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