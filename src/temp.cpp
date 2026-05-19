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

// ELSE IF VERSION
bool    Server::checkCommands(std::string input, int fd)
{
    // std::map<int, Client>::iterator it = _clientTab.find(fd);
    std::string channel_name;
    std::string client_name;
    std::string message;
    if (input[0] == '/')
    {
        if (input.substr(1, 5) == "JOIN ")
        {
            channel_name = input.substr(5);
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
                            std::string message = channel_name + ": Cannot join channel.\r\n";
                            SendToClient(fd, message);
                        }
                    }
                    else
                        channel_list[channel_name].members.insert(fd);
                }
                else
                {
                    newChannel(channel_name, fd);
                }
            }
        }
        else if (input.substr(1, 4) == "MSG ")
        {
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
                    std::string sender_name = _clientTab[fd].getNickname();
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
            // search if the next word is a channel or a client
                // If not send an error
                // If yes send the message to all of the members fd (or clientfd)
                    // If there is more than on with the same nickname:
                        // print the list of the username of the client with the same nick
                        // ask the sender to choose between [1, n] to pick the correct usename he wants to send the msg
        }
        else if (input.substr(1, 5) == "NICK ")
        {
            std::string new_name = input.substr(5);
            if (new_name.find(' ') != std::string::npos)
            {
                message = "No space in nickname please.\r\n";
                SendToClient(fd, message);
            }
            else
                changeNickname(fd, new_name);
        }
        else if (input.substr(1, 5) == "LIST ")
        {
            std::string arg = input.substr(5);
            message = "Usage: LIST [channel, client]\r\n";

            if (arg == "channel")
                SendListChannel(fd);
            else if (arg == "client")
                SendListClient(fd);
            else
                SendToClient(fd, message);
        }
        else if (input.substr(1, 5) == "INFO ")
        {
            channel_name = input.substr(5);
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
        else if (input.substr(1, 5) == "KICK ")  // OPERATOR COMMANDS -> "[COMMAND] channel_name [command_arguiment]"
        {
            // Check if fd is Operator
                // Check if the specified user is in the channel
                    // Use erase(user->fd) on the channel
            // Check if the channel exists
            size_t end_channel_name = input.find(' ', 5);
            if (end_channel_name == std::string::npos)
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
                            message = "You have been kicked from " + channel_name + " \r\n";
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
        else if (input.substr(1, 7) == "INVITE ")
        {
            // Check if fd is Operator
            // Check is client is already a member
            // Check if invite list mode 
                // If yes: add the corresponding use to the invite list
            // send a msg to the user that he has been invited to a channel
            size_t end_client_name = input.find(' ', 7);
            if (end_client_name == std::string::npos)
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
        // else if (input.substr(1, 6) = "TOPIC ")
        // {
        //     // Check if fd is Operator
        //     // Check if command argument
        //         // If yes:
        //             // Check Topic mode
        //                 // If no restriction: change the Topic string
        //         // If no: send the topic to the client
        // }
        // else if (input.substr(1, 5) = "MODE ")
        // {
        //     // Check if fd is Operator
        //     // Check if command argument if [i, t, k, o, l]
        //         // Change the corresponding boolean
        //         // If changing to true ->
        //             // If k: check if key is "" if yes, ask to create a key
        //             // If l: check if user_limit is 0 if yes, ask a int to create a user_limit (can't be lower than the n of members)
        // }
        // else if (input.substr(1, 4) = "QUIT")
        // {
        //     // Properly close socket and disconnect client
        //         // call disconnectClient() and remove him from client_tab
        // }
        // else if (input.substr(1, 7) = "HELPBOT")
        // {
        //     // BOT IDEA
        //     // Summon help bot with a command name as argument, or nothing to get the list of commands
        //         // Answer a description of the command and the way to use it
        // }
        else
        {
            message = "Command not found.\r\n";
            SendToClient(fd, message);
            return (false);
        }
    }
    else
        return (true);
    return (false);
}